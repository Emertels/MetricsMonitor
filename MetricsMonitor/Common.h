#pragma once
#include "CommonData.h"
#include "CVariant.h"
#include <set>
#include <functional>

class CCommon
{
public:
    CCommon();
    ~CCommon();
    //Convert a const char* string to a wide-character string
    static wstring StrToUnicode(const char* str, bool utf8 = false);

    static string UnicodeToStr(const wchar_t* wstr, bool utf8 = false);

    static wstring AsciiToUnicode(const string& str);
    static string AsciiToStr(const std::wstring& wstr);

    static void StringNormalize(std::string& str);
    static void StringNormalize(std::wstring& str);

    //Split a string into multiple substrings (template type can only be string or wstring)
    //str: original string
    //div_ch: delimiter character
    //result: receives the split results
    static void StringSplit(const std::string& str, char div_ch, vector<std::string>& results, bool skip_empty = true, bool trim = true);
    static void StringSplit(const std::wstring& str, wchar_t div_ch, vector<std::wstring>& results, bool skip_empty = true, bool trim = true);

    static void StringSplit(const std::string& str, const std::string& div_str, vector<std::string>& results, bool skip_empty = true, bool trim = true);
    static void StringSplit(const std::wstring& str, const std::wstring& div_str, vector<std::wstring>& results, bool skip_empty = true, bool trim = true);

    static bool StringTransform(std::string& str, bool upper);
    static bool StringTransform(std::wstring& str, bool upper);

    //Read file contents
    static bool GetFileContent(const wchar_t* file_path, string& contents_buff, bool binary = true);

    //Read file contents
    //file_path: path to the file
    //length: length of the file
    //binary: whether to read in binary mode
    //Return value: on success returns a const char pointer to file contents, which the caller must free with delete after use. Returns nullptr on failure
    static const char* GetFileContent(const wchar_t* file_path, size_t& length, bool binary = true);

    /*Convert data size to a string in KB, MB, or GB units
    size: size of data in bytes
    Return value: converted string
    */
    static CString DataSizeToString(unsigned long long size, const PublicSettingData& cfg);

    /*Convert data size to a string in KB, MB, or GB units
    size: size of data in bytes
    with_space: whether to separate value and unit with a space
    Return value: converted string
    */
    static CString DataSizeToString(unsigned long long size, bool with_space = true);

    //Convert temperature info to string
    static CString TemperatureToString(float temperature, const PublicSettingData& cfg);

    //Convert usage rate to string
    static CString UsageToString(int usage, const PublicSettingData& cfg);
    static CString FreqToString(float usage, const PublicSettingData& cfg);
    //static CString KBytesToString(unsigned int kb_size);
    static CString KBytesToString(unsigned __int64 kb_size);

    //Return the time difference between two FILETIME structures
    static __int64 CompareFileTime2(FILETIME time1, FILETIME time2);

    //Write a log message str_text to the file_path file
    static void WriteLog(const char* str_text, LPCTSTR file_path);
    static void WriteLog(const wchar_t* str_text, LPCTSTR file_path);

    /*
    Function: create a shortcut for the specified file in the specified directory
    Parameters:
    lpszLnkFileDir  target directory; cannot be NULL.
    lpszFileName    target file; NULL means the current process's EXE file.
    lpszLnkFileName shortcut name; NULL means the EXE filename.
    wHotkey         0 means no hotkey is set
    pszDescription  description
    iShowCmd        window show state, defaults to normal window
    */
    static BOOL CreateFileShortcut(LPCTSTR lpszLnkFileDir, LPCTSTR lpszFileName = NULL, LPCTSTR lpszLnkFileName = NULL, LPCTSTR lpszWorkDir = NULL, WORD wHotkey = 0, LPCTSTR lpszDescription = NULL, int iShowCmd = SW_SHOWNORMAL);

    //Get path to the "Startup" folder under Start Menu "All Programs"
    static wstring GetStartUpPath();

    //Get files or folders under path and store their names in the files container.
    static void GetFiles(const wchar_t* path, vector<wstring>& files);

    //Get files or folders under path, invoking callable func for each entry
    //path: directory path to search
    //func: function object or lambda whose parameter is the visited file or folder name
    static void GetFiles(const wchar_t* path, std::function<void(const wstring&)> func);

    //Check whether a file exists
    static bool FileExist(LPCTSTR file_name);

    //Check whether it is a folder
    static bool IsFolder(const wstring& path);

    static bool MoveAFile(LPCTSTR exist_file, LPCTSTR new_file);

    //Calculate difference between two SYSTEMTIME values (a-b, keeping only hours, minutes, and seconds)
    static SYSTEMTIME CompareSystemTime(SYSTEMTIME a, SYSTEMTIME b);

    //Get milliseconds elapsed since January 1, 1970
    static ULONGLONG GetCurrentTimeSinceEpochMilliseconds();

    //Get current application directory
    static wstring GetModuleDir();

    //Get path to the system32 folder
    static wstring GetSystemDir();

    //Get temp folder path
    static wstring GetTemplateDir();

    //Get the Appdata/Local/MetricsMonitor directory, creating it if it does not exist
    static wstring GetAppDataConfigDir();

    //Draw text at the specified position
    static void DrawWindowText(CDC* pDC, CRect rect, LPCTSTR lpszString, COLORREF color, COLORREF back_color);

    ////Set drawing clipping region
    //static void SetDrawArea(CDC* pDC, CRect rect);

    /**
     * Checks whether the foreground window currently interacting with the user is fullscreen
     * @param[in] hMonitor Monitor to check (primary monitor if null)
     * @return 
     */
    static bool IsForegroundFullscreen(HMONITOR hMonitor = NULL);

    //Save a string to the clipboard
    static bool CopyStringToClipboard(const wstring& str);

    static wstring GetJsonValueSimple(const wstring& json_str, const wstring& name);

    //Get URL content
    static bool GetURL(const wstring& url, std::string& result, const wstring& user_agent = wstring());
    static bool GetURL(const wstring& url, wstring& result, bool utf8 = false, const wstring& user_agent = wstring());

    //Get public IP address and geolocation
    static void GetInternetIp(wstring& ip_address, wstring& ip_location, bool global);

    static void GetInternetIp2(wstring& ip_address, wstring& ip_location, bool ipv6);

    static void SetRect(CRect& rect, int x, int y, int width, int height);

    //Load a string from resources. front_str and back_str are strings to prepend or append to the loaded string
    static CString LoadText(const wchar_t* id, LPCTSTR back_str = nullptr);
    static CString LoadText(LPCTSTR front_str, const wchar_t* id, LPCTSTR back_str);

    //Safe string formatting: replaces placeholders of the form <%index%> in format_str with elements from initializer list paras (supports int/double/LPCTSTR/CString; indices start at 1)
    static CString StringFormat(LPCTSTR format_str, const std::initializer_list<CVariant>& paras);

    //Load a string from resources and replace placeholders of the form <%index%> with arguments from the variadic argument list
    static CString LoadTextFormat(const wchar_t* id, const std::initializer_list<CVariant>& paras);

    //Convert int to string
    //n: value to convert
    //thousand_separation: whether to separate every 3 digits with commas
    //is_unsigned: whether the value is unsigned
    static CString IntToString(__int64 n, bool thousand_separation = false, bool is_unsigned = false);

    //Remove trailing Bold, Light, etc. from the font name and set font weight based on them
    static void NormalizeFont(LOGFONT& font);

    //Safe string copy function
    static void WStringCopy(wchar_t* str_dest, int dest_size, const wchar_t* str_source, int source_size = INT_MAX);

    //String replacement
    static bool StringReplace(wstring& str, const wstring& str_old, const wstring& str_new);

    /// <summary>
    /// String similarity algorithm - edit distance
    /// </summary>
    /// <returns>Value in range 0~1; higher means greater similarity</returns>
    static double StringSimilarDegree_LD(const std::string& srcString, const std::string& matchString);
    static double StringSimilarDegree_LD(const std::wstring& srcString, const std::wstring& matchString);
    
    //Set thread language
    static void SetThreadLanguage(WORD language);

    // Check whether a string contains CJK Unified Ideographs
    static bool ContainsCjk(const std::wstring& str);

    // Dark-mode modal message box replacements (also handles SHMessageBoxCheck persistence)
    static int MessageBoxDark(HWND hWnd, LPCTSTR text, LPCTSTR caption = nullptr, UINT type = MB_OK);
    static int MessageBoxCheckDark(HWND hWnd, LPCTSTR text, LPCTSTR caption, UINT type, int default_ret, LPCTSTR reg_val_name);

    //Set color mode
    static void SetColorMode(ColorMode mode);

    //Testing shows that when the transparent color's R and B values are equal, right-clicking the taskbar window opens the system taskbar context menu instead of the app's context menu
    //To solve this problem, the color value needs to be converted
    //Check whether a color's R and B values are equal; if so, increment B by 1 (or decrement by 1 if B==255)
    static void TransparentColorConvert(COLORREF& transparent_color);

    static void SetDialogFont(CWnd* pDlg, CFont* pFont);

    //Load a custom text resource from resources. id: resource ID, code_type: text encoding format: 0:ANSI, 1:UTF8, 2:UTF16
    static CString GetTextResource(UINT id, int code_type);

    //Read last compile time from resources
    static CString GetLastCompileTime();

    //Load an icon from resources
    static HICON LoadIconResource(UINT id, int size);

    //Get the index of a menu item
    static int GetMenuItemPosition(CMenu* pMenu, UINT id);

    //Load a menu from resources and handle text translation
    static void LoadMenuResource(CMenu& menu, UINT res_id);

    static bool IsColorSimilar(COLORREF color1, COLORREF color2);

    //Count set bits (1s) in binary
    static int CountOneBits(unsigned int value);

    //Set a specific bit of a number
    static void SetNumberBit(unsigned int& num, int bit, bool value);

    //Get a specific bit of a number
    static bool GetNumberBit(unsigned int num, int bit);

    //Remove duplicate elements from a vector without sorting
    template<class T>
    static void RemoveVectorDuplicateItem(vector<T>& vec)
    {
        std::set<T> si;
        for (auto it = vec.begin(); it != vec.end();)
        {
            if (si.count(*it) == 0)//Check if the current element has already appeared; if not, keep it and mark it
            {
                si.insert(*it);
                ++it;
            }
            else//If it has already appeared earlier, remove the current element
            {
                it = vec.erase(it);//Delete the element pointed to by it here
            }
        }
    }

    /**
     * @brief   Clamps a number to a range.
     * @param   value Value to clamp
     * @param   min_value Minimum value
     * @param   max_value Maximum value
     */
    template<class T>
    static void ValidatValue(T& value, const T& min_value, const T& max_value)
    {
        if (value < min_value)
            value = min_value;
        if (value > max_value)
            value = max_value;
    }

    //Get Windows theme color
    static COLORREF GetWindowsThemeColor();

    static CString GetErrorMessage(DWORD error_code);
};

/**
 * @brief Gets array length at compile time.
 *
 * @tparam T Array element type
 * @tparam N Array length deduced at compile time
 * @return constexpr std::size_t Array length deduced at compile time
 */
template <typename T, std::size_t N>
constexpr std::size_t GetArrayLength(const T (&)[N]) noexcept
{
    return N;
}

/**
 * @brief Default function called before destroying the object wrapped by StaticVariableWrapper; no-op.
 *
 * @tparam T
 */
template <class T>
class CDefaultStaticVariableWrapperDtor
{
public:
    void operator()(T*){};
};
/**
 * @brief Designed for static variable wrappers to customize post-default-initialization and pre-destruction behavior.
 *
 * @tparam T Type to wrap
 * @tparam DTOR Custom pre-destruction behavior
 */
template <class T, class DTOR = CDefaultStaticVariableWrapperDtor<T>>
class CStaticVariableWrapper : private DTOR
{
private:
    T m_content;

public:
    /**
     * @brief Constructs a StaticVariableWrapper.
     *
     * @tparam CTOR Function type for custom post-default-initialization behavior
     * @param ctor Custom behavior after default initialization; receives a pointer to the variable
     * @param dtor Custom behavior before running the destructor; receives a pointer to the variable
     */
    template <class CTOR>
    CStaticVariableWrapper(CTOR ctor, DTOR dtor = {})
        : DTOR{dtor}
    {
        ctor(std::addressof(m_content));
    }
    ~CStaticVariableWrapper()
    {
        (*static_cast<DTOR*>(this))(std::addressof(m_content));
    }
    T& Get() noexcept
    {
        return m_content;
    }
    const T& Get() const noexcept
    {
        return m_content;
    }
};
/**
 * @brief Factory function that creates a static variable wrapper.
 *
 * @tparam T Type to wrap
 * @tparam CTOR Function type for custom post-default-initialization behavior
 * @tparam DTOR Function type for custom pre-destruction behavior
 * @param ctor Custom behavior after default initialization; receives a pointer to the variable
 * @param dtor Custom behavior before running the destructor; receives a pointer to the variable
 * @return CStaticVariableWrapper<T, DTOR> Wrapped and initialized variable
 */
template <class T, class CTOR, class DTOR = CDefaultStaticVariableWrapperDtor<T>>
auto MakeStaticVariableWrapper(CTOR ctor, DTOR dtor = {})
    -> CStaticVariableWrapper<T, DTOR>
{
    return {ctor, dtor};
}

/**
 * @brief Invokes the destructor of the object pointed to by the pointer.
 *
 * @tparam T Input type with pointer removed
 * @param p_memory Pointer to the object whose destructor is to be invoked
 */
template <class T>
void Destroy(T* p_memory)
{
    p_memory->~T();
}

template <class T, class... Args>
void EmplaceAt(T* p_memory, Args&&... args)
{
    ::new (p_memory) T(std::forward<Args>(args)...);
}
