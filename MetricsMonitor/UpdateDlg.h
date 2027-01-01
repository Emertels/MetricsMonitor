#pragma once
#include "stdafx.h"
#include "DarkModeHelper.h"
#include "LocalizedExtras.h"
#include "MetricsMonitor.h"
#include <algorithm>
#include <atomic>
#include <bcrypt.h>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <memory>
#include <mutex>
#include <shellapi.h>
#include <string>
#include <thread>
#include <tlhelp32.h>
#include <vector>
#include <wininet.h>

#pragma comment(lib, "wininet.lib")
#pragma comment(lib, "bcrypt.lib")

namespace UpdateDlg
{
    struct UpdateInfo
    {
        std::wstring version;
        std::wstring download_url;
        std::wstring release_page_url;
        std::wstring asset_name;
        unsigned long long asset_size{};
        std::wstring asset_sha256;
        std::wstring notes;
        bool is_update_available{ false };
        bool is_no_releases{ false };
    };

    namespace Detail
    {
        constexpr UINT WM_UPD_PROGRESS = WM_APP + 240;
        constexpr UINT IDC_UPD_NOTES   = 0x7A01;
        constexpr UINT IDC_UPD_CHK_FORCE = 0x7A02;
        constexpr UINT IDC_UPD_CHK_CLOSE = 0x7A03;
        constexpr UINT IDC_UPD_BTN_PRIMARY = 0x7A04;
        constexpr UINT IDC_UPD_BTN_GITHUB  = 0x7A05;
        constexpr UINT IDC_UPD_BTN_FOLDER  = 0x7A06;
        constexpr UINT IDC_UPD_BTN_CANCEL   = 0x7A07;
        constexpr UINT IDC_UPD_PROG_BAR     = 0x7A08;
        constexpr UINT IDC_UPD_CHK_RELAUNCH = 0x7A09;

        inline const wchar_t* GetRelaunchCheckboxLabel()
        {
            const std::wstring bcp = LocalizedExtras::CurrentBcp47();
            if (bcp == L"pt-BR" || bcp == L"pt-PT") return L"Abrir o MetricsMonitor automaticamente ap\u00F3s atualizar";
            if (bcp.rfind(L"es", 0) == 0) return L"Abrir MetricsMonitor autom\u00E1ticamente despu\u00E9s de actualizar";
            if (bcp.rfind(L"fr", 0) == 0) return L"Ouvrir MetricsMonitor automatiquement apr\u00E8s la mise \u00E0 jour";
            if (bcp.rfind(L"de", 0) == 0) return L"MetricsMonitor nach dem Update automatisch starten";
            if (bcp.rfind(L"it", 0) == 0) return L"Apri MetricsMonitor automaticamente dopo l'aggiornamento";
            if (bcp.rfind(L"nl", 0) == 0) return L"MetricsMonitor automatisch openen na de update";
            if (bcp.rfind(L"ru", 0) == 0) return L"\u0410\u0432\u0442\u043E\u043C\u0430\u0442\u0438\u0447\u0435\u0441\u043A\u0438 \u043E\u0442\u043A\u0440\u044B\u0442\u044C MetricsMonitor \u043F\u043E\u0441\u043B\u0435 \u043E\u0431\u043D\u043E\u0432\u043B\u0435\u043D\u0438\u044F";
            if (bcp.rfind(L"uk", 0) == 0) return L"\u0410\u0432\u0442\u043E\u043C\u0430\u0442\u0438\u0447\u043D\u043E \u0432\u0456\u0434\u043A\u0440\u0438\u0442\u0438 MetricsMonitor \u043F\u0456\u0441\u043B\u044F \u043E\u043D\u043E\u0432\u043B\u0435\u043D\u043D\u044F";
            if (bcp.rfind(L"pl", 0) == 0) return L"Automatycznie uruchom MetricsMonitor po aktualizacji";
            if (bcp.rfind(L"tr", 0) == 0) return L"G\u00FCncellemeden sonra MetricsMonitor'u otomatik a\u00E7";
            if (bcp.rfind(L"hu", 0) == 0) return L"A MetricsMonitor automatikus megnyit\u00E1sa friss\u00EDt\u00E9s ut\u00E1n";
            if (bcp.rfind(L"sl", 0) == 0) return L"Samodejno za\u017Eeni MetricsMonitor po posodobitvi";
            if (bcp.rfind(L"he", 0) == 0) return L"\u05E4\u05EA\u05D7 \u05D0\u05EA MetricsMonitor \u05D0\u05D5\u05D8\u05D5\u05DE\u05D8\u05D9\u05EA \u05DC\u05D0\u05D7\u05E8 \u05D4\u05E2\u05D3\u05DB\u05D5\u05DF";
            if (bcp.rfind(L"vi", 0) == 0) return L"T\u1EF1 \u0111\u1ED9ng m\u1EDF MetricsMonitor sau khi c\u1EADp nh\u1EADt";
            if (bcp == L"zh-CN") return L"\u66F4\u65B0\u540E\u81EA\u52A8\u6253\u5F00 MetricsMonitor";
            if (bcp == L"zh-TW") return L"\u66F4\u65B0\u5F8C\u81EA\u52D5\u958B\u555F MetricsMonitor";
            if (bcp.rfind(L"ja", 0) == 0) return L"\u66F4\u65B0\u5F8C\u306B MetricsMonitor \u3092\u81EA\u52D5\u3067\u8D77\u52D5\u3059\u308B";
            if (bcp.rfind(L"ko", 0) == 0) return L"\uC5C5\uB370\uC774\uD2B8 \uD6C4 MetricsMonitor \uC790\uB3D9 \uC2E4\uD589";
            return L"Automatically open MetricsMonitor after updating";
        }

        enum class Phase
        {
            Idle,
            Connecting,
            Downloading,
            Verifying,
            Extracting,
            ReadyToClose,
            Applying,
            Cancelled,
            Error
        };

        inline HWND& ActiveHwnd()
        {
            static HWND s_hwnd = nullptr;
            return s_hwnd;
        }

        inline bool IsTrustedGitHubUrl(const std::wstring& url)
        {
            if (url.compare(0, 8, L"https://") != 0)
                return false;
            std::wstring rest = url.substr(8);
            return rest.compare(0, 35, L"github.com/Emertels/MetricsMonitor/") == 0;
        }

        inline bool IsZipUrl(const std::wstring& url)
        {
            std::wstring low = url;
            std::transform(low.begin(), low.end(), low.begin(), ::towlower);
            size_t q = low.find(L'?');
            if (q != std::wstring::npos) low.resize(q);
            return low.size() > 4 && low.compare(low.size() - 4, 4, L".zip") == 0;
        }

        inline std::wstring NormalizeNewlines(const std::wstring& s)
        {
            std::wstring out;
            out.reserve(s.size() + 32);
            for (size_t i = 0; i < s.size(); ++i)
            {
                if (s[i] == L'\r')
                {
                    out += L"\r\n";
                    if (i + 1 < s.size() && s[i + 1] == L'\n') ++i;
                }
                else if (s[i] == L'\n')
                {
                    out += L"\r\n";
                }
                else
                {
                    out.push_back(s[i]);
                }
            }
            return out;
        }

        inline std::wstring ExtractEnglishNotes(const std::wstring& normalized)
        {
            // Releases ship both Portuguese (BR) and English separated by a standalone "## English" heading.
            // In-app updater displays only the English changelog section when present.
            size_t pos = 0;
            while (pos < normalized.size())
            {
                size_t lineEnd = normalized.find(L"\r\n", pos);
                std::wstring line = (lineEnd == std::wstring::npos) ? normalized.substr(pos) : normalized.substr(pos, lineEnd - pos);
                size_t first = line.find_first_not_of(L" \t");
                if (first != std::wstring::npos)
                {
                    std::wstring trimmed = line.substr(first);
                    std::wstring lo = trimmed;
                    if (!lo.empty()) ::CharLowerBuffW(&lo[0], static_cast<DWORD>(lo.size()));
                    if (lo == L"## english" || lo.rfind(L"## english ", 0) == 0 || lo.rfind(L"## english(", 0) == 0
                        || lo == L"# english" || lo.rfind(L"# english ", 0) == 0)
                    {
                        size_t start = (lineEnd == std::wstring::npos) ? normalized.size() : (lineEnd + 2);
                        while (start < normalized.size() && (normalized[start] == L'\r' || normalized[start] == L'\n' || normalized[start] == L' ' || normalized[start] == L'\t'))
                            ++start;
                        if (start < normalized.size())
                            return normalized.substr(start);
                        break;
                    }
                }
                if (lineEnd == std::wstring::npos)
                    break;
                pos = lineEnd + 2;
            }
            return normalized;
        }

        inline std::wstring FormatBytes(unsigned long long bytes)
        {
            wchar_t buf[64]{};
            double mb = static_cast<double>(bytes) / (1024.0 * 1024.0);
            if (mb >= 1.0)
            {
                swprintf_s(buf, L"%.2f MB", mb);
                const std::wstring bcp = LocalizedExtras::CurrentBcp47();
                bool useDot = (bcp.rfind(L"en", 0) == 0 || bcp.rfind(L"ja", 0) == 0 || bcp.rfind(L"ko", 0) == 0 || bcp.rfind(L"zh", 0) == 0 || bcp.rfind(L"he", 0) == 0);
                if (!useDot)
                {
                    for (wchar_t& ch : buf)
                        if (ch == L'.') ch = L',';
                }
            }
            else if (bytes >= 1024)
                swprintf_s(buf, L"%.0f KB", static_cast<double>(bytes) / 1024.0);
            else
                swprintf_s(buf, L"%llu B", bytes);
            return buf;
        }

        inline std::wstring FormatSpeed(double bytesPerSec)
        {
            if (bytesPerSec <= 1.0)
                return L"";
            wchar_t buf[64]{};
            double mb = bytesPerSec / (1024.0 * 1024.0);
            if (mb >= 1.0)
                swprintf_s(buf, L"%.2f MB/s", mb);
            else
                swprintf_s(buf, L"%.0f KB/s", bytesPerSec / 1024.0);
            return buf;
        }

        inline std::wstring TrimTrailingSlash(std::wstring p)
        {
            while (p.size() > 3 && (p.back() == L'\\' || p.back() == L'/'))
                p.pop_back();
            return p;
        }

        inline bool TestDirWritable(const std::wstring& dir)
        {
            std::wstring probe = TrimTrailingSlash(dir) + L"\\.__mm_upd_write_test.tmp";
            HANDLE h = ::CreateFileW(probe.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS,
                FILE_ATTRIBUTE_TEMPORARY | FILE_FLAG_DELETE_ON_CLOSE, nullptr);
            if (h == INVALID_HANDLE_VALUE)
                return false;
            ::CloseHandle(h);
            return true;
        }

        inline bool ComputeFileSha256(const std::wstring& path, std::wstring& outHex)
        {
            outHex.clear();
            BCRYPT_ALG_HANDLE hAlg = nullptr;
            BCRYPT_HASH_HANDLE hHash = nullptr;
            DWORD cbData = 0, cbHash = 0, cbHashObj = 0;
            bool ok = false;

            if (::BCryptOpenAlgorithmProvider(&hAlg, BCRYPT_SHA256_ALGORITHM, nullptr, 0) != 0)
                return false;
            if (::BCryptGetProperty(hAlg, BCRYPT_OBJECT_LENGTH, reinterpret_cast<PUCHAR>(&cbHashObj), sizeof(cbHashObj), &cbData, 0) == 0 &&
                ::BCryptGetProperty(hAlg, BCRYPT_HASH_LENGTH, reinterpret_cast<PUCHAR>(&cbHash), sizeof(cbHash), &cbData, 0) == 0)
            {
                std::vector<BYTE> hashObj(cbHashObj);
                std::vector<BYTE> hashVal(cbHash);
                if (::BCryptCreateHash(hAlg, &hHash, hashObj.data(), cbHashObj, nullptr, 0, 0) == 0)
                {
                    HANDLE hFile = ::CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
                    if (hFile != INVALID_HANDLE_VALUE)
                    {
                        std::vector<BYTE> buf(65536);
                        DWORD readBytes = 0;
                        bool ioOk = true;
                        while (::ReadFile(hFile, buf.data(), static_cast<DWORD>(buf.size()), &readBytes, nullptr))
                        {
                            if (readBytes == 0) break;
                            if (::BCryptHashData(hHash, buf.data(), readBytes, 0) != 0)
                            {
                                ioOk = false;
                                break;
                            }
                        }
                        ::CloseHandle(hFile);
                        if (ioOk && ::BCryptFinishHash(hHash, hashVal.data(), cbHash, 0) == 0)
                        {
                            static const wchar_t kHex[] = L"0123456789abcdef";
                            outHex.reserve(cbHash * 2);
                            for (BYTE b : hashVal)
                            {
                                outHex.push_back(kHex[(b >> 4) & 0xF]);
                                outHex.push_back(kHex[b & 0xF]);
                            }
                            ok = true;
                        }
                    }
                    ::BCryptDestroyHash(hHash);
                }
            }
            ::BCryptCloseAlgorithmProvider(hAlg, 0);
            return ok;
        }

        inline std::wstring PsQuote(const std::wstring& s)
        {
            std::wstring out;
            out.push_back(L'\'');
            for (wchar_t ch : s)
            {
                if (ch == L'\'') out += L"''";
                else out.push_back(ch);
            }
            out.push_back(L'\'');
            return out;
        }

        inline bool RunHiddenProcessWait(const std::wstring& cmdLine, DWORD& exitCode, std::atomic<bool>& cancelFlag)
        {
            exitCode = 1;
            std::vector<wchar_t> cmd(cmdLine.begin(), cmdLine.end());
            cmd.push_back(L'\0');

            STARTUPINFOW si{};
            si.cb = sizeof(si);
            si.dwFlags = STARTF_USESHOWWINDOW;
            si.wShowWindow = SW_HIDE;
            PROCESS_INFORMATION pi{};
            if (!::CreateProcessW(nullptr, cmd.data(), nullptr, nullptr, FALSE, CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi))
                return false;

            while (true)
            {
                DWORD wr = ::WaitForSingleObject(pi.hProcess, 150);
                if (wr == WAIT_OBJECT_0)
                    break;
                if (cancelFlag.load())
                {
                    ::TerminateProcess(pi.hProcess, 1);
                    ::CloseHandle(pi.hThread);
                    ::CloseHandle(pi.hProcess);
                    return false;
                }
            }
            ::GetExitCodeProcess(pi.hProcess, &exitCode);
            ::CloseHandle(pi.hThread);
            ::CloseHandle(pi.hProcess);
            return true;
        }

        inline bool ExtractZipArchive(const std::wstring& zipPath, const std::wstring& extractDir, std::atomic<bool>& cancelFlag)
        {
            ::CreateDirectoryW(extractDir.c_str(), nullptr);
            wchar_t sysDir[MAX_PATH]{};
            ::GetSystemDirectoryW(sysDir, MAX_PATH);
            std::wstring tarPath = std::wstring(sysDir) + L"\\tar.exe";
            if (::GetFileAttributesW(tarPath.c_str()) != INVALID_FILE_ATTRIBUTES)
            {
                std::wstring cmd = L"\"" + tarPath + L"\" -xf \"" + zipPath + L"\" -C \"" + extractDir + L"\"";
                DWORD ec = 1;
                if (RunHiddenProcessWait(cmd, ec, cancelFlag) && ec == 0)
                    return true;
                if (cancelFlag.load())
                    return false;
            }
            // Fallback to built-in PowerShell Expand-Archive
            std::wstring psPath = std::wstring(sysDir) + L"\\WindowsPowerShell\\v1.0\\powershell.exe";
            std::wstring psCmd = L"\"" + psPath + L"\" -NoProfile -NonInteractive -WindowStyle Hidden -Command \"Expand-Archive -LiteralPath "
                + PsQuote(zipPath) + L" -DestinationPath " + PsQuote(extractDir) + L" -Force\"";
            DWORD ec = 1;
            return RunHiddenProcessWait(psCmd, ec, cancelFlag) && ec == 0;
        }

        inline std::wstring FindPayloadRoot(const std::wstring& extractDir)
        {
            std::wstring direct = extractDir + L"\\MetricsMonitor.exe";
            if (::GetFileAttributesW(direct.c_str()) != INVALID_FILE_ATTRIBUTES)
                return extractDir;

            WIN32_FIND_DATAW fd{};
            HANDLE h = ::FindFirstFileW((extractDir + L"\\*").c_str(), &fd);
            if (h != INVALID_HANDLE_VALUE)
            {
                do
                {
                    if (wcscmp(fd.cFileName, L".") == 0 || wcscmp(fd.cFileName, L"..") == 0)
                        continue;
                    if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
                    {
                        std::wstring sub = extractDir + L"\\" + fd.cFileName;
                        if (::GetFileAttributesW((sub + L"\\MetricsMonitor.exe").c_str()) != INVALID_FILE_ATTRIBUTES)
                        {
                            ::FindClose(h);
                            return sub;
                        }
                    }
                } while (::FindNextFileW(h, &fd));
                ::FindClose(h);
            }
            return L"";
        }

        inline std::vector<DWORD> FindSameFolderRunningPids(const std::wstring& targetDir)
        {
            std::vector<DWORD> pids;
            DWORD selfPid = ::GetCurrentProcessId();
            pids.push_back(selfPid);

            std::wstring targetExe = TrimTrailingSlash(targetDir) + L"\\MetricsMonitor.exe";
            HANDLE hSnap = ::CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
            if (hSnap != INVALID_HANDLE_VALUE)
            {
                PROCESSENTRY32W pe{};
                pe.dwSize = sizeof(pe);
                if (::Process32FirstW(hSnap, &pe))
                {
                    do
                    {
                        if (pe.th32ProcessID == selfPid)
                            continue;
                        if (_wcsicmp(pe.szExeFile, L"MetricsMonitor.exe") != 0)
                            continue;
                        HANDLE hProc = ::OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pe.th32ProcessID);
                        if (hProc)
                        {
                            wchar_t img[MAX_PATH * 2]{};
                            DWORD len = static_cast<DWORD>(_countof(img));
                            if (::QueryFullProcessImageNameW(hProc, 0, img, &len))
                            {
                                if (_wcsicmp(img, targetExe.c_str()) == 0)
                                    pids.push_back(pe.th32ProcessID);
                            }
                            ::CloseHandle(hProc);
                        }
                    } while (::Process32NextW(hSnap, &pe));
                }
                ::CloseHandle(hSnap);
            }
            return pids;
        }

        inline bool LaunchApplyUpdateScript(const std::wstring& stagingRoot, const std::wstring& payloadDir, const std::wstring& targetDir, bool autoRelaunch)
        {
            std::wstring scriptPath = stagingRoot + L"\\apply_update.ps1";
            std::wstring dst = TrimTrailingSlash(targetDir);
            std::wstring src = TrimTrailingSlash(payloadDir);
            std::vector<DWORD> pids = FindSameFolderRunningPids(dst);

            std::wstring pidArr;
            for (size_t i = 0; i < pids.size(); ++i)
            {
                if (i > 0) pidArr += L",";
                pidArr += std::to_wstring(pids[i]);
            }

            // Write UTF-8 with BOM so Windows PowerShell 5.1 preserves any accented paths cleanly
            std::wstring ps;
            ps += L"$ErrorActionPreference = 'Continue'\r\n";
            ps += L"$src = " + PsQuote(src) + L"\r\n";
            ps += L"$dst = " + PsQuote(dst) + L"\r\n";
            ps += L"$stage = " + PsQuote(stagingRoot) + L"\r\n";
            ps += L"$autoRelaunch = " + std::wstring(autoRelaunch ? L"$true" : L"$false") + L"\r\n";
            ps += L"$targetExe = Join-Path $dst 'MetricsMonitor.exe'\r\n";
            ps += L"$logFile = Join-Path $env:TEMP 'MetricsMonitorUpdate.log'\r\n";
            ps += L"function Write-UpdLog([string]$m) { try { Add-Content -LiteralPath $logFile -Value ((Get-Date -Format 'yyyy-MM-dd HH:mm:ss.fff') + ' ' + $m) -Encoding UTF8 } catch {} }\r\n";
            ps += L"Set-Location -LiteralPath $env:TEMP\r\n";
            ps += L"Write-UpdLog ('START src=' + $src + ' dst=' + $dst + ' autoRelaunch=' + $autoRelaunch)\r\n";
            ps += L"$waitIds = @(" + pidArr + L")\r\n";
            ps += L"$deadline = (Get-Date).AddSeconds(25)\r\n";
            ps += L"while ((Get-Date) -lt $deadline) {\r\n";
            ps += L"    $alive = $false\r\n";
            ps += L"    foreach ($id in $waitIds) {\r\n";
            ps += L"        if (Get-Process -Id $id -ErrorAction SilentlyContinue) { $alive = $true; break }\r\n";
            ps += L"    }\r\n";
            ps += L"    if (-not $alive) {\r\n";
            ps += L"        $samePath = Get-Process -Name 'MetricsMonitor' -ErrorAction SilentlyContinue | Where-Object { try { $_.Path -and [string]::Equals($_.Path, $targetExe, [System.StringComparison]::OrdinalIgnoreCase) } catch { $false } }\r\n";
            ps += L"        if (-not $samePath) { break }\r\n";
            ps += L"    }\r\n";
            ps += L"    Start-Sleep -Milliseconds 250\r\n";
            ps += L"}\r\n";
            ps += L"Start-Sleep -Milliseconds 400\r\n";
            ps += L"Write-UpdLog 'PROCESSES_EXITED'\r\n";
            ps += L"$skipRootFiles = @('config.ini','config.ini.bak','config.ini.tmp','history_traffic.dat','history_traffic.dat.bak','error_log.txt','erro_log.txt','error.log','connections.log')\r\n";
            ps += L"$skipRootDirs = @('config-backup','plugins')\r\n";
            ps += L"function Copy-WithRetry([string]$s, [string]$d) {\r\n";
            ps += L"    $parent = Split-Path -Parent $d\r\n";
            ps += L"    if ($parent -and -not (Test-Path -LiteralPath $parent)) { New-Item -ItemType Directory -Force -Path $parent | Out-Null }\r\n";
            ps += L"    for ($try = 0; $try -lt 15; $try++) {\r\n";
            ps += L"        try { Copy-Item -LiteralPath $s -Destination $d -Force -ErrorAction Stop; return $true } catch { Start-Sleep -Milliseconds 300 }\r\n";
            ps += L"    }\r\n";
            ps += L"    Write-UpdLog ('COPY_FAIL ' + $d)\r\n";
            ps += L"    return $false\r\n";
            ps += L"}\r\n";
            ps += L"# Canonicalize both paths to full long names so 8.3 short paths (e.g. EMERSO~1) never break Substring slicing\r\n";
            ps += L"$srcFull = (Get-Item -LiteralPath $src).FullName.TrimEnd('\\','/')\r\n";
            ps += L"$dstFull = (Get-Item -LiteralPath $dst).FullName.TrimEnd('\\','/')\r\n";
            ps += L"$srcPrefix = $srcFull + '\\'\r\n";
            ps += L"Write-UpdLog ('CANON src=' + $srcFull + ' dst=' + $dstFull)\r\n";
            ps += L"$copied = 0; $failed = 0\r\n";
            ps += L"Get-ChildItem -LiteralPath $srcFull -Recurse -File | ForEach-Object {\r\n";
            ps += L"    $itemFull = $_.FullName\r\n";
            ps += L"    if (-not $itemFull.StartsWith($srcPrefix, [System.StringComparison]::OrdinalIgnoreCase)) {\r\n";
            ps += L"        Write-UpdLog ('SKIP_OUTSIDE ' + $itemFull)\r\n";
            ps += L"        $failed++\r\n";
            ps += L"        return\r\n";
            ps += L"    }\r\n";
            ps += L"    $rel = $itemFull.Substring($srcPrefix.Length)\r\n";
            ps += L"    $parts = $rel -split '[\\\\/]'\r\n";
            ps += L"    if ($parts.Length -eq 1) {\r\n";
            ps += L"        $ln = $parts[0].ToLowerInvariant()\r\n";
            ps += L"        if ($skipRootFiles -contains $ln) { return }\r\n";
            ps += L"        if ($ln -eq 'global_cfg.ini' -and (Test-Path -LiteralPath (Join-Path $dstFull 'global_cfg.ini'))) { return }\r\n";
            ps += L"    } else {\r\n";
            ps += L"        if ($skipRootDirs -contains $parts[0].ToLowerInvariant()) { return }\r\n";
            ps += L"    }\r\n";
            ps += L"    if (Copy-WithRetry $itemFull (Join-Path $dstFull $rel)) { $copied++ } else { $failed++ }\r\n";
            ps += L"}\r\n";
            ps += L"Write-UpdLog ('COPY_DONE copied=' + $copied + ' failed=' + $failed)\r\n";
            ps += L"if ($autoRelaunch -and (Test-Path -LiteralPath $targetExe)) {\r\n";
            ps += L"    try {\r\n";
            ps += L"        $psi = New-Object System.Diagnostics.ProcessStartInfo\r\n";
            ps += L"        $psi.FileName = $targetExe\r\n";
            ps += L"        $psi.WorkingDirectory = $dst\r\n";
            ps += L"        $psi.UseShellExecute = $true\r\n";
            ps += L"        $psi.WindowStyle = [System.Diagnostics.ProcessWindowStyle]::Normal\r\n";
            ps += L"        [System.Diagnostics.Process]::Start($psi) | Out-Null\r\n";
            ps += L"        Write-UpdLog 'RELAUNCH_OK'\r\n";
            ps += L"    } catch {\r\n";
            ps += L"        Write-UpdLog ('RELAUNCH_PSI_ERR ' + $_.Exception.Message)\r\n";
            ps += L"        try { Start-Process -FilePath 'explorer.exe' -ArgumentList ('\"' + $targetExe + '\"') -ErrorAction Stop; Write-UpdLog 'RELAUNCH_EXPLORER_OK' } catch { Write-UpdLog ('RELAUNCH_EXPLORER_ERR ' + $_.Exception.Message) }\r\n";
            ps += L"    }\r\n";
            ps += L"}\r\n";
            ps += L"Start-Sleep -Milliseconds 1000\r\n";
            ps += L"Remove-Item -LiteralPath $stage -Recurse -Force -ErrorAction SilentlyContinue\r\n";
            ps += L"Write-UpdLog 'CLEANUP_DONE'\r\n";

            std::string utf8 = CCommon::UnicodeToStr(ps.c_str(), true);
            std::ofstream ofs(scriptPath, std::ios::binary | std::ios::trunc);
            if (!ofs.is_open())
                return false;
            const unsigned char bom[3] = { 0xEF, 0xBB, 0xBF };
            ofs.write(reinterpret_cast<const char*>(bom), 3);
            ofs.write(utf8.data(), static_cast<std::streamsize>(utf8.size()));
            ofs.close();

            wchar_t sysDir[MAX_PATH]{};
            ::GetSystemDirectoryW(sysDir, MAX_PATH);
            std::wstring psPath = std::wstring(sysDir) + L"\\WindowsPowerShell\\v1.0\\powershell.exe";
            std::wstring cmd = L"\"" + psPath + L"\" -NoProfile -NonInteractive -ExecutionPolicy Bypass -WindowStyle Hidden -File \"" + scriptPath + L"\"";
            std::vector<wchar_t> cmdBuf(cmd.begin(), cmd.end());
            cmdBuf.push_back(L'\0');

            // Never combine DETACHED_PROCESS with CREATE_NO_WINDOW (forbidden by Win32 CreateProcessW)
            STARTUPINFOW si{};
            si.cb = sizeof(si);
            si.dwFlags = STARTF_USESHOWWINDOW;
            si.wShowWindow = SW_HIDE;
            PROCESS_INFORMATION pi{};
            wchar_t tempDir[MAX_PATH]{};
            ::GetTempPathW(MAX_PATH, tempDir);
            if (!::CreateProcessW(nullptr, cmdBuf.data(), nullptr, nullptr, FALSE,
                CREATE_NEW_PROCESS_GROUP | CREATE_NO_WINDOW, nullptr, tempDir, &si, &pi))
                return false;
            ::CloseHandle(pi.hThread);
            ::CloseHandle(pi.hProcess);
            return true;
        }

        struct WorkerState
        {
            std::atomic<bool> cancel{ false };
            std::atomic<bool> window_alive{ true };
            std::atomic<bool> running{ false };
            std::mutex mtx;
            Phase phase{ Phase::Idle };
            double percent{ 0.0 };
            unsigned long long downloaded{};
            unsigned long long total{};
            double speed_bps{};
            std::wstring error_msg;
            std::wstring staging_root;
            std::wstring payload_dir;
            bool trigger_auto_apply{ false };
        };

        struct State
        {
            UpdateInfo info;
            std::wstring target_dir;
            LocalizedExtras::UpdateDlgTexts tx;
            std::shared_ptr<WorkerState> worker;

            HWND hNotes{ nullptr };
            HWND hNotesVScroll{ nullptr };
            RECT lastNotesVRect{};
            bool lastNotesVVis{ false };
            HWND hChkForce{ nullptr };
            HWND hChkClose{ nullptr };
            HWND hChkRelaunch{ nullptr };
            HWND hProgBar{ nullptr };
            HWND hBtnPrimary{ nullptr };
            HWND hBtnGitHub{ nullptr };
            HWND hBtnFolder{ nullptr };
            HWND hBtnCancel{ nullptr };

            HFONT hFont{ nullptr };
            HFONT hTitleFont{ nullptr };
            HFONT hBoldFont{ nullptr };
            HFONT hSmallFont{ nullptr };
            HBRUSH bgBrush{ nullptr };
            HBRUSH cardBrush{ nullptr };
            HBRUSH editBrush{ nullptr };
            HICON hIcon{ nullptr };
            HICON hIconSmall{ nullptr };

            RECT rcHeader{};
            RECT rcCard{};
            RECT rcNotesLabel{};
            RECT rcNotesFrame{};
            RECT rcStatusText{};
            RECT rcFooter{};
            RECT rcDivider1{};
            RECT rcDivider2{};

            bool busy{ false };
            bool ready_to_apply{ false };
            bool hover_primary{ false };
        };

        struct ProgBarData
        {
            double percent{ 0.0 };
            bool active{ false };
            bool error{ false };
            bool done{ false };
            HFONT hFont{ nullptr };
        };

        inline LRESULT CALLBACK ProgBarProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
        {
            ProgBarData* d = reinterpret_cast<ProgBarData*>(::GetWindowLongPtrW(hWnd, GWLP_USERDATA));
            switch (msg)
            {
            case WM_CREATE:
            {
                d = new ProgBarData();
                ::SetWindowLongPtrW(hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(d));
                return 0;
            }
            case WM_ERASEBKGND:
                return 1;
            case WM_PAINT:
            {
                PAINTSTRUCT ps{};
                HDC hdc = ::BeginPaint(hWnd, &ps);
                RECT rc{};
                ::GetClientRect(hWnd, &rc);
                int w = rc.right - rc.left;
                int h = rc.bottom - rc.top;
                if (w > 0 && h > 0 && d)
                {
                    HDC memDC = ::CreateCompatibleDC(hdc);
                    HBITMAP memBmp = ::CreateCompatibleBitmap(hdc, w, h);
                    HGDIOBJ oldBmp = ::SelectObject(memDC, memBmp);

                    ::FillRect(memDC, &rc, DarkMode::GetBgBrush());

                    Gdiplus::Graphics g(memDC);
                    g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
                    float radius = (std::min)(8.0f, static_cast<float>(h) / 2.0f - 0.5f);
                    auto makeRound = [](float x, float y, float rw, float rh, float r, Gdiplus::GraphicsPath& p) {
                        if (rw <= 1.0f || rh <= 1.0f) return;
                        float d2 = r * 2.0f;
                        if (d2 > rw) d2 = rw;
                        if (d2 > rh) d2 = rh;
                        p.AddArc(x, y, d2, d2, 180.0f, 90.0f);
                        p.AddArc(x + rw - d2, y, d2, d2, 270.0f, 90.0f);
                        p.AddArc(x + rw - d2, y + rh - d2, d2, d2, 0.0f, 90.0f);
                        p.AddArc(x, y + rh - d2, d2, d2, 90.0f, 90.0f);
                        p.CloseFigure();
                    };

                    Gdiplus::GraphicsPath trackPath;
                    makeRound(0.5f, 0.5f, static_cast<float>(w) - 1.5f, static_cast<float>(h) - 1.5f, radius, trackPath);
                    Gdiplus::SolidBrush trackBr(Gdiplus::Color(255, 42, 42, 42));
                    Gdiplus::Pen borderPen(Gdiplus::Color(255, 74, 74, 74), 1.0f);
                    g.FillPath(&trackBr, &trackPath);

                    double pct = (std::max)(0.0, (std::min)(100.0, d->percent));
                    if (pct > 0.2)
                    {
                        float fillW = static_cast<float>((static_cast<double>(w - 2) * pct) / 100.0);
                        Gdiplus::GraphicsPath fillPath;
                        makeRound(1.0f, 1.0f, (std::max)(static_cast<float>(h) - 2.0f, fillW), static_cast<float>(h) - 2.0f, radius - 0.5f, fillPath);
                        if (d->error)
                        {
                            Gdiplus::LinearGradientBrush br(Gdiplus::PointF(0.0f, 0.0f), Gdiplus::PointF(fillW, 0.0f),
                                Gdiplus::Color(255, 196, 62, 62), Gdiplus::Color(255, 242, 109, 109));
                            g.FillPath(&br, &fillPath);
                        }
                        else if (d->done)
                        {
                            Gdiplus::LinearGradientBrush br(Gdiplus::PointF(0.0f, 0.0f), Gdiplus::PointF(fillW, 0.0f),
                                Gdiplus::Color(255, 46, 139, 192), Gdiplus::Color(255, 96, 205, 255));
                            g.FillPath(&br, &fillPath);
                        }
                        else
                        {
                            Gdiplus::LinearGradientBrush br(Gdiplus::PointF(0.0f, 0.0f), Gdiplus::PointF(fillW, 0.0f),
                                Gdiplus::Color(255, 44, 130, 196), Gdiplus::Color(255, 128, 217, 255));
                            g.FillPath(&br, &fillPath);
                        }
                    }
                    g.DrawPath(&borderPen, &trackPath);

                    wchar_t pctBuf[32]{};
                    swprintf_s(pctBuf, L"%d%%", static_cast<int>(std::lround(pct)));
                    ::SetBkMode(memDC, TRANSPARENT);
                    HGDIOBJ oldF = d->hFont ? ::SelectObject(memDC, d->hFont) : nullptr;
                    RECT rcS = rc;
                    ::OffsetRect(&rcS, 0, 1);
                    ::SetTextColor(memDC, RGB(0, 0, 0));
                    ::DrawTextW(memDC, pctBuf, -1, &rcS, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
                    ::SetTextColor(memDC, RGB(248, 250, 252));
                    ::DrawTextW(memDC, pctBuf, -1, &rc, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
                    if (oldF) ::SelectObject(memDC, oldF);

                    ::BitBlt(hdc, 0, 0, w, h, memDC, 0, 0, SRCCOPY);
                    ::SelectObject(memDC, oldBmp);
                    ::DeleteObject(memBmp);
                    ::DeleteDC(memDC);
                }
                ::EndPaint(hWnd, &ps);
                return 0;
            }
            case WM_NCDESTROY:
                delete d;
                break;
            }
            return ::DefWindowProcW(hWnd, msg, wParam, lParam);
        }

        inline void SetProgBarState(HWND hProg, double pct, bool active, bool error, bool done, HFONT hFont)
        {
            if (!hProg || !::IsWindow(hProg)) return;
            auto* d = reinterpret_cast<ProgBarData*>(::GetWindowLongPtrW(hProg, GWLP_USERDATA));
            if (!d) return;
            d->percent = pct;
            d->active = active;
            d->error = error;
            d->done = done;
            d->hFont = hFont;
            ::InvalidateRect(hProg, nullptr, FALSE);
        }

        inline void DrawPrimaryButton(const DRAWITEMSTRUCT* dis, State* st)
        {
            if (!dis || !st) return;
            HDC hdc = dis->hDC;
            RECT rc = dis->rcItem;
            int w = rc.right - rc.left;
            int h = rc.bottom - rc.top;
            if (w <= 0 || h <= 0) return;

            HDC memDC = ::CreateCompatibleDC(hdc);
            HBITMAP memBmp = ::CreateCompatibleBitmap(hdc, w, h);
            HGDIOBJ oldBmp = ::SelectObject(memDC, memBmp);
            RECT localRc{ 0, 0, w, h };
            ::FillRect(memDC, &localRc, st->cardBrush); // footer bg matches #282828

            bool disabled = (dis->itemState & ODS_DISABLED) != 0;
            bool pressed = (dis->itemState & ODS_SELECTED) != 0;
            bool hot = st->hover_primary && !disabled;

            Gdiplus::Color fillCol = disabled ? Gdiplus::Color(255, 52, 52, 52)
                : pressed ? Gdiplus::Color(255, 30, 96, 146)
                : hot ? Gdiplus::Color(255, 56, 152, 218)
                : Gdiplus::Color(255, 40, 122, 184);
            Gdiplus::Color borderCol = disabled ? Gdiplus::Color(255, 76, 76, 76)
                : Gdiplus::Color(255, 96, 205, 255);

            HBRUSH fbr = ::CreateSolidBrush(fillCol.ToCOLORREF());
            ::FillRect(memDC, &localRc, fbr);
            ::DeleteObject(fbr);
            HBRUSH bbr = ::CreateSolidBrush(borderCol.ToCOLORREF());
            ::FrameRect(memDC, &localRc, bbr);
            ::DeleteObject(bbr);

            wchar_t txt[128]{};
            ::GetWindowTextW(dis->hwndItem, txt, static_cast<int>(_countof(txt)));
            ::SetBkMode(memDC, TRANSPARENT);
            ::SetTextColor(memDC, disabled ? RGB(130, 130, 130) : RGB(255, 255, 255));
            HGDIOBJ oldF = st->hBoldFont ? ::SelectObject(memDC, st->hBoldFont) : nullptr;
            ::DrawTextW(memDC, txt, -1, &localRc, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            if (oldF) ::SelectObject(memDC, oldF);

            ::BitBlt(hdc, rc.left, rc.top, w, h, memDC, 0, 0, SRCCOPY);
            ::SelectObject(memDC, oldBmp);
            ::DeleteObject(memBmp);
            ::DeleteDC(memDC);
        }

        inline LRESULT CALLBACK PrimaryHoverProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam, UINT_PTR uId, DWORD_PTR dwRef)
        {
            State* st = reinterpret_cast<State*>(dwRef);
            if (msg == WM_MOUSEMOVE && st)
            {
                if (!st->hover_primary)
                {
                    st->hover_primary = true;
                    TRACKMOUSEEVENT tme{ sizeof(tme), TME_LEAVE, hWnd, 0 };
                    ::TrackMouseEvent(&tme);
                    ::InvalidateRect(hWnd, nullptr, FALSE);
                }
            }
            else if (msg == WM_MOUSELEAVE && st)
            {
                st->hover_primary = false;
                ::InvalidateRect(hWnd, nullptr, FALSE);
            }
            else if (msg == WM_NCDESTROY)
            {
                ::RemoveWindowSubclass(hWnd, PrimaryHoverProc, uId);
            }
            return ::DefSubclassProc(hWnd, msg, wParam, lParam);
        }

        inline int MeasureTextW(HWND hWnd, HFONT hFont, const wchar_t* s)
        {
            if (!s || !*s) return 0;
            HDC hdc = ::GetDC(hWnd);
            HGDIOBJ oldF = hFont ? ::SelectObject(hdc, hFont) : nullptr;
            RECT rc{};
            ::DrawTextW(hdc, s, -1, &rc, DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX);
            if (oldF) ::SelectObject(hdc, oldF);
            ::ReleaseDC(hWnd, hdc);
            return rc.right - rc.left;
        }

        inline void SyncNotesScroll(HWND hWnd, State* st);

        inline void Layout(HWND hWnd, State* st)
        {
            if (!st) return;
            UINT dpi = ::GetDpiForWindow(hWnd);
            if (dpi < 96) dpi = 96;
            auto S = [dpi](int px) { return ::MulDiv(px, static_cast<int>(dpi), 96); };

            RECT rc{};
            ::GetClientRect(hWnd, &rc);
            int w = rc.right - rc.left;
            int h = rc.bottom - rc.top;
            int pad = S(16);
            int headerH = S(62);
            int footerH = S(50);
            int footerTop = h - footerH;

            st->rcHeader = { 0, 0, w, headerH };
            st->rcDivider1 = { 0, headerH, w, headerH + 1 };
            st->rcFooter = { 0, footerTop, w, h };
            st->rcDivider2 = { 0, footerTop - 1, w, footerTop };

            int y = headerH + S(12);
            int cardH = S(84);
            st->rcCard = { pad, y, w - pad, y + cardH };
            y += cardH + S(10);

            // Notes label + edit
            st->rcNotesLabel = { pad, y, w - pad, y + S(18) };
            y += S(20);

            // Reserve space from bottom up for checkboxes + progress bar + status line
            int progH = S(22);
            int statusH = S(18);
            int chkH = S(20);
            bool showForce = !st->info.is_update_available;
            int chkAreaH = (showForce ? (chkH + S(4)) : 0) + chkH + S(10);
            int progTop = footerTop - S(12) - progH;
            int statusTop = progTop - statusH - S(4);
            int chkBottom = statusTop - S(8);
            int chkRelaunchTop = chkBottom - chkH;
            int chkCloseTop = chkRelaunchTop - chkH - S(4);
            int chkForceTop = chkCloseTop - chkH - S(4);
            int notesBottom = (showForce ? chkForceTop : chkCloseTop) - S(8);
            int notesH = (std::max)(S(64), notesBottom - y);

            st->rcNotesFrame = { pad, y, w - pad, y + notesH };
            constexpr UINT kMoveFlags = SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOCOPYBITS;
            if (st->hNotes) ::SetWindowPos(st->hNotes, nullptr, pad + 1, y + 1, (std::max)(10, w - pad * 2 - 2), (std::max)(10, notesH - 2), kMoveFlags);
            SyncNotesScroll(hWnd, st);
            if (st->hChkForce)
            {
                ::ShowWindow(st->hChkForce, showForce ? SW_SHOW : SW_HIDE);
                ::SetWindowPos(st->hChkForce, nullptr, pad, chkForceTop, w - pad * 2, chkH, kMoveFlags);
            }
            if (st->hChkClose)
                ::SetWindowPos(st->hChkClose, nullptr, pad, chkCloseTop, w - pad * 2, chkH, kMoveFlags);
            if (st->hChkRelaunch)
                ::SetWindowPos(st->hChkRelaunch, nullptr, pad, chkRelaunchTop, w - pad * 2, chkH, kMoveFlags);

            st->rcStatusText = { pad, statusTop, w - pad, statusTop + statusH };
            if (st->hProgBar) ::SetWindowPos(st->hProgBar, nullptr, pad, progTop, w - pad * 2, progH, kMoveFlags);

            int btnH = S(28);
            int btnY = footerTop + (footerH - btnH) / 2;
            int gap = S(8);
            int rightX = w - pad;

            int cancelW = (std::max)(S(84), MeasureTextW(hWnd, st->hFont, st->tx.btn_cancel) + S(26));
            int closeW = (std::max)(S(84), MeasureTextW(hWnd, st->hFont, st->tx.btn_close) + S(26));
            int endW = st->busy ? cancelW : closeW;
            if (st->hBtnCancel) ::SetWindowPos(st->hBtnCancel, nullptr, rightX - endW, btnY, endW, btnH, kMoveFlags);
            rightX -= endW + gap;

            wchar_t priTxt[128]{};
            if (st->hBtnPrimary) ::GetWindowTextW(st->hBtnPrimary, priTxt, 128);
            int priW = (std::max)(S(136), MeasureTextW(hWnd, st->hBoldFont, priTxt) + S(32));
            if (st->hBtnPrimary) ::SetWindowPos(st->hBtnPrimary, nullptr, rightX - priW, btnY, priW, btnH, kMoveFlags);

            int leftX = pad;
            int ghW = (std::max)(S(106), MeasureTextW(hWnd, st->hFont, st->tx.btn_open_github) + S(24));
            if (st->hBtnGitHub) ::SetWindowPos(st->hBtnGitHub, nullptr, leftX, btnY, ghW, btnH, kMoveFlags);
            leftX += ghW + gap;

            if (st->hBtnFolder)
            {
                bool showF = st->ready_to_apply;
                ::ShowWindow(st->hBtnFolder, showF ? SW_SHOW : SW_HIDE);
                int fW = (std::max)(S(92), MeasureTextW(hWnd, st->hFont, st->tx.btn_open_extracted) + S(24));
                ::SetWindowPos(st->hBtnFolder, nullptr, leftX, btnY, fW, btnH, kMoveFlags);
            }
        }

        inline void SyncButtons(HWND hWnd, State* st)
        {
            if (!st) return;
            bool forceChecked = st->hChkForce && (::SendMessageW(st->hChkForce, BM_GETCHECK, 0, 0) == BST_CHECKED);
            bool hasZip = IsZipUrl(st->info.download_url) && IsTrustedGitHubUrl(st->info.download_url);

            if (st->ready_to_apply)
            {
                ::SetWindowTextW(st->hBtnPrimary, st->tx.btn_apply_now);
                ::EnableWindow(st->hBtnPrimary, TRUE);
                ::SetWindowTextW(st->hBtnCancel, st->tx.btn_close);
                ::EnableWindow(st->hBtnCancel, TRUE);
            }
            else if (st->busy)
            {
                ::EnableWindow(st->hBtnPrimary, FALSE);
                if (st->hChkForce) ::EnableWindow(st->hChkForce, FALSE);
                if (st->hChkClose) ::EnableWindow(st->hChkClose, FALSE);
                if (st->hChkRelaunch) ::EnableWindow(st->hChkRelaunch, FALSE);
                ::SetWindowTextW(st->hBtnCancel, st->tx.btn_cancel);
                ::EnableWindow(st->hBtnCancel, TRUE);
            }
            else
            {
                if (st->hChkForce) ::EnableWindow(st->hChkForce, TRUE);
                if (st->hChkClose) ::EnableWindow(st->hChkClose, TRUE);
                if (st->hChkRelaunch) ::EnableWindow(st->hChkRelaunch, TRUE);
                ::SetWindowTextW(st->hBtnCancel, st->tx.btn_close);
                if (!hasZip)
                {
                    ::SetWindowTextW(st->hBtnPrimary, st->tx.btn_open_github);
                    ::EnableWindow(st->hBtnPrimary, TRUE);
                }
                else if (st->info.is_update_available)
                {
                    ::SetWindowTextW(st->hBtnPrimary, st->tx.btn_download_update);
                    ::EnableWindow(st->hBtnPrimary, TRUE);
                }
                else
                {
                    ::SetWindowTextW(st->hBtnPrimary, st->tx.btn_force_update);
                    ::EnableWindow(st->hBtnPrimary, forceChecked);
                }
            }
            Layout(hWnd, st);
            ::InvalidateRect(hWnd, &st->rcFooter, TRUE);
            if (st->hBtnPrimary) ::InvalidateRect(st->hBtnPrimary, nullptr, FALSE);
        }

        inline void TriggerApplyAndExit(HWND hWnd, State* st)
        {
            std::wstring stage, payload;
            {
                std::lock_guard<std::mutex> lk(st->worker->mtx);
                stage = st->worker->staging_root;
                payload = st->worker->payload_dir;
            }
            if (stage.empty() || payload.empty())
                return;
            bool autoRelaunch = !st->hChkRelaunch || (::SendMessageW(st->hChkRelaunch, BM_GETCHECK, 0, 0) == BST_CHECKED);
            if (!LaunchApplyUpdateScript(stage, payload, st->target_dir, autoRelaunch))
            {
                std::lock_guard<std::mutex> lk(st->worker->mtx);
                st->worker->phase = Phase::Error;
                st->worker->error_msg = st->tx.err_not_writable;
                st->busy = false;
                st->ready_to_apply = false;
                SetProgBarState(st->hProgBar, 100.0, false, true, false, st->hBoldFont);
                SyncButtons(hWnd, st);
                ::InvalidateRect(hWnd, &st->rcStatusText, TRUE);
                return;
            }
            // Prevent window teardown from deleting staging dir while apply_update.ps1 runs
            {
                std::lock_guard<std::mutex> lk(st->worker->mtx);
                st->worker->staging_root.clear();
                st->worker->phase = Phase::Applying;
            }
            st->busy = true;
            ::InvalidateRect(hWnd, &st->rcStatusText, TRUE);
            ::UpdateWindow(hWnd);

            // Cleanly close MetricsMonitor so config.ini and history_traffic.dat are saved before replacing files
            if (theApp.m_pMainWnd && ::IsWindow(theApp.m_pMainWnd->GetSafeHwnd()))
                theApp.m_pMainWnd->PostMessage(WM_CLOSE, 0, 0);
            ::DestroyWindow(hWnd);
        }

        inline void StartDownloadWorker(HWND hWnd, State* st)
        {
            if (st->worker->running.load())
                return;

            if (!TestDirWritable(st->target_dir))
            {
                std::lock_guard<std::mutex> lk(st->worker->mtx);
                st->worker->phase = Phase::Error;
                st->worker->error_msg = st->tx.err_not_writable;
                SetProgBarState(st->hProgBar, 100.0, false, true, false, st->hBoldFont);
                ::InvalidateRect(hWnd, &st->rcStatusText, TRUE);
                return;
            }

            bool autoClose = !st->hChkClose || (::SendMessageW(st->hChkClose, BM_GETCHECK, 0, 0) == BST_CHECKED);
            auto ws = st->worker;
            ws->cancel = false;
            ws->running = true;
            {
                std::lock_guard<std::mutex> lk(ws->mtx);
                ws->phase = Phase::Connecting;
                ws->percent = 0.0;
                ws->downloaded = 0;
                ws->total = st->info.asset_size;
                ws->speed_bps = 0.0;
                ws->error_msg.clear();
                ws->trigger_auto_apply = false;
            }
            st->busy = true;
            st->ready_to_apply = false;
            SetProgBarState(st->hProgBar, 0.0, true, false, false, st->hBoldFont);
            SyncButtons(hWnd, st);
            ::InvalidateRect(hWnd, &st->rcStatusText, TRUE);

            std::wstring url = st->info.download_url;
            std::wstring expectedSha = st->info.asset_sha256;
            unsigned long long expectedSize = st->info.asset_size;
            auto tx = st->tx;

            std::thread([hWnd, ws, url, expectedSha, expectedSize, autoClose, tx]() {
                auto notify = [&]() {
                    if (ws->window_alive.load() && ::IsWindow(hWnd))
                        ::PostMessageW(hWnd, WM_UPD_PROGRESS, 0, 0);
                };
                auto fail = [&](const std::wstring& msg) {
                    std::lock_guard<std::mutex> lk(ws->mtx);
                    ws->phase = Phase::Error;
                    ws->error_msg = msg;
                    ws->running = false;
                    notify();
                };

                if (!IsTrustedGitHubUrl(url) || !IsZipUrl(url))
                {
                    fail(tx.err_no_zip);
                    return;
                }

                wchar_t tempBase[MAX_PATH]{};
                ::GetTempPathW(MAX_PATH, tempBase);
                wchar_t longBase[MAX_PATH]{};
                DWORD longLen = ::GetLongPathNameW(tempBase, longBase, MAX_PATH);
                const wchar_t* basePtr = (longLen > 0 && longLen < MAX_PATH) ? longBase : tempBase;
                wchar_t stageBuf[MAX_PATH]{};
                swprintf_s(stageBuf, L"%sMetricsMonitorUpdate_%lu_%llu", basePtr,
                    static_cast<unsigned long>(::GetCurrentProcessId()),
                    static_cast<unsigned long long>(::GetTickCount64()));
                std::wstring stageDir = stageBuf;
                std::wstring zipPath = stageDir + L"\\update.zip";
                std::wstring extractDir = stageDir + L"\\extract";
                ::CreateDirectoryW(stageDir.c_str(), nullptr);
                {
                    std::lock_guard<std::mutex> lk(ws->mtx);
                    ws->staging_root = stageDir;
                }

                HINTERNET hInet = ::InternetOpenW(L"MetricsMonitor/" VERSION, INTERNET_OPEN_TYPE_PRECONFIG, nullptr, nullptr, 0);
                if (!hInet) { fail(tx.state_error + std::wstring(L" WinINet")); return; }

                DWORD timeoutMs = 15000;
                ::InternetSetOptionW(hInet, INTERNET_OPTION_CONNECT_TIMEOUT, &timeoutMs, sizeof(timeoutMs));
                ::InternetSetOptionW(hInet, INTERNET_OPTION_RECEIVE_TIMEOUT, &timeoutMs, sizeof(timeoutMs));

                DWORD flags = INTERNET_FLAG_RELOAD | INTERNET_FLAG_NO_CACHE_WRITE | INTERNET_FLAG_SECURE | INTERNET_FLAG_PRAGMA_NOCACHE;
                HINTERNET hUrl = ::InternetOpenUrlW(hInet, url.c_str(), nullptr, 0, flags, 0);
                if (!hUrl)
                {
                    ::InternetCloseHandle(hInet);
                    fail(tx.state_error + std::wstring(L" HTTP"));
                    return;
                }

                DWORD statusCode = 0, statusSz = sizeof(statusCode);
                ::HttpQueryInfoW(hUrl, HTTP_QUERY_STATUS_CODE | HTTP_QUERY_FLAG_NUMBER, &statusCode, &statusSz, nullptr);
                if (statusCode != 200)
                {
                    ::InternetCloseHandle(hUrl);
                    ::InternetCloseHandle(hInet);
                    fail(tx.state_error + std::wstring(L" HTTP ") + std::to_wstring(statusCode));
                    return;
                }

                unsigned long long totalSize = expectedSize;
                wchar_t lenBuf[64]{};
                DWORD lenSz = sizeof(lenBuf);
                if (::HttpQueryInfoW(hUrl, HTTP_QUERY_CONTENT_LENGTH, lenBuf, &lenSz, nullptr))
                {
                    unsigned long long cl = _wcstoui64(lenBuf, nullptr, 10);
                    if (cl > 0) totalSize = cl;
                }

                HANDLE hFile = ::CreateFileW(zipPath.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
                if (hFile == INVALID_HANDLE_VALUE)
                {
                    ::InternetCloseHandle(hUrl);
                    ::InternetCloseHandle(hInet);
                    fail(tx.err_not_writable);
                    return;
                }

                {
                    std::lock_guard<std::mutex> lk(ws->mtx);
                    ws->phase = Phase::Downloading;
                    ws->total = totalSize;
                    ws->downloaded = 0;
                    ws->percent = 0.0;
                }
                notify();

                std::vector<BYTE> buf(32768);
                unsigned long long got = 0;
                ULONGLONG tStart = ::GetTickCount64();
                ULONGLONG tLastUi = tStart;
                int lastPctInt = -1;
                bool ioOk = true;

                while (!ws->cancel.load())
                {
                    DWORD readBytes = 0;
                    if (!::InternetReadFile(hUrl, buf.data(), static_cast<DWORD>(buf.size()), &readBytes))
                    {
                        ioOk = false;
                        break;
                    }
                    if (readBytes == 0)
                        break;
                    DWORD written = 0;
                    if (!::WriteFile(hFile, buf.data(), readBytes, &written, nullptr) || written != readBytes)
                    {
                        ioOk = false;
                        break;
                    }
                    got += readBytes;
                    ULONGLONG now = ::GetTickCount64();
                    double dlPct = (totalSize > 0) ? (std::min)(90.0, (static_cast<double>(got) / static_cast<double>(totalSize)) * 90.0) : 0.0;
                    int pctInt = static_cast<int>(dlPct);
                    if (now - tLastUi >= 40 || pctInt != lastPctInt)
                    {
                        double elapsed = (std::max)(0.1, static_cast<double>(now - tStart) / 1000.0);
                        {
                            std::lock_guard<std::mutex> lk(ws->mtx);
                            ws->downloaded = got;
                            ws->total = totalSize;
                            ws->percent = dlPct;
                            ws->speed_bps = static_cast<double>(got) / elapsed;
                        }
                        tLastUi = now;
                        lastPctInt = pctInt;
                        notify();
                    }
                }

                ::CloseHandle(hFile);
                ::InternetCloseHandle(hUrl);
                ::InternetCloseHandle(hInet);

                if (ws->cancel.load())
                {
                    ::DeleteFileW(zipPath.c_str());
                    ::RemoveDirectoryW(stageDir.c_str());
                    std::lock_guard<std::mutex> lk(ws->mtx);
                    ws->staging_root.clear();
                    ws->phase = Phase::Cancelled;
                    ws->percent = 0.0;
                    ws->running = false;
                    notify();
                    return;
                }
                if (!ioOk || got == 0)
                {
                    ::DeleteFileW(zipPath.c_str());
                    fail(tx.state_error + std::wstring(L" download"));
                    return;
                }

                // SHA-256 verification when GitHub API supplied digest
                if (expectedSha.size() == 64)
                {
                    {
                        std::lock_guard<std::mutex> lk(ws->mtx);
                        ws->phase = Phase::Verifying;
                        ws->downloaded = got;
                        ws->percent = 93.0;
                    }
                    notify();
                    std::wstring actualSha;
                    if (!ComputeFileSha256(zipPath, actualSha) || _wcsicmp(actualSha.c_str(), expectedSha.c_str()) != 0)
                    {
                        ::DeleteFileW(zipPath.c_str());
                        fail(tx.err_hash);
                        return;
                    }
                }

                {
                    std::lock_guard<std::mutex> lk(ws->mtx);
                    ws->phase = Phase::Extracting;
                    ws->percent = 96.0;
                }
                notify();

                if (!ExtractZipArchive(zipPath, extractDir, ws->cancel))
                {
                    if (ws->cancel.load())
                    {
                        std::lock_guard<std::mutex> lk(ws->mtx);
                        ws->phase = Phase::Cancelled;
                        ws->percent = 0.0;
                        ws->running = false;
                        notify();
                        return;
                    }
                    fail(tx.err_extract);
                    return;
                }

                std::wstring payload = FindPayloadRoot(extractDir);
                if (payload.empty())
                {
                    fail(tx.err_exe_missing);
                    return;
                }

                {
                    std::lock_guard<std::mutex> lk(ws->mtx);
                    ws->payload_dir = payload;
                    ws->percent = 100.0;
                    ws->phase = autoClose ? Phase::Applying : Phase::ReadyToClose;
                    ws->trigger_auto_apply = autoClose;
                    ws->running = false;
                }
                notify();
            }).detach();
        }

        inline std::wstring BuildStatusLine(State* st, COLORREF& outCol)
        {
            outCol = RGB(195, 200, 210);
            if (!st || !st->worker) return L"";
            std::lock_guard<std::mutex> lk(st->worker->mtx);
            switch (st->worker->phase)
            {
            case Phase::Connecting:
                outCol = DarkMode::ACCENT_COLOR;
                return st->tx.state_connecting;
            case Phase::Downloading:
            {
                outCol = DarkMode::ACCENT_COLOR;
                std::wstring s = st->tx.state_downloading;
                s += L"  ";
                s += FormatBytes(st->worker->downloaded);
                if (st->worker->total > 0)
                    s += L" / " + FormatBytes(st->worker->total);
                std::wstring sp = FormatSpeed(st->worker->speed_bps);
                if (!sp.empty())
                    s += L"  \u2022  " + sp;
                return s;
            }
            case Phase::Verifying:
                outCol = DarkMode::ACCENT_COLOR;
                return st->tx.state_verifying;
            case Phase::Extracting:
                outCol = DarkMode::ACCENT_COLOR;
                return st->tx.state_extracting;
            case Phase::ReadyToClose:
                outCol = RGB(245, 185, 66);
                return st->tx.state_ready_close;
            case Phase::Applying:
                outCol = RGB(76, 224, 138);
                return st->tx.state_applying;
            case Phase::Cancelled:
                outCol = RGB(210, 175, 95);
                return st->tx.state_cancelled;
            case Phase::Error:
                outCol = RGB(242, 109, 109);
                return st->worker->error_msg;
            default:
                return L"";
            }
        }

        inline void Paint(HWND hWnd, State* st)
        {
            PAINTSTRUCT ps{};
            HDC hdc = ::BeginPaint(hWnd, &ps);
            if (!st) { ::EndPaint(hWnd, &ps); return; }

            UINT dpi = ::GetDpiForWindow(hWnd);
            if (dpi < 96) dpi = 96;
            auto S = [dpi](int px) { return ::MulDiv(px, static_cast<int>(dpi), 96); };

            RECT rc{};
            ::GetClientRect(hWnd, &rc);
            ::FillRect(hdc, &rc, st->bgBrush);
            ::FillRect(hdc, &st->rcHeader, st->cardBrush);
            ::FillRect(hdc, &st->rcFooter, st->cardBrush);

            HBRUSH divBr = ::CreateSolidBrush(DarkMode::BORDER_COLOR);
            ::FillRect(hdc, &st->rcDivider1, divBr);
            ::FillRect(hdc, &st->rcDivider2, divBr);
            ::DeleteObject(divBr);

            // Header icon + title + status subtitle
            int iconSz = S(32);
            int ix = S(16);
            int iy = (st->rcHeader.bottom - iconSz) / 2;
            if (st->hIcon)
                ::DrawIconEx(hdc, ix, iy, st->hIcon, iconSz, iconSz, 0, nullptr, DI_NORMAL);

            ::SetBkMode(hdc, TRANSPARENT);
            int tx = ix + iconSz + S(12);
            HGDIOBJ oldF = ::SelectObject(hdc, st->hTitleFont);
            ::SetTextColor(hdc, RGB(245, 247, 250));
            RECT rcT{ tx, S(11), st->rcHeader.right - S(16), S(35) };
            ::DrawTextW(hdc, st->tx.dlg_title, -1, &rcT, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);

            ::SelectObject(hdc, st->hFont);
            COLORREF stCol = st->info.is_update_available ? DarkMode::ACCENT_COLOR : RGB(76, 224, 138);
            const wchar_t* headSub = st->info.is_update_available ? st->tx.status_available : st->tx.status_uptodate;
            // Small status dot
            {
                Gdiplus::Graphics g(hdc);
                g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
                Gdiplus::SolidBrush dotBr(Gdiplus::Color(255, GetRValue(stCol), GetGValue(stCol), GetBValue(stCol)));
                g.FillEllipse(&dotBr, static_cast<Gdiplus::REAL>(tx), static_cast<Gdiplus::REAL>(S(38)), static_cast<Gdiplus::REAL>(S(8)), static_cast<Gdiplus::REAL>(S(8)));
            }
            ::SetTextColor(hdc, stCol);
            RECT rcSub{ tx + S(14), S(33), st->rcHeader.right - S(16), S(53) };
            ::DrawTextW(hdc, headSub, -1, &rcSub, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);

            // Version / Destination card
            {
                Gdiplus::Graphics g(hdc);
                g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
                float cw = static_cast<float>(st->rcCard.right - st->rcCard.left);
                float ch = static_cast<float>(st->rcCard.bottom - st->rcCard.top);
                float r = 6.0f;
                Gdiplus::GraphicsPath p;
                p.AddArc(static_cast<float>(st->rcCard.left), static_cast<float>(st->rcCard.top), r * 2, r * 2, 180.0f, 90.0f);
                p.AddArc(static_cast<float>(st->rcCard.left) + cw - r * 2, static_cast<float>(st->rcCard.top), r * 2, r * 2, 270.0f, 90.0f);
                p.AddArc(static_cast<float>(st->rcCard.left) + cw - r * 2, static_cast<float>(st->rcCard.top) + ch - r * 2, r * 2, r * 2, 0.0f, 90.0f);
                p.AddArc(static_cast<float>(st->rcCard.left), static_cast<float>(st->rcCard.top) + ch - r * 2, r * 2, r * 2, 90.0f, 90.0f);
                p.CloseFigure();
                Gdiplus::SolidBrush cbr(Gdiplus::Color(255, 40, 40, 40));
                Gdiplus::Pen cpen(Gdiplus::Color(255, 70, 70, 70), 1.0f);
                g.FillPath(&cbr, &p);
                g.DrawPath(&cpen, &p);
            }

            int cx = st->rcCard.left + S(14);
            int cr = st->rcCard.right - S(14);
            int cy = st->rcCard.top + S(10);

            ::SelectObject(hdc, st->hBoldFont);
            ::SetTextColor(hdc, RGB(230, 235, 240));
            std::wstring verLine = std::wstring(st->tx.label_current_ver) + L" v" + VERSION
                + L"   \u2022   " + st->tx.label_latest_ver + L" v" + st->info.version;
            RECT rcV{ cx, cy, cr, cy + S(20) };
            ::DrawTextW(hdc, verLine.c_str(), -1, &rcV, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
            cy += S(22);

            ::SelectObject(hdc, st->hFont);
            ::SetTextColor(hdc, RGB(180, 190, 200));
            std::wstring dirLine = std::wstring(st->tx.label_target_dir) + L" " + st->target_dir;
            RECT rcD{ cx, cy, cr, cy + S(19) };
            ::DrawTextW(hdc, dirLine.c_str(), -1, &rcD, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_PATH_ELLIPSIS);
            cy += S(20);

            ::SelectObject(hdc, st->hSmallFont);
            ::SetTextColor(hdc, RGB(145, 160, 175));
            std::wstring pkgLine;
            if (!st->info.asset_name.empty())
            {
                pkgLine = st->info.asset_name;
                if (st->info.asset_size > 0)
                    pkgLine += L"  (" + FormatBytes(st->info.asset_size) + L")";
                if (st->info.asset_sha256.size() == 64)
                    pkgLine += L"  \u2022  SHA-256";
            }
            else if (!st->info.is_update_available)
            {
                pkgLine = st->tx.status_force_desc;
            }
            RECT rcP{ cx, cy, cr, cy + S(18) };
            ::DrawTextW(hdc, pkgLine.c_str(), -1, &rcP, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);

            // Notes header + subtle dark border around notes edit
            ::SelectObject(hdc, st->hBoldFont);
            ::SetTextColor(hdc, DarkMode::ACCENT_COLOR);
            ::DrawTextW(hdc, st->tx.label_notes, -1, &st->rcNotesLabel, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
            {
                HBRUSH nb = ::CreateSolidBrush(DarkMode::BORDER_COLOR);
                ::FrameRect(hdc, &st->rcNotesFrame, nb);
                ::DeleteObject(nb);
            }

            // Status text above blue progress bar
            COLORREF liveCol = RGB(195, 200, 210);
            std::wstring liveLine = BuildStatusLine(st, liveCol);
            if (!liveLine.empty())
            {
                ::SelectObject(hdc, st->hFont);
                ::SetTextColor(hdc, liveCol);
                ::DrawTextW(hdc, liveLine.c_str(), -1, &st->rcStatusText, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
            }
            else if (!st->info.is_update_available)
            {
                ::SelectObject(hdc, st->hSmallFont);
                ::SetTextColor(hdc, RGB(150, 165, 180));
                ::DrawTextW(hdc, st->tx.status_force_desc, -1, &st->rcStatusText, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
            }

            ::SelectObject(hdc, oldF);
            ::EndPaint(hWnd, &ps);
        }

        inline void SyncNotesScroll(HWND hWnd, State* st)
        {
            if (!hWnd || !st || !st->hNotes || !::IsWindow(st->hNotes) || !st->hNotesVScroll || !::IsWindow(st->hNotesVScroll))
                return;
            RECT rcNotes{};
            ::GetWindowRect(st->hNotes, &rcNotes);
            ::MapWindowPoints(nullptr, hWnd, reinterpret_cast<LPPOINT>(&rcNotes), 2);
            int dpi = static_cast<int>(::GetDpiForWindow(hWnd));
            if (dpi <= 0) dpi = 96;
            int vW = ::GetSystemMetricsForDpi(SM_CXVSCROLL, static_cast<UINT>(dpi));
            if (vW <= 0) vW = ::GetSystemMetrics(SM_CXVSCROLL);
            RECT rcV{ rcNotes.right - vW, rcNotes.top, rcNotes.right, rcNotes.bottom };
            const bool notesVis = (::IsWindowVisible(st->hNotes) != FALSE) && (rcV.right > rcV.left) && (rcV.bottom > rcV.top);
            if (notesVis)
            {
                const bool needZ = (::GetWindow(st->hNotesVScroll, GW_HWNDPREV) != nullptr);
                const bool rectChanged = !::EqualRect(&rcV, &st->lastNotesVRect);
                if (rectChanged || !st->lastNotesVVis || needZ)
                {
                    st->lastNotesVRect = rcV;
                    st->lastNotesVVis = true;
                    ::SetWindowPos(st->hNotesVScroll, HWND_TOP, rcV.left, rcV.top, rcV.right - rcV.left, rcV.bottom - rcV.top, SWP_NOACTIVATE | SWP_SHOWWINDOW);
                    ::UpdateWindow(st->hNotesVScroll);
                }
                SCROLLINFO si{ sizeof(si), SIF_ALL };
                if (::GetScrollInfo(st->hNotes, SB_VERT, &si) && si.nPage > 0 && si.nMax >= static_cast<int>(si.nPage))
                    DarkMode::ThinScroll::UpdateState(st->hNotesVScroll, si.nMin, si.nMax + 1, static_cast<int>(si.nPage), si.nPos, 0, 0, false);
                else
                    DarkMode::ThinScroll::UpdateState(st->hNotesVScroll, 0, 0, 1, 0, 0, 0, false);
            }
            else if (st->lastNotesVVis)
            {
                st->lastNotesVVis = false;
                ::ShowWindow(st->hNotesVScroll, SW_HIDE);
            }
        }

        inline LRESULT CALLBACK NotesEditSubclassProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam, UINT_PTR uId, DWORD_PTR dwRef)
        {
            if (msg == WM_NCDESTROY)
            {
                ::RemoveWindowSubclass(hWnd, NotesEditSubclassProc, uId);
                return ::DefSubclassProc(hWnd, msg, wParam, lParam);
            }
            LRESULT res = ::DefSubclassProc(hWnd, msg, wParam, lParam);
            switch (msg)
            {
            case WM_VSCROLL:
            case WM_MOUSEWHEEL:
            case WM_KEYDOWN:
            case WM_KEYUP:
            case WM_CHAR:
            case WM_LBUTTONDOWN:
            case WM_LBUTTONUP:
            case WM_SETFONT:
            case WM_SETTEXT:
            case EM_SCROLL:
            case EM_SCROLLCARET:
            case EM_LINESCROLL:
            case EM_SETSEL:
            case WM_SIZE:
            case WM_WINDOWPOSCHANGED:
            case WM_SHOWWINDOW:
            case WM_PAINT:
            case WM_NCPAINT:
            case WM_NCMOUSEMOVE:
                if (auto* st = reinterpret_cast<State*>(dwRef))
                    SyncNotesScroll(::GetParent(hWnd), st);
                break;
            case WM_MOUSEMOVE:
                if ((wParam & MK_LBUTTON) != 0)
                {
                    if (auto* st = reinterpret_cast<State*>(dwRef))
                        SyncNotesScroll(::GetParent(hWnd), st);
                }
                break;
            }
            return res;
        }

        inline LRESULT CALLBACK NotesScrollWheelProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam, UINT_PTR uId, DWORD_PTR dwRef)
        {
            if (msg == WM_NCDESTROY)
            {
                ::RemoveWindowSubclass(hWnd, NotesScrollWheelProc, uId);
                return ::DefSubclassProc(hWnd, msg, wParam, lParam);
            }
            if (msg == WM_MOUSEWHEEL)
            {
                if (auto* st = reinterpret_cast<State*>(dwRef))
                {
                    if (st->hNotes && ::IsWindow(st->hNotes))
                        return ::SendMessageW(st->hNotes, msg, wParam, lParam);
                }
            }
            return ::DefSubclassProc(hWnd, msg, wParam, lParam);
        }

        inline LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
        {
            State* st = reinterpret_cast<State*>(::GetWindowLongPtrW(hWnd, GWLP_USERDATA));
            switch (msg)
            {
            case WM_CREATE:
            {
                auto* cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
                st = reinterpret_cast<State*>(cs->lpCreateParams);
                ::SetWindowLongPtrW(hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(st));
                DarkMode::ApplyDarkTitleBar(hWnd);
                return 0;
            }
            case WM_SIZE:
                if (wParam != SIZE_MINIMIZED)
                {
                    Layout(hWnd, st);
                    ::RedrawWindow(hWnd, nullptr, nullptr, RDW_ERASE | RDW_INVALIDATE | RDW_ALLCHILDREN | RDW_UPDATENOW);
                }
                return 0;
            case WM_GETMINMAXINFO:
            {
                auto* mmi = reinterpret_cast<MINMAXINFO*>(lParam);
                UINT dpi = ::GetDpiForWindow(hWnd);
                if (dpi < 96) dpi = 96;
                mmi->ptMinTrackSize.x = ::MulDiv(580, static_cast<int>(dpi), 96);
                mmi->ptMinTrackSize.y = ::MulDiv(460, static_cast<int>(dpi), 96);
                return 0;
            }
            case WM_ERASEBKGND:
                return 1;
            case WM_PAINT:
                Paint(hWnd, st);
                return 0;
            case WM_DRAWITEM:
            {
                auto* dis = reinterpret_cast<DRAWITEMSTRUCT*>(lParam);
                if (dis && dis->CtlID == IDC_UPD_BTN_PRIMARY)
                {
                    DrawPrimaryButton(dis, st);
                    return TRUE;
                }
                break;
            }
            case WM_CTLCOLORSTATIC:
            case WM_CTLCOLORBTN:
                if (st)
                {
                    HDC hdc = reinterpret_cast<HDC>(wParam);
                    HWND hCtrl = reinterpret_cast<HWND>(lParam);
                    if (hCtrl == st->hNotes)
                    {
                        ::SetTextColor(hdc, DarkMode::TEXT_COLOR);
                        ::SetBkColor(hdc, RGB(24, 24, 24));
                        return reinterpret_cast<LRESULT>(st->editBrush);
                    }
                    bool inFooter = (hCtrl == st->hBtnGitHub || hCtrl == st->hBtnFolder || hCtrl == st->hBtnCancel);
                    ::SetTextColor(hdc, DarkMode::TEXT_COLOR);
                    ::SetBkColor(hdc, inFooter ? DarkMode::HEADER_BG_COLOR : DarkMode::BG_COLOR);
                    ::SetBkMode(hdc, OPAQUE);
                    return reinterpret_cast<LRESULT>(inFooter ? st->cardBrush : st->bgBrush);
                }
                break;
            case WM_CTLCOLOREDIT:
                if (st)
                {
                    HDC hdc = reinterpret_cast<HDC>(wParam);
                    ::SetTextColor(hdc, DarkMode::TEXT_COLOR);
                    ::SetBkColor(hdc, RGB(24, 24, 24));
                    return reinterpret_cast<LRESULT>(st->editBrush);
                }
                break;
            case WM_UPD_PROGRESS:
                if (st && st->worker)
                {
                    Phase ph;
                    double pct;
                    bool autoApply;
                    {
                        std::lock_guard<std::mutex> lk(st->worker->mtx);
                        ph = st->worker->phase;
                        pct = st->worker->percent;
                        autoApply = st->worker->trigger_auto_apply;
                        st->worker->trigger_auto_apply = false;
                    }
                    bool isErr = (ph == Phase::Error);
                    bool isDone = (ph == Phase::ReadyToClose || ph == Phase::Applying);
                    bool isBusy = (ph == Phase::Connecting || ph == Phase::Downloading || ph == Phase::Verifying || ph == Phase::Extracting);
                    st->busy = isBusy;
                    if (ph == Phase::ReadyToClose) st->ready_to_apply = true;
                    SetProgBarState(st->hProgBar, isErr ? 100.0 : pct, isBusy, isErr, isDone, st->hBoldFont);
                    SyncButtons(hWnd, st);
                    ::InvalidateRect(hWnd, &st->rcStatusText, TRUE);
                    if (autoApply)
                    {
                        ::UpdateWindow(hWnd);
                        ::Sleep(280);
                        TriggerApplyAndExit(hWnd, st);
                        return 0;
                    }
                }
                return 0;
            case WM_COMMAND:
            {
                UINT id = LOWORD(wParam);
                if (id == IDC_UPD_CHK_FORCE)
                {
                    SyncButtons(hWnd, st);
                    return 0;
                }
                if (id == IDC_UPD_BTN_GITHUB)
                {
                    ::ShellExecuteW(nullptr, L"open", L"https://github.com/Emertels/MetricsMonitor/releases", nullptr, nullptr, SW_SHOW);
                    return 0;
                }
                if (id == IDC_UPD_BTN_FOLDER)
                {
                    std::wstring dir;
                    {
                        std::lock_guard<std::mutex> lk(st->worker->mtx);
                        dir = st->worker->payload_dir;
                    }
                    if (!dir.empty())
                        ::ShellExecuteW(nullptr, L"open", dir.c_str(), nullptr, nullptr, SW_SHOW);
                    return 0;
                }
                if (id == IDC_UPD_BTN_PRIMARY)
                {
                    if (st->ready_to_apply)
                    {
                        TriggerApplyAndExit(hWnd, st);
                        return 0;
                    }
                    if (!IsZipUrl(st->info.download_url) || !IsTrustedGitHubUrl(st->info.download_url))
                    {
                        std::wstring link = !st->info.release_page_url.empty() ? st->info.release_page_url : L"https://github.com/Emertels/MetricsMonitor/releases";
                        ::ShellExecuteW(nullptr, L"open", link.c_str(), nullptr, nullptr, SW_SHOW);
                        return 0;
                    }
                    StartDownloadWorker(hWnd, st);
                    return 0;
                }
                if (id == IDC_UPD_BTN_CANCEL || id == IDCANCEL)
                {
                    if (st->busy)
                    {
                        st->worker->cancel = true;
                        return 0;
                    }
                    ::DestroyWindow(hWnd);
                    return 0;
                }
                break;
            }
            case WM_CLOSE:
                if (st && st->worker)
                    st->worker->cancel = true;
                ::DestroyWindow(hWnd);
                return 0;
            case WM_NCDESTROY:
                if (ActiveHwnd() == hWnd)
                    ActiveHwnd() = nullptr;
                if (st)
                {
                    if (st->worker)
                    {
                        st->worker->window_alive = false;
                        st->worker->cancel = true;
                    }
                    if (st->hFont) ::DeleteObject(st->hFont);
                    if (st->hTitleFont) ::DeleteObject(st->hTitleFont);
                    if (st->hBoldFont) ::DeleteObject(st->hBoldFont);
                    if (st->hSmallFont) ::DeleteObject(st->hSmallFont);
                    if (st->editBrush) ::DeleteObject(st->editBrush);
                    if (st->hIcon) ::DestroyIcon(st->hIcon);
                    if (st->hIconSmall) ::DestroyIcon(st->hIconSmall);
                    delete st;
                }
                break;
            }
            return ::DefWindowProcW(hWnd, msg, wParam, lParam);
        }
    }

    inline void OpenOrFocus(const UpdateInfo& info)
    {
        HWND hExisting = Detail::ActiveHwnd();
        if (hExisting && ::IsWindow(hExisting))
        {
            if (auto* stCur = reinterpret_cast<Detail::State*>(::GetWindowLongPtrW(hExisting, GWLP_USERDATA)))
            {
                if (!stCur->busy)
                {
                    stCur->info = info;
                    std::wstring notes = Detail::ExtractEnglishNotes(Detail::NormalizeNewlines(info.notes));
                    if (notes.empty())
                        notes = info.is_update_available ? stCur->tx.status_available : stCur->tx.status_uptodate;
                    if (stCur->hNotes && ::IsWindow(stCur->hNotes))
                    {
                        ::SendMessageW(stCur->hNotes, EM_LIMITTEXT, 0, 0);
                        ::SendMessageW(stCur->hNotes, WM_SETTEXT, 0, reinterpret_cast<LPARAM>(notes.c_str()));
                        ::SendMessageW(stCur->hNotes, EM_SETSEL, 0, 0);
                        ::SendMessageW(stCur->hNotes, EM_SCROLLCARET, 0, 0);
                        Detail::SyncNotesScroll(hExisting, stCur);
                    }
                    Detail::Layout(hExisting, stCur);
                    Detail::SyncButtons(hExisting, stCur);
                    Detail::SyncNotesScroll(hExisting, stCur);
                    ::InvalidateRect(hExisting, nullptr, TRUE);
                }
            }
            ::ShowWindow(hExisting, SW_RESTORE);
            ::SetForegroundWindow(hExisting);
            return;
        }

        static const wchar_t* kCls = L"MetricsMonitorDarkUpdateWnd";
        static const wchar_t* kProgCls = L"MetricsMonitorBlueProgressBar";
        static bool s_reg = false;
        if (!s_reg)
        {
            WNDCLASSEXW wc{};
            wc.cbSize = sizeof(wc);
            wc.style = CS_HREDRAW | CS_VREDRAW;
            wc.lpfnWndProc = Detail::WndProc;
            wc.hInstance = ::GetModuleHandleW(nullptr);
            wc.hCursor = ::LoadCursorW(nullptr, IDC_ARROW);
            wc.lpszClassName = kCls;
            ::RegisterClassExW(&wc);

            WNDCLASSEXW pc{};
            pc.cbSize = sizeof(pc);
            pc.lpfnWndProc = Detail::ProgBarProc;
            pc.hInstance = ::GetModuleHandleW(nullptr);
            pc.hCursor = ::LoadCursorW(nullptr, IDC_ARROW);
            pc.lpszClassName = kProgCls;
            ::RegisterClassExW(&pc);
            s_reg = true;
        }

        UINT dpi = 96;
        if (HWND hRef = theApp.m_pMainWnd ? theApp.m_pMainWnd->GetSafeHwnd() : ::GetActiveWindow())
        {
            UINT d = ::GetDpiForWindow(hRef);
            if (d >= 96) dpi = d;
        }
        auto S = [dpi](int px) { return ::MulDiv(px, static_cast<int>(dpi), 96); };

        auto* st = new Detail::State();
        st->info = info;
        st->target_dir = Detail::TrimTrailingSlash(theApp.m_module_dir);
        st->tx = LocalizedExtras::GetUpdateDlgTexts();
        st->worker = std::make_shared<Detail::WorkerState>();
        st->bgBrush = DarkMode::GetBgBrush();
        st->cardBrush = DarkMode::GetHeaderBrush();
        st->editBrush = ::CreateSolidBrush(RGB(24, 24, 24));
        st->hIcon = DarkMode::CreateMonochromeMenuIcon(3, S(32));

        st->hFont = ::CreateFontW(-S(12), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
            OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");
        st->hBoldFont = ::CreateFontW(-S(12), 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
            OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");
        st->hTitleFont = ::CreateFontW(-S(16), 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
            OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");
        st->hSmallFont = ::CreateFontW(-S(11), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
            OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");

        int winW = S(640);
        int winH = S(524);
        HMONITOR hMon = ::MonitorFromWindow(theApp.m_pMainWnd ? theApp.m_pMainWnd->GetSafeHwnd() : ::GetActiveWindow(), MONITOR_DEFAULTTONEAREST);
        MONITORINFO mi{ sizeof(mi) };
        ::GetMonitorInfoW(hMon, &mi);
        int x = mi.rcWork.left + ((mi.rcWork.right - mi.rcWork.left) - winW) / 2;
        int y = mi.rcWork.top + ((mi.rcWork.bottom - mi.rcWork.top) - winH) / 2;

        HWND hWnd = ::CreateWindowExW(WS_EX_APPWINDOW, kCls, st->tx.dlg_title,
            (WS_OVERLAPPEDWINDOW & ~WS_MAXIMIZEBOX) | WS_CLIPCHILDREN,
            x, y, winW, winH, nullptr, nullptr, ::GetModuleHandleW(nullptr), st);
        if (!hWnd)
        {
            delete st;
            return;
        }
        Detail::ActiveHwnd() = hWnd;
        st->hIconSmall = DarkMode::CreateMonochromeMenuIcon(3, S(16));
        ::SendMessageW(hWnd, WM_SETICON, ICON_SMALL, reinterpret_cast<LPARAM>(st->hIconSmall));

        // Release notes (multiline read-only dark edit; pass empty text to CreateWindowExW + EM_LIMITTEXT(0)
        // because lpWindowName truncates/empties strings > 32,767 UTF-16 chars via UNICODE_STRING!)
        std::wstring notes = Detail::ExtractEnglishNotes(Detail::NormalizeNewlines(info.notes));
        if (notes.empty())
            notes = info.is_update_available ? st->tx.status_available : st->tx.status_uptodate;
        st->hNotes = ::CreateWindowExW(0, L"EDIT", L"",
            WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | WS_VSCROLL | ES_MULTILINE | ES_READONLY | ES_AUTOVSCROLL,
            0, 0, 100, 100, hWnd, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(Detail::IDC_UPD_NOTES)), ::GetModuleHandleW(nullptr), nullptr);
        ::SendMessageW(st->hNotes, WM_SETFONT, reinterpret_cast<WPARAM>(st->hFont), TRUE);
        ::SendMessageW(st->hNotes, EM_LIMITTEXT, 0, 0);
        ::SendMessageW(st->hNotes, WM_SETTEXT, 0, reinterpret_cast<LPARAM>(notes.c_str()));
        ::SendMessageW(st->hNotes, EM_SETSEL, 0, 0);
        ::SendMessageW(st->hNotes, EM_SCROLLCARET, 0, 0);
        ::SetWindowTheme(st->hNotes, L"DarkMode_Explorer", nullptr);
        st->hNotesVScroll = DarkMode::ThinScroll::CreateOverlay(hWnd, false, [hNotes = st->hNotes](int newPos) {
            if (!hNotes || !::IsWindow(hNotes)) return;
            SCROLLINFO si{ sizeof(si), SIF_ALL };
            if (!::GetScrollInfo(hNotes, SB_VERT, &si)) return;
            int maxPos = (std::max)(si.nMin, si.nMax - static_cast<int>(si.nPage) + 1);
            if (newPos <= si.nMin)
                ::SendMessageW(hNotes, WM_VSCROLL, SB_TOP, 0);
            else if (newPos >= maxPos)
                ::SendMessageW(hNotes, WM_VSCROLL, SB_BOTTOM, 0);
            else
            {
                int firstVis = static_cast<int>(::SendMessageW(hNotes, EM_GETFIRSTVISIBLELINE, 0, 0));
                int delta = newPos - firstVis;
                if (delta != 0)
                    ::SendMessageW(hNotes, EM_LINESCROLL, 0, static_cast<LPARAM>(delta));
            }
        });
        DarkMode::ThinScroll::SetCustomBgColor(st->hNotesVScroll, RGB(24, 24, 24));
        ::SetWindowSubclass(st->hNotes, Detail::NotesEditSubclassProc, 0x7A21, reinterpret_cast<DWORD_PTR>(st));
        if (st->hNotesVScroll)
            ::SetWindowSubclass(st->hNotesVScroll, Detail::NotesScrollWheelProc, 0x7A22, reinterpret_cast<DWORD_PTR>(st));

        st->hChkForce = ::CreateWindowExW(0, L"BUTTON", st->tx.chk_force_reinstall,
            WS_CHILD | WS_TABSTOP | BS_AUTOCHECKBOX,
            0, 0, 100, 20, hWnd, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(Detail::IDC_UPD_CHK_FORCE)), ::GetModuleHandleW(nullptr), nullptr);
        ::SendMessageW(st->hChkForce, WM_SETFONT, reinterpret_cast<WPARAM>(st->hFont), TRUE);
        DarkMode::ApplyToControl(st->hChkForce);

        st->hChkClose = ::CreateWindowExW(0, L"BUTTON", st->tx.chk_auto_close,
            WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_AUTOCHECKBOX,
            0, 0, 100, 20, hWnd, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(Detail::IDC_UPD_CHK_CLOSE)), ::GetModuleHandleW(nullptr), nullptr);
        ::SendMessageW(st->hChkClose, WM_SETFONT, reinterpret_cast<WPARAM>(st->hFont), TRUE);
        ::SendMessageW(st->hChkClose, BM_SETCHECK, BST_CHECKED, 0);
        DarkMode::ApplyToControl(st->hChkClose);

        st->hChkRelaunch = ::CreateWindowExW(0, L"BUTTON", Detail::GetRelaunchCheckboxLabel(),
            WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_AUTOCHECKBOX,
            0, 0, 100, 20, hWnd, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(Detail::IDC_UPD_CHK_RELAUNCH)), ::GetModuleHandleW(nullptr), nullptr);
        ::SendMessageW(st->hChkRelaunch, WM_SETFONT, reinterpret_cast<WPARAM>(st->hFont), TRUE);
        ::SendMessageW(st->hChkRelaunch, BM_SETCHECK, BST_CHECKED, 0);
        DarkMode::ApplyToControl(st->hChkRelaunch);

        st->hProgBar = ::CreateWindowExW(0, kProgCls, L"",
            WS_CHILD | WS_VISIBLE,
            0, 0, 100, 22, hWnd, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(Detail::IDC_UPD_PROG_BAR)), ::GetModuleHandleW(nullptr), nullptr);
        Detail::SetProgBarState(st->hProgBar, 0.0, false, false, false, st->hBoldFont);

        st->hBtnGitHub = ::CreateWindowExW(0, L"BUTTON", st->tx.btn_open_github,
            WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
            0, 0, 100, 28, hWnd, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(Detail::IDC_UPD_BTN_GITHUB)), ::GetModuleHandleW(nullptr), nullptr);
        ::SendMessageW(st->hBtnGitHub, WM_SETFONT, reinterpret_cast<WPARAM>(st->hFont), TRUE);
        DarkMode::ApplyToControl(st->hBtnGitHub);

        st->hBtnFolder = ::CreateWindowExW(0, L"BUTTON", st->tx.btn_open_extracted,
            WS_CHILD | WS_TABSTOP | BS_PUSHBUTTON,
            0, 0, 100, 28, hWnd, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(Detail::IDC_UPD_BTN_FOLDER)), ::GetModuleHandleW(nullptr), nullptr);
        ::SendMessageW(st->hBtnFolder, WM_SETFONT, reinterpret_cast<WPARAM>(st->hFont), TRUE);
        DarkMode::ApplyToControl(st->hBtnFolder);

        st->hBtnPrimary = ::CreateWindowExW(0, L"BUTTON", st->tx.btn_download_update,
            WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW,
            0, 0, 140, 28, hWnd, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(Detail::IDC_UPD_BTN_PRIMARY)), ::GetModuleHandleW(nullptr), nullptr);
        ::SendMessageW(st->hBtnPrimary, WM_SETFONT, reinterpret_cast<WPARAM>(st->hBoldFont), TRUE);
        ::SetWindowSubclass(st->hBtnPrimary, Detail::PrimaryHoverProc, 1, reinterpret_cast<DWORD_PTR>(st));

        st->hBtnCancel = ::CreateWindowExW(0, L"BUTTON", st->tx.btn_close,
            WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
            0, 0, 88, 28, hWnd, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(Detail::IDC_UPD_BTN_CANCEL)), ::GetModuleHandleW(nullptr), nullptr);
        ::SendMessageW(st->hBtnCancel, WM_SETFONT, reinterpret_cast<WPARAM>(st->hFont), TRUE);
        DarkMode::ApplyToControl(st->hBtnCancel);

        Detail::SyncButtons(hWnd, st);
        Detail::SyncNotesScroll(hWnd, st);
        ::ShowWindow(hWnd, SW_SHOW);
        ::SetForegroundWindow(hWnd);
    }
}
