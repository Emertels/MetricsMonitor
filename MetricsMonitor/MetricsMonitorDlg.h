
// MetricsMonitorDlg.h : header file
//

#pragma once
#pragma comment (lib, "iphlpapi.lib")

#include "NetworkInfoDlg.h"
#include "afxwin.h"
#include "StaticEx.h"
#include "Common.h"
#include "TaskBarDlg.h"
#include "SkinDlg.h"
#include "HistoryTrafficDlg.h"
#include "OptionsDlg.h"
#include "PictureStatic.h"
#include "IconSelectDlg.h"
#include "DrawCommon.h"
#include "IniHelper.h"
#include "LinkStatic.h"
#include "AdapterCommon.h"
#include "AboutDlg.h"
#include "PdhHardwareQuery/CPUUsage.h"
#include "PdhHardwareQuery/CpuFreq.h"
#include "PdhHardwareQuery/GpuUsage.h"
#include "PdhHardwareQuery/DiskUsage.h"
#include "HistoryTrafficFile.h"

// CMetricsMonitorDlg dialog
class CMetricsMonitorDlg : public CDialog
{
    // Constructor
public:
    CMetricsMonitorDlg(CWnd* pParent = NULL);   // Standard constructor
    ~CMetricsMonitorDlg();
    CTaskBarDlg* GetTaskbarWindow() const;

    static CMetricsMonitorDlg* Instance();

    // Dialog data
#ifdef AFX_DESIGN_TIME
    enum { IDD = IDD_METRICSMONITOR_DIALOG };
#endif

    const CSkinFile& GetCurSkin() const { return m_skin; }

    CPdhDiskUsage& GetPdhDiskUsageHelper() { return m_disk_usage_helper; }
    bool IsGetDiskUsageByPdh() const { return m_get_disk_usage_by_pdh; }

protected:
    virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support


// Implementation
protected:
    HICON m_hIcon;
    NOTIFYICONDATA m_ntIcon;    //Notification area icon
    CTaskBarDlg* m_tBarDlg{};     //Pointer to the taskbar window

    vector<NetWorkConection> m_connections; //Store all retrieved network connections to be displayed in the "Select Network Connection" menu
    MIB_IFTABLE* m_pIfTable;
    DWORD m_dwSize{};	//Size of m_pIfTable
    int m_connection_selected{ 0 }; //Index of the connection whose traffic is displayed
    unsigned __int64 m_in_bytes{};        //Current bytes received
    unsigned __int64 m_out_bytes{};   //Current bytes sent
    unsigned __int64 m_last_in_bytes{}; //Last received byte count
    unsigned __int64 m_last_out_bytes{};    //Last sent byte count

    CCPUUsage m_cpu_usage_helper;
    CPdhCpuFreq m_cpu_freq_helper;
    CPdhGPUUsage m_gpu_usage_helper;
    CPdhDiskUsage m_disk_usage_helper;

    bool m_get_disk_usage_by_pdh{};

    bool m_first_start{ true };     //Initially true; set to false after the timer starts for the first time

    // https://www.jianshu.com/p/9d4b68cdbd99
    struct Monitors
    {
        std::vector<MONITORINFO> monitorinfos;

        static BOOL CALLBACK MonitorEnum(HMONITOR hMon, HDC hdc, LPRECT lprcMonitor, LPARAM pData)
        {
            MONITORINFO iMonitor;
            iMonitor.cbSize = sizeof(MONITORINFO);
            GetMonitorInfo(hMon, &iMonitor);

            Monitors* pThis = reinterpret_cast<Monitors*>(pData);
            pThis->monitorinfos.push_back(iMonitor);
            return TRUE;
        }

        Monitors()
        {
            EnumDisplayMonitors(0, 0, MonitorEnum, (LPARAM)this);
        }
    };

    //CRect m_screen_rect;        //Screen bounds (excluding taskbar)
    vector<CRect> m_screen_rects;       //Bounds of all screens (excluding taskbar)
    vector<CRect> m_last_screen_rects;       //Previous bounds of all screens (excluding taskbar)
    CSize m_screen_size;        //Screen size (including taskbar)
    CSkinFile m_skin;
    CommonDisplayItem m_clicked_item;           //Item clicked by the mouse

    int m_restart_cnt{ -1 };    //Reinitialization count
    unsigned int m_timer_cnt{};     //Timer tick count (seconds elapsed since program startup)
    unsigned int m_taskbar_timer_cnt{0}; //Timer trigger count for TaskBarDlg (seconds since program startup)
    unsigned int m_monitor_time_cnt{};
    int m_zero_speed_cnt{}; //Increments when no network speed can be detected
    int m_insert_to_taskbar_cnt{};  //Counts attempts to embed into the taskbar
    int m_cannot_insert_to_task_bar_warning{ true };   //Indicates whether to show a prompt when unable to embed into the taskbar

    static unsigned int m_WM_TASKBARCREATED;    //Taskbar restart message

    int m_skin_selected{};      //Selected skin index

    SYSTEMTIME m_start_time;    //Time when the application started
    CHistoryTrafficFile m_history_traffic{ theApp.m_history_traffic_path }; //Store historical traffic

    CToolTipCtrl m_tool_tips;

    bool m_connection_change_flag{ false };     //Set to true if IniConnection() has been executed
    bool m_is_foreground_fullscreen{ false };   //Indicates whether the foreground window is displayed globally
    bool m_menu_popuped{ false };               //Indicates whether a popup menu is currently open

    HDC m_desktop_dc;

    string m_connection_name_preferd{ theApp.m_cfg_data.m_connection_name };          //Store the network connection name manually selected by the user

    void DoMonitorAcquisition();    //Fetch monitoring info once
    static UINT MonitorThreadCallback(LPVOID dwUser);   //Thread function for fetching monitoring info
    bool m_monitor_data_required{ false };          //Flag indicating monitoring data needs to be fetched in the thread; set to true when needed and false once fetched
    bool m_is_thread_exit{ false }; //Thread exit flag
    CEvent m_threadExitEvent;       //Used to notify the main thread that the worker thread has exited
public:
    void ExitMonitorThread();       //Stop monitoring thread

protected:
    CString GetMouseTipsInfo();     //Get tooltip info
    void SetTransparency();         //Set window transparency according to m_transparency
    void SetTransparency(int transparency);
public:
    void SetAlwaysOnTop();          //Set window topmost state according to m_always_on_top
protected:
    void SetMousePenetrate();       //Set mouse click-through state according to m_mouse_penetrate
    POINT CalculateWindowMoveOffset(CRect rect, bool screen_changed);  //Calculate offset to move the window back on screen when outside the screen bounds
public:
    void CheckWindowPos(bool screen_changed = false);          //Test window position; if off-screen, move it fully onto the screen and return the new position
    void MoveToDefaultCorner();     //Position main widget at bottom-right of work area with ~1 cm margin (38 px at 96 DPI)
protected:
    void GetScreenSize();           //Get screen size

    void AutoSelect();
    //void UpdateConnections();
    //Auto select connection
public:
    void IniConnection();   //Initialize connection
protected:

    MIB_IFROW GetConnectIfTable(int connection_index);    //Get MIB_IFROW object for the currently selected network connection; connection_index is the index in m_connections
    NetWorkConection GetConnection(int connection_index); //Get NetWorkConection object for the currently selected network connection; connection_index is the index in m_connections

    void IniConnectionMenu(CMenu* pMenu);   //Initialize the "Select Network Connection" menu
    void IniTaskBarConnectionMenu();        //Initialize the "Select Network Connection" menu of the taskbar window
    void SetConnectionMenuState(CMenu* pMenu);      //Set selected item in the "Select Network Connection" menu

    void AddNotifyIcon();       //Add notification area icon
    void DeleteNotifyIcon();
public:
    void CloseTaskBarWnd(); //Close the taskbar window
    void OpenTaskBarWnd();  //Open taskbar window
    void ShowNotifyTip(const wchar_t* title, const wchar_t* message);       //Show notification area tooltip
    void RefreshLanguageLive();
    size_t DeleteHistoryTrafficDates(const std::vector<std::tuple<int, int, int>>& dates);
    void LoadHistoryTraffic();
    void SetNotifyIconVisibleLive(bool visible);
protected:
    void UpdateNotifyIconTip();     //Update notification area icon tooltip

    void SaveHistoryTraffic();        // Incremental save: only update the first line and today's record
    void SaveHistoryTrafficFull();    // Full save, used on exit to ensure all data is persisted
    void BackupHistoryTrafficFile();

    void _OnOptions(int tab, CWnd* pParent);   //Handler to open the "Options" dialog; tab: tab to switch to on open

    void ApplySettings(COptionsDlg& optionsDlg);

    bool LoadSkinLayout();      //Get layout data from the current skin

public:
    void SetItemPosition();     //Set positions of the 4 displayed items
    void LoadBackGroundImage();
    void SetTextFont();
    bool IsTaskbarWndValid() const;
protected:

    void TaskbarShowHideItem(DisplayItem type);

    //Determine which display item's region contains a point and save it to m_clicked_item
    void CheckClickedItem(CPoint point);

public:
    //Apply a skin
    void ApplySkin(int skin_index, bool save_config = true);
    void CheckScheduledSkin(bool forceNow = false);
    void ApplyNotifyIconSelection(int icon_idx);
    void ApplyMetricLabelMode(bool save_config);
    afx_msg void OnToggleCompactText();

    //void ApplySettings();
    bool IsTemperatureNeeded() const;       //Determine whether to display temperature info

protected:
    // Generated message map functions
    virtual BOOL OnInitDialog();
    //  afx_msg void OnPaint();
    afx_msg HCURSOR OnQueryDragIcon();
    DECLARE_MESSAGE_MAP()
public:
    //  afx_msg LRESULT OnNcHitTest(CPoint point);
    afx_msg void OnTimer(UINT_PTR nIDEvent);
    //  afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
    afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
    afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
    afx_msg void OnNetworkInfo();
    afx_msg void OnAlwaysOnTop();
    afx_msg void OnTransparency100();
    afx_msg void OnTransparency80();
    afx_msg void OnTransparency60();
    afx_msg void OnTransparency40();
    afx_msg void OnClose();
    virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
    afx_msg void OnInitMenu(CMenu* pMenu);
    virtual BOOL PreTranslateMessage(MSG* pMsg);
    afx_msg void OnLockWindowPos();
    afx_msg void OnMove(int x, int y);
protected:
    afx_msg LRESULT OnNotifyIcon(WPARAM wParam, LPARAM lParam);
public:
    afx_msg void OnShowNotifyIcon();
    afx_msg void OnDestroy();
    afx_msg void OnShowCpuMemory();
    afx_msg void OnMousePenetrate();
    //afx_msg void OnTextColor();
    afx_msg void OnShowTaskBarWnd();
    afx_msg void OnAppAbout();
    afx_msg void OnShowCpuMemory2();
    afx_msg void OnShowMainWnd();
    afx_msg void OnChangeSkin();
    afx_msg LRESULT OnTaskBarCreated(WPARAM wParam, LPARAM lParam);
    //afx_msg void OnSetFont();
    afx_msg void OnTrafficHistory();
    afx_msg void OnMouseMove(UINT nFlags, CPoint point);
    afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
    afx_msg void OnOptions();
    afx_msg void OnOptions2();
protected:
    afx_msg LRESULT OnExitmenuloop(WPARAM wParam, LPARAM lParam);
public:
    afx_msg void OnChangeNotifyIcon();
    afx_msg void OnAlowOutOfBorder();
    afx_msg void OnCheckUpdate();
protected:
    afx_msg LRESULT OnTaskbarMenuPopedUp(WPARAM wParam, LPARAM lParam);
public:
    afx_msg void OnShowNetSpeed();
    afx_msg BOOL OnQueryEndSession();
    afx_msg void OnPaint();
protected:
    afx_msg LRESULT OnDpichanged(WPARAM wParam, LPARAM lParam);
    afx_msg LRESULT OnTaskbarWndClosed(WPARAM wParam, LPARAM lParam);
    afx_msg LRESULT OnMonitorInfoUpdated(WPARAM wParam, LPARAM lParam);
    afx_msg LRESULT OnDisplaychange(WPARAM wParam, LPARAM lParam);
    afx_msg LRESULT OnReopenTaksbarWnd(WPARAM wParam, LPARAM lParam);
public:
    afx_msg void OnExitSizeMove();
    afx_msg void OnPluginManage();
    afx_msg void OnOpenTaskManager();
protected:
    afx_msg LRESULT OnSettingsApplied(WPARAM wParam, LPARAM lParam);
public:
    static void SyncTaskbarMetricDialogsOrder(const std::vector<int>& order);
    static void HighlightTaskbarMetricColor(CommonDisplayItem item);
    static void HighlightTaskbarMetricRow(CommonDisplayItem item, HWND sourceWnd);
    static void HighlightWidgetMetricRow(CommonDisplayItem item, HWND sourceWnd);
    static bool IsTaskbarMetricInUse(const CommonDisplayItem& item);
    static bool IsWidgetMetricInUse(const CommonDisplayItem& item);
    static void RefreshMetricActiveDots(bool is_desktop);
    static SIZE ApplyPairedMetricDialogSize(HWND hWnd, bool is_desktop, int rowCount);
    afx_msg void OnDisplaySettings();
    afx_msg void OnOpenMainDisplaySettings();
    afx_msg void OnOpenTaskbarTextSettings();
    afx_msg void OnOpenMainTextSettings();
    afx_msg void OnOpenMainColorSettings();
    afx_msg void OnOpenTaskbarColorSettings();
    afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
    afx_msg void OnRefreshConnectionList();
protected:
    afx_msg LRESULT OnTabletQuerysystemgesturestatus(WPARAM wParam, LPARAM lParam);
    afx_msg LRESULT OnOpenUpdateDlg(WPARAM wParam, LPARAM lParam);
public:
    void SetOpacityLive(int transparency, bool save_config = true);
    void SetWidgetTooltipOpacityLive(int opacityPct, bool save_config = true);
    void ResetWidgetPositionLive();
    afx_msg void OnPluginOptions();
    afx_msg void OnPluginDetail();
    afx_msg void OnPluginOptionsTaksbar();
    afx_msg void OnPluginDetailTaksbar();
    afx_msg UINT OnPowerBroadcast(UINT nPowerEvent, LPARAM nEventData);
    afx_msg void OnColorizationColorChanged(DWORD dwColorizationColor, BOOL bOpacity);
};
