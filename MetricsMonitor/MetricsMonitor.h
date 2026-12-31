
// MetricsMonitor.h : main header file for the PROJECT_NAME application
//

#pragma once

#ifndef __AFXWIN_H__
#error "Include 'stdafx.h' before including this file for PCH."
#endif

#include "resource.h"       // Main symbol
#include "Common.h"
#include "WinVersionHelper.h"
#include "SimpleXML.h"
#include "TaskbarDefaultStyle.h"
#include <map>
#include "OpenHardwareMonitor/OpenHardwareMonitorApi.h"
#include "PluginManager.h"
#include "Nullable.hpp"
#include "TaskBarDlgDrawCommon.h"
#include "DllFunctions.h"
#include "StrTable.h"
#include "PluginUpdateHelper.h"
#include "PluginInterface.h"

// CMetricsMonitorApp:
// For the implementation of this class, see MetricsMonitor.cpp
//


class CMetricsMonitorApp : public CWinApp, public IMetricsMonitor
{
public:
    //Various paths
    static CMetricsMonitorApp* self;
    wstring m_module_dir;       //Directory containing the application exe file
    wstring m_appdata_dir;
    wstring m_module_path;      //Path to the application exe file
    wstring m_module_path_reg;  //Path to the exe file written to the registry for auto-start (quoted if path contains spaces)
    wstring m_config_path;
    wstring m_history_traffic_path;
    wstring m_log_path;
    wstring m_skin_path;
    wstring m_system_dir;
    wstring m_config_dir;

    //The following data are defined as public members of the App class so they can be accessed from both the main dialog and taskbar window
    unsigned __int64 m_in_speed{};      //Download speed
    unsigned __int64 m_out_speed{};     //Upload speed
    int m_cpu_usage{ -1 };      //CPU usage
    int m_memory_usage{ -1 };   //Memory usage
    int m_used_memory{};    //Available physical memory (in KB)
    int m_total_memory{};   //Total physical memory (in KB)
    float m_cpu_temperature{ -1 };  //CPU temperature
    float m_cpu_freq{ -1 };  //CPU frequency
    float m_gpu_temperature{ -1 };  //GPU temperature
    float m_hdd_temperature{ -1 };  //Hard disk temperature
    float m_main_board_temperature{ -1 };    //Motherboard temperature
    int m_gpu_usage{ -1 };      //GPU utilization
    int m_hdd_usage{ -1 };      //Hard disk utilization

    unsigned __int64 m_today_up_traffic{};  //Upload traffic used today
    unsigned __int64 m_today_down_traffic{};    //Download traffic used today

    bool m_cannot_save_config_warning{ true };  //Indicates whether to show a prompt when settings cannot be saved
    bool m_cannot_save_global_config_warning{ true };   //Indicates whether to show a prompt when settings cannot be saved

    bool m_module_dir_writable{ true };         //Indicates whether the program directory is writable

    //Option settings data
    MainWndSettingData m_main_wnd_data;
    TaskBarSettingData m_taskbar_data;
    GeneralSettingData m_general_data;
    //Other settings data
    MainConfigData m_cfg_data;
    int m_notify_interval;      //Interval for showing notification messages
    bool m_debug_log{};
    bool m_taksbar_transparent_color_enable{};
    bool m_last_light_mode{};
    bool m_show_mouse_panetrate_tip{};  //Whether to show the prompt message when "Mouse click-through" is enabled.
    bool m_show_dot_net_notinstalled_tip{};

    //bool m_is_windows10_fall_creator;
    CWinVersionHelper m_win_version;        //Current Windows version

    HICON m_notify_icons[MAX_NOTIFY_ICON];

    CTaskbarDefaultStyle m_taskbar_default_style;
    CPluginManager m_plugins;
    CDllFunctions m_dll_functions;
    CStrTable m_str_table;
    CPluginUpdateHelper m_plugin_update;

    CMenu m_main_menu;          //Main window context menu
    CMenu m_main_menu_plugin;   //Context menu for right-clicking the plugin area in the main window
    CMenu m_main_menu_plugin_sub_menu;
    CMenu m_taskbar_menu;       //Taskbar window context menu
    CMenu m_taskbar_menu_plugin;    //Context menu for right-clicking the plugin area in the taskbar window
    CMenu m_taskbar_menu_plugin_sub_menu;

#ifndef WITHOUT_TEMPERATURE
    //Pointer to OpenHardwareMonitor interface
    std::shared_ptr<OpenHardwareMonitorApi::IOpenHardwareMonitor> m_pMonitor{};
#endif // !WITHOUT_TEMPERATURE

    CCriticalSection m_minitor_lib_critical;        //Critical section object for thread synchronization when accessing OpenHardwareMonitor
    //CCriticalSection m_lftable_critical;            //Critical section object for thread-safe access to LfTable2
    CLazyConstructable<class CTaskBarDlgDrawCommonSupport> m_d2d_taskbar_draw_common_support{}; // Global dependencies automatically initialized when using D2D rendering

public:
    CMetricsMonitorApp();

    void LoadLanguageConfig();
    void LoadConfig();
    void SaveConfig();
    void LoadPluginDisabledSettings();

    void LoadGlobalConfig();
    void SaveGlobalConfig();

    int DPI(int pixel);
    void DPI(CRect& rect);
    void DPIFromWindow(CWnd* pWnd);
    int GetDpi() const { return m_dpi; }
    void SetDPI(int dpi) { m_dpi = dpi; }

    void CheckUpdate(bool message);     //Check for updates; if message is true, display prompt dialogs during the check
    void CheckUpdateInThread(bool message); //Check for updates on a background thread
    //Thread function to check for updates on startup
    static UINT CheckUpdateThreadFunc(LPVOID lpParam);
    static UINT InitOpenHardwareMonitorLibThreadFunc(LPVOID lpParam);

    bool SetAutoRun(bool auto_run, bool task_scheduler);
    bool GetAutoRun(wstring* auto_run_path, bool task_scheduler);        //Check whether auto-run on boot is enabled; if so, write the auto-run path to auto_run_path

    bool SetAutoRunByRegistry(bool auto_run);       //Implement auto-start at boot via the registry
    bool SetAutoRunByTaskScheduler(bool auto_run);  //Implement auto-start at boot via Task Scheduler
    static bool IsUacEnabled();                     //Returns true when Windows UAC (EnableLUA) is enabled

    //Get system info text
    CString GetSystemInfoString();

    void InitMenuResourse();
    void ReloadMenusForLanguage();

    //Get an icon resource, automatically loading it if not yet loaded.
    //This function uses CMetricsMonitorApp::DPI, so it must be called after CMetricsMonitorApp::DPIFromWindow
    HICON GetMenuIcon(UINT id);

    void AutoSelectNotifyIcon();

    bool IsCheckingForUpdate() const { return m_checking_update; }      //Whether an update check is in progress

    void InitOpenHardwareLibInThread();     //Start a background thread to initialize OpenHardwareMonitor
    void UpdateOpenHardwareMonitorEnableState();    //Update hardware monitoring enable/disable state

    //void UpdateTaskbarWndMenu();      //Update taskbar window right-click menu
    bool IsForceShowNotifyIcon();       //Whether to force showing the notification area icon

    std::wstring GetPlauginTooltipInfo() const;
    bool IsTaksbarItemDisplayed(CommonDisplayItem item) const;

    void SendSettingsToPlugin();    //Send current option settings to all plugins

    //Update plugin submenu
    //plugin_cmd_start_index: starting menu index of plugin commands
    static void UpdatePluginMenu(CMenu* pMenu, ITMPlugin* plugin, int plugin_cmd_start_index);

    void CheckWindows11Taskbar();
    bool IsWindows11Taskbar() const { return m_is_windows11_taskbar; }

    bool DPIFromRect(const RECT& rect, UINT* out_dpi_x, UINT* out_dpi_y);

    virtual unsigned int GetThemeColor() const override;
    void SetThemeColor(COLORREF color);

private:
    //int m_no_multistart_warning_time{};       //Duration after boot during which the "Another instance is already running" warning is suppressed
    bool m_no_multistart_warning{};         //If false, never show the "another instance is already running" warning
    bool m_exit_when_start_by_restart_manager{ true };      //If the application was restarted by Windows Restart Manager, exit the application
    int m_dpi{ 96 };

    bool m_checking_update{ false };        //Whether an update check is in progress

    std::map<UINT, HICON> m_menu_icons;      //Menu icon resources; key is the icon resource ID, value is the icon handle

    ULONG_PTR m_gdiplusToken{};

    bool m_is_windows11_taskbar{ false };  //Whether it is a Windows11 taskbar
    COLORREF m_theme_color{};

// Override
public:
    virtual BOOL InitInstance();
    virtual int DoMessageBox(LPCTSTR lpszPrompt, UINT nType, UINT nIDPrompt) override;

    // Implementation

    DECLARE_MESSAGE_MAP()
    afx_msg void OnHelp();
    afx_msg void OnFrequentyAskedQuestions();
    afx_msg void OnUpdateLog();
    virtual int ExitInstance();

    // Inherited via IMetricsMonitor
private:
    virtual int GetAPIVersion() override;
    virtual const wchar_t* GetVersion() override;
    double GetMonitorValue(MonitorItem item) override;
    virtual const wchar_t* GetMonitorValueString(MonitorItem item, int is_main_window = false) override;
    virtual const wchar_t* GetStringRes(const wchar_t* key, const wchar_t* section) override;
public:
    void ShowNotifyMessage(const wchar_t* strMsg) override;
    unsigned short GetLanguageId() const override;
    const wchar_t* GetPluginConfigDir() const override;
    int GetDPI(DPIType type) const override;
    virtual void* GetMainWindowHwnd() override;
    virtual void* GetTaskbarWindowHwnd() override;
};

extern CMetricsMonitorApp theApp;
