
// MetricsMonitorDlg.cpp : implementation file
//

#include "stdafx.h"
#include "MetricsMonitor.h"
#include "MetricsMonitorDlg.h"
#include "afxdialogex.h"
#include "Test.h"
#include "PluginManagerDlg.h"
#include "SetItemOrderDlg.h"
#include "WindowsSettingHelper.h"
#include "PluginInfoDlg.h"
#include "WIC.h"
#include "SupportedRenderEnums.h"
#include "ClassicalTaskbarDlg.h"
#include "Win11TaskbarDlg.h"
#include "WineTaskbarDlg.h"
#include "TaskbarHelper.h"
#include "SkinManager.h"
#include "DarkModeHelper.h"
#include "LocalizedExtras.h"
#include "SkinDlg.h"
#include "TaskbarColorDlg.h"
#include "DisplayTextSettingDlg.h"
#include "BackupManager.h"
#include "BackupDlg.h"
#include "UpdateDlg.h"
#include "WidgetDisplayItemsDlg.h"
#include "UnifiedMetricsDlg.h"
#include "DarkColorDlg.h"
#include "DarkFontDlg.h"
#include "SkinScheduleSettingDlg.h"

namespace
{
    constexpr UINT ID_TOGGLE_COMPACT_TEXT = 0x7710;
    constexpr UINT ID_OPACITY_STEP_BASE = 0x7720; // 0x7720 = 10%, ..., 0x7729 = 100%
    constexpr UINT ID_WIDGET_TIP_OPACITY_BASE = 0x7730; // 10 steps: 10, 20, ..., 90, 100
    constexpr int kTipOpacitySteps[10] = { 10, 20, 30, 40, 50, 60, 70, 80, 90, 100 };
    constexpr UINT ID_OPEN_TASKBAR_TEXT_SETTINGS = 0x7712;
    constexpr UINT ID_OPEN_MAIN_TEXT_SETTINGS = 0x7713;
    constexpr UINT ID_OPEN_TASKBAR_COLOR_SETTINGS = 0x7714;
    constexpr UINT ID_OPEN_MAIN_DISPLAY_SETTINGS = 0x7715;
    constexpr UINT ID_OPEN_MAIN_COLOR_SETTINGS = 0x7716;
    constexpr UINT ID_TRAY_OPEN_BACKUP = 0x7740;
    constexpr UINT ID_TRAY_OPEN_CONFIG_DIR = 0x7741;
}

#ifdef _DEBUG
#define new DEBUG_NEW
#endif



// CMetricsMonitorDlg dialog

//Static member initialization
unsigned int CMetricsMonitorDlg::m_WM_TASKBARCREATED{ ::RegisterWindowMessage(_T("TaskbarCreated")) };  //Register message for taskbar creation

CMetricsMonitorDlg::CMetricsMonitorDlg(CWnd* pParent /*=NULL*/)
    : CDialog(IDD_METRICSMONITOR_DIALOG, pParent)
{
    m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
    m_desktop_dc = ::GetDC(NULL);
}

CMetricsMonitorDlg::~CMetricsMonitorDlg()
{
    free(m_pIfTable);

    if (m_tBarDlg != nullptr)
    {
        delete m_tBarDlg;
        m_tBarDlg = nullptr;
    }

    ::ReleaseDC(NULL, m_desktop_dc);

    // Destroy notify area icon handles loaded via LoadImage in OnInitDialog
    // LoadImage creates a copy of the icon resource; each must be freed with DestroyIcon
    for (int i = 0; i < MAX_NOTIFY_ICON; i++)
    {
        if (theApp.m_notify_icons[i] != NULL)
        {
            ::DestroyIcon(theApp.m_notify_icons[i]);
            theApp.m_notify_icons[i] = NULL;
        }
    }
}

CTaskBarDlg* CMetricsMonitorDlg::GetTaskbarWindow() const
{
    if (IsTaskbarWndValid())
        return m_tBarDlg;
    else
        return nullptr;
}

CMetricsMonitorDlg* CMetricsMonitorDlg::Instance()
{
    return dynamic_cast<CMetricsMonitorDlg*>(theApp.m_pMainWnd);
}

void CMetricsMonitorDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialog::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CMetricsMonitorDlg, CDialog)
    ON_WM_QUERYDRAGICON()
    ON_WM_TIMER()
    ON_WM_RBUTTONUP()
    ON_WM_LBUTTONDOWN()
    ON_COMMAND(ID_NETWORK_INFO, &CMetricsMonitorDlg::OnNetworkInfo)
    ON_COMMAND(ID_ALWAYS_ON_TOP, &CMetricsMonitorDlg::OnAlwaysOnTop)
    ON_WM_INITMENUPOPUP()
    ON_COMMAND(ID_TRANSPARENCY_100, &CMetricsMonitorDlg::OnTransparency100)
    ON_COMMAND(ID_TRANSPARENCY_80, &CMetricsMonitorDlg::OnTransparency80)
    ON_COMMAND(ID_TRANSPARENCY_60, &CMetricsMonitorDlg::OnTransparency60)
    ON_COMMAND(ID_TRANSPARENCY_40, &CMetricsMonitorDlg::OnTransparency40)
    ON_WM_CLOSE()
    ON_WM_INITMENU()
    ON_COMMAND(ID_LOCK_WINDOW_POS, &CMetricsMonitorDlg::OnLockWindowPos)
    ON_WM_MOVE()
    ON_MESSAGE(MY_WM_NOTIFYICON, &CMetricsMonitorDlg::OnNotifyIcon)
    ON_COMMAND(ID_SHOW_NOTIFY_ICON, &CMetricsMonitorDlg::OnShowNotifyIcon)
    ON_WM_DESTROY()
    ON_COMMAND(ID_SHOW_CPU_MEMORY, &CMetricsMonitorDlg::OnShowCpuMemory)
    ON_COMMAND(ID_TOGGLE_COMPACT_TEXT, &CMetricsMonitorDlg::OnToggleCompactText)
    ON_COMMAND(ID_MOUSE_PENETRATE, &CMetricsMonitorDlg::OnMousePenetrate)
    ON_COMMAND(ID_SHOW_TASK_BAR_WND, &CMetricsMonitorDlg::OnShowTaskBarWnd)
    ON_COMMAND(ID_APP_ABOUT, &CMetricsMonitorDlg::OnAppAbout)
    ON_COMMAND(ID_SHOW_CPU_MEMORY2, &CMetricsMonitorDlg::OnShowCpuMemory2)
    ON_COMMAND(ID_SHOW_MAIN_WND, &CMetricsMonitorDlg::OnShowMainWnd)
    ON_COMMAND(ID_CHANGE_SKIN, &CMetricsMonitorDlg::OnChangeSkin)
    ON_REGISTERED_MESSAGE(m_WM_TASKBARCREATED, &CMetricsMonitorDlg::OnTaskBarCreated)
    ON_COMMAND(ID_TRAFFIC_HISTORY, &CMetricsMonitorDlg::OnTrafficHistory)
    ON_WM_MOUSEMOVE()
    ON_WM_LBUTTONDBLCLK()
    ON_COMMAND(ID_OPTIONS, &CMetricsMonitorDlg::OnOptions)
    ON_COMMAND(ID_OPTIONS2, &CMetricsMonitorDlg::OnOptions2)
    ON_MESSAGE(WM_EXITMENULOOP, &CMetricsMonitorDlg::OnExitmenuloop)
    ON_COMMAND(ID_CHANGE_NOTIFY_ICON, &CMetricsMonitorDlg::OnChangeNotifyIcon)
    ON_COMMAND(ID_ALOW_OUT_OF_BORDER, &CMetricsMonitorDlg::OnAlowOutOfBorder)
    ON_COMMAND(ID_CHECK_UPDATE, &CMetricsMonitorDlg::OnCheckUpdate)
    ON_MESSAGE(WM_TASKBAR_MENU_POPED_UP, &CMetricsMonitorDlg::OnTaskbarMenuPopedUp)
    ON_COMMAND(ID_SHOW_NET_SPEED, &CMetricsMonitorDlg::OnShowNetSpeed)
    ON_WM_QUERYENDSESSION()
    ON_WM_PAINT()
    ON_MESSAGE(WM_DPICHANGED, &CMetricsMonitorDlg::OnDpichanged)
    ON_MESSAGE(WM_TASKBAR_WND_CLOSED, &CMetricsMonitorDlg::OnTaskbarWndClosed)
    ON_MESSAGE(WM_MONITOR_INFO_UPDATED, &CMetricsMonitorDlg::OnMonitorInfoUpdated)
    ON_MESSAGE(WM_DISPLAYCHANGE, &CMetricsMonitorDlg::OnDisplaychange)
    ON_WM_EXITSIZEMOVE()
    ON_COMMAND(ID_PLUGIN_MANAGE, &CMetricsMonitorDlg::OnPluginManage)
    ON_MESSAGE(WM_REOPEN_TASKBAR_WND, &CMetricsMonitorDlg::OnReopenTaksbarWnd)
    ON_COMMAND(ID_OPEN_TASK_MANAGER, &CMetricsMonitorDlg::OnOpenTaskManager)
    ON_MESSAGE(WM_SETTINGS_APPLIED, &CMetricsMonitorDlg::OnSettingsApplied)
    ON_MESSAGE(WM_OPEN_UPDATE_DLG, &CMetricsMonitorDlg::OnOpenUpdateDlg)
    ON_COMMAND(ID_DISPLAY_SETTINGS, &CMetricsMonitorDlg::OnDisplaySettings)
    ON_COMMAND(ID_OPEN_MAIN_DISPLAY_SETTINGS, &CMetricsMonitorDlg::OnOpenMainDisplaySettings)
    ON_COMMAND(ID_OPEN_TASKBAR_TEXT_SETTINGS, &CMetricsMonitorDlg::OnOpenTaskbarTextSettings)
    ON_COMMAND(ID_OPEN_MAIN_TEXT_SETTINGS, &CMetricsMonitorDlg::OnOpenMainTextSettings)
    ON_COMMAND(ID_OPEN_MAIN_COLOR_SETTINGS, &CMetricsMonitorDlg::OnOpenMainColorSettings)
    ON_COMMAND(ID_OPEN_TASKBAR_COLOR_SETTINGS, &CMetricsMonitorDlg::OnOpenTaskbarColorSettings)
    ON_WM_LBUTTONUP()
    ON_COMMAND(ID_REFRESH_CONNECTION_LIST, &CMetricsMonitorDlg::OnRefreshConnectionList)
    ON_MESSAGE(WM_TABLET_QUERYSYSTEMGESTURESTATUS, &CMetricsMonitorDlg::OnTabletQuerysystemgesturestatus)
    ON_COMMAND(ID_PLUGIN_OPTIONS, &CMetricsMonitorDlg::OnPluginOptions)
    ON_COMMAND(ID_PLUGIN_DETAIL, &CMetricsMonitorDlg::OnPluginDetail)
    ON_COMMAND(ID_PLUGIN_OPTIONS_TASKBAR, &CMetricsMonitorDlg::OnPluginOptionsTaksbar)
    ON_COMMAND(ID_PLUGIN_DETAIL_TASKBAR, &CMetricsMonitorDlg::OnPluginDetailTaksbar)
    ON_WM_POWERBROADCAST()
    ON_WM_DWMCOLORIZATIONCOLORCHANGED()
END_MESSAGE_MAP()


CString CMetricsMonitorDlg::GetMouseTipsInfo()
{
    // Organized paired tooltip localized via existing 21-language IDS_* strings.
    // Every row starts with "\u2022 " so DarkTooltipSubclassProc renders a crisp #60CDFF blue dot.
    CString tip_info;
    CString temp;

    // Network: Upload & Download live speeds + daily usage
    temp.Format(_T("\u2022 %s: %s/s  (%s)"), CCommon::LoadText(IDS_UPLOAD),
        CCommon::DataSizeToString(theApp.m_out_speed, theApp.m_main_wnd_data),
        CCommon::KBytesToString(theApp.m_today_up_traffic / 1024u));
    tip_info += temp;

    temp.Format(_T("\r\n\u2022 %s: %s/s  (%s)"), CCommon::LoadText(IDS_DOWNLOAD),
        CCommon::DataSizeToString(theApp.m_in_speed, theApp.m_main_wnd_data),
        CCommon::KBytesToString(theApp.m_today_down_traffic / 1024u));
    tip_info += temp;

    temp.Format(_T("\r\n\u2022 %s: %s"), CCommon::LoadText(IDS_TRAFFIC_USED_TODAY),
        CCommon::KBytesToString((theApp.m_today_up_traffic + theApp.m_today_down_traffic) / 1024u));
    tip_info += temp;

    // CPU: usage + freq + temperature
    temp.Format(_T("\r\n\u2022 %s: %d %%"), CCommon::LoadText(IDS_CPU_USAGE), theApp.m_cpu_usage);
    if (theApp.m_cpu_freq >= 0)
    {
        CString f;
        f.Format(_T("  |  %s"), CCommon::FreqToString(theApp.m_cpu_freq, theApp.m_main_wnd_data));
        temp += f;
    }
#ifndef WITHOUT_TEMPERATURE
    if (theApp.m_cpu_temperature > 0)
    {
        CString t;
        t.Format(_T("  |  %s"), CCommon::TemperatureToString(theApp.m_cpu_temperature, theApp.m_main_wnd_data));
        temp += t;
    }
#endif
    tip_info += temp;

    // GPU: usage + temperature
    if (theApp.m_gpu_usage >= 0)
    {
        temp.Format(_T("\r\n\u2022 %s: %d %%"), CCommon::LoadText(IDS_GPU_USAGE), theApp.m_gpu_usage);
#ifndef WITHOUT_TEMPERATURE
        if (theApp.m_gpu_temperature > 0)
        {
            CString t;
            t.Format(_T("  |  %s"), CCommon::TemperatureToString(theApp.m_gpu_temperature, theApp.m_main_wnd_data));
            temp += t;
        }
#endif
        tip_info += temp;
    }
#ifndef WITHOUT_TEMPERATURE
    else if (theApp.m_gpu_temperature > 0)
    {
        temp.Format(_T("\r\n\u2022 %s: %s"), CCommon::LoadText(IDS_GPU_TEMPERATURE), CCommon::TemperatureToString(theApp.m_gpu_temperature, theApp.m_main_wnd_data));
        tip_info += temp;
    }
#endif

    // Memory: percentage + used / total
    temp.Format(_T("\r\n\u2022 %s: %d %%  (%s / %s)"), CCommon::LoadText(IDS_MEMORY_USAGE),
        theApp.m_memory_usage,
        CCommon::KBytesToString(theApp.m_used_memory),
        CCommon::KBytesToString(theApp.m_total_memory));
    tip_info += temp;

    // Disk: usage + temperature
    if (theApp.m_hdd_usage >= 0)
    {
        temp.Format(_T("\r\n\u2022 %s: %d %%"), CCommon::LoadText(IDS_HDD_USAGE), theApp.m_hdd_usage);
#ifndef WITHOUT_TEMPERATURE
        if (theApp.m_hdd_temperature > 0)
        {
            CString t;
            t.Format(_T("  |  %s"), CCommon::TemperatureToString(theApp.m_hdd_temperature, theApp.m_main_wnd_data));
            temp += t;
        }
#endif
        tip_info += temp;
    }
#ifndef WITHOUT_TEMPERATURE
    else if (theApp.m_hdd_temperature > 0)
    {
        temp.Format(_T("\r\n\u2022 %s: %s"), CCommon::LoadText(IDS_HDD_TEMPERATURE), CCommon::TemperatureToString(theApp.m_hdd_temperature, theApp.m_main_wnd_data));
        tip_info += temp;
    }
    if (theApp.m_main_board_temperature > 0)
    {
        temp.Format(_T("\r\n\u2022 %s: %s"), CCommon::LoadText(IDS_MAINBOARD_TEMPERATURE), CCommon::TemperatureToString(theApp.m_main_board_temperature, theApp.m_main_wnd_data));
        tip_info += temp;
    }
#endif

    //Add tooltip for plugin item
    tip_info += theApp.GetPlauginTooltipInfo().c_str();

    //if (IsTaskbarWndValid())
    //{
    //    tip_info += L"\r\n";
    //    tip_info += m_tBarDlg->GetTaskbarDebugString().c_str();
    //}

    return tip_info;
}

void CMetricsMonitorDlg::SetTransparency()
{
    SetTransparency(theApp.m_cfg_data.m_transparency);
}

void CMetricsMonitorDlg::SetTransparency(int transparency)
{
    int clamped = (std::max)(10, (std::min)(100, transparency));
    BYTE alpha = static_cast<BYTE>(std::lround(static_cast<double>(clamped) * 255.0 / 100.0));
    SetWindowLong(m_hWnd, GWL_EXSTYLE, GetWindowLong(m_hWnd, GWL_EXSTYLE) | WS_EX_LAYERED);
    if (m_skin.IsPNG())
    {
        m_skin.SetAlpha(alpha);
    }
    else
    {
        SetLayeredWindowAttributes(0, alpha, LWA_ALPHA);  // Exact rounded opacity range 0..255
    }
}

void CMetricsMonitorDlg::SetAlwaysOnTop()
{
    //if (!m_is_foreground_fullscreen || (m_is_foreground_fullscreen && !theApp.m_main_wnd_data.hide_main_wnd_when_fullscreen))
    //{
    //  if (m_always_on_top)
    //      SetWindowPos(&wndTopMost, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE);         //Set topmost
    //  else
    //      SetWindowPos(&wndNoTopMost, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE);       //Cancel topmost
    //}
    if (theApp.m_cfg_data.m_hide_main_window)
        return;
    else if (theApp.m_main_wnd_data.hide_main_wnd_when_fullscreen && m_is_foreground_fullscreen)        //Do not set topmost when "Hide floating window in fullscreen" is enabled and a program is running fullscreen
        return;

    if (theApp.m_main_wnd_data.m_always_on_top)
        SetWindowPos(&wndTopMost, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE);         //Set always on top
    else
        SetWindowPos(&wndNoTopMost, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE);       //Disable always-on-top

}

void CMetricsMonitorDlg::SetMousePenetrate()
{
    if (theApp.m_main_wnd_data.m_mouse_penetrate)
    {
        SetWindowLong(m_hWnd, GWL_EXSTYLE, GetWindowLong(m_hWnd, GWL_EXSTYLE) | WS_EX_TRANSPARENT);     //Set mouse click-through
    }
    else
    {
        SetWindowLong(m_hWnd, GWL_EXSTYLE, GetWindowLong(m_hWnd, GWL_EXSTYLE) & (~WS_EX_TRANSPARENT));      //Disable mouse click-through
    }
}

POINT CMetricsMonitorDlg::CalculateWindowMoveOffset(CRect rect, bool screen_changed)
{
    POINT mov{};    // Required offset
    if (m_screen_rects.size() != 0)
    {
        // Ensure the window is fully visible within one monitor, moving it in the direction requiring the shorter distance
        LONG mov_xy = 0;          // Record movement distance
        int i = 0;
        for (auto& a : m_screen_rects)
        {
            LONG x = 0, y = 0;
            if (rect.left < a.left)                 // Need to move right
                x = a.left - rect.left;
            if (rect.top < a.top)                   // Need to move down
                y = a.top - rect.top;

            //Prevent accessing an out-of-range index when m_last_screen_rects has fewer items than m_screen_rects after connecting a new monitor
            if (i >= m_last_screen_rects.size())
            {
                break;
            }
            CRect last_screen_rect = m_last_screen_rects[i];
            if (screen_changed && a != last_screen_rect)
            {
                float proportion_width = (float)rect.left / (last_screen_rect.right - rect.Width());
                float proportion_height = (float)rect.top / (last_screen_rect.bottom - rect.Height());
                x = (a.right - rect.Width()) * proportion_width - rect.left;
                y = (a.bottom - rect.Height()) * proportion_height - rect.top;
            }
            else
            {
                if (rect.right > a.right)          // Need to move left
                    x = a.right - rect.right;
                if (rect.bottom > a.bottom)        // Need to move up
                    y = a.bottom - rect.bottom;
            }
            if (x == 0 && y == 0)           // Window is already within one monitor
            {
                mov.x = 0;
                mov.y = 0;
                break;
            }
            else if (abs(x) + abs(y) < mov_xy || mov_xy == 0)
            {
                mov.x = x;
                mov.y = y;
                mov_xy = abs(x) + abs(y);
            }
            i++;
        }
    }
    return mov;
}

void CMetricsMonitorDlg::CheckWindowPos(bool screen_changed)
{
    if (!theApp.m_main_wnd_data.m_alow_out_of_border)
    {
        CRect rect;
        GetWindowRect(rect);
        MoveWindow(rect + CalculateWindowMoveOffset(rect, screen_changed));
    }
}

void CMetricsMonitorDlg::MoveToDefaultCorner()
{
    CRect rcWork{};
    HMONITOR hMon = ::MonitorFromWindow(m_hWnd, MONITOR_DEFAULTTONEAREST);
    MONITORINFOEXW mi{};
    mi.cbSize = sizeof(mi);
    bool gotMon = (hMon && ::GetMonitorInfoW(hMon, &mi));
    if (gotMon)
        rcWork = mi.rcWork;
    else if (!m_screen_rects.empty())
        rcWork = m_screen_rects[0];
    else
        ::SystemParametersInfoW(SPI_GETWORKAREA, 0, &rcWork, 0);

    // Use effective layout dimensions so hidden/mid-transition widgets never compute stale bounds
    CSkinFile::Layout eff = m_skin.GetEffectiveLayout(theApp.m_cfg_data.m_show_more_info);
    int w = eff.width;
    int h = eff.height;
    if (w <= 0 || h <= 0)
    {
        CRect rcWnd{};
        GetWindowRect(&rcWnd);
        w = rcWnd.Width();
        h = rcWnd.Height();
    }

    // Compute exact physical pixels-per-centimeter from the active monitor's EDID size (no double DPI scaling!).
    double pxPerCmX = 0.0, pxPerCmY = 0.0;
    if (gotMon)
    {
        if (HDC hMonDC = ::CreateDCW(L"DISPLAY", mi.szDevice, nullptr, nullptr))
        {
            int mmW = ::GetDeviceCaps(hMonDC, HORZSIZE);
            int mmH = ::GetDeviceCaps(hMonDC, VERTSIZE);
            int pxW = ::GetDeviceCaps(hMonDC, HORZRES);
            int pxH = ::GetDeviceCaps(hMonDC, VERTRES);
            ::DeleteDC(hMonDC);
            if (mmW > 0 && pxW > 0)
                pxPerCmX = static_cast<double>(pxW) * 10.0 / static_cast<double>(mmW);
            if (mmH > 0 && pxH > 0)
                pxPerCmY = static_cast<double>(pxH) * 10.0 / static_cast<double>(mmH);
        }
    }
    if (pxPerCmX < 15.0 || pxPerCmX > 200.0 || pxPerCmY < 15.0 || pxPerCmY > 200.0)
    {
        // Clean single-scaled DPI fallback (96 DPI -> 37.8 px/cm; never double-multiply by theApp.DPI)
        double dpi = static_cast<double>(theApp.DPI(96));
        if (dpi <= 0.0) dpi = 96.0;
        pxPerCmX = pxPerCmY = dpi / 2.54;
    }

    int mm = (std::max)(5, (std::min)(25, theApp.m_cfg_data.m_widget_corner_margin_mm));
    double cm = static_cast<double>(mm) / 10.0;
    int marginX = static_cast<int>(std::lround(cm * pxPerCmX));
    int marginY = static_cast<int>(std::lround(cm * pxPerCmY));
    int corner = theApp.m_cfg_data.m_widget_default_corner;
    int x = (corner == 1 || corner == 3)
        ? (rcWork.left + marginX)
        : (rcWork.right - w - marginX);
    int y = (corner == 2 || corner == 3)
        ? (rcWork.top + marginY)
        : (rcWork.bottom - h - marginY);
    if (x < rcWork.left) x = rcWork.left;
    if (y < rcWork.top) y = rcWork.top;
    if (x + w > rcWork.right) x = (std::max)(rcWork.left, rcWork.right - w);
    if (y + h > rcWork.bottom) y = (std::max)(rcWork.top, rcWork.bottom - h);
    theApp.m_cfg_data.m_position_x = x;
    theApp.m_cfg_data.m_position_y = y;
    SetWindowPos(nullptr, x, y, w, h, SWP_NOZORDER | SWP_NOACTIVATE);
}

void CMetricsMonitorDlg::GetScreenSize()
{
    m_screen_size.cx = GetSystemMetrics(SM_CXSCREEN);
    m_screen_size.cy = GetSystemMetrics(SM_CYSCREEN);

    //::SystemParametersInfo(SPI_GETWORKAREA, 0, &m_screen_rect, 0);   // Get work area size

    //Get work area sizes of all screens
    m_last_screen_rects = m_screen_rects;
    m_screen_rects.clear();
    Monitors monitors;
    for (auto& a : monitors.monitorinfos)
    {
        m_screen_rects.push_back(a.rcWork);
    }
}


void CMetricsMonitorDlg::AutoSelect()
{
    unsigned __int64 max_in_out_bytes{};
    unsigned __int64 in_out_bytes;
    //m_connection_selected = m_connections[0].index;
    m_connection_selected = 0;
    //When auto-selecting a connection, find the one with the highest sum of sent and received bytes and set it as active
    for (size_t i{}; i < m_connections.size(); i++)
    {
        auto table = GetConnectIfTable(i);
        if (table.dwOperStatus == IF_OPER_STATUS_OPERATIONAL)     //Select only connections with normal network status
        {
            in_out_bytes = table.dwInOctets + table.dwOutOctets;
            if (in_out_bytes > max_in_out_bytes)
            {
                max_in_out_bytes = in_out_bytes;
                m_connection_selected = i;
            }
        }
    }
    theApp.m_cfg_data.m_connection_name = GetConnection(m_connection_selected).description_2;
    m_connection_change_flag = true;
}

void CMetricsMonitorDlg::IniConnection()
{
    //Allocate memory of the required size for m_pIfTable
    free(m_pIfTable);
    m_dwSize = sizeof(MIB_IFTABLE);
    m_pIfTable = (MIB_IFTABLE*)malloc(m_dwSize);
    int rtn;
    rtn = GetIfTable(m_pIfTable, &m_dwSize, FALSE);
    if (rtn == ERROR_INSUFFICIENT_BUFFER)	//If the return value is ERROR_INSUFFICIENT_BUFFER, m_pIfTable is not large enough
    {
        free(m_pIfTable);
        m_pIfTable = (MIB_IFTABLE*)malloc(m_dwSize);	//Reallocate a memory block with the new size
    }
    GetIfTable(m_pIfTable, &m_dwSize, FALSE);

    //Get all current connections and store them in m_connections
    if (!theApp.m_general_data.show_all_interface)
    {
        m_connections.clear();
        vector<NetWorkConection> connections;
        CAdapterCommon::GetAdapterInfo(connections);
        for (const auto& item : connections)
        {
            if (!theApp.m_general_data.connections_hide.Contains(CCommon::StrToUnicode(item.description.c_str())))
                m_connections.push_back(item);
        }
        CAdapterCommon::GetIfTableInfo(m_connections, m_pIfTable);
    }
    else
    {
        CAdapterCommon::GetAllIfTableInfo(m_connections, m_pIfTable);
    }

    //If "Select All" is set while "Show All Network Connections" is enabled, change it to "Auto Select"
    if (theApp.m_general_data.show_all_interface && theApp.m_cfg_data.m_select_all)
    {
        theApp.m_cfg_data.m_select_all = false;
        theApp.m_cfg_data.m_auto_select = true;
    }

    //Write debug log
    if (theApp.m_debug_log)
    {
        CString log_str;
        log_str += _T("Initializing network connections...\n");
        log_str += _T("Connection list:\n");
        for (size_t i{}; i < m_connections.size(); i++)
        {
            log_str += m_connections[i].description.c_str();
            log_str += _T(", ");
            log_str += CCommon::IntToString(m_connections[i].index);
            log_str += _T("\n");
        }
        log_str += _T("IfTable:\n");
        for (size_t i{}; i < m_pIfTable->dwNumEntries; i++)
        {
            log_str += CCommon::IntToString(i);
            log_str += _T(" ");
            log_str += (const char*)m_pIfTable->table[i].bDescr;
            log_str += _T("\n");
        }
        CCommon::WriteLog(log_str, (theApp.m_config_dir + L"erro_log\\connections.log").c_str());
    }

    //if (m_connection_selected < 0 || m_connection_selected >= m_connections.size() || m_auto_select)
    //  AutoSelect();
    //Select network connection
    if (theApp.m_cfg_data.m_auto_select)    //Auto select
    {
        if (m_restart_cnt != -1)    //When m_restart_cnt is not -1 (not the first initialization), delay 5 seconds before reinitializing the connection
        {
            KillTimer(DELAY_TIMER);
            SetTimer(DELAY_TIMER, 5000, NULL);
        }
        else
        {
            AutoSelect();
        }
    }
    else        //Find the network adapter matching the previously selected connection name
    {
        m_connection_selected = 0;
        for (size_t i{}; i < m_connections.size(); i++)
        {
            if (m_connections[i].description_2 == m_connection_name_preferd)
                m_connection_selected = i;
        }
    }
    if (m_connection_selected < 0 || m_connection_selected >= m_connections.size())
        m_connection_selected = 0;
    theApp.m_cfg_data.m_connection_name = GetConnection(m_connection_selected).description_2;

    //Add corresponding items to the menu for discovered connections
    IniConnectionMenu(theApp.m_main_menu.GetSubMenu(0)->GetSubMenu(0));      //Add items to the "Select Network Connection" submenu
    IniConnectionMenu(theApp.m_main_menu_plugin.GetSubMenu(0)->GetSubMenu(0));      //Add items to the "Select Network Connection" submenu

    IniTaskBarConnectionMenu();     //Initialize the "Select Network Connection" submenu items in the taskbar window

    m_restart_cnt++;    //Record initialization count
    m_connection_change_flag = true;
}

MIB_IFROW CMetricsMonitorDlg::GetConnectIfTable(int connection_index)
{
    if (connection_index >= 0 && connection_index < static_cast<int>(m_connections.size()))
    {
        int index = m_connections[connection_index].index;
        if (m_pIfTable != nullptr && index >= 0 && index < m_pIfTable->dwNumEntries)
            return m_pIfTable->table[index];
    }
    return MIB_IFROW();
}

NetWorkConection CMetricsMonitorDlg::GetConnection(int connection_index)
{
    if (connection_index >= 0 && connection_index < static_cast<int>(m_connections.size()))
        return m_connections[connection_index];
    else
        return NetWorkConection();
}

void CMetricsMonitorDlg::IniConnectionMenu(CMenu* pMenu)
{
    ASSERT(pMenu != nullptr);
    if (pMenu != nullptr)
    {
        //Delete all menu items after ID_SELECT_ALL_CONNECTION first
        int start_pos = CCommon::GetMenuItemPosition(pMenu, ID_SELECT_ALL_CONNECTION) + 1;
        while (pMenu->GetMenuItemCount() > start_pos)
        {
            pMenu->DeleteMenu(start_pos, MF_BYPOSITION);
        }

        CString connection_descr;
        for (size_t i{}; i < m_connections.size(); i++)
        {
            connection_descr = CCommon::StrToUnicode(m_connections[i].description.c_str()).c_str();
            pMenu->AppendMenu(MF_STRING | MF_ENABLED, ID_SELECT_ALL_CONNECTION + i + 1, connection_descr);
        }

        //Add "Refresh network list" command
        pMenu->AppendMenu(MF_SEPARATOR);
        pMenu->AppendMenu(MF_STRING | MF_ENABLED, ID_REFRESH_CONNECTION_LIST, CCommon::LoadText(IDS_REFRESH_CONNECTION_LIST));
    }
}

void CMetricsMonitorDlg::IniTaskBarConnectionMenu()
{
    //Add items to the "Select Network Connection" submenu
    IniConnectionMenu(theApp.m_taskbar_menu.GetSubMenu(0)->GetSubMenu(0));
    IniConnectionMenu(theApp.m_taskbar_menu_plugin.GetSubMenu(0)->GetSubMenu(0));
}

void CMetricsMonitorDlg::SetConnectionMenuState(CMenu* pMenu)
{
    if (theApp.m_cfg_data.m_select_all)
        pMenu->CheckMenuRadioItem(0, m_connections.size() + 1, 1, MF_BYPOSITION | MF_CHECKED);
    else if (theApp.m_cfg_data.m_auto_select)       //When m_auto_select is true (auto selection), select the 1st item in the menu
        pMenu->CheckMenuRadioItem(0, m_connections.size() + 1, 0, MF_BYPOSITION | MF_CHECKED);
    else        //When m_auto_select is false (manual selection), select the item corresponding to m_connection_selected
        pMenu->CheckMenuRadioItem(0, m_connections.size() + 1, m_connection_selected + 2, MF_BYPOSITION | MF_CHECKED);

    CMenuIcon::ApplyBlueRadioMarks(pMenu->GetSafeHmenu(), 0, static_cast<UINT>(m_connections.size() + 1), true);

    //When not set to "Select All", mark the currently selected item as the default menu item (bold)
    if (!theApp.m_cfg_data.m_select_all)
        pMenu->SetDefaultItem(m_connection_selected + 2, TRUE);
    else
        pMenu->SetDefaultItem(-1, TRUE);
}

void CMetricsMonitorDlg::CloseTaskBarWnd()
{
    if (m_tBarDlg != nullptr)
    {
        if (IsTaskbarWndValid())
            m_tBarDlg->OnCancel();
        delete m_tBarDlg;
        m_tBarDlg = nullptr;
        theApp.m_taskbar_data.update_layered_window_error_code = 0;
    }
}

void CMetricsMonitorDlg::OpenTaskBarWnd()
{
    // Force initialization of theApp.m_is_windows11_taskbar
    theApp.CheckWindows11Taskbar();
    if (theApp.m_win_version.IsWine())
        m_tBarDlg = new CWineTaskbarDlg();
    else if (theApp.IsWindows11Taskbar())
        m_tBarDlg = new CWin11TaskbarDlg();
    else
        m_tBarDlg = new CClassicalTaskbarDlg();

    CSupportedRenderEnums supported_render_enums{};
    CTaskBarDlg::DisableRenderFeatureIfNecessary(supported_render_enums);
    auto render_type = supported_render_enums.GetAutoFitEnum();
    // WS_EX_LAYERED and WS_EX_NOREDIRECTIONBITMAP can coexist; see Microsoft sample code
    // https://github.com/microsoft/Windows-classic-samples/blob/7cbd99ac1d2b4a0beffbaba29ea63d024ceff700/Samples/DynamicDPI/cpp/SampleDesktopWindow.cpp#L179
    // However, WS_EX_NOREDIRECTIONBITMAP seems to cause UpdateLayeredWindowIndirect to fail
    switch (render_type)
    {
        using namespace DrawCommonHelper;
    case RenderType::D2D1_WITH_DCOMPOSITION:
        m_tBarDlg->Create(IDD_TASK_BAR_DIALOG_NOREDIRECTIONBITMAP, this);
        break;
    // Other values including RenderType::D2D1
    default:
        m_tBarDlg->Create(IDD_TASK_BAR_DIALOG, this);
        break;
    }
    m_tBarDlg->ShowWindow(SW_SHOW);
    //m_tBarDlg->ShowInfo();
    //IniTaskBarConnectionMenu();
}

void CMetricsMonitorDlg::AddNotifyIcon()
{
    if (theApp.m_cfg_data.m_show_task_bar_wnd)
        CloseTaskBarWnd();
    // Use NOTIFYICON_VERSION_4 without NIF_TIP/NIF_SHOWTIP so Windows suppresses the white native tooltip
    m_ntIcon.uFlags = NIF_MESSAGE | NIF_ICON;
    m_ntIcon.uVersion = NOTIFYICON_VERSION_4;
    ::Shell_NotifyIcon(NIM_ADD, &m_ntIcon);
    ::Shell_NotifyIcon(NIM_SETVERSION, &m_ntIcon);
    if (theApp.m_cfg_data.m_show_task_bar_wnd)
        OpenTaskBarWnd();
}

void CMetricsMonitorDlg::DeleteNotifyIcon()
{
    DarkMode::TrayTooltipPopup::Hide();
    if (theApp.m_cfg_data.m_show_task_bar_wnd)
        CloseTaskBarWnd();
    ::Shell_NotifyIcon(NIM_DELETE, &m_ntIcon);
    if (theApp.m_cfg_data.m_show_task_bar_wnd)
        OpenTaskBarWnd();
}

void CMetricsMonitorDlg::ApplyMetricLabelMode(bool save_config)
{
    const bool abbrev = theApp.m_general_data.abbreviate_metric_names;
    const DisplayItem items[] = { TDI_MEMORY, TDI_HDD_TEMP, TDI_HDD_USAGE, TDI_MAIN_BOARD_TEMP };
    // Only update Desktop Widget labels here; Taskbar Metrics has its own independent abbreviate flag.
    for (DisplayItem item : items)
    {
        std::wstring lbl = abbrev
            ? LocalizedExtras::GetShortMetricLabel(item)
            : CommonDisplayItem(item).DefaultString(true);
        if (!m_skin.GetLayoutInfo().no_label)
            theApp.m_main_wnd_data.disp_str.Get(item) = lbl;
    }
    // Never leave core labels (such as GPU:, CPU:, UP:, DOWN:) blank after switching from a no_label skin or reset
    const DisplayItem coreItems[] = { TDI_UP, TDI_DOWN, TDI_CPU, TDI_GPU_USAGE, TDI_CPU_TEMP, TDI_GPU_TEMP };
    for (DisplayItem item : coreItems)
    {
        if (!m_skin.GetLayoutInfo().no_label && theApp.m_main_wnd_data.disp_str.GetConst(item).empty())
            theApp.m_main_wnd_data.disp_str.Get(item) = CommonDisplayItem(item).DefaultString(true);
        if (theApp.m_taskbar_data.disp_str.GetConst(item).empty())
            theApp.m_taskbar_data.disp_str.Get(item) = CommonDisplayItem(item).DefaultString(false);
    }

    HWND hOpt = CBaseDialog::GetUniqueHandel(_T("OptionsDlg"));
    if (hOpt != NULL && ::IsWindow(hOpt))
    {
        if (COptionsDlg* pOpt = dynamic_cast<COptionsDlg*>(CWnd::FromHandlePermanent(hOpt)))
        {
            for (DisplayItem item : items)
            {
                std::wstring lbl = abbrev
                    ? LocalizedExtras::GetShortMetricLabel(item)
                    : CommonDisplayItem(item).DefaultString(true);
                if (!m_skin.GetLayoutInfo().no_label)
                    pOpt->m_tab1_dlg.m_data.disp_str.Get(item) = lbl;
            }
            // Keep tab3 flag, tab1 live widgets, and saved snapshots in sync so OptionsDlg auto-save never reverts the toggle
            pOpt->m_tab3_dlg.m_data.abbreviate_metric_names = abbrev;
            pOpt->m_tab1_dlg.SyncWidgetExtrasLive();
            pOpt->SnapshotSavedData();
        }
    }

    HWND hSkin = CBaseDialog::GetUniqueHandel(_T("SkinDlg"));
    if (hSkin != NULL && ::IsWindow(hSkin))
    {
        if (CSkinDlg* pSkin = dynamic_cast<CSkinDlg*>(CWnd::FromHandlePermanent(hSkin)))
            pSkin->SyncCompactCheckbox();
    }

    SetTextFont();
    // Rebuild window clipping region (SetWindowRgn) and resize for compact vs full skin width
    LoadBackGroundImage();
    SetItemPosition();
    CheckWindowPos();
    Invalidate(FALSE);
    UpdateWindow();
    if (save_config)
        theApp.SaveConfig();
}

void CMetricsMonitorDlg::OnToggleCompactText()
{
    theApp.m_general_data.abbreviate_metric_names = !theApp.m_general_data.abbreviate_metric_names;
    ApplyMetricLabelMode(true);
}

    static bool IsShortableMetricItem(DisplayItem di)
    {
        return di == TDI_TODAY_TRAFFIC || di == TDI_MEMORY || di == TDI_HDD_USAGE
            || di == TDI_HDD_TEMP || di == TDI_MAIN_BOARD_TEMP || di == TDI_CPU_FREQ;
    }

    static bool ReconcileMetricLabelsForLanguage(bool mainNoLabel, bool saveIfChanged)
    {
        bool widgetChanged = false;
        bool tbChanged = false;
        const bool abbrevWidget = theApp.m_general_data.abbreviate_metric_names;
        const bool abbrevTb = theApp.m_general_data.abbreviate_taskbar_metric_names;

        for (DisplayItem di : AllDisplayItems)
        {
            CommonDisplayItem ci(di);
            if (!mainNoLabel)
            {
                const std::wstring curW = theApp.m_main_wnd_data.disp_str.GetConst(di);
                if (LocalizedExtras::IsKnownDefaultOrShortLabel(di, true, curW))
                {
                    const std::wstring targetW = (abbrevWidget && IsShortableMetricItem(di))
                        ? LocalizedExtras::GetShortMetricLabel(di)
                        : ci.DefaultString(true);
                    if (targetW != curW)
                    {
                        theApp.m_main_wnd_data.disp_str.Get(di) = targetW;
                        widgetChanged = true;
                    }
                }
            }
            const std::wstring curT = theApp.m_taskbar_data.disp_str.GetConst(di);
            if (LocalizedExtras::IsKnownDefaultOrShortLabel(di, false, curT))
            {
                const std::wstring targetT = (abbrevTb && IsShortableMetricItem(di))
                    ? LocalizedExtras::GetShortMetricLabel(di)
                    : ci.DefaultString(false);
                if (targetT != curT)
                {
                    theApp.m_taskbar_data.disp_str.Get(di) = targetT;
                    tbChanged = true;
                }
            }
        }

        if (widgetChanged)
        {
            CSkinManager::Instance().AddSkinSettingData(theApp.m_cfg_data.m_skin_name, theApp.m_main_wnd_data.ToSkinSettingData());
            CSkinManager::Instance().Save();
        }
        if ((widgetChanged || tbChanged) && saveIfChanged)
            theApp.SaveConfig();
        return widgetChanged || tbChanged;
    }

void CMetricsMonitorDlg::RefreshLanguageLive()
{
    IniConnectionMenu(theApp.m_main_menu.GetSubMenu(0)->GetSubMenu(0));
    IniConnectionMenu(theApp.m_main_menu_plugin.GetSubMenu(0)->GetSubMenu(0));
    IniTaskBarConnectionMenu();

    // Non-destructively re-translate all built-in/short labels on both Widget and Taskbar
    // while keeping user-typed custom labels untouched
    ReconcileMetricLabelsForLanguage(m_skin.GetLayoutInfo().no_label, true);

    const std::wstring& bcp47 = theApp.m_str_table.GetLanguageInfo().bcp_47;
    if (bcp47.rfind(L"zh", 0) != 0 && theApp.m_main_wnd_data.font.name.CompareNoCase(_T("Microsoft YaHei")) == 0)
    {
        theApp.m_main_wnd_data.font.name = theApp.m_str_table.GetLanguageInfo().default_font_name.c_str();
    }
    SetTextFont();
    LoadBackGroundImage();
    SetItemPosition();
    CheckWindowPos();

    UpdateNotifyIconTip();
    if (IsTaskbarWndValid())
    {
        m_tBarDlg->WidthChanged();
    }
    WidgetDisplayItemsDlg::RefreshIfOpen();
    UnifiedMetricsDlg::RefreshAllIfOpen();
    DarkColorDlg::RefreshLanguageIfOpen();
    CDarkFontDlg::RefreshAllIfOpen();
    SkinScheduleSettingDlg::RefreshLanguageIfOpen();
    // Live-refresh every open modeless dialog when language switches
    for (const wchar_t* dlgName : {
        L"SkinDlg", L"SkinAutoAdaptSettingDlg", L"BackupManagerDlg",
        L"IconSelectDlg", L"DisplayTextSettingDlg_Taskbar", L"DisplayTextSettingDlg_Main",
        L"SetItemOrderDlg", L"TaskbarColorDlg", L"MainWndColorDlg",
        L"SelectConnectionsDlg", L"NetworkInfoDlg", L"HistoryTrafficDlg",
        L"AutoAdaptSettingsDlg", L"Win11TaskbarSettingDlg", L"PluginManagerDlg", L"PluginInfoDlg", L"AboutDlg" })
    {
        HWND hDlg = CBaseDialog::GetUniqueHandel(dlgName);
        if (hDlg != NULL && ::IsWindow(hDlg))
        {
            if (auto* pBase = dynamic_cast<CBaseDialog*>(CWnd::FromHandlePermanent(hDlg)))
                pBase->RefreshLanguage();
        }
    }
    Invalidate(FALSE);
    UpdateWindow();
}

void CMetricsMonitorDlg::ShowNotifyTip(const wchar_t* title, const wchar_t* message)
{
    //The notification area icon must be shown before displaying a notification tooltip
    if (!theApp.m_general_data.show_notify_icon)
    {
        //Add notification area icon
        AddNotifyIcon();
    }
    //Show notification tooltip
    m_ntIcon.uFlags |= NIF_INFO;
    //wcscpy_s(m_ntIcon.szInfo, message ? message : _T(""));
    //wcscpy_s(m_ntIcon.szInfoTitle, title ? title : _T(""));
    CCommon::WStringCopy(m_ntIcon.szInfo, 256, message);
    CCommon::WStringCopy(m_ntIcon.szInfoTitle, 64, title);
    ::Shell_NotifyIcon(NIM_MODIFY, &m_ntIcon);
    m_ntIcon.uFlags &= ~NIF_INFO;

    //If the notification area icon is hidden, remove it shortly after showing a notification
    if (!theApp.m_general_data.show_notify_icon)
    {
        //Delete the notification area icon after a delay
        KillTimer(DELETE_NOTIFY_ICON_TIMER);
        SetTimer(DELETE_NOTIFY_ICON_TIMER, 8000, NULL);
    }
}

void CMetricsMonitorDlg::UpdateNotifyIconTip()
{
    CString strTip;         //Tooltip displayed when hovering over the icon
#ifdef _DEBUG
    strTip = CCommon::LoadText(IDS_METRICSMONITOR, _T(" (Debug)"));
#else
    strTip = CCommon::LoadText(IDS_METRICSMONITOR);
#endif

    CString in_speed = CCommon::DataSizeToString(theApp.m_in_speed);
    CString out_speed = CCommon::DataSizeToString(theApp.m_out_speed);

    strTip += CCommon::StringFormat(_T("\r\n<%1%>: <%2%>/s"), { CCommon::LoadText(IDS_UPLOAD), out_speed });
    strTip += CCommon::StringFormat(_T("\r\n<%1%>: <%2%>/s"), { CCommon::LoadText(IDS_DOWNLOAD), in_speed });
    strTip += CCommon::StringFormat(_T("\r\nCPU: <%1%> %"), { theApp.m_cpu_usage });
    strTip += CCommon::StringFormat(_T("\r\n<%1%>: <%2%> %"), { CCommon::LoadText(IDS_MEMORY), theApp.m_memory_usage });
    if (IsTemperatureNeeded())
    {
        if (theApp.m_general_data.IsHardwareEnable(HI_GPU) && theApp.m_gpu_usage >= 0)
            strTip += CCommon::StringFormat(_T("\r\n<%1%>: <%2%> %"), { CCommon::LoadText(IDS_GPU_USAGE), theApp.m_gpu_usage });
        if (theApp.m_general_data.IsHardwareEnable(HI_CPU) && theApp.m_cpu_temperature > 0)
            strTip += CCommon::StringFormat(_T("\r\n<%1%>: <%2%> \u00B0C"), { CCommon::LoadText(IDS_CPU_TEMPERATURE), static_cast<int>(theApp.m_cpu_temperature) });
        if (theApp.m_general_data.IsHardwareEnable(HI_GPU) && theApp.m_gpu_temperature > 0)
            strTip += CCommon::StringFormat(_T("\r\n<%1%>: <%2%> \u00B0C"), { CCommon::LoadText(IDS_GPU_TEMPERATURE), static_cast<int>(theApp.m_gpu_temperature) });
        if (theApp.m_general_data.IsHardwareEnable(HI_HDD) && theApp.m_hdd_temperature > 0)
            strTip += CCommon::StringFormat(_T("\r\n<%1%>: <%2%> \u00B0C"), { CCommon::LoadText(IDS_HDD_TEMPERATURE), static_cast<int>(theApp.m_hdd_temperature) });
        if (theApp.m_general_data.IsHardwareEnable(HI_MBD) && theApp.m_main_board_temperature > 0)
            strTip += CCommon::StringFormat(_T("\r\n<%1%>: <%2%> \u00B0C"), { CCommon::LoadText(IDS_MAINBOARD_TEMPERATURE), static_cast<int>(theApp.m_main_board_temperature) });
        if (theApp.m_general_data.IsHardwareEnable(HI_HDD) && theApp.m_hdd_usage >= 0)
            strTip += CCommon::StringFormat(_T("\r\n<%1%>: <%2%> %"), { CCommon::LoadText(IDS_HDD_USAGE), theApp.m_hdd_usage });
    }

    // Update our sleek dark-mode tray tooltip popup (no white shell tooltip, no 128-char cutoff!)
    DarkMode::TrayTooltipPopup::UpdateText(strTip.GetString());
}

void CMetricsMonitorDlg::SaveHistoryTraffic()
{
    // Use incremental save to update only the first line and today's record, reducing I/O operations
    m_history_traffic.SaveTodayOnly();
}

void CMetricsMonitorDlg::SaveHistoryTrafficFull()
{
    // Full save, used on exit to ensure all data is persisted
    m_history_traffic.Save();
}

size_t CMetricsMonitorDlg::DeleteHistoryTrafficDates(const std::vector<std::tuple<int, int, int>>& dates)
{
    bool clearedToday = false;
    size_t removed = m_history_traffic.RemoveByDates(dates, clearedToday);
    if (clearedToday)
    {
        theApp.m_today_up_traffic = 0;
        theApp.m_today_down_traffic = 0;
    }
    return removed;
}

void CMetricsMonitorDlg::LoadHistoryTraffic()
{
    m_history_traffic.Load();
    CHistoryTrafficFile backup_file(theApp.m_history_traffic_path + L".bak");
    backup_file.LoadSize();     //Read the number of traffic records in the backup file
    
    // If the backup file has more traffic records than the current file, attempt to restore from the backup file
    if (backup_file.Size() > m_history_traffic.Size())
    {
        size_t size_before = m_history_traffic.Size();
        backup_file.Load();     //Load backup file (cleans up "future" records)
        size_t backup_size_after_load = backup_file.Size();  //Actual record count after loading (may decrease due to cleaning up "future" records)
        
        // After loading, only restore if the backup file still has more records than the current file
        if (backup_size_after_load > m_history_traffic.Size())
        {
            m_history_traffic.Merge(backup_file, true);
            size_t size_after = m_history_traffic.Size();
            size_t recovered_count = size_after - size_before;  //Actual number of restored records
            
            // Log only when records were actually restored
            if (recovered_count > 0)
            {
                CString log_info;
                log_info.Format(_T("Historical traffic record loss detected (%zu record(s) remaining). Recovered %zu record(s) from backup."), size_before, recovered_count);
                CCommon::WriteLog(log_info, theApp.m_log_path.c_str());
            }
        }
    }

    theApp.m_today_up_traffic = m_history_traffic.GetTodayUpTraffic();
    theApp.m_today_down_traffic = m_history_traffic.GetTodayDownTraffic();
}

void CMetricsMonitorDlg::BackupHistoryTrafficFile()
{
    wstring latest_file_path = theApp.m_history_traffic_path;
    wstring backup_file_path = latest_file_path + L".bak";

    if (!CCommon::FileExist(latest_file_path.c_str()))
        return;

    // Never overwrite a good backup with an empty, corrupt, or drastically smaller file
    CHistoryTrafficFile latest_check(latest_file_path);
    latest_check.LoadSize();
    if (latest_check.Size() == 0)
        return;

    if (CCommon::FileExist(backup_file_path.c_str()))
    {
        CHistoryTrafficFile backup_check(backup_file_path);
        backup_check.LoadSize();
        if (backup_check.Size() > latest_check.Size())
            return;
    }

    ::CopyFileW(latest_file_path.c_str(), backup_file_path.c_str(), FALSE);
}

void CMetricsMonitorDlg::_OnOptions(int tab, CWnd* /*pParent*/)
{
    HWND existing = COptionsDlg::GetUniqueHandel(OPTION_DLG_NAME);
    if (existing != NULL && ::IsWindow(existing))
    {
        ::ShowWindow(existing, SW_RESTORE);
        ::SetForegroundWindow(existing);
        return;
    }

    COptionsDlg* pDlg = new COptionsDlg(tab, CWnd::GetDesktopWindow());
    pDlg->SetModeless(true);
    pDlg->m_tab1_dlg.m_data = theApp.m_main_wnd_data;
    pDlg->m_tab2_dlg.m_data = theApp.m_taskbar_data;
    pDlg->m_tab3_dlg.m_data = theApp.m_general_data;
    pDlg->m_tab1_dlg.m_text_disable = m_skin.GetLayoutInfo().no_label;
    if (pDlg->Create(IDD_OPTIONS_DIALOG, CWnd::GetDesktopWindow()))
        pDlg->ShowWindow(SW_SHOW);
    else
        delete pDlg;
}

void CMetricsMonitorDlg::ApplySettings(COptionsDlg& optionsDlg)
{
    bool is_hardware_monitor_item_changed = (optionsDlg.m_tab3_dlg.m_data.hardware_monitor_item != theApp.m_general_data.hardware_monitor_item);
    bool is_always_on_top_changed = (optionsDlg.m_tab1_dlg.m_data.m_always_on_top != theApp.m_main_wnd_data.m_always_on_top);
    bool is_mouse_penerate_changed = (optionsDlg.m_tab1_dlg.m_data.m_mouse_penetrate != theApp.m_main_wnd_data.m_mouse_penetrate);
    bool is_alow_out_of_border_changed = (optionsDlg.m_tab1_dlg.m_data.m_alow_out_of_border != theApp.m_main_wnd_data.m_alow_out_of_border);
    bool is_show_notify_icon_changed = (optionsDlg.m_tab3_dlg.m_data.show_notify_icon != theApp.m_general_data.show_notify_icon);
    bool is_connections_hide_changed = (optionsDlg.m_tab3_dlg.m_data.connections_hide.data() != theApp.m_general_data.connections_hide.data());
    bool d2d_turned_on = (theApp.m_taskbar_data.disable_d2d && !optionsDlg.m_tab2_dlg.m_data.disable_d2d);
    //Cases requiring closing and reopening the taskbar window
    bool taskbar_changed = (theApp.m_taskbar_data.show_taskbar_wnd_in_secondary_display != optionsDlg.m_tab2_dlg.m_data.show_taskbar_wnd_in_secondary_display
        || theApp.m_taskbar_data.secondary_display_index != optionsDlg.m_tab2_dlg.m_data.secondary_display_index
        || theApp.m_taskbar_data.disable_d2d != optionsDlg.m_tab2_dlg.m_data.disable_d2d
        || theApp.m_taskbar_data.IsTaskbarTransparent() != optionsDlg.m_tab2_dlg.m_data.IsTaskbarTransparent()
        || (theApp.m_taskbar_data.back_opacity < 100) != (optionsDlg.m_tab2_dlg.m_data.back_opacity < 100)
        || theApp.m_taskbar_data.auto_set_background_color != optionsDlg.m_tab2_dlg.m_data.auto_set_background_color
        );
    bool is_skin_data_changed = (theApp.m_main_wnd_data.ToSkinSettingData() != optionsDlg.m_tab1_dlg.m_data.ToSkinSettingData());

    theApp.m_main_wnd_data = optionsDlg.m_tab1_dlg.m_data;
    theApp.m_taskbar_data = optionsDlg.m_tab2_dlg.m_data;
    // Preserve general fields edited outside Options tabs (SkinDlg / BackupDlg / Metric Texts) so stale snapshots never clobber them
    const bool cur_abbrev = theApp.m_general_data.abbreviate_metric_names;
    const bool cur_abbrev_tb = theApp.m_general_data.abbreviate_taskbar_metric_names;
    const bool cur_bk_auto = theApp.m_general_data.backup_auto_enable;
    const int cur_bk_days = theApp.m_general_data.backup_interval_days;
    const int cur_bk_hour = theApp.m_general_data.backup_time_hour;
    const int cur_bk_min = theApp.m_general_data.backup_time_min;
    const int cur_bk_max = theApp.m_general_data.backup_max_count;
    const bool cur_bk_sort = theApp.m_general_data.backup_sort_newest_first;
    const bool cur_bk_smain = theApp.m_general_data.backup_scope_main;
    const bool cur_bk_stb = theApp.m_general_data.backup_scope_taskbar;
    const bool cur_bk_sgen = theApp.m_general_data.backup_scope_general;
    const bool cur_bk_shist = theApp.m_general_data.backup_scope_history;
    const __int64 cur_bk_last = theApp.m_general_data.backup_last_run_unix;
    theApp.m_general_data = optionsDlg.m_tab3_dlg.m_data;
    theApp.m_general_data.abbreviate_metric_names = cur_abbrev;
    theApp.m_general_data.abbreviate_taskbar_metric_names = cur_abbrev_tb;
    theApp.m_general_data.backup_auto_enable = cur_bk_auto;
    theApp.m_general_data.backup_interval_days = cur_bk_days;
    theApp.m_general_data.backup_time_hour = cur_bk_hour;
    theApp.m_general_data.backup_time_min = cur_bk_min;
    theApp.m_general_data.backup_max_count = cur_bk_max;
    theApp.m_general_data.backup_sort_newest_first = cur_bk_sort;
    theApp.m_general_data.backup_scope_main = cur_bk_smain;
    theApp.m_general_data.backup_scope_taskbar = cur_bk_stb;
    theApp.m_general_data.backup_scope_general = cur_bk_sgen;
    theApp.m_general_data.backup_scope_history = cur_bk_shist;
    theApp.m_general_data.backup_last_run_unix = cur_bk_last;
    theApp.SendSettingsToPlugin();

    CGeneralSettingsDlg::CheckTaskbarDisplayItem();

    SetTextFont();

    //After enabling D2D rendering, automatically enable "Transparent background" and disable "Auto-set background color from taskbar color"
    if (d2d_turned_on)
    {
        theApp.m_taskbar_data.SetTaskabrTransparent(true);
        theApp.m_taskbar_data.auto_set_background_color = false;
    }

    //CTaskBarDlg::SaveConfig();
    if (IsTaskbarWndValid())
    {
        m_tBarDlg->ApplySettings();
        //If the taskbar window font or displayed text changed, the taskbar window size may change, so close and reopen it
        if (taskbar_changed)
        {
            CloseTaskBarWnd();
            OpenTaskBarWnd();
        }
        else
        {
            m_tBarDlg->WidthChanged();
            m_tBarDlg->Invalidate(FALSE);
            m_tBarDlg->UpdateWindow();
        }
        m_tBarDlg->ApplyWindowTransparentColor();
    }

    if (optionsDlg.m_tab3_dlg.IsAutoRunModified())
    {
        if (!theApp.SetAutoRun(theApp.m_general_data.auto_run, theApp.m_general_data.auto_run_by_task_scheduler))
            CCommon::MessageBoxDark(m_hWnd, CCommon::LoadText(IDS_SET_AUTO_RUN_FAILED_WARNING), APP_NAME, MB_ICONWARNING | MB_OK);
    }

    if (optionsDlg.m_tab3_dlg.IsShowAllInterfaceModified() || is_connections_hide_changed)
        IniConnection();

    if (optionsDlg.m_tab3_dlg.IsMonitorTimeSpanModified())      //If the monitoring interval changed, reset the timer
    {
        KillTimer(MONITOR_TIMER);
        SetTimer(MONITOR_TIMER, theApp.m_general_data.monitor_time_span, NULL);
    }

#ifndef WITHOUT_TEMPERATURE
    if (is_hardware_monitor_item_changed)
    {
        //If hardware monitoring is disabled, destroy the hardware monitor object
        if (theApp.m_general_data.hardware_monitor_item == 0)
        {
            CSingleLock sync(&theApp.m_minitor_lib_critical, TRUE);
            theApp.m_pMonitor.reset();
        }
        else if (theApp.m_pMonitor != nullptr)
        {
            theApp.UpdateOpenHardwareMonitorEnableState();
        }
        else if (IsTemperatureNeeded())
        {
            theApp.InitOpenHardwareLibInThread();
        }
        //Update taskbar window context menu
        //theApp.UpdateTaskbarWndMenu();
    }
#endif

    if (is_always_on_top_changed)
    {
        SetAlwaysOnTop();
    }

    if (is_mouse_penerate_changed)
    {
        SetMousePenetrate();
        if (!theApp.m_general_data.show_notify_icon && theApp.IsForceShowNotifyIcon())   //When mouse click-through is enabled, show the notification icon if it is hidden, otherwise the context menu cannot be opened
        {
            //Add notification area icon
            AddNotifyIcon();
            theApp.m_general_data.show_notify_icon = true;
        }
    }

    if (is_alow_out_of_border_changed)
    {
        CheckWindowPos();
    }

    if (is_show_notify_icon_changed)
    {
        if (theApp.IsForceShowNotifyIcon())
            theApp.m_general_data.show_notify_icon = true;
        if (theApp.m_general_data.show_notify_icon)
            AddNotifyIcon();
        else
            DeleteNotifyIcon();
    }

    if (is_skin_data_changed)
    {
        //Save current skin settings to SkinManager
        SkinSettingData skin_data = theApp.m_main_wnd_data.ToSkinSettingData();
        CSkinManager::Instance().AddSkinSettingData(theApp.m_cfg_data.m_skin_name, skin_data);
        CSkinManager::Instance().Save();
    }

    Invalidate(FALSE);
    UpdateWindow();
    theApp.SaveConfig();
    theApp.SaveGlobalConfig();
}

void CMetricsMonitorDlg::SetItemPosition()
{
    CSkinFile::Layout layout = m_skin.GetEffectiveLayout(theApp.m_cfg_data.m_show_more_info);
    SetWindowPos(nullptr, 0, 0, layout.width, layout.height, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
}

bool CMetricsMonitorDlg::LoadSkinLayout()
{
    bool rtn = m_skin.Load(CSkinManager::Instance().GetSkinName(m_skin_selected));
    if (m_skin.GetLayoutInfo().no_label)        //If the skin layout does not display text, disallow swapping upload and download positions because they are fixed in the skin
        theApp.m_main_wnd_data.swap_up_down = false;
    return rtn;
}

void CMetricsMonitorDlg::LoadBackGroundImage()
{
    CImage img_tmp;
    CSkinFile::Layout eff_layout = m_skin.GetEffectiveLayout(theApp.m_cfg_data.m_show_more_info);
    CSize image_size(eff_layout.width, eff_layout.height);

    //Create window region
    CImage img_mask;
    //Load mask image
    if (theApp.m_cfg_data.m_show_more_info)
        img_tmp.Load((theApp.m_skin_path + CSkinManager::Instance().GetSkinName(m_skin_selected) + BACKGROUND_MASK_L).c_str());
    else
        img_tmp.Load((theApp.m_skin_path + CSkinManager::Instance().GetSkinName(m_skin_selected) + BACKGROUND_MASK_S).c_str());
    CRgn wnd_rgn;
    if (!img_tmp.IsNull())
    {
        CDrawCommon::BitmapStretch(&img_tmp, &img_mask, image_size);        //Stretch mask image
        CBitmap bitmap;
        bitmap.Attach(img_mask);
        CDrawCommon::GetRegionFromImage(wnd_rgn, bitmap, 128);      //Obtain window region from mask image
        bitmap.Detach();
    }
    else
    {
        wnd_rgn.CreateRectRgnIndirect(CRect(CPoint(0, 0), image_size));     //If loading mask image fails, use window size as window region
    }
    //Avoid obtaining an empty window region
    CRgn empty_rgn;
    empty_rgn.CreateRectRgnIndirect(CRect{});   //Create an empty CRgn object
    if (wnd_rgn.EqualRgn(&empty_rgn))
        wnd_rgn.SetRectRgn(CRect(CPoint(0, 0), image_size));    //If the retrieved window region is empty, use the window size as the window region
    SetWindowRgn(wnd_rgn, TRUE);        //Set window region
    wnd_rgn.DeleteObject();
    empty_rgn.DeleteObject();
}

void CMetricsMonitorDlg::SetTextFont()
{
    theApp.m_main_wnd_data.font.size = (std::max)(MIN_FONT_SIZE, (std::min)(MAX_FONT_SIZE, theApp.m_main_wnd_data.font.size));
    float prevScale = m_skin.GetFontScale();
    m_skin.SetSettingData(theApp.m_main_wnd_data.ToSkinSettingData());
    float newScale = m_skin.GetFontScale();
    if (std::fabs(newScale - prevScale) > 0.001f && ::IsWindow(m_hWnd))
    {
        LoadBackGroundImage();
        SetItemPosition();
        CheckWindowPos();
        Invalidate(FALSE);
    }
}

bool CMetricsMonitorDlg::IsTaskbarWndValid() const
{
    return m_tBarDlg != nullptr && ::IsWindow(m_tBarDlg->GetSafeHwnd());
}

void CMetricsMonitorDlg::TaskbarShowHideItem(DisplayItem type)
{
    if (IsTaskbarWndValid())
    {
        bool show = (theApp.m_taskbar_data.display_item.Contains(type));
        if (show)
        {
            theApp.m_taskbar_data.display_item.Remove(type);
        }
        else
        {
            theApp.m_taskbar_data.display_item.Add(type);
        }
        //CloseTaskBarWnd();
        //OpenTaskBarWnd();
        m_tBarDlg->WidthChanged();
    }
}

void CMetricsMonitorDlg::CheckClickedItem(CPoint point)
{
    CSkinFile::Layout skin_layout = m_skin.GetEffectiveLayout(theApp.m_cfg_data.m_show_more_info); //Current skin layout (scaled with font size)
    int item_h = m_skin.GetEffectiveTextHeight();
    for (const auto& layout_item : skin_layout.layout_items)
    {
        CRect rect(CPoint(layout_item.second.x, layout_item.second.y), CSize(layout_item.second.width, item_h));
        if (rect.PtInRect(point))
        {
            m_clicked_item = layout_item.first;
            break;
        }
    }
}

void CMetricsMonitorDlg::ApplySkin(int skin_index, bool save_config)
{
    if (skin_index < 0 || skin_index >= CSkinManager::Instance().Size())
        return;
    m_skin_selected = skin_index;
    theApp.m_cfg_data.m_skin_name = CSkinManager::Instance().GetSkinName(m_skin_selected);
    //Get skin layout
    LoadSkinLayout();
    //Load background image
    LoadBackGroundImage();
    //Get skin settings
    SkinSettingData cur_skin_data;
    if (!CSkinManager::Instance().GetSkinSettingDataByIndex(m_skin_selected, cur_skin_data))
    {
        CSkinManager::SkinSettingDataFronSkin(cur_skin_data, m_skin);
    }
    {
        SkinSettingData skin_def;
        CSkinManager::SkinSettingDataFronSkin(skin_def, m_skin);
        COLORREF fallback_clr = skin_def.text_colors.empty() ? RGB(255, 255, 255) : skin_def.text_colors.begin()->second;
        std::set<CommonDisplayItem> all_skin_items;
        m_skin.GetSkinDisplayItems(all_skin_items);
        for (const auto& item : all_skin_items)
        {
            auto def_it = skin_def.text_colors.find(item);
            COLORREF item_def = (def_it != skin_def.text_colors.end()) ? def_it->second : fallback_clr;
            if (cur_skin_data.text_colors.find(item) == cur_skin_data.text_colors.end())
                cur_skin_data.text_colors[item] = item_def;
            if (cur_skin_data.text_value_colors.find(item) == cur_skin_data.text_value_colors.end())
                cur_skin_data.text_value_colors[item] = cur_skin_data.text_colors[item];
        }
    }
    theApp.m_main_wnd_data.FormSkinSettingData(cur_skin_data);
    // Keep Memory, Disk, and Motherboard labels synced with active UI language and compact/expanded toggle
    ApplyMetricLabelMode(false);
    // Sync open modeless OptionsDlg so auto-save never overwrites the new skin with the previous skin's colors/font/texts
    {
        HWND hOpt = CBaseDialog::GetUniqueHandel(_T("OptionsDlg"));
        if (hOpt != NULL && ::IsWindow(hOpt))
        {
            if (COptionsDlg* pOpt = dynamic_cast<COptionsDlg*>(CWnd::FromHandlePermanent(hOpt)))
            {
                pOpt->m_tab1_dlg.SyncSkinSettings(theApp.m_main_wnd_data.ToSkinSettingData());
                pOpt->SnapshotSavedData();
            }
        }
    }
    SetTextFont();
    SetItemPosition();
    Invalidate(FALSE);      //Immediately refresh window info after changing skin
    //Reset WS_EX_LAYERED style to fix display glitches when switching between png and bmp skins
    //Clear layered window style
    SetWindowLong(m_hWnd, GWL_EXSTYLE, GetWindowLong(m_hWnd, GWL_EXSTYLE) & ~WS_EX_LAYERED);
    //Reset opacity
    SetTransparency();
    Invalidate(FALSE);
    UpdateWindow();
    WidgetDisplayItemsDlg::RefreshIfOpen();
    UnifiedMetricsDlg::RefreshIfOpen(true);
    RefreshMetricActiveDots(true);

    if (save_config)
        theApp.SaveConfig();
}

bool CMetricsMonitorDlg::IsTemperatureNeeded() const
{
    //Check whether information needs to be retrieved from OpenHardwareMonitor.
    //// Returns true only if at least one of CPU temp, GPU usage, GPU temp, disk temp, or motherboard temp is shown in the main or taskbar window
    //bool needed = false;
    //if (theApp.m_cfg_data.m_show_task_bar_wnd && IsTaskbarWndValid())
    //{
    //    needed |= m_tBarDlg->IsShowCpuTemperature();
    //    needed |= m_tBarDlg->IsShowGpu();
    //    needed |= m_tBarDlg->IsShowGpuTemperature();
    //    needed |= m_tBarDlg->IsShowHddTemperature();
    //    needed |= m_tBarDlg->IsShowMainboardTemperature();
    //    needed |= (::IsWindow(m_tBarDlg->m_tool_tips.GetSafeHwnd()) && m_tBarDlg->m_tool_tips.IsWindowVisible());
    //}

    //if (!theApp.m_cfg_data.m_hide_main_window)
    //{
    //    const CSkinFile::Layout& skin_layout{ theApp.m_cfg_data.m_show_more_info ? m_skin.GetLayoutInfo().layout_l : m_skin.GetLayoutInfo().layout_s }; //Current skin layout
    //    needed |= skin_layout.GetItem(TDI_CPU_TEMP).show;
    //    needed |= skin_layout.GetItem(TDI_GPU_USAGE).show;
    //    needed |= skin_layout.GetItem(TDI_GPU_TEMP).show;
    //    needed |= skin_layout.GetItem(TDI_HDD_TEMP).show;
    //    needed |= skin_layout.GetItem(TDI_MAIN_BOARD_TEMP).show;
    //    needed |= (::IsWindow(m_tool_tips.GetSafeHwnd()) && m_tool_tips.IsWindowVisible());
    //}
    //return needed;

    return theApp.m_general_data.IsHardwareEnable(HI_CPU) || theApp.m_general_data.IsHardwareEnable(HI_GPU)
        || theApp.m_general_data.IsHardwareEnable(HI_HDD) || theApp.m_general_data.IsHardwareEnable(HI_MBD);
}

// CMetricsMonitorDlg message handlers

BOOL CMetricsMonitorDlg::OnInitDialog()
{
    CDialog::OnInitDialog();

    // Set the icon for this dialog.  When the application main window is not a dialog, the framework will automatically
    //  Perform this action
    SetIcon(m_hIcon, TRUE);         // Set large icon
    SetIcon(m_hIcon, FALSE);        // Set small icon

    // TODO: Add extra initialization code here
    SetWindowText(APP_NAME);
    //Set whether to hide taskbar icon
    ModifyStyleEx(WS_EX_APPWINDOW, WS_EX_TOOLWINDOW);

    theApp.DPIFromWindow(this);
    //Get screen size
    GetScreenSize();
    m_last_screen_rects = m_screen_rects;
    //::SystemParametersInfo(SPI_GETWORKAREA, 0, &m_screen_rect, 0);   // Get work area size

    //Initialize menu
    theApp.InitMenuResourse();
    //theApp.UpdateTaskbarWndMenu();

    //Initialize skin
    CSkinManager::Instance().Init();
    m_skin_selected = CSkinManager::Instance().FindSkinIndex(theApp.m_cfg_data.m_skin_name);

    //Get layout data for the currently selected skin
    if (LoadSkinLayout())
    {
        //Get current skin settings from SkinManager
        SkinSettingData cur_skin_data;
        CSkinManager::SkinSettingDataFronSkin(cur_skin_data, m_skin);   //Get default skin settings
        CSkinManager::Instance().GetSkinSettingDataByIndex(m_skin_selected, cur_skin_data); //Get user-saved data for the skin
        {
            SkinSettingData skin_def;
            CSkinManager::SkinSettingDataFronSkin(skin_def, m_skin);
            COLORREF fallback_clr = skin_def.text_colors.empty() ? RGB(255, 255, 255) : skin_def.text_colors.begin()->second;
            std::set<CommonDisplayItem> all_skin_items;
            m_skin.GetSkinDisplayItems(all_skin_items);
            for (const auto& item : all_skin_items)
            {
                auto def_it = skin_def.text_colors.find(item);
                COLORREF item_def = (def_it != skin_def.text_colors.end()) ? def_it->second : fallback_clr;
                if (cur_skin_data.text_colors.find(item) == cur_skin_data.text_colors.end())
                    cur_skin_data.text_colors[item] = item_def;
                if (cur_skin_data.text_value_colors.find(item) == cur_skin_data.text_value_colors.end())
                    cur_skin_data.text_value_colors[item] = cur_skin_data.text_colors[item];
            }
        }
        theApp.m_main_wnd_data.FormSkinSettingData(cur_skin_data);
        // Keep Memory, Disk, Motherboard, Traffic, and CPU Freq labels synced with active UI language
        ApplyMetricLabelMode(false);
        ReconcileMetricLabelsForLanguage(m_skin.GetLayoutInfo().no_label, true);
    }

    //Set window opacity
    SetTransparency();

    IniConnection();    //Initialize connection

    //If mouse click-through or hide main window is enabled at startup and the taskbar window is hidden, show the notification area icon
    if ((theApp.m_main_wnd_data.m_mouse_penetrate || theApp.m_cfg_data.m_hide_main_window) && !theApp.m_cfg_data.m_show_task_bar_wnd)
        theApp.m_general_data.show_notify_icon = true;

    //Load notification area icon
    theApp.m_notify_icons[0] = (HICON)LoadImage(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDR_MAINFRAME), IMAGE_ICON, theApp.DPI(16), theApp.DPI(16), LR_DEFAULTCOLOR | LR_CREATEDIBSECTION);
    theApp.m_notify_icons[1] = (HICON)LoadImage(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDI_NOFITY_ICON2), IMAGE_ICON, theApp.DPI(16), theApp.DPI(16), LR_DEFAULTCOLOR | LR_CREATEDIBSECTION);
    theApp.m_notify_icons[2] = (HICON)LoadImage(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDI_NOFITY_ICON3), IMAGE_ICON, theApp.DPI(16), theApp.DPI(16), LR_DEFAULTCOLOR | LR_CREATEDIBSECTION);
    theApp.m_notify_icons[3] = (HICON)LoadImage(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDI_NOFITY_ICON), IMAGE_ICON, theApp.DPI(16), theApp.DPI(16), LR_DEFAULTCOLOR | LR_CREATEDIBSECTION);
    theApp.m_notify_icons[4] = (HICON)LoadImage(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDI_NOFITY_ICON4), IMAGE_ICON, theApp.DPI(16), theApp.DPI(16), LR_DEFAULTCOLOR | LR_CREATEDIBSECTION);
    theApp.m_notify_icons[5] = (HICON)LoadImage(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDI_NOTIFY_ICON5), IMAGE_ICON, theApp.DPI(16), theApp.DPI(16), LR_DEFAULTCOLOR | LR_CREATEDIBSECTION);

    //Set notification area icon
    m_ntIcon.cbSize = sizeof(NOTIFYICONDATA);   //Size of this struct variable
    if (theApp.m_cfg_data.m_notify_icon_selected < 0 || theApp.m_cfg_data.m_notify_icon_selected >= MAX_NOTIFY_ICON)
        theApp.m_cfg_data.m_notify_icon_selected = 0;
    m_ntIcon.hIcon = theApp.m_notify_icons[theApp.m_cfg_data.m_notify_icon_selected];       //Set icon
    m_ntIcon.hWnd = this->m_hWnd;               //Window handle receiving tray icon notification messages
    CString atip;           //Tooltip displayed when hovering over the icon
#ifdef _DEBUG
    atip = CCommon::LoadText(IDS_METRICSMONITOR, _T(" (Debug)"));
#else
    atip = CCommon::LoadText(IDS_METRICSMONITOR);
#endif
    //wcscpy_s(m_ntIcon.szTip, 128, strTip);
    CCommon::WStringCopy(m_ntIcon.szTip, 128, atip.GetString());
    m_ntIcon.uCallbackMessage = MY_WM_NOTIFYICON;
    // Omit NIF_TIP/NIF_SHOWTIP and use NOTIFYICON_VERSION_4 to render our own dark tray tooltip popup
    m_ntIcon.uFlags = NIF_MESSAGE | NIF_ICON;
    m_ntIcon.uVersion = NOTIFYICON_VERSION_4;
    if (theApp.m_general_data.show_notify_icon)
    {
        ::Shell_NotifyIcon(NIM_ADD, &m_ntIcon);
        ::Shell_NotifyIcon(NIM_SETVERSION, &m_ntIcon);
    }

    //Load traffic history records
    LoadHistoryTraffic();

    //Set a 1000 ms timer
    SetTimer(MAIN_TIMER, 1000, NULL);

    SetTimer(MONITOR_TIMER, theApp.m_general_data.monitor_time_span, NULL);
    AfxBeginThread(MonitorThreadCallback, (LPVOID)this);

    //Initialize window position
    SetItemPosition();
    if (theApp.m_cfg_data.m_position_x != -1 && theApp.m_cfg_data.m_position_y != -1)
        SetWindowPos(nullptr, theApp.m_cfg_data.m_position_x, theApp.m_cfg_data.m_position_y, 0, 0, SWP_NOZORDER | SWP_NOSIZE);
    else
        MoveToDefaultCorner();
    CheckWindowPos();

    //Load background image
    LoadBackGroundImage();

    //Set font
    SetTextFont();

    //Get startup time
    GetLocalTime(&m_start_time);

    //Initialize tooltip (disable fade/animate for custom opacity; 1s initial/reshow delay so fast right-clicks never overlap)
    m_tool_tips.Create(this, TTS_ALWAYSTIP | TTS_NOFADE | TTS_NOANIMATE);
    DarkMode::ApplyToTooltip(m_tool_tips.GetSafeHwnd(), 3500, m_hWnd);
    DarkMode::SetTooltipOpacity(m_tool_tips.GetSafeHwnd(), theApp.m_cfg_data.m_widget_tooltip_opacity);
    m_tool_tips.SetDelayTime(TTDT_INITIAL, 1000);
    m_tool_tips.SetDelayTime(TTDT_RESHOW, 1000);
    m_tool_tips.SetMaxTipWidth(600);
    m_tool_tips.AddTool(this, _T(""));

    //If hiding the main window at startup is set, or the window is at the top-left corner, initially set its opacity to 0
    if (theApp.m_cfg_data.m_hide_main_window || (theApp.m_cfg_data.m_position_x == 0 && theApp.m_cfg_data.m_position_y == 0))
        SetTransparency(0);

    SetTimer(TASKBAR_TIMER, 100, NULL);

#ifndef WITHOUT_TEMPERATURE
    // Automatically migrate any legacy HKCU\Run entry to a HighestAvailable Task Scheduler task
    // because Windows Explorer silently skips requireAdministrator executables in HKCU\Run when UAC is on.
    if (CMetricsMonitorApp::IsUacEnabled())
    {
        std::wstring regPath;
        if (theApp.GetAutoRun(&regPath, false))
            theApp.SetAutoRun(true, true);
    }
#endif

    return TRUE;  // Return TRUE unless you set the focus to a control
}


//Called by the system to obtain the cursor when the user drags the minimized window
//Show.
HCURSOR CMetricsMonitorDlg::OnQueryDragIcon()
{
    return static_cast<HCURSOR>(m_hIcon);
}

//Calculate how many times the Monitor timer fires in the specified number of seconds
static int GetMonitorTimerCount(int second)
{
    int count = second * 1000 / theApp.m_general_data.monitor_time_span;
    if (count <= 0) count = 1;
    return count;
}


void CMetricsMonitorDlg::DoMonitorAcquisition()
{
    //Get network connection speed
    int rtn{};
    auto getLfTable = [&]() {
        __try
        {
            rtn = GetIfTable(m_pIfTable, &m_dwSize, FALSE);
        }
        __except (EXCEPTION_EXECUTE_HANDLER)
        {
            free(m_pIfTable);
            m_dwSize = sizeof(MIB_IFTABLE);
            m_pIfTable = (MIB_IFTABLE*)malloc(m_dwSize);
            rtn = GetIfTable(m_pIfTable, &m_dwSize, FALSE);
            if (rtn == ERROR_INSUFFICIENT_BUFFER)	//If the return value is ERROR_INSUFFICIENT_BUFFER, m_pIfTable is not large enough
            {
                free(m_pIfTable);
                m_pIfTable = (MIB_IFTABLE*)malloc(m_dwSize);	//Reallocate a memory block with the new size
            }
            GetIfTable(m_pIfTable, &m_dwSize, FALSE);
        }
    };

    getLfTable();

    if (!theApp.m_cfg_data.m_select_all)        //Get network speed of the currently selected connection
    {
        auto table = GetConnectIfTable(m_connection_selected);
        m_in_bytes = table.dwInOctets;
        m_out_bytes = table.dwOutOctets;
    }
    else        //Get network speeds for all connections
    {
        m_in_bytes = 0;
        m_out_bytes = 0;
        for (size_t i{}; i < m_connections.size(); i++)
        {
            auto table = GetConnectIfTable(i);
            //if (i > 0 && m_pIfTable->table[m_connections[i].index].dwInOctets == m_pIfTable->table[m_connections[i - 1].index].dwInOctets
            //  && m_pIfTable->table[m_connections[i].index].dwOutOctets == m_pIfTable->table[m_connections[i - 1].index].dwOutOctets)
            //  continue;       //The connection list may contain duplicate entries; when totaling speed across all connections, ignore entries with identical sent and received byte counts
            m_in_bytes += table.dwInOctets;
            m_out_bytes += table.dwOutOctets;
        }
    }

    unsigned __int64 cur_in_speed{}, cur_out_speed{};       //Upload and download speeds during the current monitoring interval

    //Network speed is invalid if sent/received bytes are 0, last sent/received bytes are 0, or the current connection changed
    if ((m_in_bytes == 0 && m_out_bytes == 0) || (m_last_in_bytes == 0 && m_last_out_bytes == 0) || m_connection_change_flag
        || m_last_in_bytes > m_in_bytes || m_last_out_bytes > m_out_bytes)
    {
        cur_in_speed = 0;
        cur_out_speed = 0;
    }
    else
    {
        cur_in_speed = m_in_bytes - m_last_in_bytes;
        cur_out_speed = m_out_bytes - m_last_out_bytes;
    }
    //// If greater than 1GB/s, an anomaly likely occurred and the speed is invalid
    //if (cur_in_speed > 1073741824)
    //  cur_in_speed = 0;
    //if (cur_out_speed > 1073741824)
    //  cur_out_speed = 0;

    //Calculate time interval between two network speed samples
    static ULONGLONG last_net_speed_time = 0;
    ULONGLONG net_speed_time = CCommon::GetCurrentTimeSinceEpochMilliseconds();
    int time_span = theApp.m_general_data.monitor_time_span;
    if (last_net_speed_time != 0)
        time_span = static_cast<int>(net_speed_time - last_net_speed_time);
    last_net_speed_time = net_speed_time;

    //Convert traffic for the current monitoring interval to traffic per second
    theApp.m_in_speed = static_cast<unsigned __int64>(cur_in_speed * 1000 / time_span);
    theApp.m_out_speed = static_cast<unsigned __int64>(cur_out_speed * 1000 / time_span);

    m_connection_change_flag = false;    //Clear connection changed flag

    m_last_in_bytes = m_in_bytes;
    m_last_out_bytes = m_out_bytes;

    //In auto-select mode, if there is no network speed for 30 consecutive seconds, the selected connection may be wrong, so re-run auto-select
    if (theApp.m_cfg_data.m_auto_select)
    {
        if (cur_in_speed == 0 && cur_out_speed == 0)
            m_zero_speed_cnt++;
        else
            m_zero_speed_cnt = 0;
        if (m_zero_speed_cnt >= GetMonitorTimerCount(30))
        {
            AutoSelect();
            m_zero_speed_cnt = 0;
        }
    }

    //Check whether the current date has changed; if so, insert a new date into the traffic history list
    SYSTEMTIME current_time;
    GetLocalTime(&current_time);
    static int last_check_day = -1;  //Used to detect date changes and reset save state
    if (m_history_traffic.GetTodayTraffic().day != current_time.wDay)
    {
        m_history_traffic.OnDateChanged();
        theApp.m_today_up_traffic = 0;
        theApp.m_today_down_traffic = 0;
        last_check_day = -1;  //Reset date marker so save state is reinitialized on the next check
    }

    //Calculate total traffic used today
    theApp.m_today_up_traffic += cur_out_speed;
    theApp.m_today_down_traffic += cur_in_speed;
    m_history_traffic.GetTodayTraffic().up_kBytes = theApp.m_today_up_traffic / 1024u;
    m_history_traffic.GetTodayTraffic().down_kBytes = theApp.m_today_down_traffic / 1024u;
    //Save traffic history every 30 seconds
    if (m_monitor_time_cnt % GetMonitorTimerCount(30) == GetMonitorTimerCount(30) - 1)
    {
        static unsigned __int64 last_today_kbytes = 0;
        static bool last_today_kbytes_initialized = false;
        unsigned __int64 current_kbytes = m_history_traffic.GetTodayTraffic().kBytes();
        
        //If the date changed, reset initialization state
        if (last_check_day != current_time.wDay)
        {
            last_today_kbytes_initialized = false;
            last_check_day = current_time.wDay;
        }
        
        //Initialize on first check; do not save
        if (!last_today_kbytes_initialized)
        {
            last_today_kbytes = current_kbytes;
            last_today_kbytes_initialized = true;
        }
        else
        {
            //Save history traffic records only when traffic changes by more than 10MB within 30 seconds to avoid excessive disk writes
            unsigned __int64 change_kbytes = current_kbytes - last_today_kbytes;
            if (change_kbytes >= 10240u) // 10MB = 10240KB
            {
                SaveHistoryTraffic();
                last_today_kbytes = current_kbytes;
            }
        }
    }

    if (rtn == ERROR_INSUFFICIENT_BUFFER)
    {
        IniConnection();
        CString info;
        info.Format(_T("Network interface query returned ERROR_INSUFFICIENT_BUFFER; connection reinitialized. (Total restarts: %d)"), m_restart_cnt);
        CCommon::WriteLog(info, theApp.m_log_path.c_str());
    }

    if (m_monitor_time_cnt % GetMonitorTimerCount(3) == GetMonitorTimerCount(3) - 1)
    {
        //Reacquire current connection count
        static DWORD last_interface_num = -1;
        DWORD interface_num;
        GetNumberOfInterfaces(&interface_num);
        if (last_interface_num != -1 && interface_num != last_interface_num)    //If the number of connections changed, reinitialize the connection
        {
            if (theApp.m_debug_log)
            {
                CString info;
                info.Format(_T("Network interface count changed (%lu -> %lu); connection reinitialized. (Total restarts: %d)"),
                    static_cast<unsigned long>(last_interface_num), static_cast<unsigned long>(interface_num), m_restart_cnt + 1);
                CCommon::WriteLog(info, theApp.m_log_path.c_str());
            }
            IniConnection();
            last_interface_num = interface_num;
        }

        string descr;
        descr = (const char*)GetConnectIfTable(m_connection_selected).bDescr;
        if (descr != theApp.m_cfg_data.m_connection_name)
        {
            //Write additional debug information
            if (theApp.m_debug_log)
            {
                CString log_str;
                log_str = _T("Connection name mismatch:\r\n");
                log_str += _T("IfTable description: ");
                log_str += descr.c_str();
                log_str += _T("\r\nm_connection_name: ");
                log_str += theApp.m_cfg_data.m_connection_name.c_str();
                CCommon::WriteLog(log_str, (theApp.m_config_dir + L"erro_log\\connections.log").c_str());
            }

            IniConnection();
            CString info;
            info.Format(_T("An exception may have occurred: the selected connection does not match the expected adapter. The connection has been recovered. (Total restarts: %d)"), m_restart_cnt);
            CCommon::WriteLog(info, theApp.m_log_path.c_str());
        }
    }

    bool lite_version = false;
#ifdef WITHOUT_TEMPERATURE
    lite_version = true;
#endif

    bool cpu_freq_acquired = false;
    bool gpu_usage_acquired = false;
    m_get_disk_usage_by_pdh = false;

    //Get CPU usage
    theApp.m_cpu_usage = m_cpu_usage_helper.GetCpuUsage(theApp.m_general_data.cpu_usage_acquire_method == GeneralSettingData::CA_CPU_TIME);

    //Get CPU frequency
    //if (lite_version || is_arm64ec || !theApp.m_general_data.IsHardwareEnable(HI_CPU))
    //{
    if (m_cpu_freq_helper.GetCpuFreq(theApp.m_cpu_freq))
        cpu_freq_acquired = true;
    //}

    //Get GPU usage
    if (lite_version /*|| is_arm64ec*/ || !theApp.m_general_data.IsHardwareEnable(HI_GPU))
    {
        if (m_gpu_usage_helper.GetGpuUsage(theApp.m_gpu_usage))
            gpu_usage_acquired = true;
        else
            theApp.m_gpu_usage = -1;
    }

    //Get disk usage
    if (lite_version /*|| is_arm64ec*/ || !theApp.m_general_data.IsHardwareEnable(HI_HDD))
    {
        int disk_index = m_disk_usage_helper.FindDiskIndex(theApp.m_general_data.hard_disk_name);
        //Default to overall utilization if the target disk to monitor is not found
        if (disk_index < 0)
        {
            disk_index = m_disk_usage_helper.FindDiskIndex(L"_Total");
            if (disk_index >= 0)
            {
                theApp.m_general_data.hard_disk_name = L"_Total";
            }
            //Still have not found usage for disk 1
            else
            {
                const auto& disk_names = m_disk_usage_helper.GetDiskNames();
                if (!disk_names.empty())
                {
                    disk_index = 0;
                    theApp.m_general_data.hard_disk_name = disk_names.front();
                }
            }
        }
        if (m_disk_usage_helper.GetDiskUsage(disk_index, theApp.m_hdd_usage))
            m_get_disk_usage_by_pdh = true;
        else
            theApp.m_hdd_usage = -1;
    }

    //Get memory usage
    MEMORYSTATUSEX statex;
    statex.dwLength = sizeof(statex);
    GlobalMemoryStatusEx(&statex);
    theApp.m_memory_usage = statex.dwMemoryLoad;
    theApp.m_used_memory = static_cast<int>((statex.ullTotalPhys - statex.ullAvailPhys) / 1024);
    theApp.m_total_memory = static_cast<int>(statex.ullTotalPhys / 1024);

#ifndef WITHOUT_TEMPERATURE
    //Get temperature
    if (IsTemperatureNeeded() && theApp.m_pMonitor != nullptr)
    {
        CSingleLock sync(&theApp.m_minitor_lib_critical, TRUE);
        CString error_info = CCommon::LoadText(IDS_HARDWARE_INFO_ACQUIRE_FAILED_ERROR);

        auto getHardwareInfo = [&]() {
            __try
            {
                theApp.m_pMonitor->GetHardwareInfo();
            }
            __except (EXCEPTION_EXECUTE_HANDLER)
            {
                AfxMessageBox(error_info, MB_ICONERROR | MB_OK);
            }
        };

        getHardwareInfo();
        static std::wstring last_monitor_error;
        auto monitor_error_message{ OpenHardwareMonitorApi::GetErrorMessage() };
        if (!monitor_error_message.empty() && monitor_error_message != last_monitor_error)
        {
            last_monitor_error = monitor_error_message;
            CCommon::WriteLog(monitor_error_message.c_str(), theApp.m_log_path.c_str());
            AfxMessageBox(monitor_error_message.c_str(), MB_ICONERROR | MB_OK);
        }
        else if (monitor_error_message.empty())
        {
            last_monitor_error.clear();
        }
        //theApp.m_cpu_temperature = theApp.m_pMonitor->CpuTemperature();
        theApp.m_gpu_temperature = theApp.m_pMonitor->GpuTemperature();
        //theApp.m_hdd_temperature = theApp.m_pMonitor->HDDTemperature();
        theApp.m_main_board_temperature = theApp.m_pMonitor->MainboardTemperature();
        if (!gpu_usage_acquired)
            theApp.m_gpu_usage = theApp.m_pMonitor->GpuUsage();
        if (!cpu_freq_acquired)
            theApp.m_cpu_freq = theApp.m_pMonitor->CpuFreq();
        //Get CPU temperature
        if (!theApp.m_pMonitor->AllCpuTemperature().empty())
        {
            if (theApp.m_general_data.cpu_core_name.empty()
                || theApp.m_general_data.cpu_core_name == L"Core Average"
                || theApp.m_general_data.cpu_core_name == CCommon::LoadText(IDS_AVREAGE_TEMPERATURE).GetString())  //If average temperature is selected
            {
                theApp.m_cpu_temperature = theApp.m_pMonitor->CpuTemperature();
            }
            else
            {
                auto iter = theApp.m_pMonitor->AllCpuTemperature().find(theApp.m_general_data.cpu_core_name);
                if (iter == theApp.m_pMonitor->AllCpuTemperature().end())
                {
                    iter = theApp.m_pMonitor->AllCpuTemperature().begin();
                    theApp.m_general_data.cpu_core_name = iter->first;
                }
                theApp.m_cpu_temperature = iter->second;
            }
        }
        else
        {
            theApp.m_cpu_temperature = -1;
        }
        //Get disk temperature
        if (!theApp.m_pMonitor->AllHDDTemperature().empty())
        {
            auto iter = theApp.m_pMonitor->AllHDDTemperature().find(theApp.m_general_data.hard_disk_name);
            if (iter == theApp.m_pMonitor->AllHDDTemperature().end())
            {
                iter = theApp.m_pMonitor->AllHDDTemperature().begin();
                theApp.m_general_data.hard_disk_name = iter->first;
            }
            theApp.m_hdd_temperature = iter->second;
        }
        else
        {
            theApp.m_hdd_temperature = -1;
        }
        //Get disk usage
        if (!m_get_disk_usage_by_pdh)
        {
            if (!theApp.m_pMonitor->AllHDDUsage().empty())
            {
                auto iter = theApp.m_pMonitor->AllHDDUsage().find(theApp.m_general_data.hard_disk_name);
                if (iter == theApp.m_pMonitor->AllHDDUsage().end())
                {
                    iter = theApp.m_pMonitor->AllHDDUsage().begin();
                    theApp.m_general_data.hard_disk_name = iter->first;
                }
                theApp.m_hdd_usage = iter->second;
            }
            else
            {
                theApp.m_hdd_usage = -1;
            }
        }
    }
#endif

    //Notify plugins to fetch data and pass monitoring data to plugins
    for (const auto& plugin_info : theApp.m_plugins.GetPlugins())
    {
        if (plugin_info.plugin != nullptr)
        {
            plugin_info.plugin->DataRequired();
            ITMPlugin::MonitorInfo monitor_info;
            monitor_info.up_speed = theApp.m_out_speed;
            monitor_info.down_speed = theApp.m_in_speed;
            monitor_info.cpu_usage = theApp.m_cpu_usage;
            monitor_info.memory_usage = theApp.m_memory_usage;
            monitor_info.gpu_usage = theApp.m_gpu_usage;
            monitor_info.hdd_usage = theApp.m_hdd_usage;
            monitor_info.cpu_temperature = theApp.m_cpu_temperature;
            monitor_info.gpu_temperature = theApp.m_gpu_temperature;
            monitor_info.hdd_temperature = theApp.m_hdd_temperature;
            monitor_info.cpu_freq = theApp.m_cpu_freq;
            monitor_info.main_board_temperature = theApp.m_main_board_temperature;
            plugin_info.plugin->OnMonitorInfo(monitor_info);
        }
    }

    m_monitor_time_cnt++;

    //Send monitoring info update message
    SendMessage(WM_MONITOR_INFO_UPDATED);
}

UINT CMetricsMonitorDlg::MonitorThreadCallback(LPVOID dwUser)
{
    CMetricsMonitorDlg* pThis = (CMetricsMonitorDlg*)dwUser;
    while (true)
    {
        //Fetch monitoring data once
        if (pThis->m_monitor_data_required)
        {
            pThis->DoMonitorAcquisition();
            //Reset flag after monitoring data is retrieved
            pThis->m_monitor_data_required = false;
        }
        else
        {
            Sleep(10);
        }

        // Check exit flag
        if (pThis->m_is_thread_exit)
        {
            // Signal event to notify the main thread that the worker thread has exited
            pThis->m_threadExitEvent.SetEvent();
            return 0;
        }
    }

    return 0;
}


void CMetricsMonitorDlg::ExitMonitorThread()
{
    // Notify thread to exit
    m_is_thread_exit = true;

    // Wait for thread to exit
    ::WaitForSingleObject(m_threadExitEvent.m_hObject, 1000);
}


void CMetricsMonitorDlg::OnTimer(UINT_PTR nIDEvent)
{
    // TODO: Add message handler code here and/or call default
    if (nIDEvent == MONITOR_TIMER)
    {
        //Notify thread to fetch monitoring data
        m_monitor_data_required = true;
    }

    if (nIDEvent == MAIN_TIMER)
    {
        m_timer_cnt++;
        // Check automatic scheduled .env backup once every ~60 seconds (zero overhead)
        if ((m_timer_cnt % 60) == 10)
            BackupManager::CheckAndRunScheduledBackup();
        if (m_first_start)      //This if statement runs 1 second after program startup
        {
            //Placing the window topmost handling here is used to resolve
            //Placing it in the init function may cause setting topmost to fail
            SetAlwaysOnTop();       //Set window always on top
            SetMousePenetrate();    //Set mouse click-through
            if (theApp.m_cfg_data.m_hide_main_window)   //Set whether to hide main window
                ShowWindow(SW_HIDE);

            //Open taskbar window
            if (theApp.m_cfg_data.m_show_task_bar_wnd && m_tBarDlg == nullptr)
                OpenTaskBarWnd();

            //If the window position is (0, 0), MoveWindow has no effect during initialization, so move the window once more
            if (theApp.m_cfg_data.m_position_x == 0 && theApp.m_cfg_data.m_position_y == 0)
            {
                SetWindowPos(nullptr, theApp.m_cfg_data.m_position_x, theApp.m_cfg_data.m_position_y, 0, 0, SWP_NOZORDER | SWP_NOSIZE);
            }
            SetTransparency();              //Reset window opacity

            //Check whether DPI at the main window's position has changed
            UINT dpi_x, dpi_y;
            CRect rect;
            GetWindowRect(rect);
            bool rtn = theApp.DPIFromRect(rect, & dpi_x, & dpi_y);
            int dpi = static_cast<int>(dpi_x);
            if (rtn && dpi != theApp.GetDpi())
            {
                theApp.SetDPI(dpi_x);
                LoadSkinLayout();   //Get layout data for the currently selected skin
                SetItemPosition();  //Initialize window position
                LoadBackGroundImage();
                SetTextFont();      //Reload font
                Invalidate(FALSE);  //Redraw UI
            }

            m_first_start = false;
        }

        if (theApp.m_main_wnd_data.m_always_on_top && !theApp.m_cfg_data.m_hide_main_window)
        {
            //Check every 1 second whether the foreground window is fullscreen
            CRect rect;
            GetWindowRect(rect);
            HMONITOR h_current_monitor = ::MonitorFromRect(&rect, MONITOR_DEFAULTTONEAREST);
            m_is_foreground_fullscreen = CCommon::IsForegroundFullscreen(h_current_monitor);
            if (theApp.m_main_wnd_data.hide_main_wnd_when_fullscreen)       //When "Hide floating window in fullscreen" is enabled
            {
                if (m_is_foreground_fullscreen || theApp.m_cfg_data.m_hide_main_window)
                    ShowWindow(SW_HIDE);
                else
                    ShowWindow(SW_RESTORE);
            }
            else            //If "hide floating window in fullscreen" is not enabled, set the window topmost once when a program enters fullscreen
            {
                static bool last_foreground_fullscreen;
                if (!last_foreground_fullscreen && m_is_foreground_fullscreen)
                {
                    SetAlwaysOnTop();
                }
                last_foreground_fullscreen = m_is_foreground_fullscreen;
            }
        }

        if (!m_menu_popuped)
        {
            //A few seconds after startup, re-apply "Always on top", "Mouse click-through", and "Hide main window" settings to ensure they take effect
            if (m_timer_cnt == 5 || m_timer_cnt == 9)
            {
                if (!theApp.m_cfg_data.m_hide_main_window)
                {
                    SetAlwaysOnTop();
                    SetMousePenetrate();
                }
                else
                {
                    ShowWindow(SW_HIDE);
                }
            }

            if (m_timer_cnt % 300 == 299 && CBaseDialog::IsAllDialogClosed() && !theApp.m_cfg_data.m_hide_main_window && theApp.m_main_wnd_data.m_always_on_top)
            {
                SetAlwaysOnTop();       //Set window topmost every 5 minutes
            }
        }
        else
        {
            m_tool_tips.Pop();          //Do not show tooltip when the context menu is open
        }

        if (m_timer_cnt % 30 == 26)     //Check window position every 30 seconds and save settings when it changes
        {
            static int last_pos_x{ -1 }, last_pos_y{ -1 };
            if (last_pos_x != theApp.m_cfg_data.m_position_x || last_pos_y != theApp.m_cfg_data.m_position_y)
            {
                theApp.SaveConfig();
                last_pos_x = theApp.m_cfg_data.m_position_x;
                last_pos_y = theApp.m_cfg_data.m_position_y;
            }
        }

        if (m_timer_cnt % 2 == 1 && !m_menu_popuped)       //Get screen region every 2 seconds (never disturb open popup menu)
        {
            GetScreenSize();
            CheckWindowPos();
        }

        //Execute the following processing only when at least one of the main or taskbar windows is visible
        if (!theApp.m_cfg_data.m_hide_main_window || theApp.m_cfg_data.m_show_task_bar_wnd)
        {
            //Check every 10 seconds whether embedding into the taskbar is possible
            if (!theApp.m_win_version.IsWine() && IsTaskbarWndValid() && m_timer_cnt % 10 == 1)
            {
                if (m_tBarDlg->GetCannotInsertToTaskBar() && m_insert_to_taskbar_cnt < MAX_INSERT_TO_TASKBAR_CNT)
                {
                    CloseTaskBarWnd();
                    OpenTaskBarWnd();
                    m_insert_to_taskbar_cnt++;
                    if (m_tBarDlg->GetCannotInsertToTaskBar() && m_insert_to_taskbar_cnt >= WARN_INSERT_TO_TASKBAR_CNT)
                    {
                        //Write standardized English error log
                        CString info;
                        info.Format(_T("Failed to embed taskbar metrics window after %d attempt(s). Error code: %d."),
                            m_insert_to_taskbar_cnt, m_tBarDlg->GetErrorCode());
                        CCommon::WriteLog(info, theApp.m_log_path.c_str());
                        if (m_cannot_insert_to_task_bar_warning)      //Ensure the prompt is displayed only once
                        {
                            //Show error message
                            m_cannot_insert_to_task_bar_warning = false;
                            CCommon::MessageBoxDark(m_hWnd, CCommon::LoadText(IDS_CONNOT_INSERT_TO_TASKBAR, CCommon::IntToString(m_tBarDlg->GetErrorCode())), APP_NAME, MB_ICONWARNING);
                        }
                    }
                }
                if (!m_tBarDlg->GetCannotInsertToTaskBar())
                {
                    m_insert_to_taskbar_cnt = 0;
                }
            }
        }

        //Check whether to show tooltip
        //setting_data: notification tip settings
        //value: current value
        //last_value: pass a static variable or one that persists after this lambda returns, used to store the previous value
        //notify_time: pass a static variable or one that persists after this lambda returns, used to record the last time a tip was shown (in timer ticks)
        //tip_str: tooltip message text
        auto checkNotifyTip = [&](GeneralSettingData::NotifyTipSettings setting_data, int value, int& last_value, int& notify_time, LPCTSTR tip_str)
        {
            if (setting_data.enable)
            {
                if (last_value < setting_data.tip_value && value >= setting_data.tip_value && (m_timer_cnt - notify_time > static_cast<unsigned int>(theApp.m_notify_interval)))
                {
                    ShowNotifyTip(CCommon::LoadText(_T("MetricsMonitor "), IDS_NOTIFY, _T("")), tip_str);
                    notify_time = m_timer_cnt;
                }
                last_value = value;
            }
        };

        //Check whether to show memory usage exceeded prompt
        CString info;
        info.Format(CCommon::LoadText(IDS_MEMORY_UDAGE_EXCEED, _T(" %d%%!")), theApp.m_memory_usage);
        static int last_memory_usage;
        static int memory_usage_notify_time{ -theApp.m_notify_interval };       //Record timestamp of the last notification
        checkNotifyTip(theApp.m_general_data.memory_usage_tip, theApp.m_memory_usage, last_memory_usage, memory_usage_notify_time, info.GetString());

        //Check whether to show CPU temperature exceeded prompt
        info.Format(CCommon::LoadText(IDS_CPU_TEMPERATURE_EXCEED, _T(" %d\u00B0C!")), static_cast<int>(theApp.m_cpu_temperature));
        static int last_cpu_temp;
        static int cpu_temp_notify_time{ -theApp.m_notify_interval };       //Record timestamp of the last notification
        checkNotifyTip(theApp.m_general_data.cpu_temp_tip, theApp.m_cpu_temperature, last_cpu_temp, cpu_temp_notify_time, info.GetString());

        //Check whether to show GPU temperature exceeded prompt
        info.Format(CCommon::LoadText(IDS_GPU_TEMPERATURE_EXCEED, _T(" %d\u00B0C!")), static_cast<int>(theApp.m_gpu_temperature));
        static int last_gpu_temp;
        static int gpu_temp_notify_time{ -theApp.m_notify_interval };       //Record timestamp of the last notification
        checkNotifyTip(theApp.m_general_data.gpu_temp_tip, theApp.m_gpu_temperature, last_gpu_temp, gpu_temp_notify_time, info.GetString());

        //Check whether to show hard disk temperature exceeded prompt
        info.Format(CCommon::LoadText(IDS_HDD_TEMPERATURE_EXCEED, _T(" %d\u00B0C!")), static_cast<int>(theApp.m_hdd_temperature));
        static int last_hdd_temp;
        static int hdd_temp_notify_time{ -theApp.m_notify_interval };       //Record timestamp of the last notification
        checkNotifyTip(theApp.m_general_data.hdd_temp_tip, theApp.m_hdd_temperature, last_hdd_temp, hdd_temp_notify_time, info.GetString());

        //Check whether to show motherboard temperature exceeded prompt
        info.Format(CCommon::LoadText(IDS_MBD_TEMPERATURE_EXCEED, _T(" %d\u00B0C!")), static_cast<int>(theApp.m_main_board_temperature));
        static int last_main_board_temp;
        static int main_board_temp_notify_time{ -theApp.m_notify_interval };        //Record timestamp of the last notification
        checkNotifyTip(theApp.m_general_data.mainboard_temp_tip, theApp.m_main_board_temperature, last_main_board_temp, main_board_temp_notify_time, info.GetString());


        //Check whether to show traffic usage exceeded prompt
        if (theApp.m_general_data.traffic_tip_enable)
        {
            static __int64 last_today_traffic;
            __int64 traffic_tip_value;
            if (theApp.m_general_data.traffic_tip_unit == 0)
                traffic_tip_value = static_cast<__int64>(theApp.m_general_data.traffic_tip_value) * 1024 * 1024;
            else
                traffic_tip_value = static_cast<__int64>(theApp.m_general_data.traffic_tip_value) * 1024 * 1024 * 1024;

            __int64 today_traffic = theApp.m_today_up_traffic + theApp.m_today_down_traffic;
            if (last_today_traffic < traffic_tip_value && today_traffic >= traffic_tip_value)
            {
                CString info = CCommon::LoadText(IDS_TODAY_TRAFFIC_EXCEED, CCommon::DataSizeToString(today_traffic));
                ShowNotifyTip(CCommon::LoadText(_T("MetricsMonitor "), IDS_NOTIFY, _T("")), info.GetString());
            }
            last_today_traffic = today_traffic;
        }

        CWindowsSettingHelper::CheckWindows10LightTheme();        //Check every 1 second whether the system is using light theme

        //Automatically switch taskbar color based on current Win10 color mode
        bool light_mode = CWindowsSettingHelper::IsWindows10LightTheme();
        if (theApp.m_last_light_mode != light_mode)
        {
            theApp.m_last_light_mode = light_mode;
            bool restart_taskbar_dlg{ false };
            if (theApp.m_taskbar_data.auto_adapt_light_theme)
            {
                int style_index = CWindowsSettingHelper::IsWindows10LightTheme() ? theApp.m_taskbar_data.light_default_style : theApp.m_taskbar_data.dark_default_style;
                theApp.m_taskbar_default_style.ApplyDefaultStyle(style_index, theApp.m_taskbar_data);
                theApp.SaveConfig();
                restart_taskbar_dlg = true;
            }
            bool is_taskbar_transparent{ theApp.m_taskbar_data.IsTaskbarTransparent()};
            if (!is_taskbar_transparent)
            {
                theApp.m_taskbar_data.SetTaskabrTransparent(false);
                restart_taskbar_dlg = true;
            }
            if (restart_taskbar_dlg && IsTaskbarWndValid())
            {
                m_tBarDlg->ApplyWindowTransparentColor();
                //CloseTaskBarWnd();
                //OpenTaskBarWnd();

                //Write debug log
                if (theApp.m_debug_log)
                {
                    CString log_str;
                    log_str += _T("Windows light/dark theme change detected.\n");
                    log_str += _T("IsWindows10LightTheme: ");
                    log_str += std::to_wstring(light_mode).c_str();
                    log_str += _T("\n");
                    log_str += _T("auto_adapt_light_theme: ");
                    log_str += std::to_wstring(theApp.m_taskbar_data.auto_adapt_light_theme).c_str();
                    log_str += _T("\n");
                    log_str += _T("is_taskbar_transparent: ");
                    log_str += std::to_wstring(is_taskbar_transparent).c_str();
                    log_str += _T("\n");
                    log_str += _T("taskbar_back_color: ");
                    log_str += std::to_wstring(theApp.m_taskbar_data.back_color).c_str();
                    log_str += _T("\n");
                    log_str += _T("taskbar_transparent_color: ");
                    log_str += std::to_wstring(theApp.m_taskbar_data.transparent_color).c_str();
                    log_str += _T("\n");
                    log_str += _T("taskbar_text_colors: ");
                    for (const auto& item : theApp.m_taskbar_data.text_colors)
                    {
                        log_str += std::to_wstring(item.second.label).c_str();
                        log_str += _T('|');
                        log_str += std::to_wstring(item.second.value).c_str();
                        log_str += _T(", ");
                    }
                    log_str += _T("\n");
                    CCommon::WriteLog(log_str, (theApp.m_config_dir + L".\\debug.log").c_str());
                }
            }

            // Note: notification icon auto-adapt to Windows light/dark mode removed (dark-only app).

            //Automatically switch skin based on dark/light mode (only when scheduled switching is disabled)
            if (theApp.m_win_version.IsWindows10OrLater() && theApp.m_cfg_data.skin_auto_adapt && !theApp.m_cfg_data.skin_schedule_enable)
            {
                int skin_index = CSkinManager::Instance().FindSkinIndex(light_mode ? theApp.m_cfg_data.skin_name_light_mode : theApp.m_cfg_data.skin_name_dark_mode);
                ApplySkin(skin_index);
            }
        }

        // Automatically switch dark/light skin based on user-configured schedule (mutually exclusive with Windows theme)
        CheckScheduledSkin();

        //Automatically set taskbar window background color based on taskbar color
        if (theApp.m_taskbar_data.auto_set_background_color && theApp.m_win_version.IsWindows8OrLater()
            && IsTaskbarWndValid() && theApp.m_taskbar_data.transparent_color != 0
            && !m_is_foreground_fullscreen && theApp.m_taskbar_data.disable_d2d)
        {
            CRect rect;
            ::GetWindowRect(m_tBarDlg->GetSafeHwnd(), rect);
            int pointx{ rect.left - 1 };
            if (theApp.m_taskbar_data.tbar_wnd_on_left && m_tBarDlg->IsTasksbarOnTopOrBottom())
                pointx = rect.right + 1;
            int pointy = rect.bottom;
            if (pointx < 0) pointx = 0;
            if (pointx >= m_screen_size.cx) pointx = m_screen_size.cx - 1;
            if (pointy < 0) pointy = 0;
            if (pointy >= m_screen_size.cy) pointy = m_screen_size.cy - 1;
            COLORREF color = ::GetPixel(m_desktop_dc, pointx, pointy);        //Sample the color 1 pixel left of the taskbar window as the background color
            if (!CCommon::IsColorSimilar(color, theApp.m_taskbar_data.back_color) && (/*CWindowsSettingHelper::IsWindows10LightTheme() ||*/ color != 0))
            {
                bool is_taskbar_transparent{ theApp.m_taskbar_data.IsTaskbarTransparent()};
                theApp.m_taskbar_data.back_color = color;
                theApp.m_taskbar_data.SetTaskabrTransparent(is_taskbar_transparent);
                if (is_taskbar_transparent)
                    m_tBarDlg->ApplyWindowTransparentColor();
            }
        }

        //Write an error log when both background and text colors are detected as black
        static bool erro_log_write{ false };
        if (theApp.m_taskbar_data.back_color == 0 && !theApp.m_taskbar_data.text_colors.empty() && theApp.m_taskbar_data.text_colors.begin()->second.label == 0)
        {
            if (!erro_log_write)
            {
                CString log_str;
                log_str.Format(_T("Detected both background and text colors are black. IsWindows10LightTheme: %d, Startup time: %d/%.2d/%.2d %.2d:%.2d:%.2d"),
                    light_mode, m_start_time.wYear, m_start_time.wMonth, m_start_time.wDay, m_start_time.wHour, m_start_time.wMinute, m_start_time.wSecond);
                CCommon::WriteLog(log_str, theApp.m_log_path.c_str());
                erro_log_write = true;
            }
        }
        else
        {
            erro_log_write = false;
        }

        UpdateNotifyIconTip();


    }

    if (nIDEvent == DELAY_TIMER)
    {
        AutoSelect();
        KillTimer(DELAY_TIMER);
    }

    if (nIDEvent == TASKBAR_TIMER)
    {
        ++m_taskbar_timer_cnt;
        if (m_taskbar_timer_cnt % 5 == 0 && theApp.m_cfg_data.m_show_task_bar_wnd && theApp.m_taskbar_data.show_taskbar_wnd_in_secondary_display)
        {
            static int last_taskbar_num = 0;
            int taskbar_num = CTaskbarHelper::GetSecondaryTaskbarNum();
            //If the number of secondary monitor taskbars changes, restart the taskbar window
            if (last_taskbar_num != taskbar_num)
            {
                last_taskbar_num = taskbar_num;
                //Restart the taskbar window after a delay
                KillTimer(RESTART_TASKBAR_TIMER);
                SetTimer(RESTART_TASKBAR_TIMER, 500, [](HWND, UINT, UINT_PTR, DWORD) {
                    theApp.m_pMainWnd->SendMessage(WM_REOPEN_TASKBAR_WND);
                    ::KillTimer(theApp.m_pMainWnd->GetSafeHwnd(), RESTART_TASKBAR_TIMER);
                });
            }
        }

        if (IsTaskbarWndValid() && !m_tBarDlg->IsMenuPopuped())
        {
            //When the main window is hidden at startup, dpichange messages cannot be received, so check manually
            //Check screen DPI every 100ms*10, minimizing OS version checks
            if (m_taskbar_timer_cnt % 10 == 0 && theApp.m_win_version.IsWindows8Point1OrLater())
            {
                CTaskBarDlg::CheckWindowMonitorDPIAndHandle(*m_tBarDlg, [p_TaskBarDlg = m_tBarDlg](UINT new_dpi_x, UINT new_dpi_y)
                                                            {
                                                                // auto s_dpi = std::to_string(new_dpi_x);
                                                                // s_dpi += '\n';
                                                                // TRACE(s_dpi.c_str());
                                                                //Taskbar window may be on a different monitor than the main window, so DPI may differ
                                                                //Set DPI and refresh window
                                                                p_TaskBarDlg->SetDPI(new_dpi_x);
                                                                p_TaskBarDlg->SetTextFont();
                                                                p_TaskBarDlg->CalculateWindowSize(); });
            }

            m_tBarDlg->AdjustWindowPos();
            m_tBarDlg->Invalidate(FALSE);
        }
    }

    if (nIDEvent == DELETE_NOTIFY_ICON_TIMER)
    {
        DeleteNotifyIcon();
        KillTimer(DELETE_NOTIFY_ICON_TIMER);
    }

    CDialog::OnTimer(nIDEvent);
}


void CMetricsMonitorDlg::OnRButtonUp(UINT nFlags, CPoint point)
{
    // TODO: Add message handler code here and/or call default
    CheckClickedItem(point);
    bool is_plugin_item_clicked = (m_clicked_item.IsPlugin() && m_clicked_item.PluginItem() != nullptr);
    ITMPlugin* plugin{};
    if (is_plugin_item_clicked)
    {
        plugin = theApp.m_plugins.GetPluginByItem(m_clicked_item.PluginItem());
        if (plugin != nullptr && plugin->GetAPIVersion() >= 3)
        {
            if (m_clicked_item.PluginItem()->OnMouseEvent(IPluginItem::MT_RCLICKED, point.x, point.y, (void*)GetSafeHwnd(), 0) != 0)
            {
                if (::IsWindow(m_tool_tips.GetSafeHwnd()))
                    m_tool_tips.Activate(TRUE);
                return;
            }
        }
    }
    m_menu_popuped = true;
    if (::IsWindow(m_tool_tips.GetSafeHwnd()))
    {
        m_tool_tips.Pop();
        ::ShowWindow(m_tool_tips.GetSafeHwnd(), SW_HIDE);
        m_tool_tips.Activate(FALSE);
    }
    //Set right-click context menu
    CMenu* pContextMenu = (is_plugin_item_clicked ? theApp.m_main_menu_plugin.GetSubMenu(0) : theApp.m_main_menu.GetSubMenu(0));
    CPoint point1;  //Define a position used to determine cursor location
    GetCursorPos(&point1);  //Get current cursor position so the menu can follow the cursor
    // Keep all context menu items in regular (non-bold) weight
    pContextMenu->SetDefaultItem(-1);

    if (plugin != nullptr)
    {
        // Locate the plugin submenu dynamically so inserted items (e.g. compact text toggle) never shift its index
        HMENU hPluginSub = theApp.m_main_menu_plugin_sub_menu.GetSafeHmenu();
        int pluginMenuPos = -1;
        int menuCount = pContextMenu->GetMenuItemCount();
        for (int i = 0; i < menuCount; ++i)
        {
            if (::GetSubMenu(pContextMenu->GetSafeHmenu(), i) == hPluginSub)
            {
                pluginMenuPos = i;
                break;
            }
        }
        if (pluginMenuPos >= 0)
        {
            MENUITEMINFOW miiPlug{};
            miiPlug.cbSize = sizeof(miiPlug);
            miiPlug.fMask = MIIM_STRING;
            miiPlug.dwTypeData = const_cast<LPWSTR>(plugin->GetInfo(ITMPlugin::TMI_NAME));
            ::SetMenuItemInfoW(pContextMenu->GetSafeHmenu(), static_cast<UINT>(pluginMenuPos), TRUE, &miiPlug);
            HICON plugin_icon{};
            if (plugin->GetAPIVersion() >= 5)
                plugin_icon = (HICON)plugin->GetPluginIcon();
            if (plugin_icon != nullptr)
                CMenuIcon::AddIconToMenuItem(pContextMenu->GetSafeHmenu(), pluginMenuPos, TRUE, plugin_icon);
        }
    }
    //Update plugin submenu
    theApp.UpdatePluginMenu(&theApp.m_main_menu_plugin_sub_menu, plugin, 2);

    // Anchor menu flush to the right-top edge of the widget regardless of its size or position.
    // Flip left only if there is not enough room on the right, and align bottoms flush near the bottom edge.
    OnInitMenu(pContextMenu);
    CRect rcWidget{};
    GetWindowRect(&rcWidget);
    HMONITOR hMon = ::MonitorFromWindow(m_hWnd, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{ sizeof(mi) };
    ::SetForegroundWindow(m_hWnd);
    if (hMon && ::GetMonitorInfoW(hMon, &mi))
    {
        SIZE menuSz = DarkMode::MeasurePopupMenuSize(pContextMenu->GetSafeHmenu(), m_hWnd);
        int gap = theApp.DPI(2);
        int x = rcWidget.right + gap;
        UINT flags = TPM_RIGHTBUTTON;
        if (x + menuSz.cx <= mi.rcWork.right)
        {
            flags |= TPM_LEFTALIGN;
        }
        else if (rcWidget.left - gap - menuSz.cx >= mi.rcWork.left)
        {
            x = rcWidget.left - gap;
            flags |= TPM_RIGHTALIGN;
        }
        else
        {
            x = (std::min)(static_cast<int>(rcWidget.right), static_cast<int>(mi.rcWork.right));
            flags |= TPM_LEFTALIGN;
        }

        int y = (std::max)(static_cast<int>(mi.rcWork.top), static_cast<int>(rcWidget.top));
        if (y + menuSz.cy <= mi.rcWork.bottom)
        {
            flags |= TPM_TOPALIGN;
        }
        else
        {
            y = (std::min)(static_cast<int>(rcWidget.bottom), static_cast<int>(mi.rcWork.bottom));
            flags |= TPM_BOTTOMALIGN;
        }
        pContextMenu->TrackPopupMenu(flags, x, y, this);
    }
    else
    {
        pContextMenu->TrackPopupMenu(TPM_LEFTALIGN | TPM_TOPALIGN | TPM_RIGHTBUTTON, rcWidget.right, rcWidget.top, this);
    }

    m_menu_popuped = false;
    if (::IsWindow(m_tool_tips.GetSafeHwnd()))
        m_tool_tips.Activate(TRUE);
    CDialog::OnRButtonUp(nFlags, point1);
}


void CMetricsMonitorDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
    // TODO: Add message handler code here and/or call default
    CheckClickedItem(point);
    bool plugin_item_clicked = false;   //Whether the plugin item's left-click event was handled
    if (m_clicked_item.IsPlugin() && m_clicked_item.PluginItem() != nullptr)      //Whether the clicked item is a plugin item
    {
        ITMPlugin* plugin = theApp.m_plugins.GetPluginByItem(m_clicked_item.PluginItem());
        if (plugin != nullptr && plugin->GetAPIVersion() >= 3)
        {
            if (m_clicked_item.PluginItem()->OnMouseEvent(IPluginItem::MT_LCLICKED, point.x, point.y, (void*)GetSafeHwnd(), 0) != 0)
            {
                plugin_item_clicked = true;
                Invalidate();
            }
        }
    }

    //Allow dragging the window by clicking inside it when the window position is not locked
    if (!theApp.m_main_wnd_data.m_lock_window_pos && !plugin_item_clicked)
        PostMessage(WM_NCLBUTTONDOWN, HTCAPTION, MAKELPARAM(point.x, point.y));
    CDialog::OnLButtonDown(nFlags, point);
}


void CMetricsMonitorDlg::OnNetworkInfo()
{
    HWND existing = CBaseDialog::GetUniqueHandel(_T("NetworkInfoDlg"));
    if (existing != NULL && ::IsWindow(existing))
    {
        ::ShowWindow(existing, SW_RESTORE);
        ::SetForegroundWindow(existing);
        return;
    }
    CNetworkInfoDlg* pDlg = new CNetworkInfoDlg(m_connections, m_pIfTable->table, m_connection_selected, CWnd::GetDesktopWindow());
    pDlg->SetModeless(true);
    pDlg->m_start_time = m_start_time;
    if (pDlg->Create(IDD_NETWORK_INFO_DIALOG, CWnd::GetDesktopWindow()))
        pDlg->ShowWindow(SW_SHOW);
    else
        delete pDlg;
}


static void SyncOpenOptionsDialogLive()
{
    HWND hOpt = CBaseDialog::GetUniqueHandel(_T("OptionsDlg"));
    if (hOpt == NULL || !::IsWindow(hOpt))
        return;
    if (COptionsDlg* pOpt = dynamic_cast<COptionsDlg*>(CWnd::FromHandlePermanent(hOpt)))
    {
        pOpt->m_tab1_dlg.SyncWidgetExtrasLive();
        if (::IsWindow(pOpt->m_tab3_dlg.GetSafeHwnd()))
        {
            pOpt->m_tab3_dlg.CheckDlgButton(IDC_SHOW_NOTIFY_ICON_CHECK, theApp.m_general_data.show_notify_icon ? BST_CHECKED : BST_UNCHECKED);
            pOpt->m_tab3_dlg.m_data.show_notify_icon = theApp.m_general_data.show_notify_icon;
        }
    }
}

void CMetricsMonitorDlg::OnAlwaysOnTop()
{
    // TODO: Add command handler code here
    theApp.m_main_wnd_data.m_always_on_top = !theApp.m_main_wnd_data.m_always_on_top;
    SetAlwaysOnTop();
    SyncOpenOptionsDialogLive();
    theApp.SaveConfig();
}


void CMetricsMonitorDlg::OnTransparency100()
{
    // TODO: Add command handler code here
    theApp.m_cfg_data.m_transparency = 100;
    SetTransparency();
    SyncOpenOptionsDialogLive();
    theApp.SaveConfig();
}


void CMetricsMonitorDlg::OnTransparency80()
{
    // TODO: Add command handler code here
    theApp.m_cfg_data.m_transparency = 80;
    SetTransparency();
    SyncOpenOptionsDialogLive();
    theApp.SaveConfig();
}


void CMetricsMonitorDlg::OnTransparency60()
{
    // TODO: Add command handler code here
    theApp.m_cfg_data.m_transparency = 60;
    SetTransparency();
    SyncOpenOptionsDialogLive();
    theApp.SaveConfig();
}


void CMetricsMonitorDlg::OnTransparency40()
{
    // TODO: Add command handler code here
    theApp.m_cfg_data.m_transparency = 40;
    SetTransparency();
    SyncOpenOptionsDialogLive();
    theApp.SaveConfig();
}


void CMetricsMonitorDlg::OnClose()
{
    // TODO: Add message handler code here and/or call default
    theApp.m_cannot_save_config_warning = true;
    theApp.m_cannot_save_global_config_warning = true;
    theApp.SaveConfig();    //Save settings to ini file before exiting
    theApp.SaveGlobalConfig();
    SaveHistoryTrafficFull();  // Use full save on exit to ensure all data is saved
    BackupHistoryTrafficFile();

    if (IsTaskbarWndValid())
        m_tBarDlg->OnCancel();

    //Ensure all windows are closed before exiting
    for (const auto& item : CBaseDialog::AllUniqueHandels())
    {
        ::SendMessage(item.second, WM_COMMAND, IDCANCEL, 0);
    }

    CDialog::OnClose();
}


BOOL CMetricsMonitorDlg::OnCommand(WPARAM wParam, LPARAM lParam)
{
    // TODO: Add specialized code here and/or call the base class
    UINT uMsg = LOWORD(wParam);
    if (uMsg >= ID_OPACITY_STEP_BASE && uMsg <= ID_OPACITY_STEP_BASE + 9)
    {
        int pct = static_cast<int>((uMsg - ID_OPACITY_STEP_BASE + 1) * 10);
        SetOpacityLive(pct);
        return TRUE;
    }
    if (uMsg >= ID_WIDGET_TIP_OPACITY_BASE && uMsg <= ID_WIDGET_TIP_OPACITY_BASE + 9)
    {
        SetWidgetTooltipOpacityLive(kTipOpacitySteps[uMsg - ID_WIDGET_TIP_OPACITY_BASE]);
        return TRUE;
    }
    if (uMsg == ID_SELECT_ALL_CONNECTION)
    {
        theApp.m_cfg_data.m_select_all = true;
        theApp.m_cfg_data.m_auto_select = false;
        m_connection_change_flag = true;
    }
    //Handler when an item in the "Select Network Connection" submenu is selected
    if (uMsg == ID_SELETE_CONNECTION)   //Selected the "Auto Select" menu item
    {
        AutoSelect();
        theApp.m_cfg_data.m_auto_select = true;
        theApp.m_cfg_data.m_select_all = false;
        theApp.SaveConfig();
        m_connection_change_flag = true;
    }
    if (uMsg > ID_SELECT_ALL_CONNECTION && uMsg <= ID_SELECT_ALL_CONNECTION + m_connections.size()) //Selected a network connection
    {
        m_connection_selected = uMsg - ID_SELECT_ALL_CONNECTION - 1;
        theApp.m_cfg_data.m_connection_name = GetConnection(m_connection_selected).description_2;
        m_connection_name_preferd = theApp.m_cfg_data.m_connection_name;
        theApp.m_cfg_data.m_auto_select = false;
        theApp.m_cfg_data.m_select_all = false;
        theApp.SaveConfig();
        m_connection_change_flag = true;
    }
#ifdef DEBUG
    if (uMsg == ID_CMD_TEST)
    {
        CTest::TestCommand();
        //ShowNotifyTip(CCommon::LoadText(_T("MetricsMonitor "), IDS_NOTIFY, _T("")), _T("Test notification"));

    }
#endif // DEBUG
    //Selected a plugin command
    if (uMsg >= ID_PLUGIN_COMMAND_START && uMsg <= ID_PLUGIN_COMMAND_MAX)
    {
        int index = uMsg - ID_PLUGIN_COMMAND_START;
        if (m_clicked_item.IsPlugin() && m_clicked_item.PluginItem() != nullptr)
        {
            ITMPlugin* plugin = theApp.m_plugins.GetPluginByItem(m_clicked_item.PluginItem());
            if (plugin != nullptr && plugin->GetAPIVersion() >= 5)
            {
                plugin->OnPluginCommand(index, (void*)GetSafeHwnd(), nullptr);
            }
        }
    }


    return CDialog::OnCommand(wParam, lParam);
    }


void CMetricsMonitorDlg::OnInitMenu(CMenu* pMenu)
{
    CDialog::OnInitMenu(pMenu);

    // TODO: Add message handler code here
    m_menu_popuped = true;

    pMenu->CheckMenuItem(ID_ALWAYS_ON_TOP, MF_BYCOMMAND | (theApp.m_main_wnd_data.m_always_on_top ? MF_CHECKED : MF_UNCHECKED));
    pMenu->CheckMenuItem(ID_LOCK_WINDOW_POS, MF_BYCOMMAND | (theApp.m_main_wnd_data.m_lock_window_pos ? MF_CHECKED : MF_UNCHECKED));
    {
        // Dynamically toggle menu text between "Show More Info" (compact) and "Show Less Info" (expanded)
        std::wstring showInfoTxt = theApp.m_str_table.LoadMenuText(
            theApp.m_cfg_data.m_show_more_info ? L"TXT_SHOW_LESS_INFO" : L"TXT_SHOW_MORE_INFO");
        MENUITEMINFOW mii{};
        mii.cbSize = sizeof(mii);
        mii.fMask = MIIM_STRING;
        mii.dwTypeData = const_cast<LPWSTR>(showInfoTxt.c_str());
        ::SetMenuItemInfoW(pMenu->GetSafeHmenu(), ID_SHOW_CPU_MEMORY, FALSE, &mii);
    }
    pMenu->CheckMenuItem(ID_SHOW_CPU_MEMORY, MF_BYCOMMAND | (theApp.m_cfg_data.m_show_more_info ? MF_CHECKED : MF_UNCHECKED));
    {
        // Idempotently insert & dynamically update "Show compact text" / "Show expanded text" right below ID_SHOW_CPU_MEMORY
        HMENU hMenu = pMenu->GetSafeHmenu();
        int itemCount = ::GetMenuItemCount(hMenu);
        int showMorePos = -1;
        int compactPos = -1;
        for (int idx = 0; idx < itemCount; ++idx)
        {
            UINT cid = ::GetMenuItemID(hMenu, idx);
            if (cid == ID_SHOW_CPU_MEMORY) showMorePos = idx;
            else if (cid == ID_TOGGLE_COMPACT_TEXT) compactPos = idx;
        }
        // Hide compact/full text toggle only on icon-only skins (auto: !no_label; overridable via supports_compact_text=0/1)
        if (!m_skin.GetLayoutInfo().SupportsCompactTextToggle())
        {
            if (compactPos >= 0)
                ::DeleteMenu(hMenu, static_cast<UINT>(compactPos), MF_BYPOSITION);
        }
        else
        {
            const wchar_t* showCompact = nullptr;
            const wchar_t* showExpanded = nullptr;
            const wchar_t* chkLbl = nullptr;
            LocalizedExtras::GetCompactTextToggleLabels(showCompact, showExpanded, chkLbl);
            const wchar_t* label = theApp.m_general_data.abbreviate_metric_names ? showExpanded : showCompact;
            if (showMorePos >= 0 && compactPos < 0)
            {
                ::InsertMenuW(hMenu, static_cast<UINT>(showMorePos + 1), MF_BYPOSITION | MF_STRING, ID_TOGGLE_COMPACT_TEXT, label);
                CMenuIcon::AddIconToMenuItem(hMenu, ID_TOGGLE_COMPACT_TEXT, FALSE, DarkMode::CreateMonochromeMenuIcon(6, theApp.DPI(16)));
            }
            else if (compactPos >= 0)
            {
                MENUITEMINFOW miiC{};
                miiC.cbSize = sizeof(miiC);
                miiC.fMask = MIIM_STRING;
                miiC.dwTypeData = const_cast<LPWSTR>(label);
                ::SetMenuItemInfoW(hMenu, ID_TOGGLE_COMPACT_TEXT, FALSE, &miiC);
            }
            // Highlight blue (#60CDFF) when showing full text, normal unselected icon when showing compact text
            if (showMorePos >= 0 || compactPos >= 0)
                pMenu->CheckMenuItem(ID_TOGGLE_COMPACT_TEXT, MF_BYCOMMAND | (!theApp.m_general_data.abbreviate_metric_names ? MF_CHECKED : MF_UNCHECKED));
        }
    }
    pMenu->CheckMenuItem(ID_MOUSE_PENETRATE, MF_BYCOMMAND | (theApp.m_main_wnd_data.m_mouse_penetrate ? MF_CHECKED : MF_UNCHECKED));
    {
        const wchar_t* tbLabel = LocalizedExtras::GetTaskbarMetricsToggleText(theApp.m_cfg_data.m_show_task_bar_wnd);
        MENUITEMINFOW miiTb{};
        miiTb.cbSize = sizeof(miiTb);
        miiTb.fMask = MIIM_STRING;
        miiTb.dwTypeData = const_cast<LPWSTR>(tbLabel);
        ::SetMenuItemInfoW(pMenu->GetSafeHmenu(), ID_SHOW_TASK_BAR_WND, FALSE, &miiTb);

        const wchar_t* mainLabel = LocalizedExtras::GetDesktopWidgetsToggleText(!theApp.m_cfg_data.m_hide_main_window);
        MENUITEMINFOW miiMain{};
        miiMain.cbSize = sizeof(miiMain);
        miiMain.fMask = MIIM_STRING;
        miiMain.dwTypeData = const_cast<LPWSTR>(mainLabel);
        ::SetMenuItemInfoW(pMenu->GetSafeHmenu(), ID_SHOW_MAIN_WND, FALSE, &miiMain);
    }
    pMenu->CheckMenuItem(ID_SHOW_TASK_BAR_WND, MF_BYCOMMAND | (theApp.m_cfg_data.m_show_task_bar_wnd ? MF_CHECKED : MF_UNCHECKED));
    pMenu->CheckMenuItem(ID_SHOW_MAIN_WND, MF_BYCOMMAND | (!theApp.m_cfg_data.m_hide_main_window ? MF_CHECKED : MF_UNCHECKED));
    pMenu->CheckMenuItem(ID_ALOW_OUT_OF_BORDER, MF_BYCOMMAND | (theApp.m_main_wnd_data.m_alow_out_of_border ? MF_CHECKED : MF_UNCHECKED));

    // Idempotently keep "Metric Options \"Desktop\"" directly ABOVE "Show More/Less Info",
    // and rebuild the Widget Opacity submenu with exact 10% steps from 100% down to 10%.
    {
        HMENU hMenu = pMenu->GetSafeHmenu();
        int cnt = ::GetMenuItemCount(hMenu);
        int optPos = -1, showMorePos = -1, metricSubPos = -1;
        HMENU hMetricSub = nullptr;
        HMENU hOpacitySub = nullptr;
        for (int idx = 0; idx < cnt; ++idx)
        {
            UINT cid = ::GetMenuItemID(hMenu, idx);
            if (cid == ID_OPTIONS) optPos = idx;
            else if (cid == ID_SHOW_CPU_MEMORY) showMorePos = idx;
            else if (HMENU hSub = ::GetSubMenu(hMenu, idx))
            {
                int subCnt = ::GetMenuItemCount(hSub);
                for (int j = 0; j < subCnt; ++j)
                {
                    UINT scid = ::GetMenuItemID(hSub, j);
                    if (scid == ID_TRANSPARENCY_100 || scid == (ID_OPACITY_STEP_BASE + 9))
                        hOpacitySub = hSub;
                    else if (scid == ID_OPEN_MAIN_DISPLAY_SETTINGS)
                    {
                        metricSubPos = idx;
                        hMetricSub = hSub;
                    }
                }
            }
        }
        // Clean up any legacy flat entries if present
        for (int idx = ::GetMenuItemCount(hMenu) - 1; idx >= 0; --idx)
        {
            UINT cid = ::GetMenuItemID(hMenu, idx);
            if (cid == ID_OPEN_MAIN_TEXT_SETTINGS || cid == ID_OPEN_MAIN_COLOR_SETTINGS)
                ::DeleteMenu(hMenu, static_cast<UINT>(idx), MF_BYPOSITION);
        }
        if (hMetricSub != nullptr && metricSubPos >= 0)
        {
            ::DeleteMenu(hMenu, static_cast<UINT>(metricSubPos), MF_BYPOSITION);
            hMetricSub = nullptr;
        }
        // Recompute insert anchors cleanly
        showMorePos = -1;
        optPos = -1;
        int directPos = -1;
        cnt = ::GetMenuItemCount(hMenu);
        for (int idx = 0; idx < cnt; ++idx)
        {
            UINT cid = ::GetMenuItemID(hMenu, idx);
            if (cid == ID_SHOW_CPU_MEMORY) showMorePos = idx;
            else if (cid == ID_OPTIONS) optPos = idx;
            else if (cid == ID_OPEN_MAIN_DISPLAY_SETTINGS) directPos = idx;
        }
        CString subLbl = LocalizedExtras::GetMetricOptionsMenuLabel(true) + L"...";
        // Ensure direct item sits immediately above ID_SHOW_CPU_MEMORY
        if (directPos >= 0 && showMorePos >= 0 && directPos != showMorePos - 1)
        {
            ::DeleteMenu(hMenu, static_cast<UINT>(directPos), MF_BYPOSITION);
            directPos = -1;
            showMorePos = -1;
            optPos = -1;
            for (int idx = 0; idx < ::GetMenuItemCount(hMenu); ++idx)
            {
                UINT cid = ::GetMenuItemID(hMenu, idx);
                if (cid == ID_SHOW_CPU_MEMORY) showMorePos = idx;
                else if (cid == ID_OPTIONS) optPos = idx;
            }
        }
        if (directPos >= 0)
        {
            MENUITEMINFOW miiDirect{};
            miiDirect.cbSize = sizeof(miiDirect);
            miiDirect.fMask = MIIM_STRING;
            miiDirect.dwTypeData = const_cast<LPWSTR>(subLbl.GetString());
            ::SetMenuItemInfoW(hMenu, ID_OPEN_MAIN_DISPLAY_SETTINGS, FALSE, &miiDirect);
        }
        else
        {
            int insertPos = (showMorePos >= 0) ? showMorePos : optPos;
            if (insertPos >= 0)
            {
                ::InsertMenuW(hMenu, static_cast<UINT>(insertPos), MF_BYPOSITION | MF_STRING, ID_OPEN_MAIN_DISPLAY_SETTINGS, subLbl.GetString());
                CMenuIcon::AddIconToMenuItem(hMenu, ID_OPEN_MAIN_DISPLAY_SETTINGS, FALSE, theApp.GetMenuIcon(IDI_ITEM));
            }
        }
        // Rebuild Widget Opacity submenu with exact 10% steps from 100% down to 10%
        if (hOpacitySub)
        {
            while (::GetMenuItemCount(hOpacitySub) > 0)
                ::DeleteMenu(hOpacitySub, 0, MF_BYPOSITION);
            UINT checkedId = 0;
            for (int pct = 100; pct >= 10; pct -= 10)
            {
                UINT stepId = ID_OPACITY_STEP_BASE + static_cast<UINT>(pct / 10 - 1);
                wchar_t label[16]{};
                swprintf_s(label, L"%d%%", pct);
                ::AppendMenuW(hOpacitySub, MF_STRING, stepId, label);
                if (theApp.m_cfg_data.m_transparency == pct)
                    checkedId = stepId;
            }
            if (checkedId != 0)
                ::CheckMenuRadioItem(hOpacitySub, ID_OPACITY_STEP_BASE, ID_OPACITY_STEP_BASE + 9, checkedId, MF_BYCOMMAND);
            CMenuIcon::ApplyBlueRadioMarks(hOpacitySub, ID_OPACITY_STEP_BASE, ID_OPACITY_STEP_BASE + 9, false);
        }
        // Idempotently insert/update second opacity submenu (hover tooltip opacity) directly below Widget Opacity
        {
            int opacityPos = -1, tipOpPos = -1;
            HMENU hTipOpSub = nullptr;
            for (int idx = 0; idx < ::GetMenuItemCount(hMenu); ++idx)
            {
                HMENU hSub = ::GetSubMenu(hMenu, idx);
                if (!hSub) continue;
                for (int j = 0; j < ::GetMenuItemCount(hSub); ++j)
                {
                    UINT scid = ::GetMenuItemID(hSub, j);
                    if (scid == ID_TRANSPARENCY_100 || scid == (ID_OPACITY_STEP_BASE + 9))
                        opacityPos = idx;
                    else if (scid == (ID_WIDGET_TIP_OPACITY_BASE + 9))
                    {
                        tipOpPos = idx;
                        hTipOpSub = hSub;
                    }
                }
            }
            std::wstring tipOpLbl = LocalizedExtras::GetTooltipOpacityMenuLabel(true);
            if (!hTipOpSub && opacityPos >= 0)
            {
                hTipOpSub = ::CreatePopupMenu();
                if (hTipOpSub)
                {
                    ::InsertMenuW(hMenu, static_cast<UINT>(opacityPos + 1), MF_BYPOSITION | MF_POPUP | MF_STRING,
                        reinterpret_cast<UINT_PTR>(hTipOpSub), tipOpLbl.c_str());
                    CMenuIcon::AddIconToMenuItem(hMenu, static_cast<UINT>(opacityPos + 1), TRUE,
                        DarkMode::CreateMonochromeMenuIcon(4, theApp.DPI(16)));
                }
            }
            else if (hTipOpSub && tipOpPos >= 0)
            {
                MENUITEMINFOW miiT{};
                miiT.cbSize = sizeof(miiT);
                miiT.fMask = MIIM_STRING;
                miiT.dwTypeData = const_cast<LPWSTR>(tipOpLbl.c_str());
                ::SetMenuItemInfoW(hMenu, static_cast<UINT>(tipOpPos), TRUE, &miiT);
            }
            if (hTipOpSub)
            {
                while (::GetMenuItemCount(hTipOpSub) > 0)
                    ::DeleteMenu(hTipOpSub, 0, MF_BYPOSITION);
                UINT checkedId = 0;
                for (int i = 9; i >= 0; --i)
                {
                    UINT stepId = ID_WIDGET_TIP_OPACITY_BASE + static_cast<UINT>(i);
                    wchar_t label[16]{};
                    swprintf_s(label, L"%d%%", kTipOpacitySteps[i]);
                    ::AppendMenuW(hTipOpSub, MF_STRING, stepId, label);
                    if (theApp.m_cfg_data.m_widget_tooltip_opacity == kTipOpacitySteps[i])
                        checkedId = stepId;
                }
                if (checkedId != 0)
                    ::CheckMenuRadioItem(hTipOpSub, ID_WIDGET_TIP_OPACITY_BASE, ID_WIDGET_TIP_OPACITY_BASE + 9, checkedId, MF_BYCOMMAND);
                CMenuIcon::ApplyBlueRadioMarks(hTipOpSub, ID_WIDGET_TIP_OPACITY_BASE, ID_WIDGET_TIP_OPACITY_BASE + 9, false);
            }
        }
    }

    //Set radio check state of items under the "Select Connection" submenu
    SetConnectionMenuState(theApp.m_main_menu.GetSubMenu(0)->GetSubMenu(0));
    SetConnectionMenuState(theApp.m_main_menu_plugin.GetSubMenu(0)->GetSubMenu(0));

    if (theApp.IsForceShowNotifyIcon())    //If the taskbar window is hidden and the main window is hidden or click-through is enabled, disable the "Show Notification Area Icon" menu item
        pMenu->EnableMenuItem(ID_SHOW_NOTIFY_ICON, MF_BYCOMMAND | MF_GRAYED);
    else
        pMenu->EnableMenuItem(ID_SHOW_NOTIFY_ICON, MF_BYCOMMAND | MF_ENABLED);

    pMenu->EnableMenuItem(ID_SELECT_ALL_CONNECTION, MF_BYCOMMAND | (theApp.m_general_data.show_all_interface ? MF_GRAYED : MF_ENABLED));

    pMenu->EnableMenuItem(ID_CHECK_UPDATE, MF_BYCOMMAND | (theApp.IsCheckingForUpdate() ? MF_GRAYED : MF_ENABLED));

    //Set checked state of plugin command
    ITMPlugin* plugin = theApp.m_plugins.GetPluginByItem(m_clicked_item.PluginItem());
    if (plugin != nullptr && plugin->GetAPIVersion() >= 5)
    {
        for (int i = ID_PLUGIN_COMMAND_START; i <= ID_PLUGIN_COMMAND_MAX; i++)
        {
            bool checked = (plugin->IsCommandChecked(i) != 0);
            pMenu->CheckMenuItem(i, MF_BYCOMMAND | (checked ? MF_CHECKED : MF_UNCHECKED));
        }
    }

    //pMenu->SetDefaultItem(ID_NETWORK_INFO);
}


BOOL CMetricsMonitorDlg::PreTranslateMessage(MSG* pMsg)
{
    // TODO: Add specialized code here and/or call the base class
    //Block exiting with Enter and ESC keys (only for messages targeting this dialog, never owned/standalone pickers)
    if (pMsg->message == WM_KEYDOWN && (pMsg->wParam == VK_ESCAPE || pMsg->wParam == VK_RETURN)
        && (pMsg->hwnd == m_hWnd || ::IsChild(m_hWnd, pMsg->hwnd)))
        return TRUE;

    if (theApp.m_main_wnd_data.show_tool_tip && !m_menu_popuped && m_tool_tips.GetSafeHwnd())
    {
        if (pMsg->message == WM_RBUTTONDOWN || pMsg->message == WM_RBUTTONUP)
        {
            m_tool_tips.Pop();
            ::ShowWindow(m_tool_tips.GetSafeHwnd(), SW_HIDE);
            m_tool_tips.Activate(FALSE);
        }
        else if (pMsg->message == WM_LBUTTONDOWN || pMsg->message == WM_LBUTTONUP || pMsg->message == WM_LBUTTONDBLCLK || pMsg->message == WM_MBUTTONDOWN)
        {
            m_tool_tips.Pop();
            ::ShowWindow(m_tool_tips.GetSafeHwnd(), SW_HIDE);
        }
        else if (pMsg->message == WM_MOUSEMOVE)
        {
            m_tool_tips.RelayEvent(pMsg);
        }
    }

    if (pMsg->message == WM_KEYDOWN)
    {
        bool ctrl = (GetKeyState(VK_CONTROL) & 0x80);
        bool shift = (GetKeyState(VK_SHIFT) & 0x8000);
        bool alt = (GetKeyState(VK_MENU) & 0x8000);
        ITMPlugin* plugin = theApp.m_plugins.GetPluginByItem(m_clicked_item.PluginItem());
        if (plugin != nullptr && plugin->GetAPIVersion() >= 4)
        {
            if (m_clicked_item.PluginItem()->OnKeboardEvent(pMsg->wParam, ctrl, shift, alt, (void*)GetSafeHwnd(), IPluginItem::KF_TASKBAR_WND) != 0)
                return TRUE;
        }
    }

    return CDialog::PreTranslateMessage(pMsg);
}


void CMetricsMonitorDlg::OnLockWindowPos()
{
    // TODO: Add command handler code here
    theApp.m_main_wnd_data.m_lock_window_pos = !theApp.m_main_wnd_data.m_lock_window_pos;
    SyncOpenOptionsDialogLive();
    theApp.SaveConfig();
}


void CMetricsMonitorDlg::OnMove(int x, int y)
{
    CDialog::OnMove(x, y);

    // TODO: Add message handler code here

    if (!m_first_start)
    {
        theApp.m_cfg_data.m_position_x = x;
        theApp.m_cfg_data.m_position_y = y;
    }

    //// Ensure the window does not go outside the screen bounds
    //CheckWindowPos();
}



afx_msg LRESULT CMetricsMonitorDlg::OnNotifyIcon(WPARAM wParam, LPARAM lParam)
{
    UINT uMsg = LOWORD(lParam);
    if (uMsg == NIN_POPUPOPEN)
    {
        POINT pt{ static_cast<short>(LOWORD(wParam)), static_cast<short>(HIWORD(wParam)) };
        if (pt.x == 0 && pt.y == 0)
            ::GetCursorPos(&pt);
        DarkMode::TrayTooltipPopup::Show(m_hWnd, pt);
        return 0;
    }
    if (uMsg == NIN_POPUPCLOSE)
    {
        DarkMode::TrayTooltipPopup::Hide();
        return 0;
    }

    bool dialog_exist{ false };
    HWND handle{};
    if (uMsg == WM_LBUTTONDOWN || uMsg == WM_RBUTTONUP || uMsg == WM_LBUTTONDBLCLK)
    {
        DarkMode::TrayTooltipPopup::Hide();
        for (const auto& item : CBaseDialog::AllUniqueHandels())
        {
            if (IsWindow(item.second))
            {
                dialog_exist = true;
                handle = item.second;
                break;
            }
        }
    }

    if (uMsg == WM_LBUTTONDOWN)
    {
        if (!theApp.m_cfg_data.m_hide_main_window)
        {
            if (dialog_exist)       //When a dialog is open, set focus to the dialog after clicking the notification area icon
            {
                ::SetForegroundWindow(handle);
            }
            else        //Show main window when no dialog is open
            {
                ShowWindow(SW_RESTORE);
                theApp.m_cfg_data.m_hide_main_window = false;
                SetForegroundWindow();
                SetAlwaysOnTop();
                CheckWindowPos();
                theApp.SaveConfig();
            }
        }
    }
    if (uMsg == WM_RBUTTONUP)
    {
        // Dedicated quick-hub context menu for the system tray icon (distinct from Widget and Taskbar menus)
        ::SetForegroundWindow(m_hWnd);
        CPoint point1;
        GetCursorPos(&point1);

        const int iconSz = theApp.DPI(16);
        auto getCmdStr = [](CMenu* pMenu, UINT id, const wchar_t* fallback) -> std::wstring {
            if (pMenu && pMenu->GetSafeHmenu())
            {
                CString s;
                if (pMenu->GetMenuStringW(id, s, MF_BYCOMMAND) > 0)
                    return s.GetString();
            }
            return fallback;
        };
        auto getPosStr = [](CMenu* pMenu, int pos, const wchar_t* fallback) -> std::wstring {
            if (pMenu && pMenu->GetSafeHmenu())
            {
                CString s;
                if (pMenu->GetMenuStringW(static_cast<UINT>(pos), s, MF_BYPOSITION) > 0)
                    return s.GetString();
            }
            return fallback;
        };

        CMenu* pMainRoot = theApp.m_main_menu.GetSubMenu(0);
        CMenu* pTbRoot = theApp.m_taskbar_menu.GetSubMenu(0);
        CMenu* pMainConn = pMainRoot ? pMainRoot->GetSubMenu(0) : nullptr;

        CMenu trayMenu, connMenu, helpMenu;
        trayMenu.CreatePopupMenu();
        connMenu.CreatePopupMenu();
        helpMenu.CreatePopupMenu();

        // Populate network connections submenu using live localized labels + adapter state
        connMenu.AppendMenuW(MF_STRING, ID_SELETE_CONNECTION, getCmdStr(pMainConn, ID_SELETE_CONNECTION, L"Auto Select").c_str());
        connMenu.AppendMenuW(MF_STRING, ID_SELECT_ALL_CONNECTION, getCmdStr(pMainConn, ID_SELECT_ALL_CONNECTION, L"Select All").c_str());
        IniConnectionMenu(&connMenu);
        SetConnectionMenuState(&connMenu);

        // Clone Help submenu items directly from live localized main menu
        std::wstring helpTitle = L"Help";
        if (pMainRoot)
        {
            const int mainCnt = pMainRoot->GetMenuItemCount();
            for (int i = 0; i < mainCnt; ++i)
            {
                if (CMenu* pSub = pMainRoot->GetSubMenu(i))
                {
                    if (pSub->GetMenuState(ID_HELP, MF_BYCOMMAND) != static_cast<UINT>(-1))
                    {
                        helpTitle = getPosStr(pMainRoot, i, L"Help");
                        const int hCnt = pSub->GetMenuItemCount();
                        for (int j = 0; j < hCnt; ++j)
                        {
                            UINT hid = pSub->GetMenuItemID(j);
                            if (hid == 0)
                                helpMenu.AppendMenuW(MF_SEPARATOR);
                            else if (hid != static_cast<UINT>(-1))
                            {
                                CString hLbl;
                                pSub->GetMenuStringW(j, hLbl, MF_BYPOSITION);
                                helpMenu.AppendMenuW(MF_STRING, hid, hLbl.GetString());
                            }
                        }
                        break;
                    }
                }
            }
        }
        static HICON s_iconHelpFaq = DarkMode::CreateMonochromeMenuIcon(0, iconSz);
        static HICON s_iconHelpLog = DarkMode::CreateMonochromeMenuIcon(1, iconSz);
        static HICON s_iconHelpAbout = DarkMode::CreateMonochromeMenuIcon(2, iconSz);
        static HICON s_iconHelpUpd = DarkMode::CreateMonochromeMenuIcon(3, iconSz);
        static HICON s_iconBackup = DarkMode::CreateMonochromeMenuIcon(8, iconSz);
        static HICON s_iconFolder = DarkMode::CreateMonochromeMenuIcon(13, iconSz);
        CMenuIcon::AddIconToMenuItem(helpMenu.GetSafeHmenu(), ID_HELP, FALSE, theApp.GetMenuIcon(IDI_HELP));
        CMenuIcon::AddIconToMenuItem(helpMenu.GetSafeHmenu(), ID_FREQUENTY_ASKED_QUESTIONS, FALSE, s_iconHelpFaq);
        CMenuIcon::AddIconToMenuItem(helpMenu.GetSafeHmenu(), ID_UPDATE_LOG, FALSE, s_iconHelpLog);
        CMenuIcon::AddIconToMenuItem(helpMenu.GetSafeHmenu(), ID_APP_ABOUT, FALSE, s_iconHelpAbout);
        CMenuIcon::AddIconToMenuItem(helpMenu.GetSafeHmenu(), ID_CHECK_UPDATE, FALSE, s_iconHelpUpd);

        // 1. Monitoring & Network (100% live-localized from m_main_menu / m_taskbar_menu)
        trayMenu.AppendMenuW(MF_POPUP, reinterpret_cast<UINT_PTR>(connMenu.GetSafeHmenu()), getPosStr(pMainRoot, 0, L"Select Connections").c_str());
        trayMenu.AppendMenuW(MF_STRING, ID_NETWORK_INFO, getCmdStr(pMainRoot, ID_NETWORK_INFO, L"Connection Details").c_str());
        trayMenu.AppendMenuW(MF_STRING, ID_TRAFFIC_HISTORY, getCmdStr(pMainRoot, ID_TRAFFIC_HISTORY, L"Historical Traffic Statistics").c_str());
        trayMenu.AppendMenuW(MF_STRING, ID_OPEN_TASK_MANAGER, getCmdStr(pTbRoot, ID_OPEN_TASK_MANAGER, L"Task Manager").c_str());
        trayMenu.AppendMenuW(MF_SEPARATOR);

        // 2. Display hub (quick toggles + Metric Options for both Taskbar and Widget)
        const wchar_t* tbToggleLbl = LocalizedExtras::GetTaskbarMetricsToggleText(theApp.m_cfg_data.m_show_task_bar_wnd);
        const wchar_t* wdToggleLbl = LocalizedExtras::GetDesktopWidgetsToggleText(!theApp.m_cfg_data.m_hide_main_window);
        CString tbMetricsLbl = LocalizedExtras::GetMetricOptionsMenuLabel(false) + L"...";
        CString wdMetricsLbl = LocalizedExtras::GetMetricOptionsMenuLabel(true) + L"...";
        trayMenu.AppendMenuW(MF_STRING | (theApp.m_cfg_data.m_show_task_bar_wnd ? MF_CHECKED : MF_UNCHECKED), ID_SHOW_TASK_BAR_WND, tbToggleLbl);
        trayMenu.AppendMenuW(MF_STRING | (!theApp.m_cfg_data.m_hide_main_window ? MF_CHECKED : MF_UNCHECKED), ID_SHOW_MAIN_WND, wdToggleLbl);
        trayMenu.AppendMenuW(MF_STRING, ID_DISPLAY_SETTINGS, tbMetricsLbl.GetString());
        trayMenu.AppendMenuW(MF_STRING, ID_OPEN_MAIN_DISPLAY_SETTINGS, wdMetricsLbl.GetString());
        trayMenu.AppendMenuW(MF_SEPARATOR);

        // 3. Customization & Tools
        trayMenu.AppendMenuW(MF_STRING, ID_CHANGE_SKIN, getCmdStr(pMainRoot, ID_CHANGE_SKIN, L"Change Skin...").c_str());
        trayMenu.AppendMenuW(MF_STRING, ID_CHANGE_NOTIFY_ICON, getCmdStr(pTbRoot, ID_CHANGE_NOTIFY_ICON, getCmdStr(pMainRoot, ID_CHANGE_NOTIFY_ICON, L"Change Notify Icon...").c_str()).c_str());
        trayMenu.AppendMenuW(MF_STRING, ID_PLUGIN_MANAGE, getCmdStr(pMainRoot, ID_PLUGIN_MANAGE, L"Plugin Management...").c_str());
        auto bkTx = LocalizedExtras::GetBackupTexts();
        trayMenu.AppendMenuW(MF_STRING, ID_TRAY_OPEN_BACKUP, bkTx.btn_label);
        trayMenu.AppendMenuW(MF_SEPARATOR);

        // 4. System (4-4-4-4 symmetrical non-redundant layout across all 21 languages)
        auto titleCaseMenuLabel = [](const std::wstring& raw) -> std::wstring {
            std::wstring out;
            out.reserve(raw.size());
            for (size_t i = 0; i < raw.size(); ++i)
            {
                if (raw[i] == L'(' && i + 3 < raw.size() && raw[i + 1] == L'&' && raw[i + 3] == L')')
                {
                    i += 3;
                    continue;
                }
                if (raw[i] == L'&')
                    continue;
                out.push_back(raw[i]);
            }
            // Title Case across all Latin/Cyrillic/etc. languages, keeping minor connectors lowercase
            auto isMinor = [](const std::wstring& w) -> bool {
                std::wstring lo = w;
                if (!lo.empty()) ::CharLowerBuffW(&lo[0], static_cast<DWORD>(lo.size()));
                static const wchar_t* const kMinor[] = {
                    L"de", L"da", L"do", L"das", L"dos", L"e",
                    L"of", L"in", L"to", L"for", L"and",
                    L"le", L"la", L"les", L"des", L"du", L"et",
                    L"und", L"di", L"с", L"в", L"і", L"з"
                };
                for (const wchar_t* m : kMinor)
                    if (lo == m) return true;
                return false;
            };
            size_t pos = 0;
            bool firstWord = true;
            while (pos < out.size())
            {
                while (pos < out.size() && (out[pos] == L' ' || out[pos] == L'\t' || out[pos] == L'-'))
                    ++pos;
                size_t end = pos;
                while (end < out.size() && out[end] != L' ' && out[end] != L'\t' && out[end] != L'-')
                    ++end;
                if (end > pos)
                {
                    std::wstring word = out.substr(pos, end - pos);
                    if (firstWord || !isMinor(word))
                    {
                        wchar_t ch[2] = { out[pos], L'\0' };
                        ::CharUpperBuffW(ch, 1);
                        out[pos] = ch[0];
                    }
                    firstWord = false;
                }
                pos = end;
            }
            return out;
        };
        std::wstring openCfgLbl = titleCaseMenuLabel(theApp.m_str_table.LoadText(L"TXT_OPEN_CONFIG_PATH_BUTTON"));
        if (openCfgLbl.empty())
            openCfgLbl = L"Open Configuration File Directory";
        trayMenu.AppendMenuW(MF_STRING, ID_OPTIONS, getCmdStr(pMainRoot, ID_OPTIONS, L"General Options...").c_str());
        trayMenu.AppendMenuW(MF_STRING, ID_TRAY_OPEN_CONFIG_DIR, openCfgLbl.c_str());
        trayMenu.AppendMenuW(MF_POPUP, reinterpret_cast<UINT_PTR>(helpMenu.GetSafeHmenu()), helpTitle.c_str());
        trayMenu.AppendMenuW(MF_STRING, ID_APP_EXIT, getCmdStr(pMainRoot, ID_APP_EXIT, L"Exit").c_str());

        // Attach consistent dark icons
        HMENU hRoot = trayMenu.GetSafeHmenu();
        CMenuIcon::AddIconToMenuItem(hRoot, 0, TRUE, theApp.GetMenuIcon(IDI_CONNECTION));
        CMenuIcon::AddIconToMenuItem(hRoot, ID_NETWORK_INFO, FALSE, theApp.GetMenuIcon(IDI_INFO));
        CMenuIcon::AddIconToMenuItem(hRoot, ID_TRAFFIC_HISTORY, FALSE, theApp.GetMenuIcon(IDI_STATISTICS));
        CMenuIcon::AddIconToMenuItem(hRoot, ID_OPEN_TASK_MANAGER, FALSE, theApp.GetMenuIcon(IDI_TASK_MANAGER));
        CMenuIcon::AddIconToMenuItem(hRoot, ID_SHOW_TASK_BAR_WND, FALSE, theApp.GetMenuIcon(IDI_TASKBAR_WINDOW));
        CMenuIcon::AddIconToMenuItem(hRoot, ID_SHOW_MAIN_WND, FALSE, theApp.GetMenuIcon(IDI_MAIN_WINDOW));
        CMenuIcon::AddIconToMenuItem(hRoot, ID_DISPLAY_SETTINGS, FALSE, theApp.GetMenuIcon(IDI_ITEM));
        CMenuIcon::AddIconToMenuItem(hRoot, ID_OPEN_MAIN_DISPLAY_SETTINGS, FALSE, theApp.GetMenuIcon(IDI_ITEM));
        CMenuIcon::AddIconToMenuItem(hRoot, ID_CHANGE_SKIN, FALSE, theApp.GetMenuIcon(IDI_SKIN));
        CMenuIcon::AddIconToMenuItem(hRoot, ID_CHANGE_NOTIFY_ICON, FALSE, theApp.GetMenuIcon(IDI_NOTIFY));
        CMenuIcon::AddIconToMenuItem(hRoot, ID_PLUGIN_MANAGE, FALSE, theApp.GetMenuIcon(IDI_PLUGINS));
        CMenuIcon::AddIconToMenuItem(hRoot, ID_TRAY_OPEN_BACKUP, FALSE, s_iconBackup);
        CMenuIcon::AddIconToMenuItem(hRoot, ID_OPTIONS, FALSE, theApp.GetMenuIcon(IDI_SETTINGS));
        CMenuIcon::AddIconToMenuItem(hRoot, ID_TRAY_OPEN_CONFIG_DIR, FALSE, s_iconFolder);
        CMenuIcon::AddIconToMenuItem(hRoot, 17, TRUE, theApp.GetMenuIcon(IDI_HELP));
        CMenuIcon::AddIconToMenuItem(hRoot, ID_APP_EXIT, FALSE, theApp.GetMenuIcon(IDI_EXIT));

        UINT cmd = static_cast<UINT>(trayMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON | TPM_RETURNCMD, point1.x, point1.y, this));
        ::PostMessageW(m_hWnd, WM_NULL, 0, 0);
        if (cmd == ID_TRAY_OPEN_BACKUP)
            CBackupManagerDlg::OpenOrFocus();
        else if (cmd == ID_TRAY_OPEN_CONFIG_DIR)
            ::ShellExecuteW(nullptr, L"explore", theApp.m_config_dir.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
        else if (cmd != 0)
            SendMessage(WM_COMMAND, cmd, 0);
        CheckWindowPos();
    }
    if (uMsg == WM_LBUTTONDBLCLK)
    {
        if (dialog_exist)       //When a dialog is open, set focus to the dialog after clicking the notification area icon
        {
            ::SetForegroundWindow(handle);
        }
        else        //Show main window when no dialog is open
        {
            ShowWindow(SW_RESTORE);
            theApp.m_cfg_data.m_hide_main_window = false;
            SetForegroundWindow();
            SetAlwaysOnTop();
            CheckWindowPos();
            theApp.SaveConfig();
        }
    }
    return 0;
}


void CMetricsMonitorDlg::OnShowNotifyIcon()
{
    SetNotifyIconVisibleLive(!theApp.m_general_data.show_notify_icon);
}

void CMetricsMonitorDlg::SetNotifyIconVisibleLive(bool visible)
{
    if (!visible && theApp.IsForceShowNotifyIcon())
        visible = true;
    if (visible)
    {
        AddNotifyIcon();
        theApp.m_general_data.show_notify_icon = true;
    }
    else
    {
        DeleteNotifyIcon();
        theApp.m_general_data.show_notify_icon = false;
    }
    theApp.SaveConfig();

    // Sync open OptionsDlg -> General Settings checkbox immediately
    HWND hOpt = CBaseDialog::GetUniqueHandel(_T("OptionsDlg"));
    if (hOpt != NULL && ::IsWindow(hOpt))
    {
        if (COptionsDlg* pOpt = dynamic_cast<COptionsDlg*>(CWnd::FromHandlePermanent(hOpt)))
        {
            pOpt->m_tab3_dlg.m_data.show_notify_icon = visible;
            pOpt->m_tab3_dlg.CheckDlgButton(IDC_SHOW_NOTIFY_ICON_CHECK, visible ? BST_CHECKED : BST_UNCHECKED);
            pOpt->SnapshotSavedData();
        }
    }
}


void CMetricsMonitorDlg::OnDestroy()
{
    DarkMode::TrayTooltipPopup::Hide();
    CDialog::OnDestroy();

    //Remove notification area icon on application exit
    ::Shell_NotifyIcon(NIM_DELETE, &m_ntIcon);

    // Stop monitoring thread
    ExitMonitorThread();
}


void CMetricsMonitorDlg::OnShowCpuMemory()
{
    theApp.m_cfg_data.m_show_more_info = !theApp.m_cfg_data.m_show_more_info;
    // Update region BEFORE resizing so the expanding/shrinking widget never shows a clipped frame
    LoadBackGroundImage();
    SetItemPosition();
    CheckWindowPos();
    if (!theApp.m_cfg_data.m_hide_main_window)
        SetTransparency();
    Invalidate(FALSE);
    UpdateWindow();
    HWND hOpt = CBaseDialog::GetUniqueHandel(_T("OptionsDlg"));
    if (hOpt != NULL && ::IsWindow(hOpt))
    {
        if (COptionsDlg* pOpt = dynamic_cast<COptionsDlg*>(CWnd::FromHandlePermanent(hOpt)))
            pOpt->m_tab1_dlg.SyncWidgetExtrasLive();
    }
    RefreshMetricActiveDots(true);
    UnifiedMetricsDlg::RefreshIfOpen(true);
    theApp.SaveConfig();
}


//Handling when the taskbar window toggles displaying CPU and memory usage
void CMetricsMonitorDlg::OnShowCpuMemory2()
{
    // TODO: Add command handler code here
    if (IsTaskbarWndValid())
    {
        bool show_cpu_memory = (theApp.m_taskbar_data.display_item.Contains(TDI_CPU) || theApp.m_taskbar_data.display_item.Contains(TDI_MEMORY));
        if (show_cpu_memory)
        {
            theApp.m_taskbar_data.display_item.Remove(TDI_CPU);
            theApp.m_taskbar_data.display_item.Remove(TDI_MEMORY);
        }
        else
        {
            theApp.m_taskbar_data.display_item.Add(TDI_CPU);
            theApp.m_taskbar_data.display_item.Add(TDI_MEMORY);
        }
        //theApp.m_cfg_data.m_tbar_show_cpu_memory = !theApp.m_cfg_data.m_tbar_show_cpu_memory;
        //When toggling CPU and memory usage display, delete the taskbar window and show it again
        //CloseTaskBarWnd();
        //OpenTaskBarWnd();
        m_tBarDlg->WidthChanged();
    }
}


void CMetricsMonitorDlg::OnMousePenetrate()
{
    // TODO: Add command handler code here
    theApp.m_main_wnd_data.m_mouse_penetrate = !theApp.m_main_wnd_data.m_mouse_penetrate;
    SetMousePenetrate();
    if (!theApp.m_general_data.show_notify_icon && theApp.IsForceShowNotifyIcon())   //When mouse click-through is enabled, show the notification icon if it is hidden, otherwise the context menu cannot be opened
    {
        //Add notification area icon
        AddNotifyIcon();
        theApp.m_general_data.show_notify_icon = true;
    }

    //After enabling mouse click-through, pop up a message telling the user how to disable it
    if (theApp.m_main_wnd_data.m_mouse_penetrate && theApp.m_show_mouse_panetrate_tip)
    {
        if (CCommon::MessageBoxDark(m_hWnd, CCommon::LoadText(IDS_MOUSE_PENETRATE_TIP_INFO), APP_NAME, MB_ICONINFORMATION | MB_OKCANCEL) == IDCANCEL)        //Do not prompt again after clicking "Cancel"
        {
            theApp.m_show_mouse_panetrate_tip = false;
        }
    }

    SyncOpenOptionsDialogLive();
    theApp.SaveConfig();
}


void CMetricsMonitorDlg::OnShowTaskBarWnd()
{
    // TODO: Add command handler code here
    if (m_tBarDlg != nullptr)
    {
        CloseTaskBarWnd();
    }
    if (!theApp.m_cfg_data.m_show_task_bar_wnd)
    {
        theApp.m_cfg_data.m_show_task_bar_wnd = true;
        OpenTaskBarWnd();
    }
    else
    {
        theApp.m_cfg_data.m_show_task_bar_wnd = false;
        //After closing the taskbar window, if the tray icon is not shown and either the main window is hidden or click-through is enabled, show the tray icon
        if (!theApp.m_general_data.show_notify_icon && theApp.IsForceShowNotifyIcon())
        {
            AddNotifyIcon();
            theApp.m_general_data.show_notify_icon = true;
        }
    }
    SyncOpenOptionsDialogLive();
    theApp.SaveConfig();
}


void CMetricsMonitorDlg::OnAppAbout()
{
    HWND existing = CBaseDialog::GetUniqueHandel(_T("AboutDlg"));
    if (existing != NULL && ::IsWindow(existing))
    {
        ::ShowWindow(existing, SW_RESTORE);
        ::SetForegroundWindow(existing);
        return;
    }
    CAboutDlg* pDlg = new CAboutDlg();
    pDlg->SetModeless(true);
    if (pDlg->Create(IDD_ABOUTBOX, CWnd::GetDesktopWindow()))
        pDlg->ShowWindow(SW_SHOW);
    else
        delete pDlg;
}


//Triggered when Explorer restarts
LRESULT CMetricsMonitorDlg::OnTaskBarCreated(WPARAM wParam, LPARAM lParam)
{
    if (m_tBarDlg != nullptr)
    {
        CloseTaskBarWnd();
        if (theApp.m_general_data.show_notify_icon)
        {
            m_ntIcon.uFlags = NIF_MESSAGE | NIF_ICON;
            m_ntIcon.uVersion = NOTIFYICON_VERSION_4;
            ::Shell_NotifyIcon(NIM_ADD, &m_ntIcon);
            ::Shell_NotifyIcon(NIM_SETVERSION, &m_ntIcon);
        }
        OpenTaskBarWnd();
    }
    else
    {
        if (theApp.m_general_data.show_notify_icon)
        {
            m_ntIcon.uFlags = NIF_MESSAGE | NIF_ICON;
            m_ntIcon.uVersion = NOTIFYICON_VERSION_4;
            ::Shell_NotifyIcon(NIM_ADD, &m_ntIcon);
            ::Shell_NotifyIcon(NIM_SETVERSION, &m_ntIcon);
        }
    }
    return LRESULT();
}


void CMetricsMonitorDlg::OnShowMainWnd()
{
    if (!theApp.m_cfg_data.m_hide_main_window)
    {
        ShowWindow(SW_HIDE);
        theApp.m_cfg_data.m_hide_main_window = true;
        //After hiding the main window, show the notification area icon if it is not currently visible
        if (!theApp.m_general_data.show_notify_icon && theApp.IsForceShowNotifyIcon())
        {
            AddNotifyIcon();
            theApp.m_general_data.show_notify_icon = true;
        }
    }
    else
    {
        theApp.m_cfg_data.m_hide_main_window = false;
        LoadBackGroundImage();
        SetItemPosition();
        CheckWindowPos();
        SetTransparency();
        ShowWindow(SW_SHOWNOACTIVATE);
        Invalidate(FALSE);
        UpdateWindow();
    }
    HWND hOpt = CBaseDialog::GetUniqueHandel(_T("OptionsDlg"));
    if (hOpt != NULL && ::IsWindow(hOpt))
    {
        if (COptionsDlg* pOpt = dynamic_cast<COptionsDlg*>(CWnd::FromHandlePermanent(hOpt)))
            pOpt->m_tab1_dlg.SyncWidgetExtrasLive();
    }
    RefreshMetricActiveDots(true);
    UnifiedMetricsDlg::RefreshIfOpen(true);
    theApp.SaveConfig();
}


void CMetricsMonitorDlg::CheckScheduledSkin(bool forceNow)
{
    static int s_lastSchedSlot = -1; // -1 = unset, 0 = slot 2 (light), 1 = slot 1 (dark)
    if (!theApp.m_cfg_data.skin_schedule_enable)
    {
        s_lastSchedSlot = -1;
        return;
    }
    std::time_t now = std::time(nullptr);
    std::tm lt{};
    localtime_s(&lt, &now);
    int curMin = lt.tm_hour * 60 + lt.tm_min;
    int darkMin = theApp.m_cfg_data.skin_schedule_dark_hour * 60 + theApp.m_cfg_data.skin_schedule_dark_min;
    int lightMin = theApp.m_cfg_data.skin_schedule_light_hour * 60 + theApp.m_cfg_data.skin_schedule_light_min;
    if (darkMin == lightMin)
        return;
    bool wantDark = (darkMin > lightMin)
        ? (curMin >= darkMin || curMin < lightMin)
        : (curMin >= darkMin && curMin < lightMin);
    int wantSlot = wantDark ? 1 : 0;

    // Only auto-switch on startup, on explicit schedule change, or when the clock crosses the boundary.
    // Never overwrite a user's manual skin choice or compact/full toggle every second!
    if (!forceNow && s_lastSchedSlot == wantSlot)
        return;
    s_lastSchedSlot = wantSlot;

    const std::wstring& targetName = wantDark
        ? (theApp.m_cfg_data.skin_schedule_dark_skin.empty() ? theApp.m_cfg_data.skin_name_dark_mode : theApp.m_cfg_data.skin_schedule_dark_skin)
        : (theApp.m_cfg_data.skin_schedule_light_skin.empty() ? theApp.m_cfg_data.skin_name_light_mode : theApp.m_cfg_data.skin_schedule_light_skin);
    int skinIdx = CSkinManager::Instance().FindSkinIndex(targetName);
    if (skinIdx >= 0 && skinIdx != m_skin_selected)
        ApplySkin(skinIdx, true);
}

void CMetricsMonitorDlg::OnChangeSkin()
{
    HWND existing = CBaseDialog::GetUniqueHandel(_T("SkinDlg"));
    if (existing != NULL && ::IsWindow(existing))
    {
        ::ShowWindow(existing, SW_RESTORE);
        ::SetForegroundWindow(existing);
        if (HWND hList = ::GetDlgItem(existing, IDC_LIST1))
            ::SetFocus(hList);
        return;
    }
    CSkinDlg* pDlg = new CSkinDlg(CWnd::GetDesktopWindow());
    pDlg->SetModeless(true);
    pDlg->m_skin_selected = m_skin_selected;
    if (pDlg->Create(IDD_SKIN_DIALOG, CWnd::GetDesktopWindow()))
    {
        pDlg->ShowWindow(SW_SHOW);
        ::SetForegroundWindow(pDlg->GetSafeHwnd());
        if (HWND hList = ::GetDlgItem(pDlg->GetSafeHwnd(), IDC_LIST1))
            ::SetFocus(hList);
    }
    else
        delete pDlg;
}



void CMetricsMonitorDlg::OnTrafficHistory()
{
    HWND existing = CBaseDialog::GetUniqueHandel(_T("HistoryTrafficDlg"));
    if (existing != NULL && ::IsWindow(existing))
    {
        ::ShowWindow(existing, SW_RESTORE);
        ::SetForegroundWindow(existing);
        return;
    }
    CHistoryTrafficDlg* pDlg = new CHistoryTrafficDlg(m_history_traffic.GetTraffics(), CWnd::GetDesktopWindow());
    pDlg->SetModeless(true);
    if (pDlg->Create(IDD_HISTORY_TRAFFIC_DIALOG, CWnd::GetDesktopWindow()))
        pDlg->ShowWindow(SW_SHOW);
    else
        delete pDlg;
}


void CMetricsMonitorDlg::OnMouseMove(UINT nFlags, CPoint point)
{
    // TODO: Add message handler code here and/or call default

    CDialog::OnMouseMove(nFlags, point);
}


void CMetricsMonitorDlg::OnLButtonDblClk(UINT nFlags, CPoint point)
{
    // TODO: Add message handler code here and/or call default
    CheckClickedItem(point);
    if (m_clicked_item.IsPlugin() && m_clicked_item.PluginItem() != nullptr)
    {
        ITMPlugin* plugin = theApp.m_plugins.GetPluginByItem(m_clicked_item.PluginItem());
        if (plugin != nullptr && plugin->GetAPIVersion() >= 3)
        {
            if (m_clicked_item.PluginItem()->OnMouseEvent(IPluginItem::MT_DBCLICKED, point.x, point.y, (void*)GetSafeHwnd(), 0) != 0)
                return;
        }
    }

    switch (theApp.m_main_wnd_data.double_click_action)
    {
    case DoubleClickAction::CONNECTION_INFO:
        OnNetworkInfo();            //Double-click opens the "Connection Details" dialog
        break;
    case DoubleClickAction::HISTORY_TRAFFIC:
        OnTrafficHistory();         //Double-click opens the "History Traffic Statistics" dialog
        break;
    case DoubleClickAction::SHOW_MORE_INFO:
        OnShowCpuMemory();          //Toggle displaying CPU and memory usage
        break;
    case DoubleClickAction::OPTIONS:
        OnOptions();                //Double-click opens the "Option Settings" dialog
        break;
    case DoubleClickAction::TASK_MANAGER:
        ShellExecuteW(NULL, _T("open"), (theApp.m_system_dir + L"\\Taskmgr.exe").c_str(), NULL, NULL, SW_NORMAL);       //Open Task Manager
        break;
    case DoubleClickAction::SEPCIFIC_APP:
        ShellExecuteW(NULL, _T("open"), (theApp.m_main_wnd_data.double_click_exe).c_str(), NULL, NULL, SW_NORMAL);  //Open the specified program, defaulting to Task Manager
        break;
    case DoubleClickAction::CHANGE_SKIN:
        OnChangeSkin();             //Double-click opens the "Change Skin" dialog
        break;
    default:
        break;
    }
    CDialog::OnLButtonDblClk(nFlags, point);
}


void CMetricsMonitorDlg::OnOptions()
{
    _OnOptions(0, this);
}


//Open the "Options" dialog via the taskbar window right-click menu
void CMetricsMonitorDlg::OnOptions2()
{
    CWnd* pParent = this;
    if (IsTaskbarWndValid())
        pParent = m_tBarDlg;
    _OnOptions(0, pParent);
}


afx_msg LRESULT CMetricsMonitorDlg::OnExitmenuloop(WPARAM wParam, LPARAM lParam)
{
    m_menu_popuped = false;
    if (::IsWindow(m_tool_tips.GetSafeHwnd()))
        m_tool_tips.Activate(TRUE);
    return 0;
}


void CMetricsMonitorDlg::ApplyNotifyIconSelection(int icon_idx)
{
    theApp.m_cfg_data.m_notify_icon_selected = icon_idx;
    theApp.m_cfg_data.m_notify_icon_auto_adapt = false;
    m_ntIcon.hIcon = theApp.m_notify_icons[theApp.m_cfg_data.m_notify_icon_selected];
    if (theApp.m_general_data.show_notify_icon)
    {
        DeleteNotifyIcon();
        AddNotifyIcon();
    }
    theApp.SaveConfig();
}

void CMetricsMonitorDlg::OnChangeNotifyIcon()
{
    HWND existing = CBaseDialog::GetUniqueHandel(_T("IconSelectDlg"));
    if (existing != NULL && ::IsWindow(existing))
    {
        ::ShowWindow(existing, SW_RESTORE);
        ::SetForegroundWindow(existing);
        return;
    }
    CIconSelectDlg* pDlg = new CIconSelectDlg(theApp.m_cfg_data.m_notify_icon_selected, CWnd::GetDesktopWindow());
    pDlg->SetModeless(true);
    if (pDlg->Create(IDD_ICON_SELECT_DIALOG, CWnd::GetDesktopWindow()))
        pDlg->ShowWindow(SW_SHOW);
    else
        delete pDlg;
}


void CMetricsMonitorDlg::OnAlowOutOfBorder()
{
    // TODO: Add command handler code here
    theApp.m_main_wnd_data.m_alow_out_of_border = !theApp.m_main_wnd_data.m_alow_out_of_border;
    CheckWindowPos();
    SyncOpenOptionsDialogLive();
    theApp.SaveConfig();
}


void CMetricsMonitorDlg::OnCheckUpdate()
{
    // TODO: Add command handler code here
    theApp.CheckUpdateInThread(true);
}

LRESULT CMetricsMonitorDlg::OnOpenUpdateDlg(WPARAM /*wParam*/, LPARAM lParam)
{
    std::unique_ptr<UpdateDlg::UpdateInfo> pInfo(reinterpret_cast<UpdateDlg::UpdateInfo*>(lParam));
    if (pInfo)
        UpdateDlg::OpenOrFocus(*pInfo);
    return 0;
}

void CMetricsMonitorDlg::SetOpacityLive(int transparency, bool save_config)
{
    if (transparency < 10) transparency = 10;
    if (transparency > 100) transparency = 100;
    theApp.m_cfg_data.m_transparency = transparency;
    SetTransparency(transparency);
    Invalidate(FALSE);
    UpdateWindow();
    if (!save_config)
        return;
    HWND hOpt = CBaseDialog::GetUniqueHandel(_T("OptionsDlg"));
    if (hOpt != NULL && ::IsWindow(hOpt))
    {
        if (COptionsDlg* pOpt = dynamic_cast<COptionsDlg*>(CWnd::FromHandlePermanent(hOpt)))
            pOpt->m_tab1_dlg.SyncWidgetExtrasLive();
    }
    RefreshMetricActiveDots(true);
    UnifiedMetricsDlg::RefreshIfOpen(true);
    theApp.SaveConfig();
}

void CMetricsMonitorDlg::SetWidgetTooltipOpacityLive(int opacityPct, bool save_config)
{
    int clamped = (std::max)(10, (std::min)(100, opacityPct));
    theApp.m_cfg_data.m_widget_tooltip_opacity = clamped;
    DarkMode::SetTooltipOpacity(m_tool_tips.GetSafeHwnd(), clamped);
    if (!save_config)
        return;
    HWND hOpt = CBaseDialog::GetUniqueHandel(_T("OptionsDlg"));
    if (hOpt != NULL && ::IsWindow(hOpt))
    {
        if (COptionsDlg* pOpt = dynamic_cast<COptionsDlg*>(CWnd::FromHandlePermanent(hOpt)))
            pOpt->m_tab1_dlg.SyncWidgetExtrasLive();
    }
    theApp.SaveConfig();
}

void CMetricsMonitorDlg::ResetWidgetPositionLive()
{
    LoadBackGroundImage();
    SetItemPosition();
    MoveToDefaultCorner();
    if (!theApp.m_cfg_data.m_hide_main_window)
    {
        SetTransparency();
        ShowWindow(SW_SHOWNOACTIVATE);
        Invalidate(FALSE);
        UpdateWindow();
    }
    theApp.SaveConfig();
}


afx_msg LRESULT CMetricsMonitorDlg::OnTaskbarMenuPopedUp(WPARAM wParam, LPARAM lParam)
{
    //Set radio check state of items under the "Select Connection" submenu
    SetConnectionMenuState(theApp.m_taskbar_menu.GetSubMenu(0)->GetSubMenu(0));
    SetConnectionMenuState(theApp.m_taskbar_menu_plugin.GetSubMenu(0)->GetSubMenu(0));
    return 0;
}


//Handling when the taskbar window toggles displaying network speed
void CMetricsMonitorDlg::OnShowNetSpeed()
{
    // TODO: Add command handler code here
    if (IsTaskbarWndValid())
    {
        bool show_net_speed = (theApp.m_taskbar_data.display_item.Contains(TDI_UP) || theApp.m_taskbar_data.display_item.Contains(TDI_DOWN));
        if (show_net_speed)
        {
            theApp.m_taskbar_data.display_item.Remove(TDI_UP);
            theApp.m_taskbar_data.display_item.Remove(TDI_DOWN);
        }
        else
        {
            theApp.m_taskbar_data.display_item.Add(TDI_UP);
            theApp.m_taskbar_data.display_item.Add(TDI_DOWN);
        }
        //CloseTaskBarWnd();
        //OpenTaskBarWnd();
        m_tBarDlg->WidthChanged();
    }
}


BOOL CMetricsMonitorDlg::OnQueryEndSession()
{
    if (!CDialog::OnQueryEndSession())
        return FALSE;

    // TODO:  Add special code to query end session here
    theApp.SaveConfig();
    theApp.SaveGlobalConfig();
    SaveHistoryTrafficFull();  // Perform full save on system shutdown to ensure all data is saved
    BackupHistoryTrafficFile();

    if (theApp.m_debug_log)
    {
        CCommon::WriteLog(_T("MetricsMonitor process terminated; settings saved."), (theApp.m_config_dir + L".\\debug.log").c_str());
    }

    return TRUE;
}


void CMetricsMonitorDlg::OnPaint()
{
    CPaintDC dc(this); // device context for painting
                       // TODO: Add message handler code here
                       // Do not call CDialog::OnPaint() for painting messages
    m_skin.DrawInfo(&dc, theApp.m_cfg_data.m_show_more_info);
}


afx_msg LRESULT CMetricsMonitorDlg::OnDpichanged(WPARAM wParam, LPARAM lParam)
{
    static int dpi;
    static CMetricsMonitorDlg* pThis;
    dpi = LOWORD(wParam);
    pThis = this;

    //Dragging the floating window across monitors with different DPIs triggers multiple DPI change messages rapidly, so delay handling briefly after receiving the message
    KillTimer(DPI_CHANGE_TIMER);
    SetTimer(DPI_CHANGE_TIMER, 500, [](HWND, UINT, UINT_PTR, DWORD) {
        //Get DPI based on the main window's position
        CRect rect;
        pThis->GetWindowRect(rect);
        UINT dpi_x, dpi_y;
        if (theApp.DPIFromRect(rect, &dpi_x, &dpi_y))   //If retrieved successfully, use the DPI derived from the main window's position
            dpi = dpi_x;
        TRACE("Dpi changed: %d\n", dpi);

        theApp.SetDPI(dpi);
        //Use the original behavior when the OS version is older than Windows 8.1
        if (pThis->IsTaskbarWndValid() && !theApp.m_win_version.IsWindows8Point1OrLater())
        {
            //Reassign DPI for the taskbar window
            pThis->m_tBarDlg->SetDPI(dpi);
            //Reset taskbar window font based on the new DPI
            pThis->m_tBarDlg->SetTextFont();
        }

        pThis->LoadSkinLayout();   //Get layout data for the currently selected skin
        pThis->SetItemPosition();  //Initialize window position
        pThis->LoadBackGroundImage();
        pThis->SetTextFont();      //Reload font
        pThis->Invalidate(FALSE);  //Redraw UI

        pThis->KillTimer(DPI_CHANGE_TIMER);
    });

    return 0;
}


afx_msg LRESULT CMetricsMonitorDlg::OnTaskbarWndClosed(WPARAM wParam, LPARAM lParam)
{
    theApp.m_cfg_data.m_show_task_bar_wnd = false;
    //After closing the taskbar window, if the tray icon is not shown and either the main window is hidden or click-through is enabled, show the tray icon
    if (!theApp.m_general_data.show_notify_icon && theApp.IsForceShowNotifyIcon())
    {
        AddNotifyIcon();
        theApp.m_general_data.show_notify_icon = true;
    }
    return 0;
}



afx_msg LRESULT CMetricsMonitorDlg::OnMonitorInfoUpdated(WPARAM wParam, LPARAM lParam)
{
    Invalidate(FALSE);      //Refresh window info

    //Update tooltip only when content changes to avoid redundant erase/repaint flicker
    if (theApp.m_main_wnd_data.show_tool_tip && m_tool_tips.GetSafeHwnd() != NULL)
    {
        CString tip_info = GetMouseTipsInfo();
        static HWND s_last_main_hwnd = nullptr;
        static CString s_last_main_tip;
        if (m_tool_tips.GetSafeHwnd() != s_last_main_hwnd || tip_info != s_last_main_tip)
        {
            s_last_main_hwnd = m_tool_tips.GetSafeHwnd();
            s_last_main_tip = tip_info;
            m_tool_tips.UpdateTipText(tip_info, this);
        }
    }
    //Update taskbar window tooltip
    if (IsTaskbarWndValid())
        m_tBarDlg->UpdateToolTips();
    return 0;
}


LRESULT CMetricsMonitorDlg::OnDisplaychange(WPARAM wParam, LPARAM lParam)
{
    GetScreenSize();
    CheckWindowPos(true);
    return 0;
}


void CMetricsMonitorDlg::OnExitSizeMove()
{
    // TODO: Add message handler code here and/or call default
    CheckWindowPos();

    CDialog::OnExitSizeMove();
}


void CMetricsMonitorDlg::OnPluginManage()
{
    HWND existing = CBaseDialog::GetUniqueHandel(_T("PluginManagerDlg"));
    if (existing != NULL && ::IsWindow(existing))
    {
        ::ShowWindow(existing, SW_RESTORE);
        ::SetForegroundWindow(existing);
        return;
    }
    CPluginManagerDlg* pDlg = new CPluginManagerDlg(CWnd::GetDesktopWindow());
    pDlg->SetModeless(true);
    if (pDlg->Create(IDD_PLUGIN_MANAGER_DIALOG, CWnd::GetDesktopWindow()))
        pDlg->ShowWindow(SW_SHOW);
    else
        delete pDlg;
}

LRESULT CMetricsMonitorDlg::OnReopenTaksbarWnd(WPARAM wParam, LPARAM lParam)
{
    CloseTaskBarWnd();
    OpenTaskBarWnd();
    return 0;
}


void CMetricsMonitorDlg::OnOpenTaskManager()
{
    ShellExecuteW(NULL, _T("open"), (theApp.m_system_dir + L"\\Taskmgr.exe").c_str(), NULL, NULL, SW_NORMAL);       //Open Task Manager
}


afx_msg LRESULT CMetricsMonitorDlg::OnSettingsApplied(WPARAM wParam, LPARAM lParam)
{
    COptionsDlg* pOptionsDlg = (COptionsDlg*)wParam;
    if (pOptionsDlg != nullptr)
    {
        ApplySettings(*pOptionsDlg);
    }
    return 0;
}


void CMetricsMonitorDlg::SyncTaskbarMetricDialogsOrder(const std::vector<int>& order)
{
    HWND hTxt = CBaseDialog::GetUniqueHandel(_T("DisplayTextSettingDlg_Taskbar"));
    if (hTxt != NULL && ::IsWindow(hTxt))
    {
        if (auto* pTxt = dynamic_cast<CDisplayTextSettingDlg*>(CWnd::FromHandlePermanent(hTxt)))
            pTxt->ReloadOrder(order);
    }
    HWND hCol = CBaseDialog::GetUniqueHandel(_T("TaskbarColorDlg"));
    if (hCol != NULL && ::IsWindow(hCol))
    {
        if (auto* pCol = dynamic_cast<CTaskbarColorDlg*>(CWnd::FromHandlePermanent(hCol)))
            pCol->ReloadOrder(order);
    }
    RefreshMetricActiveDots(false);
}

bool CMetricsMonitorDlg::IsTaskbarMetricInUse(const CommonDisplayItem& item)
{
    if (item.IsPlugin())
    {
        return item.PluginItem() != nullptr
            && theApp.m_taskbar_data.plugin_display_item.Contains(item.PluginItem()->GetItemId());
    }
    return theApp.m_taskbar_data.display_item.Contains(item.ItemType());
}

bool CMetricsMonitorDlg::IsWidgetMetricInUse(const CommonDisplayItem& item)
{
    CMetricsMonitorDlg* pMain = Instance();
    if (!pMain)
        return false;
    CSkinFile::Layout layout = pMain->GetCurSkin().GetEffectiveLayout(theApp.m_cfg_data.m_show_more_info);
    CommonDisplayItem layout_key = item;
    if (!item.IsPlugin() && theApp.m_main_wnd_data.swap_up_down)
    {
        if (item.ItemType() == TDI_UP)
            layout_key = CommonDisplayItem(TDI_DOWN);
        else if (item.ItemType() == TDI_DOWN)
            layout_key = CommonDisplayItem(TDI_UP);
    }
    if (!layout.GetItem(layout_key).show)
        return false;
    if (item.IsPlugin())
        return true;
    return !theApp.m_cfg_data.m_widget_hidden_items.Contains(item.ItemType());
}

void CMetricsMonitorDlg::RefreshMetricActiveDots(bool is_desktop)
{
    auto redrawList = [](HWND hDlg) {
        if (hDlg != NULL && ::IsWindow(hDlg))
        {
            if (HWND hList = ::GetDlgItem(hDlg, IDC_LIST1))
            {
                ::InvalidateRect(hList, nullptr, FALSE);
                ::UpdateWindow(hList);
            }
        }
    };
    if (is_desktop)
    {
        redrawList(CBaseDialog::GetUniqueHandel(_T("MainWndColorDlg")));
        redrawList(CBaseDialog::GetUniqueHandel(_T("DisplayTextSettingDlg_Main")));
        WidgetDisplayItemsDlg::InvalidateListIfOpen();
    }
    else
    {
        redrawList(CBaseDialog::GetUniqueHandel(_T("TaskbarColorDlg")));
        redrawList(CBaseDialog::GetUniqueHandel(_T("DisplayTextSettingDlg_Taskbar")));
        redrawList(CBaseDialog::GetUniqueHandel(_T("SetItemOrderDlg")));
    }
}

SIZE CMetricsMonitorDlg::ApplyPairedMetricDialogSize(HWND hWnd, bool is_desktop, int rowCount)
{
    CString t1 = LocalizedExtras::GetDisplayedMetricsTitle(is_desktop);
    CString t2 = LocalizedExtras::GetMetricTextsTitle(is_desktop);
    CString t3 = LocalizedExtras::GetMetricColorsTitle(is_desktop);
    return DarkMode::ApplyPairedMetricsWindowSizeAndCenter(hWnd, rowCount, 0, { t1.GetString(), t2.GetString(), t3.GetString() });
}

void CMetricsMonitorDlg::HighlightTaskbarMetricColor(CommonDisplayItem item)
{
    HighlightTaskbarMetricRow(item, nullptr);
}

void CMetricsMonitorDlg::HighlightTaskbarMetricRow(CommonDisplayItem item, HWND sourceWnd)
{
    // Simultaneously flash the matching row 3 times (#60CDFF) in every open sibling dialog EXCEPT sourceWnd
    HWND hCol = CBaseDialog::GetUniqueHandel(_T("TaskbarColorDlg"));
    if (hCol != NULL && hCol != sourceWnd && ::IsWindow(hCol))
    {
        if (auto* pCol = dynamic_cast<CTaskbarColorDlg*>(CWnd::FromHandlePermanent(hCol)))
            pCol->FlashItem(item);
    }
    HWND hTxt = CBaseDialog::GetUniqueHandel(_T("DisplayTextSettingDlg_Taskbar"));
    if (hTxt != NULL && hTxt != sourceWnd && ::IsWindow(hTxt))
    {
        if (auto* pTxt = dynamic_cast<CDisplayTextSettingDlg*>(CWnd::FromHandlePermanent(hTxt)))
            pTxt->FlashItem(item);
    }
    HWND hOrd = CBaseDialog::GetUniqueHandel(_T("SetItemOrderDlg"));
    if (hOrd != NULL && hOrd != sourceWnd && ::IsWindow(hOrd))
    {
        if (auto* pOrd = dynamic_cast<CSetItemOrderDlg*>(CWnd::FromHandlePermanent(hOrd)))
            pOrd->FlashItem(item);
    }
}

void CMetricsMonitorDlg::HighlightWidgetMetricRow(CommonDisplayItem item, HWND sourceWnd)
{
    // Simultaneously flash the matching row 3 times (#60CDFF) across the other open Desktop Widget dialogs
    HWND hCol = CBaseDialog::GetUniqueHandel(_T("MainWndColorDlg"));
    if (hCol != NULL && hCol != sourceWnd && ::IsWindow(hCol))
    {
        if (auto* pCol = dynamic_cast<CMainWndColorDlg*>(CWnd::FromHandlePermanent(hCol)))
            pCol->FlashItem(item);
    }
    HWND hTxt = CBaseDialog::GetUniqueHandel(_T("DisplayTextSettingDlg_Main"));
    if (hTxt != NULL && hTxt != sourceWnd && ::IsWindow(hTxt))
    {
        if (auto* pTxt = dynamic_cast<CDisplayTextSettingDlg*>(CWnd::FromHandlePermanent(hTxt)))
            pTxt->FlashItem(item);
    }
    if (!item.IsPlugin())
    {
        if (WidgetDisplayItemsDlg::GetState().hWnd != sourceWnd)
            WidgetDisplayItemsDlg::FlashItem(item.ItemType());
    }
}

void CMetricsMonitorDlg::OnDisplaySettings()
{
    UnifiedMetricsDlg::OpenOrFocus(false);
}

void CMetricsMonitorDlg::OnOpenMainDisplaySettings()
{
    UnifiedMetricsDlg::OpenOrFocus(true);
}

void CMetricsMonitorDlg::OnOpenMainColorSettings()
{
    UnifiedMetricsDlg::OpenOrFocus(true);
}

void CMetricsMonitorDlg::OnOpenTaskbarTextSettings()
{
    UnifiedMetricsDlg::OpenOrFocus(false);
}

void CMetricsMonitorDlg::OnOpenMainTextSettings()
{
    UnifiedMetricsDlg::OpenOrFocus(true);
}

void CMetricsMonitorDlg::OnOpenTaskbarColorSettings()
{
    UnifiedMetricsDlg::OpenOrFocus(false);
}


void CMetricsMonitorDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
    // TODO: Add message handler code here and/or call default
    //CheckClickedItem(point);
    //if (m_clicked_item.IsPlugin() && m_clicked_item.PluginItem() != nullptr)
    //{
    //    ITMPlugin* plugin = theApp.m_plugins.GetPluginByItem(m_clicked_item.PluginItem());
    //    if (plugin != nullptr && plugin->GetAPIVersion() >= 3)
    //    {
    //        if (m_clicked_item.PluginItem()->OnMouseEvent(IPluginItem::MT_LCLICKED, point.x, point.y, (void*)GetSafeHwnd(), 0) != 0)
    //            return;
    //    }
    //}

    CDialog::OnLButtonUp(nFlags, point);
}


void CMetricsMonitorDlg::OnRefreshConnectionList()
{
    IniConnection();

}


afx_msg LRESULT CMetricsMonitorDlg::OnTabletQuerysystemgesturestatus(WPARAM wParam, LPARAM lParam)
{
    return 0;
}


void CMetricsMonitorDlg::OnPluginOptions()
{
    if (m_clicked_item.IsPlugin())
    {
        //Find the corresponding plugin
        ITMPlugin* plugin = theApp.m_plugins.GetPluginByItem(m_clicked_item.PluginItem());
        if (plugin != nullptr)
        {
            //Show plugin options
            auto rtn = plugin->ShowOptionsDialog(GetSafeHwnd());
            if (rtn == ITMPlugin::OR_OPTION_NOT_PROVIDED)
                CCommon::MessageBoxDark(m_hWnd, CCommon::LoadText(IDS_PLUGIN_NO_OPTIONS_INFO), APP_NAME, MB_ICONINFORMATION | MB_OK);
        }
    }
}


void CMetricsMonitorDlg::OnPluginDetail()
{
    if (m_clicked_item.IsPlugin())
    {
        //Find the corresponding plugin
        ITMPlugin* plugin = theApp.m_plugins.GetPluginByItem(m_clicked_item.PluginItem());
        if (plugin != nullptr)
        {
            int index = theApp.m_plugins.GetPluginIndex(plugin);
            CPluginInfoDlg dlg(index);
            dlg.DoModal();
        }
    }
}


void CMetricsMonitorDlg::OnPluginOptionsTaksbar()
{
    //Check whether the clicked item in the taskbar window is a plugin item
    if (IsTaskbarWndValid() && m_tBarDlg->GetClickedItem().IsPlugin())
    {
        //Find the corresponding plugin
        ITMPlugin* plugin = theApp.m_plugins.GetPluginByItem(m_tBarDlg->GetClickedItem().PluginItem());
        if (plugin != nullptr)
        {
            //Show plugin options
            auto rtn = plugin->ShowOptionsDialog(m_tBarDlg->GetSafeHwnd());
            if (rtn == ITMPlugin::OR_OPTION_CHANGED)    //Option settings changed; reopen the taskbar window
            {
                //CloseTaskBarWnd();
                //OpenTaskBarWnd();
                m_tBarDlg->WidthChanged();
            }
            if (rtn == ITMPlugin::OR_OPTION_NOT_PROVIDED)
                CCommon::MessageBoxDark(m_hWnd, CCommon::LoadText(IDS_PLUGIN_NO_OPTIONS_INFO), APP_NAME, MB_ICONINFORMATION | MB_OK);
        }
    }
}


void CMetricsMonitorDlg::OnPluginDetailTaksbar()
{
    if (IsTaskbarWndValid() && m_tBarDlg->GetClickedItem().IsPlugin())
    {
        //Find the corresponding plugin
        ITMPlugin* plugin = theApp.m_plugins.GetPluginByItem(m_tBarDlg->GetClickedItem().PluginItem());
        if (plugin != nullptr)
        {
            int index = theApp.m_plugins.GetPluginIndex(plugin);
            CPluginInfoDlg dlg(index);
            dlg.DoModal();
        }
    }
}


UINT CMetricsMonitorDlg::OnPowerBroadcast(UINT nPowerEvent, LPARAM nEventData)
{
    // System resumed from sleep
    if (nPowerEvent == PBT_APMRESUMESUSPEND)
    {
        //Reinitialize the network connection after a delay
        KillTimer(INIT_CONNECT_TIMER);
        static CMetricsMonitorDlg* pThis = this;
        static int check_times = 0;
        SetTimer(INIT_CONNECT_TIMER, 10000, [](HWND, UINT, UINT_PTR, DWORD) {
            pThis->IniConnection();
            check_times++;

            //Write standardized English log
            CString info;
            info.Format(_T("System resumed from sleep; network connection reinitialized. (Total restarts: %d)"), pThis->m_restart_cnt);
            CCommon::WriteLog(info, theApp.m_log_path.c_str());

            //If the connection is empty, keep the timer running and periodically reinitialize the connection
            if (pThis->m_connections.size() == 0)
            {
                //Exceeded 20 times, kill the timer
                if (check_times >= 20)
                    pThis->KillTimer(INIT_CONNECT_TIMER);
            }
            //Connection acquired successfully; stop the timer
            else
            {
                pThis->KillTimer(INIT_CONNECT_TIMER);
                check_times = 0;
            }
        });
    }
    return CDialog::OnPowerBroadcast(nPowerEvent, nEventData);
}


void CMetricsMonitorDlg::OnColorizationColorChanged(DWORD dwColorizationColor, BOOL bOpacity)
{
    // This feature requires Windows Vista or later.
    // _WIN32_WINNT symbol must be >= 0x0600.
    // TODO: Add message handler code here and/or call default

    static DWORD last_color;
    if (last_color != dwColorizationColor)
    {
        last_color = dwColorizationColor;
        BYTE red = (dwColorizationColor >> 16) & 0xFF;
        BYTE green = (dwColorizationColor >> 8) & 0xFF;
        BYTE blue = dwColorizationColor & 0xFF;
        COLORREF theme_color = RGB(red, green, blue);
        theApp.SetThemeColor(theme_color);
    }
    CDialog::OnColorizationColorChanged(dwColorizationColor, bOpacity);
}
