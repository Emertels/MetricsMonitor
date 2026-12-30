#pragma once
#include "CVariant.h"
#include <map>
#include "CommonData.h"
class CIniHelper;

class CStrTable
{
public:
    CStrTable();
    ~CStrTable();

    void Init();
    void Reload();

    // Load translated string
    const wstring& LoadText(const wstring& key) const;
    // Load translated string and replace placeholders of the form <%index%> with arguments from the variadic argument list
    wstring LoadTextFormat(const wstring& key, const std::initializer_list<CVariant>& paras) const;

    const wstring& LoadMenuText(const wstring& key) const;

    const wstring& LoadText(const wstring& key, const wstring& section);

    // Get default font name
    const LanguageInfo& GetLanguageInfo() const { return m_language_info; }

    // Get all supported languages
    const std::vector<LanguageInfo>& GetLanguageList() const { return m_language_list; }

    // Whether the current language is Simplified Chinese (selects default update source and update info language)
    bool IsSimplifiedChinese() const { return  m_language_info.bcp_47 == L"zh-CN"; };

protected:
    void ReadStringtableFronIni(const CIniHelper& ini);
    const std::map<std::wstring, std::wstring>& GetTextStringTable() const;
    const std::map<std::wstring, std::wstring>& GetMenuStringTable() const;

    static const wstring& LoadText(const wstring& key, const std::map<std::wstring, std::wstring>& string_table);
    static wstring LoadTextFormat(const wstring& key, const std::map<std::wstring, std::wstring>& string_table, const std::initializer_list<CVariant>& paras);


private:
    std::map<std::wstring, std::map<std::wstring, std::wstring>> m_string_table;    //Store key-value pairs for each section in the ini file
    LanguageInfo m_language_info;                   //Current language
    std::vector<LanguageInfo> m_language_list;      //All supported languages
};

