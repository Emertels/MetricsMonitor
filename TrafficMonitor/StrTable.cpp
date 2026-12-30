#include "stdafx.h"
#include "StrTable.h"
#include "Common.h"
#include "IniHelper.h"
#include "TrafficMonitor.h"
CStrTable::CStrTable()
{
}

CStrTable::~CStrTable()
{
}

static void LanguageInfoFromIni(LanguageInfo& language_info, const CIniHelper& ini)
{
    language_info.display_name = ini.GetString(L"general", L"DISPLAY_NAME", L"");
    language_info.bcp_47 = ini.GetString(L"general", L"BCP_47", L"");
    language_info.default_font_name = ini.GetString(L"general", L"DEFAULT_FONT", L"Microsoft Sans Serif");
    language_info.translator = ini.GetString(L"general", L"TRANSLATOR", L"");
    language_info.translator_url = ini.GetString(L"general", L"TRANSLATOR_URL", L"");
}

// Callback function used to enumerate resource languages
static BOOL CALLBACK EnumResLangProc(HMODULE hModule, LPCTSTR lpType, LPCTSTR lpName, WORD wIDLanguage, LONG_PTR lParam)
{
    std::vector<LanguageInfo>* pLanguages = reinterpret_cast<std::vector<LanguageInfo>*>(lParam);

    // Get resource handle
    HRSRC hRes = FindResourceEx(hModule, lpType, lpName, wIDLanguage);
    if (hRes != NULL)
    {
        // Load resource
        HGLOBAL hGlobal = LoadResource(hModule, hRes);
        if (hGlobal != NULL)
        {
            // Lock resource and obtain data pointer
            LPVOID pResourceData = LockResource(hGlobal);
            if (pResourceData != NULL)
            {
                // Get resource size
                DWORD resSize = SizeofResource(hModule, hRes);

                // Convert resource content to string
                std::string strData((const char*)pResourceData, resSize);
                std::wstring resData = CCommon::StrToUnicode(strData.c_str(), true).c_str();

                CIniHelper ini;
                ini.FromDirectString(resData);
                LanguageInfo lanugage_info;
                LanguageInfoFromIni(lanugage_info, ini);
                lanugage_info.language_id = wIDLanguage;
                pLanguages->push_back(lanugage_info);
            }
        }
    }

    return TRUE; // Continue enumeration
}


static std::wstring ToLowerAscii(std::wstring s)
{
    std::transform(s.begin(), s.end(), s.begin(), [](wchar_t ch) {
        return (ch >= L'A' && ch <= L'Z') ? static_cast<wchar_t>(ch + (L'a' - L'A')) : ch;
    });
    return s;
}

static std::vector<WORD> CollectSystemLanguageCandidates()
{
    std::vector<WORD> candidates;
    auto push_unique = [&candidates](WORD id) {
        if (id != 0 && std::find(candidates.begin(), candidates.end(), id) == candidates.end())
            candidates.push_back(id);
    };

    // 1. Windows 10/11 preferred display languages list (in exact Settings priority order)
    ULONG num_langs = 0;
    ULONG buf_len = 0;
    if (::GetUserPreferredUILanguages(MUI_LANGUAGE_NAME, &num_langs, nullptr, &buf_len) && buf_len > 0)
    {
        std::vector<wchar_t> buf(buf_len, L'\0');
        if (::GetUserPreferredUILanguages(MUI_LANGUAGE_NAME, &num_langs, buf.data(), &buf_len))
        {
            const wchar_t* p = buf.data();
            while (*p != L'\0')
            {
                DWORD lcid = ::LocaleNameToLCID(p, 0);
                if (lcid != 0 && lcid != LOCALE_CUSTOM_UNSPECIFIED)
                    push_unique(LANGIDFROMLCID(lcid));
                p += wcslen(p) + 1;
            }
        }
    }

    // 2. Current user UI language
    push_unique(::GetUserDefaultUILanguage());

    // 3. Current user regional format locale (helps when base OS UI differs from user locale, e.g. en-US image + pt-BR locale)
    wchar_t locale_name[LOCALE_NAME_MAX_LENGTH]{};
    if (::GetUserDefaultLocaleName(locale_name, LOCALE_NAME_MAX_LENGTH) > 0)
    {
        DWORD lcid = ::LocaleNameToLCID(locale_name, 0);
        if (lcid != 0 && lcid != LOCALE_CUSTOM_UNSPECIFIED)
            push_unique(LANGIDFROMLCID(lcid));
    }

    // 4. System default UI language and user default LCID
    push_unique(::GetSystemDefaultUILanguage());
    push_unique(LANGIDFROMLCID(::GetUserDefaultLCID()));

    return candidates;
}

static WORD PreferredChineseSublang(WORD lang_id)
{
    if (PRIMARYLANGID(lang_id) != LANG_CHINESE)
        return 0;
    WORD sub = SUBLANGID(lang_id);
    if (sub == SUBLANG_CHINESE_HONGKONG || sub == SUBLANG_CHINESE_MACAU)
        return SUBLANG_CHINESE_TRADITIONAL;
    if (sub == SUBLANG_CHINESE_SINGAPORE)
        return SUBLANG_CHINESE_SIMPLIFIED;
    return 0;
}

void CStrTable::Init()
{
    // Load embedded resource language variants first
    EnumResourceLanguages(NULL, _T("TEXT"), MAKEINTRESOURCE(IDR_LANGUAGE), EnumResLangProc, reinterpret_cast<LONG_PTR>(&m_language_list));
    std::sort(m_language_list.begin(), m_language_list.end(), [](const LanguageInfo& a, const LanguageInfo& b) {
        return a.bcp_47 < b.bcp_47;
    });

    // Load default English fallback string table
    CIniHelper ini_default(IDR_LANGUAGE_DEFAULT);
    ReadStringtableFronIni(ini_default);

    // Load base resource table
    CIniHelper ini(IDR_LANGUAGE);
    ReadStringtableFronIni(ini);
    LanguageInfoFromIni(m_language_info, ini);
    if (!m_language_info.bcp_47.empty())
    {
        DWORD base_lcid = ::LocaleNameToLCID(m_language_info.bcp_47.c_str(), 0);
        m_language_info.language_id = (base_lcid != 0) ? LANGIDFROMLCID(base_lcid) : 0;
    }

    // Enumerate external language/*.ini files
    vector<wstring> files;
    std::wstring language_dir;
#ifdef _DEBUG
    language_dir = L".\\language";
#else
    language_dir = theApp.m_module_dir + L"language";
#endif
    CCommon::GetFiles((language_dir + L"\\*.ini").c_str(), files);
    std::sort(files.begin(), files.end());

    struct IniLangEntry
    {
        std::wstring file_path;
        LanguageInfo info;
    };
    std::vector<IniLangEntry> entries;
    entries.reserve(files.size());

    for (const wstring& file_name : files)
    {
        std::wstring file_path = language_dir + ((!file_name.empty() && file_name.front() == L'\\') ? L"" : L"\\") + file_name;
        CIniHelper ini_file(file_path, true);
        LanguageInfo language_info;
        LanguageInfoFromIni(language_info, ini_file);
        DWORD lcid = language_info.bcp_47.empty() ? 0 : ::LocaleNameToLCID(language_info.bcp_47.c_str(), 0);
        language_info.language_id = (lcid != 0) ? LANGIDFROMLCID(lcid) : 0;

        entries.push_back({ file_path, language_info });

        auto iter = std::find(m_language_list.begin(), m_language_list.end(), language_info);
        if (iter == m_language_list.end())
            m_language_list.push_back(language_info);
    }

    LanguageInfo settings_language = theApp.m_general_data.language;
    std::wstring matched_file_path;
    LanguageInfo matched_language_info;

    if (settings_language.isEmpty())
    {
        // Auto-detect OS language using prioritized Windows APIs
        const std::vector<WORD> candidates = CollectSystemLanguageCandidates();
        for (WORD cand_id : candidates)
        {
            WORD cand_primary = PRIMARYLANGID(cand_id);
            WORD pref_zh_sub = PreferredChineseSublang(cand_id);
            std::wstring primary_path;
            LanguageInfo primary_info;

            for (const auto& e : entries)
            {
                if (e.info.language_id == cand_id && cand_id != 0)
                {
                    matched_file_path = e.file_path;
                    matched_language_info = e.info;
                    break;
                }
                if (e.info.language_id != 0 && PRIMARYLANGID(e.info.language_id) == cand_primary)
                {
                    bool is_pref_zh = (pref_zh_sub != 0 && SUBLANGID(e.info.language_id) == pref_zh_sub);
                    if (primary_path.empty() || is_pref_zh)
                    {
                        primary_path = e.file_path;
                        primary_info = e.info;
                    }
                }
            }

            if (!matched_file_path.empty())
                break;
            if (!primary_path.empty())
            {
                matched_file_path = primary_path;
                matched_language_info = primary_info;
                break;
            }
        }

        // Clean fallback to en-US if no system candidate matches an installed .ini
        if (matched_file_path.empty())
        {
            for (const auto& e : entries)
            {
                if (ToLowerAscii(e.info.bcp_47) == L"en-us")
                {
                    matched_file_path = e.file_path;
                    matched_language_info = e.info;
                    break;
                }
            }
        }
    }
    else
    {
        // Match explicit language choice: exact first, then case-insensitive BCP-47 fallback
        std::wstring target_bcp = ToLowerAscii(settings_language.bcp_47);
        std::wstring bcp_fallback_path;
        LanguageInfo bcp_fallback_info;

        for (const auto& e : entries)
        {
            if (e.info == settings_language)
            {
                matched_file_path = e.file_path;
                matched_language_info = e.info;
                break;
            }
            if (!target_bcp.empty() && bcp_fallback_path.empty() && ToLowerAscii(e.info.bcp_47) == target_bcp)
            {
                bcp_fallback_path = e.file_path;
                bcp_fallback_info = e.info;
            }
        }
        if (matched_file_path.empty() && !bcp_fallback_path.empty())
        {
            matched_file_path = bcp_fallback_path;
            matched_language_info = bcp_fallback_info;
        }
    }

    if (!matched_file_path.empty())
    {
        CIniHelper ini_matched(matched_file_path, true);
        m_language_info = matched_language_info;
        ReadStringtableFronIni(ini_matched);
    }

    // Keep the language selector sorted consistently by BCP-47 tag
    std::sort(m_language_list.begin(), m_language_list.end(), [](const LanguageInfo& a, const LanguageInfo& b) {
        return a.bcp_47 < b.bcp_47;
    });
}

void CStrTable::Reload()
{
    m_string_table.clear();
    m_language_list.clear();
    m_language_info = LanguageInfo();
    Init();
}

const wstring& CStrTable::LoadText(const wstring& key) const
{
    const auto& text_string_table = GetTextStringTable();
    return LoadText(key, text_string_table);
}

wstring CStrTable::LoadTextFormat(const wstring& key, const std::initializer_list<CVariant>& paras) const
{
    const auto& text_string_table = GetTextStringTable();
    return LoadTextFormat(key, text_string_table, paras);
}

const wstring& CStrTable::LoadMenuText(const wstring& key) const
{
    const auto& menu_string_table = GetMenuStringTable();
    return LoadText(key, menu_string_table);
}

const wstring& CStrTable::LoadText(const wstring& key, const wstring& section)
{
    auto iter = m_string_table.find(section);
    if (iter != m_string_table.end())
    {
        return LoadText(key, iter->second);
    }
    static std::wstring str_empty;
    return str_empty;
}

void CStrTable::ReadStringtableFronIni(const CIniHelper& ini)
{
    std::set<std::wstring> sections{ L"general", L"text", L"menu" };
    auto section_list = ini.GetAllAppName(L"");
    for (const auto& section : section_list)
        sections.insert(section);

    for (const auto& section : sections)
    {
        auto& value_map = m_string_table[section];
        ini.GetAllKeyValues(section, value_map);
    }
}

const std::map<std::wstring, std::wstring>& CStrTable::GetTextStringTable() const
{
    auto iter = m_string_table.find(L"text");
    if (iter != m_string_table.end())
        return iter->second;
    static std::map<std::wstring, std::wstring> empty_map;
    return empty_map;
}

const std::map<std::wstring, std::wstring>& CStrTable::GetMenuStringTable() const
{
    auto iter = m_string_table.find(L"menu");
    if (iter != m_string_table.end())
        return iter->second;
    static std::map<std::wstring, std::wstring> empty_map;
    return empty_map;
}

const wstring& CStrTable::LoadText(const wstring& key, const std::map<std::wstring, std::wstring>& string_table)
{
    auto iter = string_table.find(key);
    if (iter != string_table.end())
        return iter->second;
    ASSERT(false);
    static std::wstring str_empty;
    return str_empty;
}

wstring CStrTable::LoadTextFormat(const wstring& key, const std::map<std::wstring, std::wstring>& string_table, const std::initializer_list<CVariant>& paras)
{
    auto iter = string_table.find(key);
    if (iter == string_table.end())
    {
        ASSERT(false);
        return std::wstring();
    }
    wstring str{ iter->second };    // Copy to avoid modifying the original string
    int index{ 1 };
    for (const auto& para : paras)
    {
        wstring format_str{ L"<%" + std::to_wstring(index) + L"%>" };
        CCommon::StringReplace(str, format_str, para.ToString().GetString());
        ++index;
    }
    return str;
}
