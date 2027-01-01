#include "stdafx.h"
#include "Common.h"
#include "DarkModeHelper.h"
#include "LocalizedExtras.h"
#include "MetricsMonitor.h"
#include <mutex>


CCommon::CCommon()
{
}


CCommon::~CCommon()
{
}

wstring CCommon::StrToUnicode(const char* str, bool utf8)
{
    wstring result;
    int size;
    size = MultiByteToWideChar((utf8 ? CP_UTF8 : CP_ACP), 0, str, -1, NULL, 0);
    if (size <= 0) return wstring();
    wchar_t* str_unicode = new wchar_t[size + 1];
    MultiByteToWideChar((utf8 ? CP_UTF8 : CP_ACP), 0, str, -1, str_unicode, size);
    result.assign(str_unicode);
    delete[] str_unicode;
    return result;
}

string CCommon::UnicodeToStr(const wchar_t* wstr, bool utf8)
{
    string result;
    int size{ 0 };
    size = WideCharToMultiByte((utf8 ? CP_UTF8 : CP_ACP), 0, wstr, -1, NULL, 0, NULL, NULL);
    if (size <= 0) return string();
    char* str = new char[size + 1];
    WideCharToMultiByte((utf8 ? CP_UTF8 : CP_ACP), 0, wstr, -1, str, size, NULL, NULL);
    result.assign(str);
    delete[] str;
    return result;
}

wstring CCommon::AsciiToUnicode(const string& str)
{
    std::wstring result;
    result.resize(str.size());
    for (size_t i{}; i < str.size(); i++)
        result[i] = str[i];
    return result;
}

string CCommon::AsciiToStr(const std::wstring& wstr)
{
    std::string result;
    result.resize(wstr.size());
    for (size_t i{}; i < wstr.size(); i++)
        result[i] = static_cast<char>(wstr[i]);
    return result;
}

template<class T>
static void _StringNormalize(T& str)
{
    if (str.empty()) return;

    int size = static_cast<int>(str.size());  //Length of the string
    if (size < 0) return;
    int index1 = 0;     //Position of the first character in the string that is neither a space nor a control character
    int index2 = size - 1;  //Position of the last character in the string that is neither a space nor a control character
    while (index1 < size && str[index1] >= 0 && str[index1] <= 32)
        index1++;
    while (index2 >= 0 && str[index2] >= 0 && str[index2] <= 32)
        index2--;
    if (index1 > index2)    //If index1 > index2, the string consists entirely of spaces or control characters
        str.clear();
    else if (index1 == 0 && index2 == size - 1) //If index1 and index2 are 0 and size - 1 respectively, there are no leading or trailing spaces or control characters; return directly
        return;
    else
        str = str.substr(index1, index2 - index1 + 1);
}

void CCommon::StringNormalize(std::string& str)
{
    _StringNormalize(str);
}

void CCommon::StringNormalize(std::wstring& str)
{
    _StringNormalize(str);
}

template<class T>
static void _StringSplit(const T& str, wchar_t div_ch, vector<T>& results, bool skip_empty = true, bool trim = true)
{
    results.clear();
    size_t split_index = -1;
    size_t last_split_index = -1;
    while (true)
    {
        split_index = str.find(div_ch, split_index + 1);
        T split_str = str.substr(last_split_index + 1, split_index - last_split_index - 1);
        if (trim)
            _StringNormalize(split_str);
        if (!split_str.empty() || !skip_empty)
            results.push_back(split_str);
        if (split_index == wstring::npos)
            break;
        last_split_index = split_index;
    }
}

void CCommon::StringSplit(const std::string& str, char div_ch, vector<std::string>& results, bool skip_empty, bool trim)
{
    _StringSplit(str, div_ch, results, skip_empty, trim);
}

void CCommon::StringSplit(const std::wstring& str, wchar_t div_ch, vector<std::wstring>& results, bool skip_empty, bool trim)
{
    _StringSplit(str, div_ch, results, skip_empty, trim);
}

template<class T>
static void _StringSplit(const T& str, const T& div_str, vector<T>& results, bool skip_empty = true, bool trim = true)
{
    results.clear();
    size_t split_index = 0 - div_str.size();
    size_t last_split_index = 0 - div_str.size();
    while (true)
    {
        split_index = str.find(div_str, split_index + div_str.size());
        T split_str = str.substr(last_split_index + div_str.size(), split_index - last_split_index - div_str.size());
        if (trim)
            _StringNormalize(split_str);
        if (!split_str.empty() || !skip_empty)
            results.push_back(split_str);
        if (split_index == wstring::npos)
            break;
        last_split_index = split_index;
    }
}

void CCommon::StringSplit(const std::string& str, const std::string& div_str, vector<std::string>& results, bool skip_empty, bool trim)
{
    _StringSplit(str, div_str, results, skip_empty, trim);
}

void CCommon::StringSplit(const std::wstring& str, const std::wstring& div_str, vector<std::wstring>& results, bool skip_empty, bool trim)
{
    _StringSplit(str, div_str, results, skip_empty, trim);
}

template<class T>
static bool _StringTransform(T& str, bool upper)
{
    if (str.empty()) return false;
    if (upper)
    {
        for (auto& ch : str)
        {
            {
                if (ch >= 'a' && ch <= 'z')
                    ch -= 32;
            }
        }
    }
    else
    {
        for (auto& ch : str)
        {
            if (ch >= 'A' && ch <= 'Z')
                ch += 32;
        }
    }
    return true;
}

bool CCommon::StringTransform(std::string& str, bool upper)
{
    return _StringTransform(str, upper);
}

bool CCommon::StringTransform(std::wstring& str, bool upper)
{
    return _StringTransform(str, upper);
}

bool CCommon::GetFileContent(const wchar_t* file_path, string& contents_buff, bool binary /*= true*/)
{
    std::ifstream file{ file_path, (binary ? std::ios::binary : std::ios::in) };
    if (file.fail())
        return false;
    //Get file length
    file.seekg(0, file.end);
    size_t length = file.tellg();
    file.seekg(0, file.beg);

    char* buff = new char[length];
    file.read(buff, length);
    file.close();

    contents_buff.assign(buff, length);
    delete[] buff;

    return true;
}

const char* CCommon::GetFileContent(const wchar_t* file_path, size_t& length, bool binary /*= true*/)
{
    std::ifstream file{ file_path, (binary ? std::ios::binary : std::ios::in) };
    length = 0;
    if (file.fail())
        return nullptr;
    //Get file length
    file.seekg(0, file.end);
    length = file.tellg();
    file.seekg(0, file.beg);

    char* buff = new char[length];
    file.read(buff, length);
    file.close();

    return buff;
}

CString CCommon::DataSizeToString(unsigned long long size, const PublicSettingData& cfg)
{
    //CString str;
    CString value_str, unit_str;
    if (!cfg.unit_byte)     //If using bits (bit) as the unit, multiply the value by 8
    {
        size *= 8;
    }
    switch (cfg.speed_unit)
    {
    case SpeedUnit::AUTO:
        if (cfg.speed_short_mode)
        {
            if (size < 1024 * 10)                   //Under 10 KB, display in KB with 1 decimal place
            {
                value_str.Format(_T("%.1f"), size / 1024.0f);
                unit_str = _T("K");
            }
            else if (size < 1024 * 1000)            //Under 1000 KB, display in KB as an integer
            {
                value_str.Format(_T("%.0f"), size / 1024.0f);
                unit_str = _T("K");
            }
            else if (size < 1024 * 1024 * 1000)     //Under 1000 MB, display in MB with 1 decimal place
            {
                value_str.Format(_T("%.1f"), size / 1024.0f / 1024.0f);
                unit_str = _T("M");
            }
            else
            {
                value_str.Format(_T("%.2f"), size / 1024.0f / 1024.0f / 1024.0f);
                unit_str = _T("G");
            }
        }
        else
        {
            if (size < 1024 * 10)                   //Under 10 KB, display in KB with 2 decimal places
            {
                value_str.Format(_T("%.2f"), size / 1024.0f);
                unit_str = _T("KB");
            }
            else if (size < 1024 * 1000)            //Under 1000 KB, display in KB with 1 decimal place
            {
                value_str.Format(_T("%.1f"), size / 1024.0f);
                unit_str = _T("KB");
            }
            else if (size < 1024 * 1024 * 1000)     //Under 1000 MB, display in MB with 2 decimal places
            {
                value_str.Format(_T("%.2f"), size / 1024.0f / 1024.0f);
                unit_str = _T("MB");
            }
            else
            {
                value_str.Format(_T("%.2f"), size / 1024.0f / 1024.0f / 1024.0f);
                unit_str = _T("GB");
            }
        }
        break;
    case SpeedUnit::KBPS:
        if (cfg.speed_short_mode)
        {
            if (size < 1024 * 10)                   //Under 10 KB, keep 1 decimal place
                value_str.Format(_T("%.1f"), size / 1024.0f);
            else                    //Above 10 KB, keep as integer
                value_str.Format(_T("%.0f"), size / 1024.0f);
            if (!cfg.hide_unit)
                unit_str = _T("K");
        }
        else
        {
            if (size < 1024 * 10)                   //Under 10 KB, keep 2 decimal places
                value_str.Format(_T("%.2f"), size / 1024.0f);
            else            //Above 10 KB, keep 1 decimal place
                value_str.Format(_T("%.1f"), size / 1024.0f);
            if (!cfg.hide_unit)
                unit_str = _T("KB");
        }
        break;
    case SpeedUnit::MBPS:
        if (cfg.speed_short_mode)
        {
            value_str.Format(_T("%.1f"), size / 1024.0f / 1024.0f);
            if (!cfg.hide_unit)
                unit_str = _T("M");
        }
        else
        {
            value_str.Format(_T("%.2f"), size / 1024.0f / 1024.0f);
            if (!cfg.hide_unit)
                unit_str = _T("MB");
        }
        break;
    }
    CString str;
    if (cfg.separate_value_unit_with_space && !cfg.hide_unit)
        str = value_str + _T(' ') + unit_str;
    else
        str = value_str + unit_str;
    if (!cfg.unit_byte)
    {
        if (cfg.speed_short_mode && !cfg.hide_unit)
            str += _T('b');     //If using bits (bit) as the unit, show "b" even when compact speed mode is enabled
        else
            str.Replace(_T('B'), _T('b'));  //If using bits (bit) as the unit, replace B with b
    }
    return str;
}

CString CCommon::DataSizeToString(unsigned long long size, bool with_space)
{
    CString str;
    if (size < 1024 * 10)                   //Under 10 KB, display in KB with 2 decimal places
        str.Format(_T("%.2f KB"), size / 1024.0);
    else if (size < 1024 * 1024)            //Under 1 MB, display in KB with 1 decimal place
        str.Format(_T("%.1f KB"), size / 1024.0);
    else if (size < 1024 * 1024 * 1024)     //Under 1 GB, display in MB with 2 decimal places
        str.Format(_T("%.2f MB"), size / 1024.0 / 1024.0);
    else if (size < 1024ll * 1024 * 1024 * 1024)
        str.Format(_T("%.2f GB"), size / 1024.0 / 1024.0 / 1024.0);
    else
        str.Format(_T("%.2f TB"), size / 1024.0 / 1024.0 / 1024.0 / 1024.0);
    if (!with_space)
        str.Remove(_T(' '));
    return str;
}

CString CCommon::TemperatureToString(float temperature, const PublicSettingData& cfg)
{
    CString str_val;
    if (temperature <= 0)
        str_val = _T("--");
    else
        str_val.Format(_T("%d"), static_cast<int>(temperature));
    if (cfg.separate_value_unit_with_space)
        str_val += _T(' ');
    str_val += _T("°C");
    return str_val;
}

CString CCommon::UsageToString(int usage, const PublicSettingData& cfg)
{
    CString str_val;
    if (usage < 0)
        str_val = _T("--");
    else
        str_val.Format(_T("%d"), usage);
    if (!cfg.hide_percent)
    {
        if (cfg.separate_value_unit_with_space)
            str_val += _T(' ');
        str_val += _T('%');
    }
    return str_val;
}

CString CCommon::FreqToString(float freq, const PublicSettingData& cfg)
{
    CString str_val;
    if (freq < 0)
        str_val = _T("--");
    else
        str_val.Format(_T("%.2f"), freq);
    if (cfg.separate_value_unit_with_space)
        str_val += _T(' ');
    str_val += _T("GHz");
    return str_val;
}
//CString CCommon::KBytesToString(unsigned int kb_size)
//{
//  CString k_bytes_str;
//  if (kb_size < 1024)
//      k_bytes_str.Format(_T("%d KB"), kb_size);
//  else if (kb_size < 1024 * 1024)
//      k_bytes_str.Format(_T("%.2f MB"), kb_size / 1024.0);
//  else if (kb_size < 1024 * 1024 * 1024)
//      k_bytes_str.Format(_T("%.2f GB"), kb_size / 1024.0 / 1024.0);
//  else
//      k_bytes_str.Format(_T("%.2f TB"), kb_size / 1024.0 / 1024.0 / 1024.0);
//  return k_bytes_str;
//}

CString CCommon::KBytesToString(unsigned __int64 kb_size)
{
    CString k_bytes_str;
    if (kb_size < 1024)
        k_bytes_str.Format(_T("%d KB"), kb_size);
    else if (kb_size < 1024 * 1024)
        k_bytes_str.Format(_T("%.2f MB"), kb_size / 1024.0);
    else if (kb_size < 1024 * 1024 * 1024)
        k_bytes_str.Format(_T("%.2f GB"), kb_size / 1024.0 / 1024.0);
    else
        k_bytes_str.Format(_T("%.2f TB"), kb_size / 1024.0 / 1024.0 / 1024.0);
    return k_bytes_str;
}

__int64 CCommon::CompareFileTime2(FILETIME time1, FILETIME time2)
{
    __int64 a = static_cast<__int64>(time1.dwHighDateTime) << 32 | time1.dwLowDateTime;
    __int64 b = static_cast<__int64>(time2.dwHighDateTime) << 32 | time2.dwLowDateTime;
    return b - a;
}

namespace
{
    void WriteLogLineInternal(const std::string& utf8_text, LPCTSTR file_path)
    {
        if (file_path == nullptr || file_path[0] == _T('\0'))
            return;
        static std::mutex s_log_mtx;
        std::lock_guard<std::mutex> lock(s_log_mtx);

        std::wstring path(file_path);
        size_t slash = path.find_last_of(L"\\/");
        if (slash != std::wstring::npos && slash > 0)
        {
            std::wstring dir = path.substr(0, slash);
            ::SHCreateDirectoryExW(nullptr, dir.c_str(), nullptr);
        }

        WIN32_FILE_ATTRIBUTE_DATA fad{};
        bool need_bom = !::GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &fad)
            || (fad.nFileSizeHigh == 0 && fad.nFileSizeLow == 0);

        SYSTEMTIME cur_time{};
        ::GetLocalTime(&cur_time);
        char buff[32]{};
        sprintf_s(buff, "%d/%.2d/%.2d %.2d:%.2d:%.2d.%.3d: ", cur_time.wYear, cur_time.wMonth, cur_time.wDay,
            cur_time.wHour, cur_time.wMinute, cur_time.wSecond, cur_time.wMilliseconds);

        std::ofstream file{ file_path, std::ios::app | std::ios::binary };  // real-time UTF-8 append
        if (!file.is_open())
            return;
        if (need_bom)
        {
            static constexpr unsigned char kUtf8Bom[3] = { 0xEF, 0xBB, 0xBF };
            file.write(reinterpret_cast<const char*>(kUtf8Bom), 3);
        }
        file << buff << utf8_text << "\r\n";
        file.flush();
    }
}

void CCommon::WriteLog(const char* str_text, LPCTSTR file_path)
{
    std::string utf8 = (str_text != nullptr) ? str_text : "";
    if (!utf8.empty() && ::MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, utf8.c_str(), -1, nullptr, 0) == 0)
        utf8 = UnicodeToStr(StrToUnicode(utf8.c_str(), false).c_str(), true);
    WriteLogLineInternal(utf8, file_path);
}

void CCommon::WriteLog(const wchar_t* str_text, LPCTSTR file_path)
{
    std::string utf8 = (str_text != nullptr) ? UnicodeToStr(str_text, true) : "";
    WriteLogLineInternal(utf8, file_path);
}

BOOL CCommon::CreateFileShortcut(LPCTSTR lpszLnkFileDir, LPCTSTR lpszFileName, LPCTSTR lpszLnkFileName, LPCTSTR lpszWorkDir, WORD wHotkey, LPCTSTR lpszDescription, int iShowCmd)
{
    if (lpszLnkFileDir == NULL)
        return FALSE;

    HRESULT hr;
    IShellLink* pLink;  //IShellLink object pointer
    IPersistFile* ppf; //IPersisFil object pointer

                         //Create IShellLink object
    hr = CoCreateInstance(CLSID_ShellLink, NULL, CLSCTX_INPROC_SERVER, IID_IShellLink, (void**)&pLink);
    if (FAILED(hr))
        return FALSE;

    //Obtain the IPersistFile interface from the IShellLink object
    hr = pLink->QueryInterface(IID_IPersistFile, (void**)&ppf);
    if (FAILED(hr))
    {
        pLink->Release();
        return FALSE;
    }

    TCHAR file_path[MAX_PATH];
    GetModuleFileName(NULL, file_path, MAX_PATH);

    //Target
    if (lpszFileName == NULL)
        pLink->SetPath(file_path);
    else
        pLink->SetPath(lpszFileName);

    //Working directory
    if (lpszWorkDir != NULL)
    {
        pLink->SetWorkingDirectory(lpszWorkDir);
    }
    else
    {
        //Set working directory to the shortcut target location
        TCHAR workDirBuf[MAX_PATH]{};
        if (lpszFileName == NULL)
            //wcscpy_s(workDirBuf, file_path);
            WStringCopy(workDirBuf, 260, file_path, 260);
        else
            //wcscpy_s(workDirBuf, lpszFileName);
            WStringCopy(workDirBuf, 260, lpszFileName);
        LPTSTR pstr = wcsrchr(workDirBuf, _T('\\'));
        *pstr = _T('\0');
        pLink->SetWorkingDirectory(workDirBuf);
    }

    //Hotkey
    if (wHotkey != 0)
        pLink->SetHotkey(wHotkey);

    //Notes
    if (lpszDescription != NULL)
        pLink->SetDescription(lpszDescription);

    //Display mode
    pLink->SetShowCmd(iShowCmd);


    //Shortcut path + name
    wchar_t szBuffer[MAX_PATH];
    if (lpszLnkFileName != NULL) //Shortcut name is specified
        swprintf_s(szBuffer, L"%s\\%s", lpszLnkFileDir, lpszLnkFileName);
    else
    {
        //If no name is specified, use the target file's name as the shortcut name.
        const wchar_t* pstr;
        if (lpszFileName != NULL)
            pstr = wcsrchr(lpszFileName, L'\\');
        else
            pstr = wcsrchr(file_path, L'\\');

        if (pstr == NULL)
        {
            ppf->Release();
            pLink->Release();
            return FALSE;
        }
        //Note: Change file extension from .exe to .lnk
        swprintf_s(szBuffer, L"%s\\%s", lpszLnkFileDir, pstr);
        int nLen = wcslen(szBuffer);
        szBuffer[nLen - 3] = L'l';
        szBuffer[nLen - 2] = L'n';
        szBuffer[nLen - 1] = L'k';
    }
    //Save shortcut to the specified directory
    //WCHAR  wsz[MAX_PATH];  //Define Unicode string
    //MultiByteToWideChar(CP_ACP, 0, szBuffer, -1, wsz, MAX_PATH);

    hr = ppf->Save(szBuffer, TRUE);

    ppf->Release();
    pLink->Release();
    return SUCCEEDED(hr);
}

wstring CCommon::GetStartUpPath()
{
    LPITEMIDLIST ppidl;
    TCHAR pszStartUpPath[MAX_PATH]{};
    if (SHGetSpecialFolderLocation(NULL, CSIDL_STARTUP, &ppidl) == S_OK)
    {
        SHGetPathFromIDList(ppidl, pszStartUpPath);
        CoTaskMemFree(ppidl);
    }
    return wstring(pszStartUpPath);
}

void CCommon::GetFiles(const wchar_t* path, vector<wstring>& files)
{
    //File handle
    intptr_t hFile = 0;
    //File info (uses _wfinddata_t for Unicode, _finddata_t for multi-byte character set)
    _wfinddata_t fileinfo;
    wstring file_name;
    if ((hFile = _wfindfirst(path, &fileinfo)) != -1)
    {
        do
        {
            file_name.assign(fileinfo.name);
            if (file_name != L"." && file_name != L"..")
                //files.push_back(wstring(path) + L"\\" + file_name);  //Save filename (ignoring "." and "..")
                files.push_back(L"\\" + file_name);  //Save file names (ignoring "." and "..")
        } while (_wfindnext(hFile, &fileinfo) == 0);
    }
    _findclose(hFile);
}

void CCommon::GetFiles(const wchar_t* path, std::function<void(const wstring&)> func)
{
    //File handle
    intptr_t hFile = 0;
    _wfinddata_t fileinfo;
    wstring file_name;
    if ((hFile = _wfindfirst(path, &fileinfo)) != -1)
    {
        do
        {
            file_name.assign(fileinfo.name);
            if (file_name != L"." && file_name != L"..")
                func(file_name);
        } while (_wfindnext(hFile, &fileinfo) == 0);
    }
    _findclose(hFile);
}

bool CCommon::FileExist(LPCTSTR file_name)
{
    return (PathFileExists(file_name) != 0);
}

bool CCommon::IsFolder(const wstring& path)
{
    DWORD dwAttrib = GetFileAttributes(path.c_str());
    return (dwAttrib & FILE_ATTRIBUTE_DIRECTORY) != 0;
}

bool CCommon::MoveAFile(LPCTSTR exist_file, LPCTSTR new_file)
{
    if (!FileExist(exist_file))
        return false;
    //if (FileExist(new_file))      //If destination file already exists, delete it first
    //  DeleteFile(new_file);
    return (MoveFile(exist_file, new_file) != 0);
}

SYSTEMTIME CCommon::CompareSystemTime(SYSTEMTIME a, SYSTEMTIME b)
{
    SYSTEMTIME result{};
    short hour = a.wHour - b.wHour;
    short minute = a.wMinute - b.wMinute;
    short second = a.wSecond - b.wSecond;

    if (second < 0)
    {
        second += 60;
        minute--;
    }

    if (minute < 0)
    {
        minute += 60;
        hour--;
    }

    if (hour < 0)
    {
        hour += 24;
    }
    result.wHour = hour;
    result.wMinute = minute;
    result.wSecond = second;
    return result;
}

ULONGLONG CCommon::GetCurrentTimeSinceEpochMilliseconds()
{
    FILETIME fileTime;
    GetSystemTimeAsFileTime(&fileTime);  // Get current system time

    // Convert FILETIME to ULARGE_INTEGER for arithmetic
    ULARGE_INTEGER uli;
    uli.LowPart = fileTime.dwLowDateTime;
    uli.HighPart = fileTime.dwHighDateTime;

    // Number of 100-nanosecond intervals from January 1, 1601 to January 1, 1970
    const ULONGLONG EPOCH_OFFSET = 116444736000000000ULL;

    // Convert to milliseconds since January 1, 1970
    ULONGLONG millisecondsSince1970 = (uli.QuadPart - EPOCH_OFFSET) / 10000;
    return millisecondsSince1970;
}

wstring CCommon::GetModuleDir()
{
    wchar_t path[MAX_PATH];
    GetModuleFileNameW(NULL, path, MAX_PATH);
    size_t index;
    wstring current_path{ path };
    index = current_path.find_last_of(L'\\');
    current_path = current_path.substr(0, index + 1);
    return current_path;
}

wstring CCommon::GetSystemDir()
{
    wchar_t buff[MAX_PATH];
    GetSystemDirectory(buff, MAX_PATH);
    return wstring(buff);
}

wstring CCommon::GetTemplateDir()
{
    wstring result;
    wchar_t buff[MAX_PATH];
    GetTempPath(MAX_PATH, buff);        //Get temp folder path
    result = buff;
    if (result.back() != L'\\' && result.back() != L'/')        //Ensure path ends with a slash
        result.push_back(L'\\');
    return result;
}

wstring CCommon::GetAppDataConfigDir()
{
    LPITEMIDLIST ppidl;
    TCHAR pszAppDataPath[MAX_PATH];
    if (SHGetSpecialFolderLocation(NULL, CSIDL_APPDATA, &ppidl) == S_OK)
    {
        SHGetPathFromIDList(ppidl, pszAppDataPath);
        CoTaskMemFree(ppidl);
    }
    wstring app_data_path{ pszAppDataPath };        //Get the C:/User/<username>/AppData/Roaming path
    CreateDirectory(app_data_path.c_str(), NULL);       //Create Roaming if it does not exist
    app_data_path += L"\\MetricsMonitor\\";
    CreateDirectory(app_data_path.c_str(), NULL);       //Create C:/User/<username>/AppData/Roaming/MetricsMonitor if it does not exist

    return app_data_path;
}

void CCommon::DrawWindowText(CDC* pDC, CRect rect, LPCTSTR lpszString, COLORREF color, COLORREF back_color)
{
    pDC->SetTextColor(color);
    //m_pDC->SetBkMode(TRANSPARENT);
    //Fill rectangular region with background color
    pDC->FillSolidRect(rect, back_color);
    pDC->DrawText(lpszString, rect, DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

}

//void CCommon::SetDrawArea(CDC * pDC, CRect rect)
//{
//  CRgn rgn;
//  rgn.CreateRectRgnIndirect(rect);
//  pDC->SelectClipRgn(&rgn);
//}


bool CCommon::IsForegroundFullscreen(HMONITOR hMonitor)
{
    if (hMonitor == NULL)
        hMonitor = MonitorFromWindow(NULL, MONITOR_DEFAULTTOPRIMARY);
    bool bFullscreen{ false };      //Indicates whether the foreground window is fullscreen
    HWND hWnd{};
    RECT rcApp{};

    // Get monitor info
    MONITORINFOEX monitorInfo{};
    monitorInfo.cbSize = sizeof(monitorInfo);
    GetMonitorInfo(hMonitor, &monitorInfo);
    RECT monitorRect = monitorInfo.rcMonitor;

    hWnd = GetForegroundWindow();   //Get handle to the foreground window currently interacting with the user
    TCHAR buff[256];
    GetClassName(hWnd, buff, 256);      //Get foreground window class name
    CString class_name{ buff };
    if (hWnd != GetDesktopWindow() && class_name != _T("WorkerW") && hWnd != GetShellWindow())//If the foreground window is neither the desktop window nor a console window
    {
        GetWindowRect(hWnd, &rcApp);    //Get foreground window coordinates
        if (rcApp.left <= monitorRect.left && //If the foreground window's coordinates completely cover the desktop window, it is fullscreen
            rcApp.top <= monitorRect.top &&
            rcApp.right >= monitorRect.right &&
            rcApp.bottom >= monitorRect.bottom)
        {
            bFullscreen = true;
        }
    }//If the foreground window is the desktop window or a console window, immediately return not fullscreen
    return bFullscreen;
}

bool CCommon::CopyStringToClipboard(const wstring& str)
{
    if (OpenClipboard(NULL))
    {
        HGLOBAL clipbuffer;
        EmptyClipboard();
        size_t size = (str.size() + 1) * 2;
        clipbuffer = GlobalAlloc(GMEM_DDESHARE, size);
        memcpy_s(GlobalLock(clipbuffer), size, str.c_str(), size);
        GlobalUnlock(clipbuffer);
        if (SetClipboardData(CF_UNICODETEXT, clipbuffer) == NULL)
            return false;
        CloseClipboard();
        return true;
    }
    else return false;
}


wstring CCommon::GetJsonValueSimple(const wstring& json_str, const wstring& name)
{
    wstring str_name{ L"\"" };
    str_name += name;
    str_name += L'\"';
    size_t index = json_str.find(str_name);
    if (index == wstring::npos)
        return wstring();
    index = json_str.find(L':', index + 1);
    if (index == wstring::npos)
        return wstring();
    index = json_str.find_first_not_of(L"\" ", index + 1);
    size_t index_end = json_str.find_first_of(L"\",]}\r\n", index);
    wstring result = json_str.substr(index, index_end - index);
    return result;
}

bool CCommon::GetURL(const wstring& url, std::string& result, const wstring& user_agent)
{
    bool succeed{ false };
    CInternetSession* pSession{};
    CHttpFile* pfile{};
    try
    {
        pSession = new CInternetSession(user_agent.c_str());
        pfile = (CHttpFile*)pSession->OpenURL(url.c_str());
        DWORD dwStatusCode;
        pfile->QueryInfoStatusCode(dwStatusCode);
        if (dwStatusCode == HTTP_STATUS_OK)
        {
            CString content;
            CString data;
            while (pfile->ReadString(data))
            {
                content += data;
            }
            result = std::string((const char*)content.GetString());
            succeed = true;
        }
        pfile->Close();
        delete pfile;
        pSession->Close();
    }
    catch (CInternetException* e)
    {
        //Write error log
        if (theApp.m_debug_log)
        {
            CString info;
            info.Format(_T("HTTP request failed for \"%s\". Error code: %lu."), url, static_cast<unsigned long>(e->m_dwError));
            CCommon::WriteLog(info, theApp.m_log_path.c_str());
        }
        if (pfile != nullptr)
        {
            pfile->Close();
            delete pfile;
        }
        if (pSession != nullptr)
            pSession->Close();
        succeed = false;
        e->Delete();        //Omitting this line causes a memory leak
        SAFE_DELETE(pSession);
    }
    SAFE_DELETE(pSession);
    return succeed;
}

bool CCommon::GetURL(const wstring& url, wstring& result, bool utf8, const wstring& user_agent)
{
    std::string str_result;
    bool succeed = GetURL(url, str_result, user_agent);
    if (succeed)
    {
        result = CCommon::StrToUnicode(str_result.c_str(), utf8);
    }
    return succeed;
}


void CCommon::GetInternetIp(wstring& ip_address, wstring& ip_location, bool /*global*/)
{
    // External third-party Chinese IP lookup removed
    ip_address.clear();
    ip_location.clear();
}

void CCommon::GetInternetIp2(wstring& ip_address, wstring& ip_location, bool /*ipv6*/)
{
    // External third-party Chinese IP lookup removed
    ip_address.clear();
    ip_location.clear();
}


void CCommon::SetRect(CRect& rect, int x, int y, int width, int height)
{
    rect.left = x;
    rect.top = y;
    rect.right = x + width;
    rect.bottom = y + height;
}

CString CCommon::LoadText(const wchar_t* id, LPCTSTR back_str)
{
    CString str = theApp.m_str_table.LoadText(id).c_str();
    if (back_str != nullptr)
        str += back_str;
    return str;
}

CString CCommon::LoadText(LPCTSTR front_str, const wchar_t* id, LPCTSTR back_str)
{
    CString str = theApp.m_str_table.LoadText(id).c_str();
    if (back_str != nullptr)
        str += back_str;
    if (front_str != nullptr)
        str = front_str + str;
    return str;
}

CString CCommon::StringFormat(LPCTSTR format_str, const std::initializer_list<CVariant>& paras)
{
    CString str_rtn = format_str;
    int index = 1;
    for (const auto& para : paras)
    {
        CString para_str = para.ToString();
        CString format_para;
        format_para.Format(_T("<%%%d%%>"), index);
        str_rtn.Replace(format_para, para_str);

        index++;
    }
    return str_rtn;
}

CString CCommon::LoadTextFormat(const wchar_t* id, const std::initializer_list<CVariant>& paras)
{
    CString str = theApp.m_str_table.LoadText(id).c_str();
    return StringFormat(str.GetString(), paras);
}

CString CCommon::IntToString(__int64 n, bool thousand_separation, bool is_unsigned)
{
    wstring str = std::to_wstring(is_unsigned ? static_cast<unsigned __int64>(n) : n);
    int count{};
    if (thousand_separation)
    {
        int length{ static_cast<int>(str.size()) };
        for (int i{ length - 1 }; i > 0; i--)
        {
            count++;
            if (count % 3 == 0)
                str.insert(i, L",");
        }
    }
    return str.c_str();
}

void CCommon::NormalizeFont(LOGFONT& font)
{
    wstring name;
    wstring style;
    name = font.lfFaceName;
    if (name.empty())
        return;
    if (name.back() == L' ')
        name.pop_back();
    size_t index = name.rfind(L' ');
    if (index == wstring::npos)
        return;
    style = name.substr(index + 1);
    bool style_acquired = false;
    if (style == L"Light")
    {
        font.lfWeight = FW_LIGHT;
        style_acquired = true;
    }
    else if (style == L"Semilight")
    {
        font.lfWeight = 350;
        style_acquired = true;
    }
    else if (style == L"Semibold")
    {
        font.lfWeight = FW_SEMIBOLD;
        style_acquired = true;
    }
    else if (style == L"Bold")
    {
        font.lfWeight = FW_BOLD;
        style_acquired = true;
    }
    else if (style == L"Black")
    {
        font.lfWeight = FW_BLACK;
        style_acquired = true;
    }

    if (style_acquired)
    {
        name = name.substr(0, index);
    }
    //wcsncpy_s(font.lfFaceName, name.c_str(), 32);
    WStringCopy(font.lfFaceName, 32, name.c_str(), name.size());
}

void CCommon::WStringCopy(wchar_t* str_dest, int dest_size, const wchar_t* str_source, int source_size)
{
    if (dest_size <= 0)
        return;
    if (source_size <= 0 || str_source == nullptr)
    {
        str_dest[0] = L'\0';
        return;
    }
    int i;
    for (i = 0; i < dest_size && i < source_size && str_source[i] != L'\0'; i++)
        str_dest[i] = str_source[i];
    //Ensure the target string ends with \0
    int copy_cnt = i;
    if (copy_cnt < dest_size)
        str_dest[copy_cnt] = L'\0';
    else
        str_dest[dest_size - 1] = L'\0';
}

bool CCommon::StringReplace(wstring& str, const wstring& str_old, const wstring& str_new)
{
    if (str.empty())
        return false;
    bool replaced{ false };
    size_t pos = 0;
    while ((pos = str.find(str_old, pos)) != std::wstring::npos)
    {
        str.replace(pos, str_old.length(), str_new);
        replaced = true;
        pos += str_new.length();    // Advance to the end of the replaced string
    }
    return replaced;
}

template<class T>
static double _StringSimilarDegree_LD(const T& srcString, const T& matchString)
{
    int n = static_cast<int>(srcString.size());
    int m = static_cast<int>(matchString.size());
    //int[, ] d = new int[n + 1, m + 1]; // matrix
    vector<vector<int>> d(n + 1, vector<int>(m + 1));
    int cost; // cost
    // Step 1 (if one of the strings has length 0, similarity is 1)?
    //if (n == 0) return (double)m / max(srcString.size(), matchString.size());
    //if (m == 0) return (double)n / max(srcString.size(), matchString.size());
    if (n == 0 || m == 0) return 0.0;   //If either string has length 0, similarity is 0
    // Step 2
    for (int i = 0; i <= n; i++)
    {
        d[i][0] = i;
    }
    for (int j = 0; j <= m; j++)
    {
        d[0][j] = j;
    }
    // Step 3
    for (int i = 1; i <= n; i++)
    {
        //Step 4
        for (int j = 1; j <= m; j++)
        {
            // Step 5
            cost = (matchString.substr(j - 1, 1) == srcString.substr(i - 1, 1) ? 0 : 1);
            // Step 6
            d[i][j] = min(min(d[i - 1][j] + 1, d[i][j - 1] + 1), d[i - 1][j - 1] + cost);
        }
    }

    // Step 7
    double ds = 1 - (double)d[n][m] / max(srcString.size(), matchString.size());

    return ds;
}


double CCommon::StringSimilarDegree_LD(const std::string& srcString, const std::string& matchString)
{
    return _StringSimilarDegree_LD(srcString, matchString);
}

double CCommon::StringSimilarDegree_LD(const std::wstring& srcString, const std::wstring& matchString)
{
    return _StringSimilarDegree_LD(srcString, matchString);
}

void CCommon::SetThreadLanguage(WORD language)
{
    if (language != 0)
        SetThreadUILanguage(language);
}

bool CCommon::ContainsCjk(const std::wstring& str)
{
    for (wchar_t ch : str)
    {
        if ((ch >= 0x4E00 && ch <= 0x9FFF) || (ch >= 0x3400 && ch <= 0x4DBF) || (ch >= 0x3000 && ch <= 0x303F))
            return true;
    }
    return false;
}

int CCommon::MessageBoxDark(HWND hWnd, LPCTSTR text, LPCTSTR caption, UINT type)
{
    const std::wstring& ok_str = theApp.m_str_table.LoadText(TXT_OK);
    const std::wstring& cancel_str = theApp.m_str_table.LoadText(TXT_CANCEL);
    const wchar_t* ok_txt = ok_str.empty() ? L"OK" : ok_str.c_str();
    const wchar_t* cancel_txt = cancel_str.empty() ? L"Cancel" : cancel_str.c_str();

    const wchar_t* yes_txt = L"Yes";
    const wchar_t* no_txt = L"No";
    LocalizedExtras::GetYesNoTexts(yes_txt, no_txt);

    LPCWSTR title = (caption != nullptr && caption[0] != L'\0') ? caption : APP_NAME;
    return DarkMode::ShowMessageBox(hWnd, text, title, type, nullptr, nullptr, ok_txt, cancel_txt, yes_txt, no_txt);
}

int CCommon::MessageBoxCheckDark(HWND hWnd, LPCTSTR text, LPCTSTR caption, UINT type, int default_ret, LPCTSTR reg_val_name)
{
    const wchar_t* subkey = L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Explorer\\DontShowMeThisDialogAgain";
    if (reg_val_name && reg_val_name[0])
    {
        HKEY hKey = nullptr;
        if (::RegOpenKeyExW(HKEY_CURRENT_USER, subkey, 0, KEY_READ, &hKey) == ERROR_SUCCESS)
        {
            wchar_t val[32]{};
            DWORD sz = sizeof(val);
            DWORD val_type = 0;
            LONG rc = ::RegQueryValueExW(hKey, reg_val_name, nullptr, &val_type, reinterpret_cast<LPBYTE>(val), &sz);
            ::RegCloseKey(hKey);
            if (rc == ERROR_SUCCESS && _wcsicmp(val, L"no") == 0)
                return default_ret;
        }
    }

    const std::wstring& ok_str = theApp.m_str_table.LoadText(TXT_OK);
    const std::wstring& cancel_str = theApp.m_str_table.LoadText(TXT_CANCEL);
    const wchar_t* ok_txt = ok_str.empty() ? L"OK" : ok_str.c_str();
    const wchar_t* cancel_txt = cancel_str.empty() ? L"Cancel" : cancel_str.c_str();
    const wchar_t* dont_ask_txt = LocalizedExtras::GetDontShowAgainText();
    const wchar_t* yes_txt = L"Yes";
    const wchar_t* no_txt = L"No";
    LocalizedExtras::GetYesNoTexts(yes_txt, no_txt);

    bool dont_ask = false;
    LPCWSTR title = (caption != nullptr && caption[0] != L'\0') ? caption : APP_NAME;
    int ret = DarkMode::ShowMessageBox(hWnd, text, title, type, &dont_ask, dont_ask_txt, ok_txt, cancel_txt, yes_txt, no_txt);
    if (dont_ask && reg_val_name && reg_val_name[0])
    {
        HKEY hKey = nullptr;
        if (::RegCreateKeyExW(HKEY_CURRENT_USER, subkey, 0, nullptr, 0, KEY_WRITE, nullptr, &hKey, nullptr) == ERROR_SUCCESS)
        {
            const wchar_t* no_val = L"no";
            ::RegSetValueExW(hKey, reg_val_name, 0, REG_SZ, reinterpret_cast<const BYTE*>(no_val), static_cast<DWORD>((wcslen(no_val) + 1) * sizeof(wchar_t)));
            ::RegCloseKey(hKey);
        }
    }
    return ret;
}

void CCommon::SetColorMode(ColorMode mode)
{
    switch (mode)
    {
    case ColorMode::Default:
        //On Win8/8.1, avoid pure black for background and transparent colors
        if (theApp.m_win_version.IsWindows8Or8point1())
        {
            CMetricsMonitorApp::self->m_taskbar_data.dft_back_color = RGB(0, 0, 1);
            CMetricsMonitorApp::self->m_taskbar_data.dft_transparent_color = RGB(0, 0, 1);
        }
        else
        {
            CMetricsMonitorApp::self->m_taskbar_data.dft_back_color = 0;
            CMetricsMonitorApp::self->m_taskbar_data.dft_transparent_color = 0;
        }
        CMetricsMonitorApp::self->m_taskbar_data.dft_status_bar_color = 0x005A5A5A;
        CMetricsMonitorApp::self->m_taskbar_data.dft_text_colors = 0x00ffffffU;
        CMetricsMonitorApp::self->m_cfg_data.m_dft_notify_icon = 0;
        break;
    case ColorMode::Light:
        CMetricsMonitorApp::self->m_taskbar_data.dft_back_color = 0x00D3D2D2;
        CMetricsMonitorApp::self->m_taskbar_data.dft_transparent_color = 0x00D3D2D2;
        CMetricsMonitorApp::self->m_taskbar_data.dft_status_bar_color = 0x00A5A5A5;
        CMetricsMonitorApp::self->m_taskbar_data.dft_text_colors = 0x00000000U;
        CMetricsMonitorApp::self->m_cfg_data.m_dft_notify_icon = 0;
        break;
    default:
        break;
    }
}

void CCommon::TransparentColorConvert(COLORREF& transparent_color)
{
    if (transparent_color == 0)
        return;
    BYTE r = GetRValue(transparent_color);
    BYTE g = GetGValue(transparent_color);
    BYTE b = GetBValue(transparent_color);
    if (r == b)
    {
        if (b >= 255)
            b--;
        else
            b++;
        transparent_color = RGB(r, g, b);
    }
}

void CCommon::SetDialogFont(CWnd* pDlg, CFont* pFont)
{
    if (pDlg->GetSafeHwnd() != NULL)
    {
        CWnd* pWndChild;
        pWndChild = pDlg->GetWindow(GW_CHILD);
        while (pWndChild)
        {
            pWndChild->SetFont(pFont);
            pWndChild = pWndChild->GetWindow(GW_HWNDNEXT);
        }
    }
}

CString CCommon::GetTextResource(UINT id, int code_type)
{
    CString res_str;
    HRSRC hRes = FindResource(NULL, MAKEINTRESOURCE(id), _T("TEXT"));
    if (hRes != NULL)
    {
        DWORD resSize = SizeofResource(NULL, hRes);  // Get resource size
        HGLOBAL hglobal = LoadResource(NULL, hRes);
        if (hglobal != NULL)
        {
            LPVOID pResourceData = LockResource(hglobal);  // Get pointer to resource data
            if (code_type == 2)
            {
                // Resource is a wide-character string
                res_str = CString((const wchar_t*)pResourceData, resSize / sizeof(wchar_t));
            }
            else
            {
                // Resource is a narrow-character string
                std::string strData((const char*)pResourceData, resSize);
                res_str = CCommon::StrToUnicode(strData.c_str(), (code_type != 0)).c_str();
            }
        }
    }
    return res_str;
}

CString CCommon::GetLastCompileTime()
{
    CString str_compile_time = GetTextResource(IDR_COMPILE_TIME, 0);
    str_compile_time.Replace(_T("\r\n"), _T(""));
    str_compile_time.Delete(str_compile_time.GetLength() - 1, 1);
    return str_compile_time;
}

HICON CCommon::LoadIconResource(UINT id, int size)
{
    return (HICON)LoadImage(AfxGetInstanceHandle(), MAKEINTRESOURCE(id), IMAGE_ICON, size, size, 0);
}

int CCommon::GetMenuItemPosition(CMenu* pMenu, UINT id)
{
    int pos = -1;
    int item_count = pMenu->GetMenuItemCount();
    for (int i = 0; i < item_count; i++)
    {
        if (pMenu->GetMenuItemID(i) == id)
        {
            pos = i;
            break;
        }
    }
    return pos;
}

// Recursively traverse menu items and handle multi-language translation
static void TranslateMenuItems(CMenu& menu)
{
    // Iterate over menu items
    for (int i = 0; i < menu.GetMenuItemCount(); ++i)
    {
        UINT menuItemID = menu.GetMenuItemID(i);
        CString menuText;
        menu.GetMenuString(i, menuText, MF_BYPOSITION);

        // Check whether menu item text starts with TXT_
        if (menuText.Left(4) == _T("TXT_"))
        {
            // Get translated text
            std::wstring key(menuText);
            const std::wstring& translatedText = theApp.m_str_table.LoadMenuText(key);

            // Update menu item text
            menu.ModifyMenu(i, MF_BYPOSITION | MF_STRING, menuItemID, translatedText.c_str());
        }

        if (menuItemID == -1)
        {
            // This is a popup menu (submenu); process recursively
            CMenu* pSubMenu = menu.GetSubMenu(i);
            if (pSubMenu)
            {
                TranslateMenuItems(*pSubMenu); // Recursive call
            }
        }
    }
}

void CCommon::LoadMenuResource(CMenu& menu, UINT res_id)
{
    // Load menu resource
    menu.LoadMenu(res_id);

    // Handle menu item translation
    TranslateMenuItems(menu);
}

bool CCommon::IsColorSimilar(COLORREF color1, COLORREF color2)
{
    const int DIFF{ 24 };
    return (std::abs(GetRValue(color1) - GetRValue(color2)) < DIFF
        && std::abs(GetGValue(color1) - GetGValue(color2)) < DIFF
        && std::abs(GetBValue(color1) - GetBValue(color2)) < DIFF);
}

int CCommon::CountOneBits(unsigned int value)
{
    int count = 0;
    while (value != 0)
    {
        if (value % 2 == 1)
        {
            count++;
        }
        value = value >> 1;
    }
    return count;
}

void CCommon::SetNumberBit(unsigned int& num, int bit, bool value)
{
    if (value)
    {
        num |= (1 << bit);
    }
    else
    {
        num &= ~(1 << bit);
    }
}

bool CCommon::GetNumberBit(unsigned int num, int bit)
{
    return (num & (1 << bit)) != 0;
}

COLORREF CCommon::GetWindowsThemeColor()
{
    DWORD crColorization;
    BOOL fOpaqueBlend;
    COLORREF theme_color{};
    HRESULT result = DwmGetColorizationColor(&crColorization, &fOpaqueBlend);
    if (result == S_OK)
    {
        BYTE r, g, b;
        r = (crColorization >> 16) % 256;
        g = (crColorization >> 8) % 256;
        b = crColorization % 256;
        theme_color = RGB(r, g, b);
    }
    return theme_color;
}

CString CCommon::GetErrorMessage(DWORD error_code)
{
    CString error_msg;
    if (error_code != 0)
    {
        LPVOID lpMsgBuf = nullptr;
        FormatMessage(
            FORMAT_MESSAGE_ALLOCATE_BUFFER |
            FORMAT_MESSAGE_FROM_SYSTEM |
            FORMAT_MESSAGE_IGNORE_INSERTS,
            NULL,
            error_code,
            MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
            (LPTSTR)&lpMsgBuf,
            0,
            NULL);

        if (lpMsgBuf != nullptr)
            error_msg = (LPCTSTR)lpMsgBuf;

        LocalFree(lpMsgBuf);
    }
    return error_msg;
}
