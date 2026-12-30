#pragma once
#include "CommonData.h"
#include "TinyXml2Helper.h"
#include "DrawCommon.h"
#include <gdiplus.h>

class CSkinFile
{
public:
    CSkinFile();
    ~CSkinFile();


    //
    /**
     * @brief  Loads skin info from a file.
     * @param skin_name Skin name
     */
    bool Load(const wstring& skin_name);

    //Skin info
    struct SkinInfo
    {
        std::vector<COLORREF> text_color;   //Text color
        bool specify_each_item_color{};     //Whether to specify a color for each item
        wstring skin_author;                //Author of the skin
        FontInfo font_info;                 //Font info
        DispStrings display_text;    //Display text for each item

        COLORREF TextColor(size_t i) const
        {
            if (i >= 0 && i < text_color.size())
                return text_color[i];
            else if (!text_color.empty())
                return text_color.front();
            else
                return 0;
        }
    };

    //Alignment
    enum class Alignment
    {
        LEFT,       //Left-aligned
        RIGHT,      //Right-aligned
        CENTER,     //Center
        SIDE        //Justify text
    };

    //Layout info for each item in the skin
    struct LayoutItem
    {
        int x{};            //X position
        int y{};            //Y position
        int width{};        //Width
        int compact_x{ -1 };     //Optional X position when abbreviate_metric_names is true
        int compact_width{ -1 }; //Optional width when abbreviate_metric_names is true
        Alignment align{};  //Alignment
        bool show{};        //Whether to show
    };

    //Skin layout
    struct Layout
    {
        int width{};        //Width
        int compact_width{ -1 }; //Optional window width when abbreviate_metric_names is true
        int height{};       //Height
        std::map<CommonDisplayItem, LayoutItem> layout_items; //Layout info for each item
        LayoutItem GetItem(CommonDisplayItem display_item) const
        {
            auto iter = layout_items.find(display_item);
            if (iter != layout_items.end())
                return iter->second;
            return LayoutItem();
        }
    };

    //Skin layout info
    struct LayoutInfo
    {
        int text_height{};  //Skin text height
        bool no_label{};    //Whether to hide labels
        int compact_text_toggle{ -1 }; // explicit supports_compact_text param: -1 auto (!no_label), 0 off, 1 on
        bool has_baked_memory_rect_l{}; // optional baked_memory_rect_l=x,y,w,h (scaled by DPI) for skins with baked MEM text
        CRect baked_memory_rect_l{};
        Layout layout_l;    //Layout when "Show More Info" is enabled
        Layout layout_s;    //Layout when "Show More Info" is disabled

        bool SupportsCompactTextToggle() const
        {
            return (compact_text_toggle >= 0) ? (compact_text_toggle != 0) : !no_label;
        }
    };

    //Skin preview image info
    struct PreviewInfo
    {
        struct Pos
        {
            int x{};
            int y{};
        };
        int width{};    //Preview image width
        int height{};   //Preview image height
        Pos l_pos;      //Window position in the preview image when "Show More Info" is enabled
        Pos s_pos;      //Window position in the preview image when "Show More Info" is disabled
    };

    const SkinInfo& GetSkinInfo() const { return m_skin_info; }
    const LayoutInfo& GetLayoutInfo() const { return m_layout_info; }
    float GetFontScale() const;
    int GetEffectiveTextHeight() const;
    Layout GetEffectiveLayout(bool show_more_info) const;
    const PreviewInfo& GetPreviewInfo() const { return m_preview_info; }

    const CImage& GetBackgroundL() const { return m_background_l; }
    const CImage& GetBackgroundS() const { return m_background_s; }

    bool IsPNG() const { return m_is_png; }
    void SetAlpha(int alpha);       //Set main window opacity, alpha: 0~255, effective only when using a png background

    void SetSettingData(const SkinSettingData& setting_data);

    //Draw preview image
    //pDC: CDC used for drawing
    //rect: drawing area
    void DrawPreview(CDC* pDC, CRect rect);

    //Draw main UI
    void DrawInfo(CDC* pDC, bool show_more_info);

    static string GetDisplayItemXmlNodeName(DisplayItem display_item);

    //Get all display items on this skin
    void GetSkinDisplayItems(std::set<CommonDisplayItem>& skin_all_items) const;

private:
    bool LoadFromXml(const wstring& file_path);     //Read skin data from xml file
    void LoadFromIni(const wstring& file_path);     //Read skin data from ini file (for compatibility with legacy skins)

    CSkinFile::Layout LayoutFromXmlNode(tinyxml2::XMLElement* ele);

    struct DrawStr
    {
        CString label;
        CString value;
        CString GetStr() const
        {
            return label + value;
        }
    };

    static void DrawSkinText(IDrawCommon& drawer, DrawStr draw_str, CRect rect, COLORREF color, Alignment align);
    static void DrawSkinText(IDrawCommon& drawer, DrawStr draw_str, CRect rect, COLORREF label_color, COLORREF value_color, Alignment align);

    //Draw all display items in the main UI except the background image
    void DrawItemsInfo(IDrawCommon& drawer, Layout& layout, CFont& font) const;

private:
    SkinInfo m_skin_info;
    LayoutInfo m_layout_info;
    PreviewInfo m_preview_info;
    std::map<std::string, std::string> m_plugin_map;  //Mapping between plugin name and xml node name. key is the xml node name, value is the plugin ID

    CFont m_font;
    CImage m_background_s;
    CImage m_background_l;
    bool m_is_png{};
    Gdiplus::Image* m_background_png_s{};
    Gdiplus::Image* m_background_png_l{};
    Gdiplus::Image* m_background_png_s_compact{};
    Gdiplus::Image* m_background_png_l_compact{};
    int m_alpha{ 255 };     //Opacity, only effective when the background is PNG
    SkinSettingData m_setting_data;
    bool m_is_error{ false };
};
