#include "stdafx.h"
#include "SkinManager.h"
#include "Common.h"
#include "MetricsMonitor.h"
#include "SettingsHelper.h"

CSkinManager CSkinManager::m_instance;

const std::wstring SKIN_SETTINGS_PREFIX = L"skin_";

void CSkinManager::Init()
{
    if (!m_init)    //Prevent duplicate loading
    {
        //Get all skin names
        CCommon::GetFiles((theApp.m_skin_path + L"*").c_str(), [&](const wstring& file_name)
            {
                if (CCommon::IsFolder(theApp.m_skin_path + file_name))
                    m_skins.push_back(file_name);
            });
        std::sort(m_skins.begin(), m_skins.end());
        if (m_skins.empty())
            m_skins.push_back(L"");

        //Load per-skin settings for all skins
        CSettingsHelper ini;
        std::vector<std::wstring> skin_data_app_names = ini.GetAllAppName(SKIN_SETTINGS_PREFIX);
        for (const std::wstring& skin_name : skin_data_app_names)
        {
            std::wstring app_name = SKIN_SETTINGS_PREFIX + skin_name;
            //Check if the skin exists
            if (std::find(m_skins.begin(), m_skins.end(), skin_name) != m_skins.end())
            {
                CSkinFile skin_file;
                if (!skin_file.Load(skin_name))
                    continue;
                //Get all display items of the skin
                std::set<CommonDisplayItem> skin_all_items;
                skin_file.GetSkinDisplayItems(skin_all_items);

                SkinSettingData data;
                //Text color (label + optional independent value color; fall back to label color for legacy configs)
                ini.LoadMainWndColors(app_name.c_str(), L"text_color", skin_all_items, data.text_colors, RGB(255, 255, 255));
                data.text_value_colors = data.text_colors;
                if (!ini.GetString(app_name.c_str(), L"text_value_color", L"").empty())
                    ini.LoadMainWndColors(app_name.c_str(), L"text_value_color", skin_all_items, data.text_value_colors, RGB(255, 255, 255));
                data.specify_each_item_color = ini.GetBool(app_name.c_str(), L"specify_each_item_color", false);
                //Font
                FontInfo default_font{};
                default_font.name = theApp.m_str_table.GetLanguageInfo().default_font_name.c_str();
                default_font.size = 10;
                ini.LoadFontData(app_name.c_str(), data.font, default_font);
                //Display text
                ini.LoadDisplayStr(app_name.c_str(), data.disp_str, true);
                ini.LoadPluginDisplayStr(app_name.c_str(), data.disp_str, true);

                m_skin_setting_data_map[skin_name] = data;
            }
        }
        m_init = true;
    }
}

CSkinManager& CSkinManager::Instance()
{
    return m_instance;
}

std::wstring CSkinManager::GetSkinName(int index) const
{
    if (index >= 0 && index < static_cast<int>(m_skins.size()))
        return m_skins[index];
    else
        return std::wstring();
}

int CSkinManager::FindSkinIndex(const std::wstring& skin_name) const
{
    std::wstring _skin_name{ skin_name };
    SkinNameNormalize(_skin_name);
    for (size_t i{}; i < m_skins.size(); i++)
    {
        if (m_skins[i] == _skin_name)
            return static_cast<int>(i);
    }
    return 0;
}

bool CSkinManager::GetSkinSettingDataByIndex(int index, SkinSettingData& skin_data)
{
    std::wstring skin_name = GetSkinName(index);
    if (!skin_name.empty())
    {
        auto iter = m_skin_setting_data_map.find(skin_name);
        if (iter != m_skin_setting_data_map.end())
        {
            skin_data = iter->second;
            return true;
        }
    }
    return false;
}

const vector<wstring>& CSkinManager::GetSkinNames() const
{
    return m_skins;
}

int CSkinManager::Size() const
{
    return static_cast<int>(m_skins.size());
}

void CSkinManager::AddSkinSettingData(const std::wstring& skin_name, const SkinSettingData& data)
{
    m_skin_setting_data_map[skin_name] = data;
}

void CSkinManager::ClearSkinSettings()
{
    m_skin_setting_data_map.clear();
}

void CSkinManager::Reload()
{
    m_skins.clear();
    m_skin_setting_data_map.clear();
    m_init = false;
    Init();
}

void CSkinManager::Save()
{
    //Store independent configurations for all skins
    CSettingsHelper ini;
    for (const auto& data : m_skin_setting_data_map)
    {
        std::wstring app_name = SKIN_SETTINGS_PREFIX + data.first;
        //Text color (save both label color and value color for full backup parity)
        ini.SaveMainWndColors(app_name.c_str(), L"text_color", data.second.text_colors);
        ini.SaveMainWndColors(app_name.c_str(), L"text_value_color", data.second.text_value_colors.empty() ? data.second.text_colors : data.second.text_value_colors);
        ini.WriteBool(app_name.c_str(), L"specify_each_item_color", data.second.specify_each_item_color);
        //Font
        ini.SaveFontData(app_name.c_str(), data.second.font);
        //Display text
        ini.SaveDisplayStr(app_name.c_str(), data.second.disp_str);
        ini.SavePluginDisplayStr(app_name.c_str(), data.second.disp_str);
    }

    //Remove nonexistent skin configs
    //Get all skin configuration sections
    auto all_skin_section = ini.GetAllAppName(SKIN_SETTINGS_PREFIX);
    for (const auto& skin_name : all_skin_section)
    {
        //Check if the skin config exists
        auto iter = m_skin_setting_data_map.find(skin_name);
        //If the skin config does not exist, remove it from the ini file
        if (iter == m_skin_setting_data_map.end())
        {
            ini.RemoveSection(SKIN_SETTINGS_PREFIX + skin_name);
        }
    }

    ini.Save();
}

void CSkinManager::SkinSettingDataFronSkin(SkinSettingData& skin_setting_data, const CSkinFile& skin_file)
{
    //Get all display items of the skin
    std::set<CommonDisplayItem> skin_all_items;
    skin_file.GetSkinDisplayItems(skin_all_items);
    //Get skin text color
    skin_setting_data.specify_each_item_color = skin_file.GetSkinInfo().specify_each_item_color;
    int i{};

    for (const auto& item : skin_all_items)
    {
        COLORREF c = skin_file.GetSkinInfo().TextColor(i);
        skin_setting_data.text_colors[item] = c;
        skin_setting_data.text_value_colors[item] = c;
        i++;
    }
    //Get skin font
    const std::wstring& cur_bcp47 = theApp.m_str_table.GetLanguageInfo().bcp_47;
    bool is_chinese_ui = (cur_bcp47.rfind(L"zh", 0) == 0);
    if (!skin_file.GetSkinInfo().font_info.name.IsEmpty()
        && (is_chinese_ui || skin_file.GetSkinInfo().font_info.name.CompareNoCase(_T("Microsoft YaHei")) != 0))
    {
        skin_setting_data.font = skin_file.GetSkinInfo().font_info;
    }
    else
    {
        skin_setting_data.font.name = theApp.m_str_table.GetLanguageInfo().default_font_name.c_str();
        skin_setting_data.font.size = (skin_file.GetSkinInfo().font_info.size >= MIN_FONT_SIZE && skin_file.GetSkinInfo().font_info.size <= MAX_FONT_SIZE)
            ? skin_file.GetSkinInfo().font_info.size : 10;
    }
    if (skin_file.GetSkinInfo().font_info.size >= MIN_FONT_SIZE && skin_file.GetSkinInfo().font_info.size <= MAX_FONT_SIZE)
        skin_setting_data.font.size = skin_file.GetSkinInfo().font_info.size;

    //Get item display text
    if (!skin_file.GetLayoutInfo().no_label)
    {
        if (!skin_file.GetSkinInfo().display_text.IsInvalid())
        {
            for (const auto& display_item : skin_all_items)
            {
                std::wstring txt = skin_file.GetSkinInfo().display_text.GetConst(display_item);
                if (txt.empty() || (!is_chinese_ui && CCommon::ContainsCjk(txt)))
                    txt = display_item.DefaultString(true);
                skin_setting_data.disp_str.Get(display_item) = txt;
            }
        }
        //Get default display text for the skin
        else
        {
            //Get default display text for all display items
            for (const auto& display_item : skin_all_items)
                skin_setting_data.disp_str.Get(display_item) = display_item.DefaultString(true);
        }
    }
}

void CSkinManager::SkinNameNormalize(std::wstring& skin_name)
{
    //If the name has a leading slash, remove it
    if (!skin_name.empty() && (skin_name[0] == L'\\' || skin_name[0] == L'/'))
    {
        skin_name = skin_name.substr(1);
    }

}
