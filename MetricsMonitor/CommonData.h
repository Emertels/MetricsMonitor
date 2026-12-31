//This file contains global struct and enum definitions
#pragma once
#include "stdafx.h"
#include "TaskbarItemOrderHelper.h"

struct Date
{
    int year{};
    int month{};
    int day{};

    int week() const;       //Week number of the year for this date

    //Compare the dates of two HistoryTraffic objects; return true if a's time is later than b's
    static bool DateGreater(const Date& a, const Date& b);

    //Check whether the dates of two HistoryTraffic objects are equal
    static bool DateEqual(const Date& a, const Date& b);

};

//Store historical traffic for a given day
struct HistoryTraffic : public Date
{
    //Traffic used today (in KB)
    unsigned __int64 up_kBytes{};
    unsigned __int64 down_kBytes{};
    bool mixed{ true };     //True if upload and download traffic are not tracked separately

    unsigned __int64 kBytes() const;

};

//Colors used in traffic history statistics to indicate traffic in different ranges
#define TRAFFIC_COLOR_BLUE RGB(0, 183, 238)
#define TRAFFIC_COLOR_GREEN RGB(128, 194, 105)
#define TRAFFIC_COLOR_YELLOE RGB(255, 216, 58)
#define TRAFFIC_COLOR_RED RGB(255, 95, 74)
#define TRAFFIC_COLOR_DARK_RED RGB(166, 19, 0)

//Network speed unit
enum class SpeedUnit
{
    AUTO,       //Auto
    KBPS,       //KB/s
    MBPS        //MB/s
};


//Hardware monitoring items
enum HardwareItem
{
    HI_CPU = 1 << 0,        //CPU
    HI_GPU = 1 << 1,        //GPU
    HI_HDD = 1 << 2,        //Hard disk
    HI_MBD = 1 << 3         //Motherboard
};

#define DEF_CH L'\"'        //Characters added before and after strings when writing to and reading from ini files
struct DispStrings      //Displayed text
{
private:
    std::map<CommonDisplayItem, wstring> map_str;

public:
    //Get a display text
    wstring& Get(CommonDisplayItem item);
    const wstring& GetConst(CommonDisplayItem item) const;

    const std::map<CommonDisplayItem, wstring>& GetAllItems() const;

    bool operator==(const DispStrings& disp_str) const;

    //Load display text for a plugin item
    void Load(const std::wstring& plugin_id, const std::wstring& disp_str);

    //Whether it is invalid
    bool IsInvalid() const;
};

//Window mouse double-click action
enum class DoubleClickAction
{
    CONNECTION_INFO,    //Connection details
    HISTORY_TRAFFIC,    //Traffic history statistics
    SHOW_MORE_INFO,     //Show more info
    OPTIONS,            //Option settings
    TASK_MANAGER,       //Task Manager
    SEPCIFIC_APP,       //Specified application
    CHANGE_SKIN,        //Change skin
    NONE                //Do not perform any action
};

//Color mode
enum class ColorMode
{
    Default, //Default color
    Light   //Light
};

//Convert font size to lfHeight in the LOGFONT structure
inline int FontSizeToLfHeight(int font_size, int dpi = 0)
{
    if (dpi == 0)
    {
        HDC hDC = ::GetDC(HWND_DESKTOP);
        dpi = GetDeviceCaps(hDC, LOGPIXELSY);
        ::ReleaseDC(HWND_DESKTOP, hDC);
    }
    int lfHeight = -MulDiv(font_size, dpi, 72);
    return lfHeight;
}

//Font
struct FontInfo
{
    CString name;       //Font name
    int size{ 10 };     //Font size (default 10 for both Widget and Taskbar)
    bool bold{};        //Bold
    bool italic{};      //Italic
    bool underline{};   //Underline
    bool strike_out{};  //Strikethrough

    bool operator==(const FontInfo& a) const;

    //Create a CFont object
    void Create(CFont& font, int dpi = 0) const
    {
        font.CreateFont(
            FontSizeToLfHeight(size, dpi), // nHeight
            0, // nWidth
            0, // nEscapement
            0, // nOrientation
            (bold ? FW_BOLD : FW_NORMAL), // nWeight
            italic, // bItalic
            underline, // bUnderline
            strike_out, // cStrikeOut
            DEFAULT_CHARSET, // nCharSet
            OUT_DEFAULT_PRECIS, // nOutPrecision
            CLIP_DEFAULT_PRECIS, // nClipPrecision
            CLEARTYPE_QUALITY, // nQuality
            DEFAULT_PITCH | FF_SWISS, // nPitchAndFamily
            name);
    }
};

//Display mode in the traffic history statistics list view
enum class HistoryTrafficViewType
{
    HV_DAY,         //Day view
    HV_WEEK,        //Week view
    HV_MONTH,          //Month view
    HV_QUARTER,     //Quarter view
    HV_YEAR            //Year view
};

struct StringSet
{
public:
    bool Contains(const std::wstring& str) const;
    void SetStrContained(const std::wstring& str, bool contained);
    void FromString(const std::wstring& str);
    std::wstring ToString() const;
    void FromVector(const std::vector<std::wstring>& vec);
    std::vector<std::wstring> ToVector() const;
    std::set<std::wstring>& data();
private:
    std::set<std::wstring> string_set;
};

struct LanguageInfo
{
    wstring display_name;           // String shown in the language selection dropdown menu
    wstring bcp_47;                 // BCP-47 code
    wstring default_font_name;      // Default font
    wstring translator;
    wstring translator_url;
    WORD language_id{};

    bool operator==(const LanguageInfo& another) const;
    wstring toConfigString() const;
    void fromConfigString(const wstring& config_str);
    bool isEmpty() const;
};

//Option settings data
struct MainConfigData
{
    int m_transparency{ 80 };           //Window transparency
    int m_widget_tooltip_opacity{ 90 }; // Independent Desktop Widget hover tooltip opacity (10..100)
    bool m_show_more_info{ true };      //Show more info (default: full widget including temperatures)
    bool m_show_task_bar_wnd{ true };   //Show taskbar window by default
    bool m_hide_main_window;            //Hide main window
    //bool m_tbar_show_cpu_memory;      //Show CPU and memory usage in the taskbar window

    int m_position_x;   //Window position x coordinate
    int m_position_y;   //Window position y coordinate
    int m_widget_default_corner{ 0 };   // 0: bottom-right, 1: bottom-left, 2: top-right, 3: top-left
    int m_widget_corner_margin_mm{ 15 }; // Default margin from screen edge/taskbar (5..25 mm = 0.5..2.5 cm, default 15 mm = 1.5 cm)
    DisplayItemSet m_widget_hidden_items; // Independent Desktop Widget hidden built-in items (default: temperatures hidden)

    static DisplayItemSet GetDefaultWidgetHiddenItems()
    {
        DisplayItemSet s;
#ifndef WITHOUT_TEMPERATURE
        s.Add(TDI_CPU_TEMP);
        s.Add(TDI_GPU_TEMP);
        s.Add(TDI_HDD_TEMP);
        s.Add(TDI_MAIN_BOARD_TEMP);
#endif
        return s;
    }
    std::vector<int> m_widget_item_order; // Independent Desktop Widget built-in metric order (empty = canonical skin order)

    bool m_auto_select{ false };    //Auto select connection
    bool m_select_all{ false };     //Sum network speeds across all connections
    string m_connection_name;      //Name of the currently selected network

    wstring m_skin_name;            //Selected skin name

    bool skin_auto_adapt{ true };   //Automatically switch skin based on dark/light mode
    wstring skin_name_light_mode{ L"Skin 01 (Blue)" };      //Skin name for light mode
    wstring skin_name_dark_mode{ L"Skin 00 (Default)" };    //Skin name for dark mode
    bool skin_schedule_enable{ false };     //Automatically switch dark/light skin by time of day
    wstring skin_schedule_dark_skin{ L"Skin 00 (Default)" };    //Skin name for scheduled slot 1
    wstring skin_schedule_light_skin{ L"Skin 01 (Blue)" };      //Skin name for scheduled slot 2
    int skin_schedule_dark_hour{ 18 };      //Hour (0..23) when scheduled slot 1 starts
    int skin_schedule_dark_min{ 0 };        //Minute (0 or 30) when scheduled slot 1 starts
    int skin_schedule_light_hour{ 6 };      //Hour (0..23) when scheduled slot 2 starts
    int skin_schedule_light_min{ 0 };       //Minute (0 or 30) when scheduled slot 2 starts

    int m_dft_notify_icon = 0;      //Default notification icon (used to distinguish win10 dark and light modes)
    int m_notify_icon_selected{};   //Notification area icon to display
    bool m_notify_icon_auto_adapt{ false }; //Whether the notification area icon automatically adapts to Win10 light/dark mode

    //bool m_show_internet_ip{ false };     //Whether to show external IP address in the "Connection Details" dialog
    bool m_use_log_scale{ false };          //Whether to use a logarithmic scale when drawing bars for historical traffic values in the "History Traffic Statistics" dialog
    HistoryTrafficViewType m_view_type{};
    bool m_sunday_first{ true };            //Whether to treat Sunday as the first day of the week
    bool m_history_oldest_first{ false };   //Default false = newest first in Traffic History list
    int m_history_sort_col{ 0 };            //0=Date, 1=Upload, 2=Download, 3=Total Traffic
    bool m_history_sort_asc{ false };       //false=descending (largest/newest first), true=ascending
    int m_history_hidden_cols{ 0 };         //Bitmask: bit0=Date, bit1=Upload, bit2=Download, bit3=Total, bit4=Chart
    StringSet plugin_disabled;      //Disabled plugins

};

//Memory display mode
enum class MemoryDisplay
{
    USAGE_PERCENTAGE,       //Percentage used
    MEMORY_USED,            //Used memory
    MEMORY_AVAILABLE        //Available memory
};

//Data saved separately for each skin
struct SkinSettingData
{
    FontInfo font;          //Font
    DispStrings disp_str;   //Displayed text
    std::map<CommonDisplayItem, COLORREF> text_colors{};       //Label color (also legacy single color)
    std::map<CommonDisplayItem, COLORREF> text_value_colors{}; //Value color (defaults to label color when absent)
    bool specify_each_item_color{};

    bool IsEmpty() const;
    bool operator==(const SkinSettingData& a) const;
};

//Common data shared by "Main Window Settings" and "Taskbar Window Settings" in options (do not instantiate this struct directly)
struct PublicSettingData
{
    bool specify_each_item_color{ false };      //Whether to specify a color for each item
    FontInfo font;          //Font
    DispStrings disp_str;   //Displayed text
    bool speed_short_mode{ false };     //Compact network speed display mode (fewer decimal places, omit "B" in unit)
    bool separate_value_unit_with_space{ true };    //Separate network speed value and unit with a space
    bool show_tool_tip{ true };         //Show tooltip
    int tooltip_opacity{ 90 };          // Independent Taskbar hover tooltip opacity (10..100)
    int back_opacity{ 100 };            // Taskbar background color opacity (0..100, default 100% solid)
    MemoryDisplay memory_display{ MemoryDisplay::USAGE_PERCENTAGE };    //Memory display mode

    bool unit_byte{ true };             //Use bytes (B) instead of bits (b) as the unit
    SpeedUnit speed_unit;       //Network speed unit
    bool hide_unit;         //Hide unit
    bool hide_percent;      //Hide percent sign
    DoubleClickAction double_click_action;      //Mouse double-click action
    wstring double_click_exe;   //Program path to open when mouse double-click action is set to open a specified application
};

//#define MAIN_WND_COLOR_NUM 9      // Number of main window colors
//Data for "Main Window Settings" in options
struct MainWndSettingData : public PublicSettingData
{
    std::map<CommonDisplayItem, COLORREF> text_colors{};       //Label color (also legacy single color)
    std::map<CommonDisplayItem, COLORREF> text_value_colors{}; //Value color (defaults to label color when absent)
    bool swap_up_down{ false };     //Swap upload and download display positions
    bool hide_main_wnd_when_fullscreen;     //Hide floating window when a program runs in fullscreen
    bool m_always_on_top{ false };      //Window topmost (default: off)
    bool m_lock_window_pos{ false };    //Lock window position
    bool m_mouse_penetrate{ false };    //Mouse click-through
    bool m_alow_out_of_border{ false };     //Whether to allow the floating window to extend beyond screen bounds

    void FormSkinSettingData(const SkinSettingData& sking_setting_data);
    SkinSettingData ToSkinSettingData() const;
};

//#define TASKBAR_COLOR_NUM 18      // Number of taskbar window colors

struct TaskbarItemColor //Color of each item in the taskbar window
{
    COLORREF label{};   //Label color
    COLORREF value{};   //Value color

    bool operator==(const TaskbarItemColor& item) const
    {
        return label == item.label && value == item.value;
    }
};

//Data for "Taskbar Window Settings" in options
struct TaskBarSettingData : public PublicSettingData
{
    COLORREF  back_color{ RGB(0, 0, 0) };   //Background color
    COLORREF transparent_color{ RGB(0, 0, 0) };     //Transparent color
    COLORREF status_bar_color{ RGB(0, 0, 0) };      // CPU/memory status bar color
    std::map<CommonDisplayItem, TaskbarItemColor> text_colors{};    //Text color
    int dft_back_color = 0;                         //Default background color
    int dft_transparent_color = 0;                  //Default transparent color
    int dft_status_bar_color = 0x005A5A5A;          //Default CPU/memory status bar color
    int dft_text_colors = 0x00ffffffU;              //Default text color

    bool auto_adapt_light_theme{ false };           // Permanently disabled (dark-only mode)
    int dark_default_style{ 0 };                    //Preset scheme used for dark theme
    int light_default_style{ -1 };                  //Preset scheme used for light theme
    bool auto_set_background_color{ false };        // Permanently disabled
    bool auto_save_taskbar_color_settings_to_preset{};    //When "Auto-adapt to Windows10 dark/light theme" is enabled, whether to auto-save color setting changes to the corresponding preset
    bool IsTaskbarTransparent() const;
    void SetTaskabrTransparent(bool transparent);

    CTaskbarItemOrderHelper item_order;
    DisplayItemSet display_item{ TDI_UP, TDI_DOWN, TDI_CPU, TDI_MEMORY, TDI_GPU_USAGE };      //Items displayed in the taskbar window (temperatures off by default)
    StringSet plugin_display_item;                  //Plugin items displayed in the taskbar window

    bool show_taskbar_wnd_in_secondary_display{ false };    //Whether to show the taskbar window on secondary monitors
    int secondary_display_index{};      //Index of the secondary monitor on which to display the taskbar window
    bool value_right_align{ false };    //Whether to right-align values
    int digits_number{ 4 };             //Number of data bits
    bool horizontal_arrange{ true };    //Horizontal layout
    bool show_status_bar{ false };       //Show CPU/memory status bar
    bool tbar_wnd_on_left{ false };     //If true, show the taskbar window on the left (or top) side of the taskbar
    bool tbar_wnd_snap{ false };     	//If true, dock the taskbar window near the center taskbar on Win11; otherwise place it near the edge
    bool cm_graph_type{ false };        //If false, use the default bar chart for usage; if true, use a scrolling graph
    bool show_graph_dashed_box{ true }; //Show dashed frame for usage graph

    int item_space{};                   //Item spacing
    int vertical_margin{};              //Vertical item spacing
    int window_offset_top{};            //Top margin of the taskbar window
    int window_offset_left{};           //Left margin of the taskbar window
    void ValidItemSpace();
    void ValidVerticalMargin();
    void ValidWindowOffsetTop();
    void ValidWindowOffsetLeft();
    bool avoid_overlap_with_widgets{ false };   //Avoid overlapping with widgets on the right
    int taskbar_left_space_win11{};         //On Windows11, width of taskbar widgets
    int taskbar_right_space_win11{};        //On Windows11, distance from the taskbar window to the right edge of the taskbar (only used when TrayNotifyWnd position cannot be obtained)

    bool show_netspeed_figure{ false };     //Whether to show the network speed graph
    int netspeed_figure_max_value;          //Max value of network speed graph
    int netspeed_figure_max_value_unit{};   //Unit for max value of network speed graph (0: KB, 1: MB)
    unsigned __int64 GetNetspeedFigureMaxValueInBytes() const;  //Get max value of network speed graph (in bytes)
    bool graph_color_following_system{ false }; //Usage graph color follows the system accent color
    COLORREF GetUsageGraphColor() const;    //Get usage graph color

    bool disable_d2d{ false };//Whether to disable d2d drawing
    DWORD update_layered_window_error_code{0}; // Error code when UpdateLayeredWindowIndirect fails during D2D1 rendering; reset to 0 when the taskbar window closes
    bool enable_colorful_emoji{ true };       //Whether to show color emoji

    bool is_windows_web_experience_detected{ false }; //Whether Windows Web Experience widget installation info is detected
};

//Data for "General Settings" in options
struct GeneralSettingData
{
    bool check_update_when_start{ true };
    int update_source{};                    //Update source. 0: GitHub; 1: Gitee
    bool auto_run{ false };
    bool auto_run_by_task_scheduler{ false };   //Whether to enable auto-start at boot via Task Scheduler
    bool show_notify_icon{ true };    //Show notification area icon
//Notification message
    bool traffic_tip_enable{ false };       //Whether to enable traffic limit alert
    int traffic_tip_value;                  //Traffic threshold for notification
    int traffic_tip_unit{};                 //Unit for traffic notification threshold (0: MB, 1: GB)

    struct NotifyTipSettings        //Settings for popping up notifications when exceeding a threshold
    {
        bool enable;                //Whether to enable notifications
        int tip_value;              //Threshold for showing notification
    };
    NotifyTipSettings memory_usage_tip;     //Memory usage exceeded prompt
    NotifyTipSettings cpu_temp_tip;         //CPU temperature exceeded alert
    NotifyTipSettings gpu_temp_tip;         //GPU temperature limit alert
    NotifyTipSettings hdd_temp_tip;         //Hard disk temperature exceeded prompt
    NotifyTipSettings mainboard_temp_tip;   //Motherboard temperature exceeded alert


    //Language
    LanguageInfo language;

    bool show_all_interface{ true };

    //CPU usage retrieval method
    enum CpuUsageAcquireMethod
    {
        CA_CPU_TIME,    //Usage time
        CA_PDH         //Performance counter
    };
    CpuUsageAcquireMethod cpu_usage_acquire_method{};  //Method for getting CPU usage

    bool portable_mode{ true };         //Portable mode: if true, all program data is saved in the exe directory; otherwise saved in Appdata\Roaming
    int monitor_time_span{ 1000 };    //Monitoring interval

    std::wstring hard_disk_name;        //Name of the disk to monitor
    bool close_button_exits_app{ false }; // false: close Options back to system tray (default); true: exit app
    bool abbreviate_metric_names{ true };           // true: compact abbreviations (default); false: full metric names
    bool abbreviate_taskbar_metric_names{ true };   // true: compact taskbar metric labels (default); false: full names
    // Scheduled full-interface .env backup settings
    bool backup_auto_enable{ true };
    int backup_interval_days{ 7 };
    int backup_time_hour{ 12 };
    int backup_time_min{ 0 };
    int backup_max_count{ 10 };
    bool backup_sort_newest_first{ true };
    bool backup_scope_main{ true };
    bool backup_scope_taskbar{ true };
    bool backup_scope_general{ true };
    bool backup_scope_history{ true };
    __int64 backup_last_run_unix{ 0 };
    std::wstring cpu_core_name;         //Name of the CPU core to monitor

    unsigned int hardware_monitor_item{ HI_CPU | HI_GPU | HI_HDD | HI_MBD };   //Which hardware components to monitor (default: all 4 enabled via bundled LHM 0.9.6.0)
    bool IsHardwareEnable(HardwareItem item_type) const
    {
        return hardware_monitor_item & item_type;
    }
    void SetHardwareEnable(HardwareItem item_type, bool enable)
    {
        if (enable)
            hardware_monitor_item |= item_type;
        else
            hardware_monitor_item &= ~item_type;
    }

    StringSet connections_hide;     //Stores which networks are hidden from the "Select network connection" submenu
};

//Define valid maximum and minimum monitoring intervals
#define MONITOR_TIME_SPAN_MIN 200
#define MONITOR_TIME_SPAN_MAX 30000

//Pass a bool reference to the constructor; set it to true on construction and false on destruction
class CFlagLocker
{
public:
    CFlagLocker(bool& flag)
        : m_flag(flag)
    {
        m_flag = true;
    }

    ~CFlagLocker()
    {
        m_flag = false;
    }

private:
    bool& m_flag;
};
