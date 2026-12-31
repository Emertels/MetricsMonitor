#pragma once
#include "stdafx.h"
#include "MetricsMonitor.h"
#include "Common.h"
#include "SkinManager.h"
#include <algorithm>
#include <ctime>
#include <fstream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

namespace BackupManager
{
    struct BackupEntry
    {
        std::wstring file_name;
        std::wstring full_path;
        std::wstring timestamp;
        std::wstring scopes;
        std::wstring history_file;
        std::wstring global_cfg_file;
        std::wstring plugins_dir;
        std::wstring skins_dir;
        bool is_zip{ false };
        ULONGLONG size_bytes{};
        FILETIME write_time{};
    };

    inline bool EndsWithNoCase(const std::wstring& s, const std::wstring& suf)
    {
        if (s.size() < suf.size()) return false;
        std::wstring a = s.substr(s.size() - suf.size());
        std::wstring b = suf;
        std::transform(a.begin(), a.end(), a.begin(), ::towlower);
        std::transform(b.begin(), b.end(), b.begin(), ::towlower);
        return a == b;
    }

    inline std::wstring GetTarPath()
    {
        wchar_t sysDir[MAX_PATH]{};
        ::GetSystemDirectoryW(sysDir, MAX_PATH);
        std::wstring p = std::wstring(sysDir) + L"\\tar.exe";
        if (::GetFileAttributesW(p.c_str()) != INVALID_FILE_ATTRIBUTES)
            return p;
        return L"";
    }

    inline bool RunHiddenProcess(const std::wstring& cmdLine, std::string* outStdout = nullptr)
    {
        SECURITY_ATTRIBUTES sa{};
        sa.nLength = sizeof(sa);
        sa.bInheritHandle = TRUE;
        HANDLE hRead = nullptr, hWrite = nullptr;
        if (outStdout)
        {
            if (!::CreatePipe(&hRead, &hWrite, &sa, 0))
                return false;
            ::SetHandleInformation(hRead, HANDLE_FLAG_INHERIT, 0);
        }
        STARTUPINFOW si{};
        si.cb = sizeof(si);
        si.dwFlags = STARTF_USESHOWWINDOW;
        si.wShowWindow = SW_HIDE;
        if (outStdout)
        {
            si.dwFlags |= STARTF_USESTDHANDLES;
            si.hStdOutput = hWrite;
            si.hStdError = hWrite;
        }
        PROCESS_INFORMATION pi{};
        std::wstring mutableCmd = cmdLine;
        BOOL ok = ::CreateProcessW(nullptr, &mutableCmd[0], nullptr, nullptr, outStdout ? TRUE : FALSE,
            CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi);
        if (hWrite) ::CloseHandle(hWrite);
        if (!ok)
        {
            if (hRead) ::CloseHandle(hRead);
            return false;
        }
        if (outStdout && hRead)
        {
            char buf[4096];
            DWORD read = 0;
            while (::ReadFile(hRead, buf, sizeof(buf), &read, nullptr) && read > 0)
                outStdout->append(buf, read);
            ::CloseHandle(hRead);
        }
        ::WaitForSingleObject(pi.hProcess, 30000);
        DWORD exitCode = 1;
        ::GetExitCodeProcess(pi.hProcess, &exitCode);
        ::CloseHandle(pi.hThread);
        ::CloseHandle(pi.hProcess);
        return exitCode == 0;
    }

    inline std::wstring UnescapeEnvValue(const std::wstring& s);

    inline void ParseEnvMetadata(const std::vector<std::wstring>& lines, BackupEntry& e)
    {
        for (const auto& ln : lines)
        {
            if (ln.rfind(L"MM_BACKUP_TIMESTAMP=\"", 0) == 0 && ln.size() > 22)
                e.timestamp = UnescapeEnvValue(ln.substr(21, ln.size() - 22));
            else if (ln.rfind(L"MM_BACKUP_SCOPES=\"", 0) == 0 && ln.size() > 19)
                e.scopes = UnescapeEnvValue(ln.substr(18, ln.size() - 19));
            else if (ln.rfind(L"MM_BACKUP_HISTORY_FILE=\"", 0) == 0 && ln.size() > 25)
                e.history_file = UnescapeEnvValue(ln.substr(24, ln.size() - 25));
            else if (ln.rfind(L"MM_BACKUP_GLOBAL_CFG=\"", 0) == 0 && ln.size() > 23)
                e.global_cfg_file = UnescapeEnvValue(ln.substr(22, ln.size() - 23));
            else if (ln.rfind(L"MM_BACKUP_PLUGINS_DIR=\"", 0) == 0 && ln.size() > 24)
                e.plugins_dir = UnescapeEnvValue(ln.substr(23, ln.size() - 24));
            else if (ln.rfind(L"MM_BACKUP_SKINS_DIR=\"", 0) == 0 && ln.size() > 22)
                e.skins_dir = UnescapeEnvValue(ln.substr(21, ln.size() - 22));
            else if (!ln.empty() && ln[0] != L'#' && ln.rfind(L"MM_BACKUP_", 0) != 0)
                break;
        }
    }

    inline bool ReadZipMetadata(const std::wstring& zipPath, BackupEntry& e)
    {
        struct CacheVal { ULONGLONG sz; FILETIME ft; std::wstring ts; std::wstring sc; };
        static std::map<std::wstring, CacheVal> s_cache;
        auto it = s_cache.find(zipPath);
        if (it != s_cache.end() && it->second.sz == e.size_bytes && ::CompareFileTime(&it->second.ft, &e.write_time) == 0)
        {
            e.timestamp = it->second.ts;
            e.scopes = it->second.sc;
            return true;
        }
        std::wstring tar = GetTarPath();
        if (tar.empty())
            return false;
        std::string raw;
        std::wstring cmd = L"\"" + tar + L"\" -x -O -f \"" + zipPath + L"\" backup.env";
        if (!RunHiddenProcess(cmd, &raw) || raw.empty())
        {
            raw.clear();
            cmd = L"\"" + tar + L"\" -x -O -f \"" + zipPath + L"\" ./backup.env";
            if (!RunHiddenProcess(cmd, &raw) || raw.empty())
                return false;
        }
        size_t off = (raw.size() >= 3 && static_cast<unsigned char>(raw[0]) == 0xEF && static_cast<unsigned char>(raw[1]) == 0xBB && static_cast<unsigned char>(raw[2]) == 0xBF) ? 3 : 0;
        std::wstring text = CCommon::StrToUnicode(raw.substr(off).c_str(), true);
        std::vector<std::wstring> lines;
        std::wstring cur;
        for (wchar_t ch : text)
        {
            if (ch == L'\r') continue;
            if (ch == L'\n') { lines.push_back(cur); cur.clear(); }
            else cur.push_back(ch);
        }
        if (!cur.empty()) lines.push_back(cur);
        ParseEnvMetadata(lines, e);
        s_cache[zipPath] = { e.size_bytes, e.write_time, e.timestamp, e.scopes };
        return true;
    }

    inline std::wstring GetTempStageDir(const wchar_t* tag)
    {
        wchar_t tempRoot[MAX_PATH]{};
        ::GetTempPathW(MAX_PATH, tempRoot);
        std::wstring dir = tempRoot;
        if (!dir.empty() && dir.back() != L'\\' && dir.back() != L'/')
            dir.push_back(L'\\');
        dir += std::wstring(L"mm_") + tag + L"_" + std::to_wstring(::GetTickCount64()) + L"_" + std::to_wstring(::GetCurrentProcessId());
        ::CreateDirectoryW(dir.c_str(), nullptr);
        return dir;
    }

    inline std::wstring GetBackupDir()
    {
        std::wstring dir = theApp.m_config_dir;
        if (!dir.empty() && dir.back() != L'\\' && dir.back() != L'/')
            dir.push_back(L'\\');
        dir += L"config-backup";
        ::CreateDirectoryW(dir.c_str(), nullptr);
        return dir;
    }

    inline std::wstring EscapeEnvValue(const std::wstring& s)
    {
        std::wstring out;
        out.reserve(s.size() + 8);
        for (wchar_t ch : s)
        {
            if (ch == L'\\') out += L"\\\\";
            else if (ch == L'"') out += L"\\\"";
            else if (ch == L'\r') out += L"\\r";
            else if (ch == L'\n') out += L"\\n";
            else out.push_back(ch);
        }
        return out;
    }

    inline std::wstring UnescapeEnvValue(const std::wstring& s)
    {
        std::wstring out;
        out.reserve(s.size());
        for (size_t i = 0; i < s.size(); ++i)
        {
            if (s[i] == L'\\' && i + 1 < s.size())
            {
                wchar_t nx = s[++i];
                if (nx == L'\\') out.push_back(L'\\');
                else if (nx == L'"') out.push_back(L'"');
                else if (nx == L'r') out.push_back(L'\r');
                else if (nx == L'n') out.push_back(L'\n');
                else { out.push_back(L'\\'); out.push_back(nx); }
            }
            else
            {
                out.push_back(s[i]);
            }
        }
        return out;
    }

    inline int SectionScope(const std::wstring& section)
    {
        // 0 = main (Widget), 1 = taskbar, 2 = general, 3 = history
        if (section == L"config" || section == L"skins" || section == L"plugin_display_str_main_window" || section.rfind(L"skin_", 0) == 0)
            return 0;
        if (section == L"task_bar" || section == L"taskbar_default_style" || section == L"plugin_display_str_taskbar_window")
            return 1;
        if (section == L"histroy_traffic")
            return 3;
        return 2;
    }

    inline int KeyScope(const std::wstring& section, const std::wstring& key)
    {
        if (section == L"general" && key == L"abbreviate_metric_names")
            return 0;
        if (section == L"config")
        {
            if (key == L"show_task_bar_wnd")
                return 1;
            if (key == L"show_notify_icon" || key == L"notify_icon_selected" || key == L"plugin_disabled")
                return 2;
        }
        return SectionScope(section);
    }

    inline bool ReadUtf8FileLines(const std::wstring& path, std::vector<std::wstring>& outLines, bool& outHasBom)
    {
        outLines.clear();
        outHasBom = false;
        std::ifstream ifs(path, std::ios::binary);
        if (!ifs.is_open())
            return false;
        std::string bytes((std::istreambuf_iterator<char>(ifs)), std::istreambuf_iterator<char>());
        ifs.close();
        size_t offset = 0;
        if (bytes.size() >= 3 && static_cast<unsigned char>(bytes[0]) == 0xEF && static_cast<unsigned char>(bytes[1]) == 0xBB && static_cast<unsigned char>(bytes[2]) == 0xBF)
        {
            outHasBom = true;
            offset = 3;
        }
        std::wstring text = CCommon::StrToUnicode(bytes.substr(offset).c_str(), true);
        std::wstring cur;
        for (wchar_t ch : text)
        {
            if (ch == L'\r') continue;
            if (ch == L'\n') { outLines.push_back(cur); cur.clear(); }
            else cur.push_back(ch);
        }
        if (!cur.empty()) outLines.push_back(cur);
        return true;
    }

    inline bool WriteUtf8FileAtomic(const std::wstring& path, const std::wstring& text, bool withBom)
    {
        std::wstring tmpPath = path + L".tmp";
        std::string utf8 = CCommon::UnicodeToStr(text.c_str(), true);
        std::ofstream ofs(tmpPath, std::ios::binary | std::ios::trunc);
        if (!ofs.is_open())
            return false;
        if (withBom)
        {
            const unsigned char bom[3] = { 0xEF, 0xBB, 0xBF };
            ofs.write(reinterpret_cast<const char*>(bom), 3);
        }
        ofs.write(utf8.data(), static_cast<std::streamsize>(utf8.size()));
        ofs.flush();
        bool ok = ofs.good();
        ofs.close();
        if (!ok)
        {
            ::DeleteFileW(tmpPath.c_str());
            return false;
        }
        if (!::MoveFileExW(tmpPath.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
        {
            ::DeleteFileW(tmpPath.c_str());
            return false;
        }
        return true;
    }

    inline bool CopyFileAtomic(const std::wstring& src, const std::wstring& dst)
    {
        if (::GetFileAttributesW(src.c_str()) == INVALID_FILE_ATTRIBUTES)
            return false;
        std::wstring tmpPath = dst + L".tmp";
        if (!::CopyFileW(src.c_str(), tmpPath.c_str(), FALSE))
        {
            ::DeleteFileW(tmpPath.c_str());
            return false;
        }
        if (!::MoveFileExW(tmpPath.c_str(), dst.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
        {
            ::DeleteFileW(tmpPath.c_str());
            return false;
        }
        return true;
    }

    inline std::wstring GetHistoryDataPath()
    {
        std::wstring dir = theApp.m_config_dir;
        if (!dir.empty() && dir.back() != L'\\' && dir.back() != L'/')
            dir.push_back(L'\\');
        return dir + L"history_traffic.dat";
    }

    inline ULONGLONG GetFileSizeBytes(const std::wstring& path)
    {
        WIN32_FILE_ATTRIBUTE_DATA fad{};
        if (!::GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &fad))
            return 0;
        if (fad.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
            return 0;
        LARGE_INTEGER li{};
        li.LowPart = fad.nFileSizeLow;
        li.HighPart = static_cast<LONG>(fad.nFileSizeHigh);
        return static_cast<ULONGLONG>(li.QuadPart);
    }

    inline ULONGLONG GetDirSizeBytes(const std::wstring& dir)
    {
        ULONGLONG total = 0;
        WIN32_FIND_DATAW fd{};
        HANDLE h = ::FindFirstFileW((dir + L"\\*").c_str(), &fd);
        if (h == INVALID_HANDLE_VALUE)
            return 0;
        do
        {
            if (wcscmp(fd.cFileName, L".") == 0 || wcscmp(fd.cFileName, L"..") == 0) continue;
            std::wstring child = dir + L"\\" + fd.cFileName;
            if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
                total += GetDirSizeBytes(child);
            else
            {
                LARGE_INTEGER li{};
                li.LowPart = fd.nFileSizeLow;
                li.HighPart = static_cast<LONG>(fd.nFileSizeHigh);
                total += static_cast<ULONGLONG>(li.QuadPart);
            }
        } while (::FindNextFileW(h, &fd));
        ::FindClose(h);
        return total;
    }

    inline std::vector<BackupEntry> ListBackups(bool newestFirst = true)
    {
        std::vector<BackupEntry> list;
        std::wstring dir = GetBackupDir();
        auto scanPattern = [&](const wchar_t* pattern, bool isZip) {
            WIN32_FIND_DATAW fd{};
            HANDLE hFind = ::FindFirstFileW((dir + L"\\" + pattern).c_str(), &fd);
            if (hFind == INVALID_HANDLE_VALUE)
                return;
            do
            {
                if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
                    continue;
                BackupEntry e;
                e.file_name = fd.cFileName;
                e.full_path = dir + L"\\" + e.file_name;
                e.is_zip = isZip;
                e.write_time = fd.ftLastWriteTime;
                LARGE_INTEGER li{};
                li.LowPart = fd.nFileSizeLow;
                li.HighPart = static_cast<LONG>(fd.nFileSizeHigh);
                e.size_bytes = static_cast<ULONGLONG>(li.QuadPart);

                if (isZip)
                {
                    ReadZipMetadata(e.full_path, e);
                }
                else
                {
                    std::vector<std::wstring> lines;
                    bool dummyBom = false;
                    if (ReadUtf8FileLines(e.full_path, lines, dummyBom))
                        ParseEnvMetadata(lines, e);
                    if (!e.history_file.empty())
                        e.size_bytes += GetFileSizeBytes(dir + L"\\" + e.history_file);
                    if (!e.global_cfg_file.empty())
                        e.size_bytes += GetFileSizeBytes(dir + L"\\" + e.global_cfg_file);
                    if (!e.plugins_dir.empty())
                        e.size_bytes += GetDirSizeBytes(dir + L"\\" + e.plugins_dir);
                    if (!e.skins_dir.empty())
                        e.size_bytes += GetDirSizeBytes(dir + L"\\" + e.skins_dir);
                }
                if (e.timestamp.empty())
                {
                    SYSTEMTIME stUtc{}, stLocal{};
                    ::FileTimeToSystemTime(&fd.ftLastWriteTime, &stUtc);
                    ::SystemTimeToTzSpecificLocalTime(nullptr, &stUtc, &stLocal);
                    wchar_t buf[64]{};
                    swprintf_s(buf, L"%04d-%02d-%02d %02d:%02d:%02d", stLocal.wYear, stLocal.wMonth, stLocal.wDay, stLocal.wHour, stLocal.wMinute, stLocal.wSecond);
                    e.timestamp = buf;
                }
                list.push_back(std::move(e));
            } while (::FindNextFileW(hFind, &fd));
            ::FindClose(hFind);
        };
        scanPattern(L"backup_*.zip", true);
        scanPattern(L"backup_*.env", false);

        std::sort(list.begin(), list.end(), [newestFirst](const BackupEntry& a, const BackupEntry& b) {
            int cmp = ::CompareFileTime(&a.write_time, &b.write_time);
            if (cmp != 0) return newestFirst ? (cmp > 0) : (cmp < 0);
            return newestFirst ? (a.file_name > b.file_name) : (a.file_name < b.file_name);
        });
        return list;
    }

    inline void RemoveDirRecursive(const std::wstring& dir)
    {
        WIN32_FIND_DATAW fd{};
        HANDLE h = ::FindFirstFileW((dir + L"\\*").c_str(), &fd);
        if (h != INVALID_HANDLE_VALUE)
        {
            do
            {
                if (wcscmp(fd.cFileName, L".") == 0 || wcscmp(fd.cFileName, L"..") == 0) continue;
                std::wstring child = dir + L"\\" + fd.cFileName;
                if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) RemoveDirRecursive(child);
                else ::DeleteFileW(child.c_str());
            } while (::FindNextFileW(h, &fd));
            ::FindClose(h);
        }
        ::RemoveDirectoryW(dir.c_str());
    }

    inline void CopyDirRecursive(const std::wstring& src, const std::wstring& dst)
    {
        ::CreateDirectoryW(dst.c_str(), nullptr);
        WIN32_FIND_DATAW fd{};
        HANDLE h = ::FindFirstFileW((src + L"\\*").c_str(), &fd);
        if (h != INVALID_HANDLE_VALUE)
        {
            do
            {
                if (wcscmp(fd.cFileName, L".") == 0 || wcscmp(fd.cFileName, L"..") == 0) continue;
                std::wstring sChild = src + L"\\" + fd.cFileName;
                std::wstring dChild = dst + L"\\" + fd.cFileName;
                if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) CopyDirRecursive(sChild, dChild);
                else ::CopyFileW(sChild.c_str(), dChild.c_str(), FALSE);
            } while (::FindNextFileW(h, &fd));
            ::FindClose(h);
        }
    }

    inline void CopyPluginConfigsRecursive(const std::wstring& src, const std::wstring& dst, bool& createdRoot, const std::wstring& rootDst)
    {
        WIN32_FIND_DATAW pfd{};
        HANDLE hP = ::FindFirstFileW((src + L"\\*").c_str(), &pfd);
        if (hP == INVALID_HANDLE_VALUE)
            return;
        do
        {
            if (wcscmp(pfd.cFileName, L".") == 0 || wcscmp(pfd.cFileName, L"..") == 0) continue;
            std::wstring sChild = src + L"\\" + pfd.cFileName;
            std::wstring dChild = dst + L"\\" + pfd.cFileName;
            if (pfd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
            {
                CopyPluginConfigsRecursive(sChild, dChild, createdRoot, rootDst);
            }
            else
            {
                std::wstring low = pfd.cFileName;
                std::transform(low.begin(), low.end(), low.begin(), ::towlower);
                bool isCfg = (low.size() > 4 && (low.substr(low.size() - 4) == L".ini" || low.substr(low.size() - 4) == L".cfg" || low.substr(low.size() - 4) == L".xml")) ||
                             (low.size() > 5 && low.substr(low.size() - 5) == L".json");
                if (!isCfg) continue;
                if (!createdRoot)
                {
                    ::CreateDirectoryW(rootDst.c_str(), nullptr);
                    createdRoot = true;
                }
                ::CreateDirectoryW(dst.c_str(), nullptr);
                ::CopyFileW(sChild.c_str(), dChild.c_str(), FALSE);
            }
        } while (::FindNextFileW(hP, &pfd));
        ::FindClose(hP);
    }

    inline bool IsBuiltinSkinFolder(const std::wstring& name)
    {
        if (name == L"Skin 00 (Default)" || name == L"Skin 01 (Blue)")
            return true;
        for (int i = 2; i <= 15; ++i)
        {
            wchar_t buf[16]{};
            swprintf_s(buf, L"Skin %02d", i);
            if (name == buf) return true;
        }
        return false;
    }

    inline bool DeleteBackup(const BackupEntry& entry)
    {
        if (entry.is_zip)
            return ::DeleteFileW(entry.full_path.c_str()) != FALSE;
        std::wstring dir = GetBackupDir();
        if (!entry.history_file.empty())
            ::DeleteFileW((dir + L"\\" + entry.history_file).c_str());
        if (!entry.global_cfg_file.empty())
            ::DeleteFileW((dir + L"\\" + entry.global_cfg_file).c_str());
        if (!entry.plugins_dir.empty())
            RemoveDirRecursive(dir + L"\\" + entry.plugins_dir);
        if (!entry.skins_dir.empty())
            RemoveDirRecursive(dir + L"\\" + entry.skins_dir);
        return ::DeleteFileW(entry.full_path.c_str()) != FALSE;
    }

    inline void PruneOldBackups(int maxCount)
    {
        if (maxCount < 1) maxCount = 1;
        auto items = ListBackups();
        for (size_t i = static_cast<size_t>(maxCount); i < items.size(); ++i)
            DeleteBackup(items[i]);
    }

    inline bool CreateBackup(std::wstring* outMasterPath = nullptr, bool forceAllScopes = false)
    {
        const auto& gd = theApp.m_general_data;
        const bool scMain = forceAllScopes || gd.backup_scope_main;
        const bool scTaskbar = forceAllScopes || gd.backup_scope_taskbar;
        const bool scGeneral = forceAllScopes || gd.backup_scope_general;
        const bool scHistory = forceAllScopes || gd.backup_scope_history;
        if (!scMain && !scTaskbar && !scGeneral && !scHistory)
            return false;

        // Flush latest settings and per-skin Widget customizations to config.ini first
        theApp.SaveConfig();
        CSkinManager::Instance().Save();

        std::vector<std::wstring> cfgLines;
        bool hasBom = true;
        ReadUtf8FileLines(theApp.m_config_path, cfgLines, hasBom);

        SYSTEMTIME st{};
        ::GetLocalTime(&st);
        wchar_t tsHuman[64]{}, tsFile[64]{};
        swprintf_s(tsHuman, L"%04d-%02d-%02d %02d:%02d:%02d", st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond);
        swprintf_s(tsFile, L"%02d-%02d-%04d_%02d.%02d.%02d", st.wDay, st.wMonth, st.wYear, st.wHour, st.wMinute, st.wSecond);

        std::wstring scopes;
        auto addScope = [&](const wchar_t* s) { if (!scopes.empty()) scopes += L","; scopes += s; };
        if (scMain) addScope(L"main");
        if (scTaskbar) addScope(L"taskbar");
        if (scGeneral) addScope(L"general");

        std::wstring dir = GetBackupDir();
        std::wstring stage = GetTempStageDir(L"bak_create");
        std::vector<std::wstring> zipItems;

        std::wstring historyName;
        if (scHistory)
        {
            std::wstring srcHist = GetHistoryDataPath();
            if (::GetFileAttributesW(srcHist.c_str()) != INVALID_FILE_ATTRIBUTES)
            {
                if (::CopyFileW(srcHist.c_str(), (stage + L"\\history_traffic.dat").c_str(), FALSE) != FALSE)
                {
                    historyName = L"history_traffic.dat";
                    zipItems.push_back(historyName);
                    addScope(L"history");
                }
            }
        }
        // Archive global_cfg.ini and recursive plugin configuration files inside the single zip
        std::wstring globalCfgName;
        std::wstring pluginBakDir;
        if (scGeneral)
        {
            std::wstring srcGlobal = theApp.m_module_dir;
            if (!srcGlobal.empty() && srcGlobal.back() != L'\\' && srcGlobal.back() != L'/')
                srcGlobal.push_back(L'\\');
            srcGlobal += L"global_cfg.ini";
            if (::GetFileAttributesW(srcGlobal.c_str()) != INVALID_FILE_ATTRIBUTES)
            {
                if (::CopyFileW(srcGlobal.c_str(), (stage + L"\\global_cfg.ini").c_str(), FALSE) != FALSE)
                {
                    globalCfgName = L"global_cfg.ini";
                    zipItems.push_back(globalCfgName);
                }
            }
            std::wstring pluginsSrc = theApp.m_module_dir;
            if (!pluginsSrc.empty() && pluginsSrc.back() != L'\\' && pluginsSrc.back() != L'/')
                pluginsSrc.push_back(L'\\');
            pluginsSrc += L"plugins";
            std::wstring stagePlugins = stage + L"\\plugins";
            bool createdPluginBak = false;
            CopyPluginConfigsRecursive(pluginsSrc, stagePlugins, createdPluginBak, stagePlugins);
            if (createdPluginBak)
            {
                pluginBakDir = L"plugins";
                zipItems.push_back(L"plugins");
            }
        }

        // Archive active/auto-adapt skins AND all custom user-created skin folders inside the single zip
        std::wstring skinsBakDir;
        if (scMain)
        {
            std::wstring skinsRoot = theApp.m_skin_path;
            while (!skinsRoot.empty() && (skinsRoot.back() == L'\\' || skinsRoot.back() == L'/'))
                skinsRoot.pop_back();
            std::wstring stageSkins = stage + L"\\skins";
            WIN32_FIND_DATAW sfd{};
            HANDLE hS = ::FindFirstFileW((skinsRoot + L"\\*").c_str(), &sfd);
            if (hS != INVALID_HANDLE_VALUE)
            {
                do
                {
                    if (!(sfd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) continue;
                    std::wstring sName = sfd.cFileName;
                    if (sName == L"." || sName == L"..") continue;
                    bool shouldCopy = !IsBuiltinSkinFolder(sName)
                        || sName == theApp.m_cfg_data.m_skin_name
                        || sName == theApp.m_cfg_data.skin_name_dark_mode
                        || sName == theApp.m_cfg_data.skin_name_light_mode
                        || sName == theApp.m_cfg_data.skin_schedule_dark_skin
                        || sName == theApp.m_cfg_data.skin_schedule_light_skin;
                    if (!shouldCopy) continue;
                    if (skinsBakDir.empty())
                    {
                        skinsBakDir = L"skins";
                        ::CreateDirectoryW(stageSkins.c_str(), nullptr);
                    }
                    CopyDirRecursive(skinsRoot + L"\\" + sName, stageSkins + L"\\" + sName);
                } while (::FindNextFileW(hS, &sfd));
                ::FindClose(hS);
            }
            if (!skinsBakDir.empty())
                zipItems.push_back(L"skins");
        }

        std::wstring env;
        env += L"# MetricsMonitor V1.1.0 Full Configuration Backup (.zip)\r\n";
        env += L"# Covers: widget (all 9 items visible by default, widget_item_order, reflow, corner=0/margin_mm=15, font_size=10, opacity, tooltip_opacity, bold, label/value colors, texts, skins, skin_schedule_*, abbreviate_metric_names), taskbar (5 default items UP/DOWN/CPU/GPU/MEM, show_task_bar_wnd, order, texts, label/value colors, abbrev, font_size=10, bold, back_opacity, tooltip_opacity, Direct2D), general (notify_tip, notify_icon, plugin_disabled, backup, language, global_cfg.ini, plugins), histroy_traffic (oldest_first, sort_col, sort_asc, hidden_columns, use_log_scale, sunday_first, view_type, history_traffic.dat)\r\n";
        env += L"MM_BACKUP_VERSION=\"1.1.0\"\r\n";
        env += L"MM_BACKUP_TIMESTAMP=\"" + std::wstring(tsHuman) + L"\"\r\n";
        env += L"MM_BACKUP_SCOPES=\"" + scopes + L"\"\r\n";
        if (!historyName.empty())
            env += L"MM_BACKUP_HISTORY_FILE=\"" + historyName + L"\"\r\n";
        if (!globalCfgName.empty())
            env += L"MM_BACKUP_GLOBAL_CFG=\"" + globalCfgName + L"\"\r\n";
        if (!pluginBakDir.empty())
            env += L"MM_BACKUP_PLUGINS_DIR=\"" + pluginBakDir + L"\"\r\n";
        if (!skinsBakDir.empty())
            env += L"MM_BACKUP_SKINS_DIR=\"" + skinsBakDir + L"\"\r\n";
        env += L"# Settings encoded as section__key=\"value\"\r\n";

        std::wstring curSec;
        for (const auto& ln : cfgLines)
        {
            if (ln.empty() || ln[0] == L';' || ln[0] == L'#')
                continue;
            if (ln.front() == L'[' && ln.back() == L']')
            {
                curSec = ln.substr(1, ln.size() - 2);
                continue;
            }
            if (curSec.empty()) continue;
            size_t eq = ln.find(L'=');
            if (eq == std::wstring::npos) continue;
            std::wstring key = ln.substr(0, eq);
            std::wstring val = ln.substr(eq + 1);
            while (!key.empty() && (key.back() == L' ' || key.back() == L'\t')) key.pop_back();
            while (!val.empty() && (val.front() == L' ' || val.front() == L'\t')) val.erase(val.begin());
            int sc = KeyScope(curSec, key);
            if ((sc == 0 && !scMain) ||
                (sc == 1 && !scTaskbar) ||
                (sc == 2 && !scGeneral) ||
                (sc == 3 && !scHistory))
                continue;
            env += EscapeEnvValue(curSec) + L"__" + EscapeEnvValue(key) + L"=\"" + EscapeEnvValue(val) + L"\"\r\n";
        }

        if (!WriteUtf8FileAtomic(stage + L"\\backup.env", env, false))
        {
            RemoveDirRecursive(stage);
            return false;
        }
        zipItems.insert(zipItems.begin(), L"backup.env");

        std::wstring zipName = std::wstring(L"backup_") + tsFile + L".zip";
        std::wstring zipFinal = dir + L"\\" + zipName;
        std::wstring zipTmp = zipFinal + L".tmp";
        ::DeleteFileW(zipTmp.c_str());

        bool packed = false;
        std::wstring tar = GetTarPath();
        if (!tar.empty())
        {
            std::wstring cmd = L"\"" + tar + L"\" -a -c -f \"" + zipTmp + L"\" -C \"" + stage + L"\"";
            for (const auto& item : zipItems)
                cmd += L" \"" + item + L"\"";
            packed = RunHiddenProcess(cmd);
        }
        if (!packed)
        {
            std::wstring psCmd = L"powershell.exe -NoProfile -NonInteractive -Command \"Compress-Archive -Path '" + stage + L"\\*' -DestinationPath '" + zipTmp + L"' -Force\"";
            packed = RunHiddenProcess(psCmd);
        }
        RemoveDirRecursive(stage);
        if (!packed || !::MoveFileExW(zipTmp.c_str(), zipFinal.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
        {
            ::DeleteFileW(zipTmp.c_str());
            return false;
        }
        theApp.m_general_data.backup_last_run_unix = static_cast<__int64>(std::time(nullptr));
        theApp.SaveConfig();
        PruneOldBackups(theApp.m_general_data.backup_max_count);
        if (outMasterPath) *outMasterPath = zipFinal;
        return true;
    }

    inline bool RestoreBackup(const BackupEntry& entry, bool rMain, bool rTaskbar, bool rGeneral, bool rHistory)
    {
        if (!rMain && !rTaskbar && !rGeneral && !rHistory)
            return false;

        std::wstring stage;
        std::wstring baseDir;
        std::wstring envPath;
        const bool isZip = entry.is_zip || EndsWithNoCase(entry.full_path, L".zip");
        if (isZip)
        {
            stage = GetTempStageDir(L"bak_restore");
            bool extracted = false;
            std::wstring tar = GetTarPath();
            if (!tar.empty())
            {
                std::wstring cmd = L"\"" + tar + L"\" -x -f \"" + entry.full_path + L"\" -C \"" + stage + L"\"";
                extracted = RunHiddenProcess(cmd);
            }
            if (!extracted)
            {
                std::wstring psCmd = L"powershell.exe -NoProfile -NonInteractive -Command \"Expand-Archive -LiteralPath '" + entry.full_path + L"' -DestinationPath '" + stage + L"' -Force\"";
                extracted = RunHiddenProcess(psCmd);
            }
            if (!extracted)
            {
                RemoveDirRecursive(stage);
                return false;
            }
            baseDir = stage;
            envPath = stage + L"\\backup.env";
        }
        else
        {
            size_t slash = entry.full_path.find_last_of(L"\\/");
            baseDir = (slash != std::wstring::npos) ? entry.full_path.substr(0, slash) : GetBackupDir();
            envPath = entry.full_path;
        }

        std::vector<std::wstring> envLines;
        bool envBom = false;
        if (!ReadUtf8FileLines(envPath, envLines, envBom))
        {
            if (!stage.empty()) RemoveDirRecursive(stage);
            return false;
        }
        // Validate backup.env contains backup header or at least one section__key entry before touching config.ini
        bool envValid = false;
        for (const auto& ln : envLines)
        {
            if (ln.rfind(L"MM_BACKUP_VERSION=", 0) == 0 || (ln.find(L"__") != std::wstring::npos && ln.find(L"=\"") != std::wstring::npos))
            {
                envValid = true;
                break;
            }
        }
        if (!envValid)
        {
            if (!stage.empty()) RemoveDirRecursive(stage);
            return false;
        }

        BackupEntry meta = entry;
        ParseEnvMetadata(envLines, meta);

        // Parse .env entries into section -> (key -> raw value)
        std::map<std::wstring, std::vector<std::pair<std::wstring, std::wstring>>> restoredSections;
        bool hasAbbrevOverride = false;
        std::wstring abbrevOverrideVal;
        for (const auto& ln : envLines)
        {
            if (ln.empty() || ln[0] == L'#' || ln.rfind(L"MM_BACKUP_", 0) == 0)
                continue;
            size_t sep = ln.find(L"__");
            size_t eq = ln.find(L"=\"", sep == std::wstring::npos ? 0 : sep + 2);
            if (sep == std::wstring::npos || eq == std::wstring::npos || ln.back() != L'"')
                continue;
            std::wstring sec = UnescapeEnvValue(ln.substr(0, sep));
            std::wstring key = UnescapeEnvValue(ln.substr(sep + 2, eq - (sep + 2)));
            std::wstring val = UnescapeEnvValue(ln.substr(eq + 2, ln.size() - eq - 3));
            int sc = KeyScope(sec, key);
            if (rMain && sec == L"general" && key == L"abbreviate_metric_names")
            {
                hasAbbrevOverride = true;
                abbrevOverrideVal = val;
            }
            if ((sc == 0 && rMain) || (sc == 1 && rTaskbar) || (sc == 2 && rGeneral) || (sc == 3 && rHistory))
                restoredSections[sec].emplace_back(key, val);
        }

        // Key-level merge into existing config.ini while keeping unselected scopes intact
        if (rMain || rTaskbar || rGeneral || rHistory)
        {
            std::vector<std::wstring> cfgLines;
            bool cfgBom = true;
            ReadUtf8FileLines(theApp.m_config_path, cfgLines, cfgBom);

            std::vector<std::wstring> sectionOrder;
            std::map<std::wstring, std::vector<std::pair<std::wstring, std::wstring>>> mergedSections;
            auto ensureSec = [&](const std::wstring& s) {
                if (mergedSections.find(s) == mergedSections.end())
                {
                    sectionOrder.push_back(s);
                    mergedSections[s] = {};
                }
            };
            auto scopeSelected = [&](int sc) {
                return (sc == 0 && rMain) || (sc == 1 && rTaskbar) || (sc == 2 && rGeneral) || (sc == 3 && rHistory);
            };

            std::wstring curSec;
            for (const auto& ln : cfgLines)
            {
                if (!ln.empty() && ln.front() == L'[' && ln.back() == L']')
                {
                    curSec = ln.substr(1, ln.size() - 2);
                    // Drop all stale per-skin overrides when restoring main scope so clean skin.xml defaults take effect
                    if (rMain && curSec.rfind(L"skin_", 0) == 0)
                        continue;
                    ensureSec(curSec);
                    continue;
                }
                if (curSec.empty() || ln.empty() || ln[0] == L';' || ln[0] == L'#')
                    continue;
                if (rMain && curSec.rfind(L"skin_", 0) == 0)
                    continue;
                size_t eq = ln.find(L'=');
                if (eq == std::wstring::npos)
                    continue;
                std::wstring key = ln.substr(0, eq);
                std::wstring val = ln.substr(eq + 1);
                while (!key.empty() && (key.back() == L' ' || key.back() == L'\t')) key.pop_back();
                while (!val.empty() && (val.front() == L' ' || val.front() == L'\t')) val.erase(val.begin());
                int sc = KeyScope(curSec, key);
                if (scopeSelected(sc) && restoredSections.count(curSec) > 0)
                    continue;
                ensureSec(curSec);
                mergedSections[curSec].emplace_back(key, val);
            }

            for (const auto& kv : restoredSections)
            {
                ensureSec(kv.first);
                auto& dst = mergedSections[kv.first];
                for (const auto& p : kv.second)
                    dst.push_back(p);
            }

            std::wstring outText;
            for (const auto& sec : sectionOrder)
            {
                const auto& kvs = mergedSections[sec];
                if (kvs.empty() && restoredSections.count(sec) == 0)
                    continue;
                outText += L"[" + sec + L"]\r\n";
                for (const auto& p : kvs)
                    outText += p.first + L" = " + p.second + L"\r\n";
            }
            if (!WriteUtf8FileAtomic(theApp.m_config_path, outText, true))
            {
                if (!stage.empty()) RemoveDirRecursive(stage);
                return false;
            }
        }

        if (rHistory && !meta.history_file.empty())
        {
            std::wstring srcHist = baseDir + L"\\" + meta.history_file;
            CopyFileAtomic(srcHist, GetHistoryDataPath());
        }
        // Restore backed-up active and custom widget skins when main scope is selected
        if (rMain && !meta.skins_dir.empty())
        {
            std::wstring srcSkins = baseDir + L"\\" + meta.skins_dir;
            std::wstring dstSkins = theApp.m_skin_path;
            while (!dstSkins.empty() && (dstSkins.back() == L'\\' || dstSkins.back() == L'/'))
                dstSkins.pop_back();
            ::CreateDirectoryW(dstSkins.c_str(), nullptr);
            WIN32_FIND_DATAW sfd{};
            HANDLE hS = ::FindFirstFileW((srcSkins + L"\\*").c_str(), &sfd);
            if (hS != INVALID_HANDLE_VALUE)
            {
                do
                {
                    if (!(sfd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) continue;
                    std::wstring sName = sfd.cFileName;
                    if (sName == L"." || sName == L"..") continue;
                    CopyDirRecursive(srcSkins + L"\\" + sName, dstSkins + L"\\" + sName);
                } while (::FindNextFileW(hS, &sfd));
                ::FindClose(hS);
            }
        }
        // Restore companion global_cfg.ini & plugin config files when general scope is selected
        if (rGeneral)
        {
            if (!meta.global_cfg_file.empty())
            {
                std::wstring srcG = baseDir + L"\\" + meta.global_cfg_file;
                if (::GetFileAttributesW(srcG.c_str()) != INVALID_FILE_ATTRIBUTES)
                {
                    std::wstring dstG = theApp.m_module_dir;
                    if (!dstG.empty() && dstG.back() != L'\\' && dstG.back() != L'/') dstG.push_back(L'\\');
                    dstG += L"global_cfg.ini";
                    CopyFileAtomic(srcG, dstG);
                }
            }
            if (!meta.plugins_dir.empty())
            {
                std::wstring srcP = baseDir + L"\\" + meta.plugins_dir;
                if (::GetFileAttributesW(srcP.c_str()) != INVALID_FILE_ATTRIBUTES)
                {
                    std::wstring dstP = theApp.m_module_dir;
                    if (!dstP.empty() && dstP.back() != L'\\' && dstP.back() != L'/') dstP.push_back(L'\\');
                    dstP += L"plugins";
                    ::CreateDirectoryW(dstP.c_str(), nullptr);
                    CopyDirRecursive(srcP, dstP);
                }
            }
        }
        if (!stage.empty())
            RemoveDirRecursive(stage);

        const __int64 prevLastRun = theApp.m_general_data.backup_last_run_unix;
        const bool prevSortNewest = theApp.m_general_data.backup_sort_newest_first;
        const bool prevScopeMain = theApp.m_general_data.backup_scope_main;
        const bool prevScopeTb = theApp.m_general_data.backup_scope_taskbar;
        const bool prevScopeGen = theApp.m_general_data.backup_scope_general;
        const bool prevScopeHist = theApp.m_general_data.backup_scope_history;

        theApp.LoadConfig();
        // Ensure widget metric abbreviation setting also restores when only Widget scope is selected
        if (rMain && !rGeneral && hasAbbrevOverride)
        {
            std::wstring low = abbrevOverrideVal;
            std::transform(low.begin(), low.end(), low.begin(), ::towlower);
            theApp.m_general_data.abbreviate_metric_names = (low == L"true" || low == L"1");
        }
        // Keep active backup scheduling metadata so restoring an older snapshot never rolls back last-run or UI sort/scopes
        theApp.m_general_data.backup_last_run_unix = (std::max)(prevLastRun, theApp.m_general_data.backup_last_run_unix);
        theApp.m_general_data.backup_sort_newest_first = prevSortNewest;
        theApp.m_general_data.backup_scope_main = prevScopeMain;
        theApp.m_general_data.backup_scope_taskbar = prevScopeTb;
        theApp.m_general_data.backup_scope_general = prevScopeGen;
        theApp.m_general_data.backup_scope_history = prevScopeHist;
        // Enforce valid V1.1.0 font limits, exact opacity bounds, and widget corner/margin bounds after restore
        if (theApp.m_main_wnd_data.font.size < MIN_FONT_SIZE || theApp.m_main_wnd_data.font.size > MAX_FONT_SIZE)
            theApp.m_main_wnd_data.font.size = 10;
        if (theApp.m_taskbar_data.font.size < MIN_FONT_SIZE || theApp.m_taskbar_data.font.size > MAX_TASKBAR_FONT_SIZE)
            theApp.m_taskbar_data.font.size = 10;
        if (theApp.m_cfg_data.m_transparency < 10 || theApp.m_cfg_data.m_transparency > 100)
            theApp.m_cfg_data.m_transparency = 80;
        if (theApp.m_cfg_data.m_widget_tooltip_opacity < 10 || theApp.m_cfg_data.m_widget_tooltip_opacity > 100)
            theApp.m_cfg_data.m_widget_tooltip_opacity = 90;
        if (theApp.m_taskbar_data.tooltip_opacity < 10 || theApp.m_taskbar_data.tooltip_opacity > 100)
            theApp.m_taskbar_data.tooltip_opacity = 90;
        if (theApp.m_taskbar_data.back_opacity < 0 || theApp.m_taskbar_data.back_opacity > 100)
            theApp.m_taskbar_data.back_opacity = 100;
        // Taskbar dark-only mode: never reactivate removed light-theme or taskbar-color auto-adapt flags
        theApp.m_taskbar_data.auto_adapt_light_theme = false;
        theApp.m_taskbar_data.auto_set_background_color = false;
        // Keep Direct2D active on transparent or translucent taskbar so right-clicks are never click-through
        if (CTaskBarDlgDrawCommonSupport::CheckSupport()
            && (theApp.m_taskbar_data.back_opacity < 100 || theApp.m_taskbar_data.IsTaskbarTransparent()))
            theApp.m_taskbar_data.disable_d2d = false;
        if (theApp.m_cfg_data.m_widget_default_corner < 0 || theApp.m_cfg_data.m_widget_default_corner > 3)
            theApp.m_cfg_data.m_widget_default_corner = 0;
        if (theApp.m_cfg_data.m_widget_corner_margin_mm < 5 || theApp.m_cfg_data.m_widget_corner_margin_mm > 25)
            theApp.m_cfg_data.m_widget_corner_margin_mm = 15;
        // Clamp skin schedule bounds, trim whitespace, fallback empty skin names, and enforce mutual exclusivity with Windows light/dark auto-adapt
        CCommon::StringNormalize(theApp.m_cfg_data.skin_schedule_dark_skin);
        CCommon::StringNormalize(theApp.m_cfg_data.skin_schedule_light_skin);
        if (theApp.m_cfg_data.skin_schedule_dark_skin.empty())
            theApp.m_cfg_data.skin_schedule_dark_skin = theApp.m_cfg_data.skin_name_dark_mode.empty() ? L"Skin 00 (Default)" : theApp.m_cfg_data.skin_name_dark_mode;
        if (theApp.m_cfg_data.skin_schedule_light_skin.empty())
            theApp.m_cfg_data.skin_schedule_light_skin = theApp.m_cfg_data.skin_name_light_mode.empty() ? L"Skin 01 (Blue)" : theApp.m_cfg_data.skin_name_light_mode;
        if (theApp.m_cfg_data.skin_schedule_dark_hour < 0 || theApp.m_cfg_data.skin_schedule_dark_hour > 23)
            theApp.m_cfg_data.skin_schedule_dark_hour = 18;
        if (theApp.m_cfg_data.skin_schedule_light_hour < 0 || theApp.m_cfg_data.skin_schedule_light_hour > 23)
            theApp.m_cfg_data.skin_schedule_light_hour = 6;
        theApp.m_cfg_data.skin_schedule_dark_min = (theApp.m_cfg_data.skin_schedule_dark_min >= 30) ? 30 : 0;
        theApp.m_cfg_data.skin_schedule_light_min = (theApp.m_cfg_data.skin_schedule_light_min >= 30) ? 30 : 0;
        if (theApp.m_cfg_data.skin_schedule_enable && theApp.m_cfg_data.skin_auto_adapt)
            theApp.m_cfg_data.skin_auto_adapt = false;
        theApp.SaveConfig();
        return true;
    }

    inline void CheckAndRunScheduledBackup()
    {
        const auto& gd = theApp.m_general_data;
        if (!gd.backup_auto_enable)
            return;
        __int64 nowUnix = static_cast<__int64>(std::time(nullptr));
        __int64 intervalSec = static_cast<__int64>((std::max)(1, gd.backup_interval_days)) * 86400LL;
        if (gd.backup_last_run_unix > 0 && (nowUnix - gd.backup_last_run_unix) < intervalSec)
            return;
        SYSTEMTIME st{};
        ::GetLocalTime(&st);
        int curMinOfDay = st.wHour * 60 + st.wMinute;
        int targetMinOfDay = gd.backup_time_hour * 60 + gd.backup_time_min;
        if (curMinOfDay >= targetMinOfDay)
            CreateBackup();
    }
}
