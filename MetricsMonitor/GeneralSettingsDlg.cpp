// GeneralSettingsDlg.cpp : implementation file
//

#include "stdafx.h"
#include "MetricsMonitor.h"
#include "MetricsMonitorDlg.h"
#include "SkinManager.h"
#include "GeneralSettingsDlg.h"
#include "PluginManagerDlg.h"
#include "SelectConnectionsDlg.h"
#include "OptionsDlg.h"
#include "DarkModeHelper.h"
#include "LocalizedExtras.h"
#include "BackupManager.h"
#include "BackupDlg.h"
#include "WidgetDisplayItemsDlg.h"
#include "UnifiedMetricsDlg.h"
#include "CMFCColorDialogEx.h"
#include "DarkColorDlg.h"
#include "DarkFontDlg.h"
#include "SkinScheduleSettingDlg.h"


// CGeneralSettingsDlg dialog

static const int MONITOR_SPAN_STEP = 100;

IMPLEMENT_DYNAMIC(CGeneralSettingsDlg, CTabDlg)

CGeneralSettingsDlg::CGeneralSettingsDlg(CWnd* pParent /*=NULL*/)
    : CTabDlg(IDD_GENERAL_SETTINGS_DIALOG, pParent)
{

}

CGeneralSettingsDlg::~CGeneralSettingsDlg()
{
}

void CGeneralSettingsDlg::CheckTaskbarDisplayItem()
{
    // Preserve user-selected and factory-default taskbar items (including temperature metrics)
    // even when hardware monitoring is disabled so items are never silently removed.
}

void CGeneralSettingsDlg::SetControlMouseWheelEnable(bool enable)
{
    m_traffic_tip_combo.SetMouseWheelEnable(enable);
    m_language_combo.SetMouseWheelEnable(enable);
    m_traffic_tip_edit.SetMouseWheelEnable(enable);
    m_memory_tip_edit.SetMouseWheelEnable(enable);
    m_monitor_span_edit.SetMouseWheelEnable(enable);
    m_cpu_temp_tip_edit.SetMouseWheelEnable(enable);
    m_gpu_temp_tip_edit.SetMouseWheelEnable(enable);
    m_hdd_temp_tip_edit.SetMouseWheelEnable(enable);
    m_mbd_temp_tip_edit.SetMouseWheelEnable(enable);
    m_hard_disk_combo.SetMouseWheelEnable(enable);
    m_select_cpu_combo.SetMouseWheelEnable(enable);
    m_close_action_combo.SetMouseWheelEnable(enable);
}

void CGeneralSettingsDlg::OnSettingsApplied()
{
    //Reset xxxx_ori values when settings are applied
    m_monitor_time_span_ori = m_data.monitor_time_span;
    m_update_source_ori = m_data.update_source;
    m_auto_run_modified = false;
    m_show_all_interface_modified = false;
}

namespace
{
    constexpr UINT IDC_GEN_OTHER_OPTS_GROUP  = 0x7700;
    constexpr UINT IDC_GEN_QUICK_HISTORY_BTN = 0x7701;
    constexpr UINT IDC_GEN_QUICK_PLUGINS_BTN = 0x7702;
    constexpr UINT IDC_GEN_RESET_FACTORY_BTN = 0x7703;
    constexpr UINT IDC_GEN_BACKUP_BTN        = 0x7704;
    constexpr UINT IDC_GEN_CLOSE_ACTION_LBL  = 0x7705;
    constexpr UINT IDC_GEN_CLOSE_ACTION_ICON = 0x7706;
    constexpr UINT IDC_GEN_CLOSE_ACTION_CMB  = 0x7707;
    constexpr UINT IDC_GEN_QUICK_ICON_BTN    = 0x7708;
    constexpr UINT IDC_GEN_QUICK_NETINFO_BTN = 0x7709;

    CString StripMenuMnemonic(const std::wstring& s)
    {
        CString out;
        for (wchar_t ch : s)
        {
            if (ch != L'&')
                out.AppendChar(ch);
        }
        out.Trim();
        return out;
    }

    void GetResetFactoryTexts(CString& btnText, CString& confirmText, CString& doneText)
    {
        LocalizedExtras::GetResetFactoryTexts(btnText, confirmText, doneText);
    }

    HWND FindGroupBoxContaining(CWnd* pDlg, UINT ctrlId, HWND hExclude)
    {
        if (!pDlg || !::IsWindow(pDlg->GetSafeHwnd()))
            return nullptr;
        CWnd* pCtrl = pDlg->GetDlgItem(ctrlId);
        if (!pCtrl)
            return nullptr;
        CRect rcCtrl{};
        pCtrl->GetWindowRect(&rcCtrl);
        pDlg->ScreenToClient(&rcCtrl);
        for (HWND h = ::GetWindow(pDlg->GetSafeHwnd(), GW_CHILD); h != nullptr; h = ::GetWindow(h, GW_HWNDNEXT))
        {
            if (h == hExclude)
                continue;
            wchar_t cls[32]{};
            ::GetClassNameW(h, cls, _countof(cls));
            if (_wcsicmp(cls, L"Button") != 0)
                continue;
            LONG style = ::GetWindowLongW(h, GWL_STYLE);
            if ((style & BS_TYPEMASK) != BS_GROUPBOX)
                continue;
            CRect rc{};
            ::GetWindowRect(h, &rc);
            pDlg->ScreenToClient(&rc);
            if (rc.left <= rcCtrl.left && rc.right >= rcCtrl.left && rc.top <= rcCtrl.top && rc.bottom >= rcCtrl.top)
                return h;
        }
        return nullptr;
    }

    HWND FindAdvancedGroupBox(CWnd* pDlg, HWND hOtherGroup)
    {
        return FindGroupBoxContaining(pDlg, IDC_RESTORE_DEFAULT_TIME_SPAN_BUTTON, hOtherGroup);
    }

    HWND FindNotificationGroupBox(CWnd* pDlg, HWND hOtherGroup)
    {
        return FindGroupBoxContaining(pDlg, IDC_MBD_TEMP_TIP_CHECK, hOtherGroup);
    }

    void ShiftNotificationGroupTo(CWnd* pDlg, HWND hNotif, int targetTop)
    {
        if (!pDlg || !hNotif || !::IsWindow(hNotif))
            return;
        CRect rcGrp{};
        ::GetWindowRect(hNotif, &rcGrp);
        pDlg->ScreenToClient(&rcGrp);
        int dy = targetTop - rcGrp.top;
        if (dy == 0)
            return;
        static const UINT kIds[] = {
            IDC_TODAY_TRAFFIC_TIP_CHECK, IDC_TODAY_TRAFFIC_TIP_EDIT, IDC_TODAY_TRAFFIC_TIP_COMBO, IDC_TODAY_TRAFFIC_BACK_STATIC,
            IDC_MEMORY_USAGE_TIP_CHECK, IDC_MEMORY_USAGE_TIP_EDIT, IDC_MEMORY_USAGE_BACK_STATIC,
            IDC_CPU_TEMP_TIP_CHECK, IDC_CPU_TEMP_TIP_EDIT, IDC_CPU_TEMP_STATIC,
            IDC_GPU_TEMP_TIP_CHECK, IDC_GPU_TEMP_TIP_EDIT, IDC_GPU_TEMP_STATIC,
            IDC_HDD_TEMP_TIP_CHECK, IDC_HDD_TIP_EDIT, IDC_HDD_STATIC,
            IDC_MBD_TEMP_TIP_CHECK, IDC_MBD_TEMP_TIP_EDIT, IDC_MBD_TEMP_STATIC
        };
        ::SetWindowPos(hNotif, nullptr, rcGrp.left, rcGrp.top + dy, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
        for (UINT id : kIds)
        {
            if (CWnd* pW = pDlg->GetDlgItem(id))
            {
                CRect rc{};
                pW->GetWindowRect(&rc);
                pDlg->ScreenToClient(&rc);
                pW->SetWindowPos(nullptr, rc.left, rc.top + dy, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
            }
        }
        ::InvalidateRect(hNotif, nullptr, TRUE);
    }

    void SwapSaveLocationRadios(CWnd* pDlg)
    {
        // Keep "Save to program directory" on top as the primary option and "Save to AppData" below it
        CWnd* pApp = pDlg ? pDlg->GetDlgItem(IDC_SAVE_TO_APPDATA_RADIO) : nullptr;
        CWnd* pProg = pDlg ? pDlg->GetDlgItem(IDC_SAVE_TO_PROGRAM_DIR_RADIO) : nullptr;
        if (!pApp || !pProg)
            return;
        CRect rcApp{}, rcProg{};
        pApp->GetWindowRect(&rcApp); pDlg->ScreenToClient(&rcApp);
        pProg->GetWindowRect(&rcProg); pDlg->ScreenToClient(&rcProg);
        if (rcProg.top > rcApp.top)
        {
            pProg->SetWindowPos(nullptr, rcApp.left, rcApp.top, rcProg.Width(), rcProg.Height(), SWP_NOZORDER | SWP_NOACTIVATE);
            pApp->SetWindowPos(nullptr, rcProg.left, rcProg.top, rcApp.Width(), rcApp.Height(), SWP_NOZORDER | SWP_NOACTIVATE);
        }
    }

    void AlignGeneralCombos(CWnd* pDlg)
    {
        if (!pDlg || !::IsWindow(pDlg->GetSafeHwnd()))
            return;
        int dpi = static_cast<int>(::GetDpiForWindow(pDlg->GetSafeHwnd()));
        if (dpi <= 0) dpi = 96;
        SwapSaveLocationRadios(pDlg);
        DarkMode::AlignLabelAndCombo(pDlg, IDC_LANGUAGE_STATIC, IDC_LANGUAGE_COMBO, dpi, 120, IDC_SAVE_TO_PROGRAM_DIR_RADIO);
        DarkMode::PushRowBelow(pDlg, IDC_SAVE_TO_APPDATA_RADIO, 0, IDC_OPEN_CONFIG_PATH_BUTTON, dpi, 6);
        DarkMode::AutoSizePushButton(pDlg, IDC_OPEN_CONFIG_PATH_BUTTON, dpi, 24);
        DarkMode::PushRowBelow(pDlg, IDC_HDD_CHECK, IDC_SELECT_HDD_STATIC, IDC_SELECT_HARD_DISK_COMBO, dpi, 6);
        DarkMode::PushRowBelow(pDlg, IDC_SELECT_HARD_DISK_COMBO, IDC_SELECT_CPU_STATIC, IDC_SELECT_CPU_COMBO, dpi, 5);
        DarkMode::AlignLabelAndCombo(pDlg, IDC_SELECT_HDD_STATIC, IDC_SELECT_HARD_DISK_COMBO, dpi, 70);
        DarkMode::AlignLabelAndCombo(pDlg, IDC_SELECT_CPU_STATIC, IDC_SELECT_CPU_COMBO, dpi, 90);
        DarkMode::AutoSizeTogglesSafe(pDlg, dpi);
        // Mathematically uniform horizontal spacing across CPU / GPU / Disk / Motherboard checkboxes
        {
            auto S = [dpi](int v) { return ::MulDiv(v, dpi, 96); };
            const UINT hwIds[4] = { IDC_CPU_CHECK, IDC_GPU_CHECK, IDC_HDD_CHECK, IDC_MBD_CHECK };
            CWnd* pFirst = pDlg->GetDlgItem(hwIds[0]);
            if (pFirst && ::IsWindow(pFirst->GetSafeHwnd()))
            {
                CRect rc0{};
                pFirst->GetWindowRect(&rc0); pDlg->ScreenToClient(&rc0);
                int x = rc0.left;
                int y = rc0.top;
                int h = rc0.Height();
                int gap = S(18);
                for (UINT id : hwIds)
                {
                    if (CWnd* pW = pDlg->GetDlgItem(id))
                    {
                        int w = DarkMode::MeasureControlTextWidth(pW->GetSafeHwnd()) + S(24);
                        pW->SetWindowPos(nullptr, x, y, w, h, SWP_NOZORDER | SWP_NOACTIVATE);
                        x += w + gap;
                    }
                }
            }
        }
    }
}

void CGeneralSettingsDlg::PostResizeLayout()
{
    AlignGeneralCombos(this);
    if (m_plugin_manager_btn.GetSafeHwnd())
        m_plugin_manager_btn.ShowWindow(SW_HIDE);
    LayoutOtherOptionsSection();
}

int CGeneralSettingsDlg::GetDesiredHeight() const
{
    int dpi = ::IsWindow(m_hWnd) ? static_cast<int>(::GetDpiForWindow(m_hWnd)) : 96;
    if (dpi <= 0) dpi = 96;
    if (m_other_opts_group.GetSafeHwnd())
    {
        RECT rc{};
        ::GetWindowRect(m_other_opts_group.GetSafeHwnd(), &rc);
        ::MapWindowPoints(nullptr, m_hWnd, reinterpret_cast<LPPOINT>(&rc), 2);
        return rc.bottom + m_last_pos + ::MulDiv(16, dpi, 96);
    }
    RECT rc{};
    if (::IsWindow(m_hWnd))
        ::GetWindowRect(m_hWnd, &rc);
    return (rc.bottom - rc.top) + ::MulDiv(150, dpi, 96);
}

void CGeneralSettingsDlg::CreateOtherOptionsSection()
{
    if (m_other_opts_group.GetSafeHwnd())
        return;

    CFont* pFont = GetFont();
    DWORD btnStyle = WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON;
    CRect rcZero(0, 0, 10, 10);

    m_other_opts_group.Create(L"", WS_CHILD | WS_VISIBLE | BS_GROUPBOX, rcZero, this, IDC_GEN_OTHER_OPTS_GROUP);
    m_backup_btn.Create(L"", btnStyle, rcZero, this, IDC_GEN_BACKUP_BTN);
    m_reset_factory_btn.Create(L"", btnStyle, rcZero, this, IDC_GEN_RESET_FACTORY_BTN);
    m_quick_netinfo_btn.Create(L"", btnStyle, rcZero, this, IDC_GEN_QUICK_NETINFO_BTN);
    m_quick_history_btn.Create(L"", btnStyle, rcZero, this, IDC_GEN_QUICK_HISTORY_BTN);
    m_quick_icon_btn.Create(L"", btnStyle, rcZero, this, IDC_GEN_QUICK_ICON_BTN);
    m_quick_plugins_btn.Create(L"", btnStyle, rcZero, this, IDC_GEN_QUICK_PLUGINS_BTN);
    m_close_action_icon.Create(L"", WS_CHILD | WS_VISIBLE | SS_ICON | SS_CENTERIMAGE, rcZero, this, IDC_GEN_CLOSE_ACTION_ICON);
    m_close_action_label.Create(L"", WS_CHILD | WS_VISIBLE | SS_LEFT | SS_CENTERIMAGE | SS_NOTIFY, rcZero, this, IDC_GEN_CLOSE_ACTION_LBL);
    m_close_action_combo.Create(WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_VSCROLL | CBS_DROPDOWNLIST, CRect(0, 0, 220, 120), this, IDC_GEN_CLOSE_ACTION_CMB);

    if (pFont)
    {
        m_other_opts_group.SetFont(pFont);
        m_backup_btn.SetFont(pFont);
        m_reset_factory_btn.SetFont(pFont);
        m_quick_netinfo_btn.SetFont(pFont);
        m_quick_history_btn.SetFont(pFont);
        m_quick_icon_btn.SetFont(pFont);
        m_quick_plugins_btn.SetFont(pFont);
        m_close_action_label.SetFont(pFont);
        m_close_action_combo.SetFont(pFont);
    }

    m_backup_btn.SetIcon(DarkMode::CreateMonochromeMenuIcon(8, theApp.DPI(16)));
    m_reset_factory_btn.SetIcon(DarkMode::CreateMonochromeMenuIcon(9, theApp.DPI(16)));
    m_quick_netinfo_btn.SetIcon(theApp.GetMenuIcon(IDI_INFO));
    m_quick_history_btn.SetIcon(theApp.GetMenuIcon(IDI_STATISTICS));
    m_quick_icon_btn.SetIcon(theApp.GetMenuIcon(IDI_NOTIFY));
    m_quick_plugins_btn.SetIcon(theApp.GetMenuIcon(IDI_PLUGINS));
    m_close_action_icon.SetIcon(DarkMode::CreateMonochromeMenuIcon(10, theApp.DPI(16)));
    m_close_action_combo.SetMouseWheelEnable(false);

    DarkMode::ApplyToControl(m_other_opts_group.GetSafeHwnd());
    DarkMode::ApplyToControl(m_backup_btn.GetSafeHwnd());
    DarkMode::ApplyToControl(m_reset_factory_btn.GetSafeHwnd());
    DarkMode::ApplyToControl(m_quick_netinfo_btn.GetSafeHwnd());
    DarkMode::ApplyToControl(m_quick_history_btn.GetSafeHwnd());
    DarkMode::ApplyToControl(m_quick_icon_btn.GetSafeHwnd());
    DarkMode::ApplyToControl(m_quick_plugins_btn.GetSafeHwnd());
    DarkMode::ApplyToControl(m_close_action_combo.GetSafeHwnd());

    UpdateOtherOptionsTexts();
    LayoutOtherOptionsSection();
}

void CGeneralSettingsDlg::UpdateOtherOptionsTexts()
{
    if (!m_other_opts_group.GetSafeHwnd())
        return;
    m_other_opts_group.SetWindowTextW(LocalizedExtras::GetOtherOptionsTitle());
    m_quick_netinfo_btn.SetWindowTextW(L" " + StripMenuMnemonic(theApp.m_str_table.LoadMenuText(L"TXT_CONNECTION_DETAILS")));
    m_quick_history_btn.SetWindowTextW(L" " + StripMenuMnemonic(theApp.m_str_table.LoadMenuText(L"TXT_HISTORY_TRAFFIC_STATISTICS")));
    m_quick_plugins_btn.SetWindowTextW(StripMenuMnemonic(theApp.m_str_table.LoadMenuText(L"TXT_PLUGIN_MANAGE")));

    CString resetTxt, dummy1, dummy2;
    GetResetFactoryTexts(resetTxt, dummy1, dummy2);
    m_reset_factory_btn.SetWindowTextW(L" " + resetTxt);
    m_backup_btn.SetWindowTextW(CString(L" ") + LocalizedExtras::GetBackupTexts().btn_label);
    m_quick_icon_btn.SetWindowTextW(L" " + StripMenuMnemonic(theApp.m_str_table.LoadMenuText(L"TXT_CHANGE_NOTIFY_ICON")));

    CString closeLbl, toTrayTxt, exitAppTxt;
    LocalizedExtras::GetCloseActionTexts(closeLbl, toTrayTxt, exitAppTxt);
    m_close_action_label.SetWindowTextW(closeLbl);
    m_close_action_combo.ResetContent();
    m_close_action_combo.AddString(toTrayTxt);
    m_close_action_combo.AddString(exitAppTxt);
    m_close_action_combo.SetCurSel(m_data.close_button_exits_app ? 1 : 0);
}

int CGeneralSettingsDlg::GetMinOtherOptionsWidth() const
{
    if (!m_other_opts_group.GetSafeHwnd())
        return 0;
    int dpi = ::IsWindow(m_hWnd) ? static_cast<int>(::GetDpiForWindow(m_hWnd)) : 96;
    if (dpi <= 0) dpi = 96;
    auto S = [dpi](int v) { return ::MulDiv(v, dpi, 96); };
    int padX = S(10);
    int colGap = S(6);
    int row1W = padX * 2 + colGap;
    const CButton* r1[2] = { &m_backup_btn, &m_reset_factory_btn };
    for (int i = 0; i < 2; ++i)
    {
        if (r1[i]->GetSafeHwnd())
            row1W += (std::max)(S(120), DarkMode::MeasureControlTextWidth(r1[i]->GetSafeHwnd()) + S(36));
    }
    int row2W = padX * 2 + colGap * 3;
    const CButton* r2[4] = { &m_quick_netinfo_btn, &m_quick_history_btn, &m_quick_icon_btn, &m_quick_plugins_btn };
    for (int i = 0; i < 4; ++i)
    {
        if (r2[i]->GetSafeHwnd())
            row2W += (std::max)(S(84), DarkMode::MeasureControlTextWidth(r2[i]->GetSafeHwnd()) + S(34));
    }
    return (std::max)(row1W, row2W);
}

void CGeneralSettingsDlg::LayoutOtherOptionsSection()
{
    if (!m_other_opts_group.GetSafeHwnd() || !::IsWindow(m_hWnd))
        return;
    CWnd* pSpanBtn = GetDlgItem(IDC_RESTORE_DEFAULT_TIME_SPAN_BUTTON);
    if (!pSpanBtn)
        return;

    int dpi = static_cast<int>(::GetDpiForWindow(m_hWnd));
    if (dpi <= 0) dpi = 96;
    auto S = [dpi](int v) { return ::MulDiv(v, dpi, 96); };

    CRect rcClient{}, rcSpan{};
    GetClientRect(&rcClient);
    pSpanBtn->GetWindowRect(&rcSpan);
    ScreenToClient(&rcSpan);

    int grpLeft = S(10);
    int grpRight = rcClient.right - S(10);
    int grpTop = rcSpan.bottom + S(22);

    // Shrink the "Advanced" groupbox bottom neatly below the monitoring-interval row,
    // keep "Notification Messages" anchored right beneath it, and place "Other Options" below Notification Messages.
    if (HWND hAdv = FindAdvancedGroupBox(this, m_other_opts_group.GetSafeHwnd()))
    {
        CRect rcAdv{};
        ::GetWindowRect(hAdv, &rcAdv);
        ScreenToClient(&rcAdv);
        grpLeft = rcAdv.left;
        grpRight = rcAdv.right;
        int newAdvH = (rcSpan.bottom + S(12)) - rcAdv.top;
        if (newAdvH > S(40) && newAdvH != rcAdv.Height())
        {
            ::SetWindowPos(hAdv, nullptr, rcAdv.left, rcAdv.top, rcAdv.Width(), newAdvH, SWP_NOZORDER | SWP_NOACTIVATE);
            ::InvalidateRect(hAdv, nullptr, TRUE);
        }
        int nextTop = rcAdv.top + newAdvH + S(10);
        if (HWND hNotif = FindNotificationGroupBox(this, m_other_opts_group.GetSafeHwnd()))
        {
            ShiftNotificationGroupTo(this, hNotif, nextTop);
            CRect rcNotif{};
            ::GetWindowRect(hNotif, &rcNotif);
            ScreenToClient(&rcNotif);
            grpTop = rcNotif.bottom + S(10);
        }
        else
        {
            grpTop = nextTop;
        }
    }

    int padX = S(10);
    int padTop = S(24);
    int colGap = S(6);
    int btnH = S(28);

    // Two balanced horizontal rows:
    // Row 1: Backup | Reset to Factory Defaults
    // Row 2: Connection Details | Traffic History | Change Icon | Manage Plugins
    int rowGap = S(8);
    int totalInnerW = (std::max)(S(300), (grpRight - grpLeft) - padX * 2);

    auto calcRowWidths = [&](CButton* const* arr, int count, int minEach, int* outW) {
        int avail = (std::max)(S(200), totalInnerW - colGap * (count - 1));
        int sumNeed = 0;
        for (int i = 0; i < count; ++i)
        {
            outW[i] = (std::max)(minEach, DarkMode::MeasureControlTextWidth(arr[i]->GetSafeHwnd()) + S(34));
            sumNeed += outW[i];
        }
        if (avail > sumNeed)
        {
            int extra = avail - sumNeed;
            int each = extra / count;
            int rem = extra % count;
            for (int i = 0; i < count; ++i)
                outW[i] += each + (i >= count - rem ? 1 : 0);
        }
        else if (sumNeed > 0 && avail < sumNeed)
        {
            int used = 0;
            for (int i = 0; i < count; ++i)
            {
                if (i < count - 1)
                {
                    outW[i] = (std::max)(S(54), ::MulDiv(outW[i], avail, sumNeed));
                    used += outW[i];
                }
                else
                {
                    outW[i] = (std::max)(S(54), avail - used);
                }
            }
        }
    };

    CButton* row1Btns[2] = { &m_backup_btn, &m_reset_factory_btn };
    CButton* row2Btns[4] = { &m_quick_netinfo_btn, &m_quick_history_btn, &m_quick_icon_btn, &m_quick_plugins_btn };
    int row1W[2]{}, row2W[4]{};
    calcRowWidths(row1Btns, 2, S(120), row1W);
    calcRowWidths(row2Btns, 4, S(84), row2W);

    int y1 = grpTop + padTop;
    int y2 = y1 + btnH + rowGap;
    int closeY = y2 + btnH + S(14);
    int x1 = grpLeft + padX;
    int iconSz = S(16);
    int lblH = S(18);
    int cmbH = S(22);
    int lblW = DarkMode::MeasureControlTextWidth(m_close_action_label.GetSafeHwnd()) + S(4);
    int iconX = x1 + lblW + S(4);
    int maxItemW = 0;
    if (HDC hdc = ::GetDC(m_close_action_combo.GetSafeHwnd()))
    {
        HFONT hFont = reinterpret_cast<HFONT>(::SendMessageW(m_close_action_combo.GetSafeHwnd(), WM_GETFONT, 0, 0));
        HGDIOBJ oldF = hFont ? ::SelectObject(hdc, hFont) : nullptr;
        int cnt = m_close_action_combo.GetCount();
        for (int i = 0; i < cnt; ++i)
        {
            CString item;
            m_close_action_combo.GetLBText(i, item);
            RECT rcM{};
            ::DrawTextW(hdc, item, -1, &rcM, DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX);
            if ((rcM.right - rcM.left) > maxItemW)
                maxItemW = rcM.right - rcM.left;
        }
        if (oldF) ::SelectObject(hdc, oldF);
        ::ReleaseDC(m_close_action_combo.GetSafeHwnd(), hdc);
    }
    int cmbX = iconX + iconSz + S(8);
    int cmbW = (std::max)(S(130), maxItemW + S(36));
    int maxRight = (std::max)(cmbX + S(120), grpRight - padX);
    if (cmbX + cmbW > maxRight)
        cmbW = maxRight - cmbX;

    int grpH = (closeY + cmbH + S(14)) - grpTop;
    m_other_opts_group.SetWindowPos(nullptr, grpLeft, grpTop, grpRight - grpLeft, grpH, SWP_NOZORDER | SWP_NOACTIVATE);

    int curX = x1;
    HWND prevZ = m_other_opts_group.GetSafeHwnd();
    for (int i = 0; i < 2; ++i)
    {
        HWND hBtn = row1Btns[i]->GetSafeHwnd();
        ::SetWindowPos(hBtn, prevZ, curX, y1, row1W[i], btnH, SWP_NOACTIVATE);
        prevZ = hBtn;
        curX += row1W[i] + colGap;
    }
    curX = x1;
    for (int i = 0; i < 4; ++i)
    {
        HWND hBtn = row2Btns[i]->GetSafeHwnd();
        ::SetWindowPos(hBtn, prevZ, curX, y2, row2W[i], btnH, SWP_NOACTIVATE);
        prevZ = hBtn;
        curX += row2W[i] + colGap;
    }
    m_close_action_label.SetWindowPos(nullptr, x1, closeY + (cmbH - lblH) / 2, lblW, lblH, SWP_NOZORDER | SWP_NOACTIVATE);
    m_close_action_icon.SetWindowPos(nullptr, iconX, closeY + (cmbH - iconSz) / 2, iconSz, iconSz, SWP_NOZORDER | SWP_NOACTIVATE);
    m_close_action_combo.SetWindowPos(nullptr, cmbX, closeY, cmbW, cmbH + S(80), SWP_NOZORDER | SWP_NOACTIVATE);
    m_other_opts_group.Invalidate(FALSE);
}

bool CGeneralSettingsDlg::InitializeControls()
{
    RepositionTextBasedControls({
        { CtrlTextInfo::L4, IDC_CHECK_NOW_BUTTON, CtrlTextInfo::W16 }
        });
    RepositionTextBasedControls({
        { CtrlTextInfo::L4, IDC_UPDATE_SORUCE_STATIC },
        { CtrlTextInfo::L3, IDC_GITHUB_RADIO }
        });
    RepositionTextBasedControls({
        { CtrlTextInfo::L4, IDC_RESET_AUTO_RUN_BUTTON, CtrlTextInfo::W16 }
        });

    RepositionTextBasedControls({
        { CtrlTextInfo::L4, IDC_LANGUAGE_STATIC, CtrlTextInfo::W16 },
        { CtrlTextInfo::L3, IDC_LANGUAGE_COMBO }
        });

    //Adjust horizontal position of controls in the "Traffic used today has reached" row
    RepositionTextBasedControls({
        { CtrlTextInfo::L4, IDC_TODAY_TRAFFIC_TIP_CHECK, CtrlTextInfo::W24 },
        { CtrlTextInfo::L3, IDC_TODAY_TRAFFIC_TIP_EDIT },
        { CtrlTextInfo::L2, IDC_TODAY_TRAFFIC_TIP_COMBO },
        { CtrlTextInfo::L1, IDC_TODAY_TRAFFIC_BACK_STATIC}
        });
    //Adjust horizontal position of controls in the "Memory usage has reached" and "Temperature has reached" rows
    RepositionTextBasedControls({
        { CtrlTextInfo::L4, IDC_MEMORY_USAGE_TIP_CHECK, CtrlTextInfo::W24 },
        { CtrlTextInfo::L3, IDC_MEMORY_USAGE_TIP_EDIT },
        { CtrlTextInfo::L2, IDC_MEMORY_USAGE_BACK_STATIC },
        { CtrlTextInfo::L4, IDC_CPU_TEMP_TIP_CHECK, CtrlTextInfo::W24 },
        { CtrlTextInfo::L3, IDC_CPU_TEMP_TIP_EDIT },
        { CtrlTextInfo::L2, IDC_CPU_TEMP_STATIC },
        { CtrlTextInfo::L4, IDC_GPU_TEMP_TIP_CHECK, CtrlTextInfo::W24 },
        { CtrlTextInfo::L3, IDC_GPU_TEMP_TIP_EDIT },
        { CtrlTextInfo::L2, IDC_GPU_TEMP_STATIC },
        { CtrlTextInfo::L4, IDC_HDD_TEMP_TIP_CHECK, CtrlTextInfo::W24 },
        { CtrlTextInfo::L3, IDC_HDD_TIP_EDIT },
        { CtrlTextInfo::L2, IDC_HDD_STATIC },
        { CtrlTextInfo::L4, IDC_MBD_TEMP_TIP_CHECK, CtrlTextInfo::W24 },
        { CtrlTextInfo::L3, IDC_MBD_TEMP_TIP_EDIT },
        { CtrlTextInfo::L2, IDC_MBD_TEMP_STATIC },
        });
    RepositionTextBasedControls({
        { CtrlTextInfo::L1, IDC_SELECT_HDD_STATIC },
        { CtrlTextInfo::C0, IDC_SELECT_HARD_DISK_COMBO },
        { CtrlTextInfo::L1, IDC_SELECT_CPU_STATIC },
        { CtrlTextInfo::C0, IDC_SELECT_CPU_COMBO },
    });

    RepositionTextBasedControls({
        { CtrlTextInfo::L4, IDC_SELECT_CONNECTIONS_BUTTON, CtrlTextInfo::W32 }
    });
    RepositionTextBasedControls({
        { CtrlTextInfo::L4, IDC_MONITOR_INTERVAL_STATIC },
        { CtrlTextInfo::L3, IDC_MONITOR_SPAN_EDIT },
        { CtrlTextInfo::L2, IDC_MILLISECONDS_STATIC },
        { CtrlTextInfo::L1, IDC_RESTORE_DEFAULT_TIME_SPAN_BUTTON, CtrlTextInfo::W16 }
    });
    m_select_connection_btn.SetIcon(theApp.GetMenuIcon(IDI_CONNECTION));
    AlignGeneralCombos(this);

    return true;
}

bool CGeneralSettingsDlg::ShowHardwareMonitorWarning()
{
    //If any hardware monitoring item is already checked, do not show the prompt again
    if (m_data.hardware_monitor_item != 0)
        return true;

    if (CCommon::MessageBoxCheckDark(m_hWnd, CCommon::LoadText(IDS_HARDWARE_MONITOR_WARNING), APP_NAME, MB_OKCANCEL | MB_ICONWARNING, IDOK, _T("{B8A281A7-76DF-4F0F-BF6A-1A394EF8BAD5}")) == IDOK)
        return true;

    return false;
}

void CGeneralSettingsDlg::AddOrUpdateAutoRunTooltip(bool add)
{
    auto arTips = LocalizedExtras::GetAutoRunTips();
    CString str_chk = arTips.chk_autorun;
    if (m_data.auto_run)
    {
        str_chk += _T("\r\n");
        str_chk += m_data.auto_run_by_task_scheduler
            ? CCommon::LoadText(IDS_AUTO_RUN_METHOD_TASK_SCHEDULE)
            : CCommon::LoadText(IDS_AUTO_RUN_METHOD_REGESTRY);
        if (!m_auto_run_path.empty())
        {
            str_chk += _T("\r\n");
            str_chk += CCommon::LoadText(IDS_PATH, _T(": "));
            str_chk += m_auto_run_path.c_str();
        }
    }
    auto setTip = [&](CWnd* pW, LPCTSTR txt) {
        if (!pW || !::IsWindow(pW->GetSafeHwnd())) return;
        if (add) m_toolTip.AddTool(pW, txt);
        else m_toolTip.UpdateTipText(txt, pW);
    };
    setTip(GetDlgItem(IDC_AUTO_RUN_CHECK), str_chk);
    setTip(GetDlgItem(IDC_RESET_AUTO_RUN_BUTTON), arTips.btn_reset);
    setTip(GetDlgItem(IDC_AUTO_RUN_METHOD_REGESTRY_RADIO), arTips.radio_registry);
    setTip(GetDlgItem(IDC_AUTO_RUN_METHOD_TASK_SCHEDULE_RADIO), arTips.radio_task);
    if (add)
        m_toolTip.AddTool(this, CString());
    else if (m_last_disabled_tip_id != 0)
    {
        m_last_disabled_tip_id = 0;
        m_toolTip.UpdateTipText(CString(), this);
    }
}

bool CGeneralSettingsDlg::IsMonitorTimeSpanModified() const
{
    return m_data.monitor_time_span != m_monitor_time_span_ori;
}

void CGeneralSettingsDlg::DoDataExchange(CDataExchange* pDX)
{
    CTabDlg::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_TODAY_TRAFFIC_TIP_EDIT, m_traffic_tip_edit);
    DDX_Control(pDX, IDC_TODAY_TRAFFIC_TIP_COMBO, m_traffic_tip_combo);
    DDX_Control(pDX, IDC_MEMORY_USAGE_TIP_EDIT, m_memory_tip_edit);
    DDX_Control(pDX, IDC_LANGUAGE_COMBO, m_language_combo);
    DDX_Control(pDX, IDC_MONITOR_SPAN_EDIT, m_monitor_span_edit);
    DDX_Control(pDX, IDC_CPU_TEMP_TIP_EDIT, m_cpu_temp_tip_edit);
    DDX_Control(pDX, IDC_GPU_TEMP_TIP_EDIT, m_gpu_temp_tip_edit);
    DDX_Control(pDX, IDC_HDD_TIP_EDIT, m_hdd_temp_tip_edit);
    DDX_Control(pDX, IDC_MBD_TEMP_TIP_EDIT, m_mbd_temp_tip_edit);
    DDX_Control(pDX, IDC_SELECT_HARD_DISK_COMBO, m_hard_disk_combo);
    DDX_Control(pDX, IDC_SELECT_CPU_COMBO, m_select_cpu_combo);
    DDX_Control(pDX, IDC_PLUGIN_MANAGE_BUTTON, m_plugin_manager_btn);
    DDX_Control(pDX, IDC_SELECT_CONNECTIONS_BUTTON, m_select_connection_btn);
}

void CGeneralSettingsDlg::SetControlEnable()
{
    m_traffic_tip_edit.EnableWindow(m_data.traffic_tip_enable);
    m_traffic_tip_combo.EnableWindow(m_data.traffic_tip_enable);
    m_memory_tip_edit.EnableWindow(m_data.memory_usage_tip.enable);
    m_cpu_temp_tip_edit.EnableWindow(m_data.cpu_temp_tip.enable);
    m_gpu_temp_tip_edit.EnableWindow(m_data.gpu_temp_tip.enable);
    m_hdd_temp_tip_edit.EnableWindow(m_data.hdd_temp_tip.enable);
    m_mbd_temp_tip_edit.EnableWindow(m_data.mainboard_temp_tip.enable);

    //m_hard_disk_combo.EnableWindow(m_data.IsHardwareEnable(HI_HDD));
    m_select_cpu_combo.EnableWindow(m_data.IsHardwareEnable(HI_CPU));

    EnableDlgCtrl(IDC_SELECT_CONNECTIONS_BUTTON, !m_data.show_all_interface);

    EnableDlgCtrl(IDC_RESET_AUTO_RUN_BUTTON, m_data.auto_run);
#ifndef WITHOUT_TEMPERATURE
    const bool forceTaskScheduler = CMetricsMonitorApp::IsUacEnabled();
#else
    const bool forceTaskScheduler = false;
#endif
    EnableDlgCtrl(IDC_AUTO_RUN_METHOD_REGESTRY_RADIO, m_data.auto_run && !forceTaskScheduler);
    EnableDlgCtrl(IDC_AUTO_RUN_METHOD_TASK_SCHEDULE_RADIO, m_data.auto_run);
}


BEGIN_MESSAGE_MAP(CGeneralSettingsDlg, CTabDlg)
    ON_BN_CLICKED(IDC_CHECK_NOW_BUTTON, &CGeneralSettingsDlg::OnBnClickedCheckNowButton)
    ON_BN_CLICKED(IDC_CHECK_UPDATE_CHECK, &CGeneralSettingsDlg::OnBnClickedCheckUpdateCheck)
    ON_BN_CLICKED(IDC_AUTO_RUN_CHECK, &CGeneralSettingsDlg::OnBnClickedAutoRunCheck)
    ON_BN_CLICKED(IDC_TODAY_TRAFFIC_TIP_CHECK, &CGeneralSettingsDlg::OnBnClickedTodayTrafficTipCheck)
    ON_BN_CLICKED(IDC_MEMORY_USAGE_TIP_CHECK, &CGeneralSettingsDlg::OnBnClickedMemoryUsageTipCheck)
    ON_BN_CLICKED(IDC_OPEN_CONFIG_PATH_BUTTON, &CGeneralSettingsDlg::OnBnClickedOpenConfigPathButton)
    ON_BN_CLICKED(IDC_SHOW_ALL_CONNECTION_CHECK, &CGeneralSettingsDlg::OnBnClickedShowAllConnectionCheck)
    ON_BN_CLICKED(IDC_USE_CPU_TIME_RADIO, &CGeneralSettingsDlg::OnBnClickedUseCpuTimeRadio)
    ON_BN_CLICKED(IDC_USE_PDH_RADIO, &CGeneralSettingsDlg::OnBnClickedUsePdhRadio)
    ON_EN_KILLFOCUS(IDC_MONITOR_SPAN_EDIT, &CGeneralSettingsDlg::OnEnKillfocusMonitorSpanEdit)
    ON_BN_CLICKED(IDC_CPU_TEMP_TIP_CHECK, &CGeneralSettingsDlg::OnBnClickedCpuTempTipCheck)
    ON_BN_CLICKED(IDC_GPU_TEMP_TIP_CHECK, &CGeneralSettingsDlg::OnBnClickedGpuTempTipCheck)
    ON_BN_CLICKED(IDC_HDD_TEMP_TIP_CHECK, &CGeneralSettingsDlg::OnBnClickedHddTempTipCheck)
    ON_BN_CLICKED(IDC_MBD_TEMP_TIP_CHECK, &CGeneralSettingsDlg::OnBnClickedMbdTempTipCheck)
    ON_BN_CLICKED(IDC_GITHUB_RADIO, &CGeneralSettingsDlg::OnBnClickedGithubRadio)
    ON_BN_CLICKED(IDC_RESTORE_DEFAULT_TIME_SPAN_BUTTON, &CGeneralSettingsDlg::OnBnClickedRestoreDefaultTimeSpanButton)
    ON_CBN_SELCHANGE(IDC_SELECT_HARD_DISK_COMBO, &CGeneralSettingsDlg::OnCbnSelchangeSelectHardDiskCombo)
    ON_BN_CLICKED(IDC_CPU_CHECK, &CGeneralSettingsDlg::OnBnClickedCpuCheck)
    ON_BN_CLICKED(IDC_GPU_CHECK, &CGeneralSettingsDlg::OnBnClickedGpuCheck)
    ON_BN_CLICKED(IDC_HDD_CHECK, &CGeneralSettingsDlg::OnBnClickedHddCheck)
    ON_BN_CLICKED(IDC_MBD_CHECK, &CGeneralSettingsDlg::OnBnClickedMbdCheck)
    ON_CBN_SELCHANGE(IDC_SELECT_CPU_COMBO, &CGeneralSettingsDlg::OnCbnSelchangeSelectCpuCombo)
    ON_BN_CLICKED(IDC_PLUGIN_MANAGE_BUTTON, &CGeneralSettingsDlg::OnBnClickedPluginManageButton)
    ON_BN_CLICKED(IDC_SHOW_NOTIFY_ICON_CHECK, &CGeneralSettingsDlg::OnBnClickedShowNotifyIconCheck)
    ON_BN_CLICKED(IDC_SELECT_CONNECTIONS_BUTTON, &CGeneralSettingsDlg::OnBnClickedSelectConnectionsButton)
    ON_BN_CLICKED(IDC_RESET_AUTO_RUN_BUTTON, &CGeneralSettingsDlg::OnBnClickedResetAutoRunButton)
    ON_BN_CLICKED(IDC_GEN_QUICK_NETINFO_BTN, &CGeneralSettingsDlg::OnBnClickedQuickNetInfo)
    ON_BN_CLICKED(IDC_GEN_QUICK_HISTORY_BTN, &CGeneralSettingsDlg::OnBnClickedQuickHistory)
    ON_BN_CLICKED(IDC_GEN_QUICK_PLUGINS_BTN, &CGeneralSettingsDlg::OnBnClickedQuickPlugins)
    ON_BN_CLICKED(IDC_GEN_QUICK_ICON_BTN, &CGeneralSettingsDlg::OnBnClickedQuickIcon)
    ON_BN_CLICKED(IDC_GEN_RESET_FACTORY_BTN, &CGeneralSettingsDlg::OnBnClickedResetFactory)
    ON_BN_CLICKED(IDC_GEN_BACKUP_BTN, &CGeneralSettingsDlg::OnBnClickedBackup)
    ON_CBN_SELCHANGE(IDC_GEN_CLOSE_ACTION_CMB, &CGeneralSettingsDlg::OnCbnSelchangeCloseActionCombo)
    ON_EN_CHANGE(IDC_MONITOR_SPAN_EDIT, &CGeneralSettingsDlg::OnEnChangeMonitorSpanEdit)
    ON_MESSAGE(WM_SPIN_EDIT_POS_CHANGED, &CGeneralSettingsDlg::OnSpinEditPosChanged)
    ON_BN_CLICKED(IDC_AUTO_RUN_METHOD_REGESTRY_RADIO, &CGeneralSettingsDlg::OnBnClickedAutoRunMethodRegestryRadio)
    ON_BN_CLICKED(IDC_AUTO_RUN_METHOD_TASK_SCHEDULE_RADIO, &CGeneralSettingsDlg::OnBnClickedAutoRunMethodTaskScheduleRadio)
    ON_CBN_SELCHANGE(IDC_LANGUAGE_COMBO, &CGeneralSettingsDlg::OnCbnSelchangeLanguageCombo)
END_MESSAGE_MAP()


// CGeneralSettingsDlg message handlers


BOOL CGeneralSettingsDlg::OnInitDialog()
{
    CTabDlg::OnInitDialog();

    // TODO:  Add extra initialization here

    ((CButton*)GetDlgItem(IDC_CHECK_UPDATE_CHECK))->SetCheck(m_data.check_update_when_start);
    if (theApp.IsForceShowNotifyIcon())
    {
        m_data.show_notify_icon = true;
        EnableDlgCtrl(IDC_SHOW_NOTIFY_ICON_CHECK, FALSE);
    }
    CheckDlgButton(IDC_SHOW_NOTIFY_ICON_CHECK, m_data.show_notify_icon);

    m_data.update_source = 0;
    CheckDlgButton(IDC_GITHUB_RADIO, TRUE);

    //Check for an app shortcut in the Start menu Startup folder; if found, enable auto-start and delete the shortcut
    wstring start_up_path = CCommon::GetStartUpPath();
    bool shortcut_exist = CCommon::FileExist((start_up_path + L"\\MetricsMonitor.lnk").c_str());
    m_data.auto_run = false;
#ifdef WITHOUT_TEMPERATURE
    m_data.auto_run_by_task_scheduler = false;
#else
    m_data.auto_run_by_task_scheduler = true;
#endif

    if (shortcut_exist)
    {
#ifndef WITHOUT_TEMPERATURE
        bool useTaskSched = true;
#else
        bool useTaskSched = false;
#endif
        theApp.SetAutoRun(true, useTaskSched);
        m_data.auto_run = true;
        m_data.auto_run_by_task_scheduler = useTaskSched;
        DeleteFile((start_up_path + L"\\MetricsMonitor.lnk").c_str());
    }
    //Check whether auto-start is configured via Task Scheduler or the registry and set the corresponding option
    else
    {
        bool auto_run_by_task_scheduler = theApp.GetAutoRun(&m_auto_run_path, true);
        if (auto_run_by_task_scheduler)
        {
            m_data.auto_run = true;
            m_data.auto_run_by_task_scheduler = true;
        }
        else
        {
            bool auto_run_by_registry = theApp.GetAutoRun(&m_auto_run_path, false);
            if (auto_run_by_registry)
            {
#ifndef WITHOUT_TEMPERATURE
                if (CMetricsMonitorApp::IsUacEnabled() && theApp.SetAutoRun(true, true))
                {
                    theApp.GetAutoRun(&m_auto_run_path, true);
                    m_data.auto_run = true;
                    m_data.auto_run_by_task_scheduler = true;
                }
                else
#endif
                {
                    m_data.auto_run = true;
                    m_data.auto_run_by_task_scheduler = false;
                }
            }
        }
    }
    if (m_data.auto_run_by_task_scheduler)
    {
        CheckDlgButton(IDC_AUTO_RUN_METHOD_TASK_SCHEDULE_RADIO, TRUE);
        CheckDlgButton(IDC_AUTO_RUN_METHOD_REGESTRY_RADIO, FALSE);
    }
    else
    {
        CheckDlgButton(IDC_AUTO_RUN_METHOD_REGESTRY_RADIO, TRUE);
        CheckDlgButton(IDC_AUTO_RUN_METHOD_TASK_SCHEDULE_RADIO, FALSE);
    }


    ((CButton*)GetDlgItem(IDC_SAVE_TO_APPDATA_RADIO))->SetCheck(!m_data.portable_mode);
    ((CButton*)GetDlgItem(IDC_SAVE_TO_PROGRAM_DIR_RADIO))->SetCheck(m_data.portable_mode);
    GetDlgItem(IDC_SAVE_TO_PROGRAM_DIR_RADIO)->EnableWindow(theApp.m_module_dir_writable);

    ((CButton*)GetDlgItem(IDC_AUTO_RUN_CHECK))->SetCheck(m_data.auto_run);

    ((CButton*)GetDlgItem(IDC_TODAY_TRAFFIC_TIP_CHECK))->SetCheck(m_data.traffic_tip_enable);
    m_traffic_tip_edit.SetRange(1, 32767);
    m_traffic_tip_edit.SetValue(m_data.traffic_tip_value);
    m_traffic_tip_combo.AddString(_T("MB"));
    m_traffic_tip_combo.AddString(_T("GB"));
    m_traffic_tip_combo.SetCurSel(m_data.traffic_tip_unit);
    CheckDlgButton(IDC_MEMORY_USAGE_TIP_CHECK, m_data.memory_usage_tip.enable);
    m_memory_tip_edit.SetRange(1, 100);
    m_memory_tip_edit.SetValue(m_data.memory_usage_tip.tip_value);

    CheckDlgButton(IDC_CPU_TEMP_TIP_CHECK, m_data.cpu_temp_tip.enable);
    m_cpu_temp_tip_edit.SetRange(1, 120);
    m_cpu_temp_tip_edit.SetValue(m_data.cpu_temp_tip.tip_value);

    CheckDlgButton(IDC_GPU_TEMP_TIP_CHECK, m_data.gpu_temp_tip.enable);
    m_gpu_temp_tip_edit.SetRange(1, 120);
    m_gpu_temp_tip_edit.SetValue(m_data.gpu_temp_tip.tip_value);

    CheckDlgButton(IDC_HDD_TEMP_TIP_CHECK, m_data.hdd_temp_tip.enable);
    m_hdd_temp_tip_edit.SetRange(1, 120);
    m_hdd_temp_tip_edit.SetValue(m_data.hdd_temp_tip.tip_value);

    CheckDlgButton(IDC_MBD_TEMP_TIP_CHECK, m_data.mainboard_temp_tip.enable);
    m_mbd_temp_tip_edit.SetRange(1, 120);
    m_mbd_temp_tip_edit.SetValue(m_data.mainboard_temp_tip.tip_value);

    SetControlEnable();

    m_language_combo.AddString(CCommon::LoadText(IDS_FOLLOWING_SYSTEM));
    int current_language_index{ -1 };       //Index of the current language in the list of all languages
    for (size_t i = 0; i < theApp.m_str_table.GetLanguageList().size(); i++)
    {
        const LanguageInfo& language_info = theApp.m_str_table.GetLanguageList()[i];
        m_language_combo.AddString(language_info.display_name.c_str());
        if (language_info == m_data.language)
            current_language_index = static_cast<int>(i);
    }
    m_language_combo.SetCurSel(current_language_index + 1);     //ComboBox index needs +1 because the first item is "Follow system"

    ((CButton*)GetDlgItem(IDC_SHOW_ALL_CONNECTION_CHECK))->SetCheck(m_data.show_all_interface);

    m_toolTip.Create(this);
    DarkMode::ApplyToTooltip(m_toolTip.GetSafeHwnd());
    m_toolTip.SetMaxTipWidth(theApp.DPI(320));
    m_toolTip.AddTool(GetDlgItem(IDC_SHOW_ALL_CONNECTION_CHECK), CCommon::LoadText(IDS_SHOW_ALL_INFO_TIP));
    m_toolTip.AddTool(GetDlgItem(IDC_SAVE_TO_APPDATA_RADIO), theApp.m_appdata_dir.c_str());
    m_toolTip.AddTool(GetDlgItem(IDC_SAVE_TO_PROGRAM_DIR_RADIO), theApp.m_module_dir.c_str());
    AddOrUpdateAutoRunTooltip(true);

    if (m_data.cpu_usage_acquire_method == GeneralSettingData::CA_CPU_TIME)
    {
        CheckDlgButton(IDC_USE_CPU_TIME_RADIO, TRUE);
    }
    else if (m_data.cpu_usage_acquire_method == GeneralSettingData::CA_PDH)
    {
        CheckDlgButton(IDC_USE_PDH_RADIO, TRUE);
    }

    m_monitor_span_edit.SetRange(MONITOR_TIME_SPAN_MIN, MONITOR_TIME_SPAN_MAX, MONITOR_SPAN_STEP);
    m_monitor_span_edit.SetValue(m_data.monitor_time_span);

    m_monitor_time_span_ori = m_data.monitor_time_span;
    m_update_source_ori = m_data.update_source;

    m_hard_disk_raw_names.clear();
    if (CMetricsMonitorDlg::Instance()->IsGetDiskUsageByPdh())
    {
        const auto& disk_names = CMetricsMonitorDlg::Instance()->GetPdhDiskUsageHelper().GetDiskNames();
        int cur_index = -1;
        for (size_t i = 0; i < disk_names.size(); ++i)
        {
            std::wstring raw = disk_names[i].GetString();
            m_hard_disk_raw_names.push_back(raw);
            m_hard_disk_combo.AddString(raw == L"_Total" ? LocalizedExtras::GetAllDisksText() : disk_names[i]);
            if (raw == m_data.hard_disk_name)
                cur_index = static_cast<int>(i);
        }
        m_hard_disk_combo.SetCurSel(cur_index);
    }
#ifndef WITHOUT_TEMPERATURE
    //Initialize hardware monitoring checkbox
    CheckDlgButton(IDC_CPU_CHECK, m_data.IsHardwareEnable(HI_CPU));
    CheckDlgButton(IDC_GPU_CHECK, m_data.IsHardwareEnable(HI_GPU));
    CheckDlgButton(IDC_HDD_CHECK, m_data.IsHardwareEnable(HI_HDD));
    CheckDlgButton(IDC_MBD_CHECK, m_data.IsHardwareEnable(HI_MBD));

    if (theApp.m_pMonitor != nullptr)
    {
        CSingleLock sync(&theApp.m_minitor_lib_critical, TRUE);
        //Initialize disk selection dropdown list
        if (!CMetricsMonitorDlg::Instance()->IsGetDiskUsageByPdh())
        {
            int idx = 0;
            int cur_index = -1;
            for (const auto& hdd_item : theApp.m_pMonitor->AllHDDTemperature())
            {
                m_hard_disk_raw_names.push_back(hdd_item.first);
                m_hard_disk_combo.AddString(hdd_item.first == L"_Total" ? LocalizedExtras::GetAllDisksText().GetString() : hdd_item.first.c_str());
                if (hdd_item.first == m_data.hard_disk_name)
                    cur_index = idx;
                ++idx;
            }
            m_hard_disk_combo.SetCurSel(cur_index);
        }
        //Initialize CPU selection dropdown list
        m_select_cpu_combo.AddString(CCommon::LoadText(IDS_AVREAGE_TEMPERATURE));
        for (const auto& cpu_item : theApp.m_pMonitor->AllCpuTemperature())
            m_select_cpu_combo.AddString(cpu_item.first.c_str());
        int cur_index = m_select_cpu_combo.FindString(-1, m_data.cpu_core_name.c_str());
        if (cur_index < 0)
            cur_index = 0;
        m_select_cpu_combo.SetCurSel(cur_index);
    }
#endif

    //Build without temperature monitoring; disable temperature-related controls
#ifdef WITHOUT_TEMPERATURE
    EnableDlgCtrl(IDC_CPU_TEMP_TIP_CHECK, false);
    EnableDlgCtrl(IDC_CPU_TEMP_TIP_EDIT, false);
    EnableDlgCtrl(IDC_GPU_TEMP_TIP_CHECK, false);
    EnableDlgCtrl(IDC_GPU_TEMP_TIP_EDIT, false);
    EnableDlgCtrl(IDC_HDD_TEMP_TIP_CHECK, false);
    EnableDlgCtrl(IDC_HDD_TIP_EDIT, false);
    EnableDlgCtrl(IDC_MBD_TEMP_TIP_CHECK, false);
    EnableDlgCtrl(IDC_MBD_TEMP_TIP_EDIT, false);
    EnableDlgCtrl(IDC_CPU_CHECK, false);
    EnableDlgCtrl(IDC_GPU_CHECK, false);
    EnableDlgCtrl(IDC_HDD_CHECK, false);
    EnableDlgCtrl(IDC_MBD_CHECK, false);
    //EnableDlgCtrl(IDC_SELECT_HARD_DISK_COMBO, false);
    EnableDlgCtrl(IDC_SELECT_CPU_COMBO, false);
    EnableDlgCtrl(IDC_CPU_TEMP_STATIC, false);
    EnableDlgCtrl(IDC_GPU_TEMP_STATIC, false);
    EnableDlgCtrl(IDC_HDD_STATIC, false);
    EnableDlgCtrl(IDC_MBD_TEMP_STATIC, false);
    //EnableDlgCtrl(IDC_SELECT_HDD_STATIC, false);
    EnableDlgCtrl(IDC_SELECT_CPU_STATIC, false);
    EnableDlgCtrl(IDC_HARDWARE_MONITOR_STATIC, false);
#endif

    m_plugin_manager_btn.ShowWindow(SW_HIDE);
    m_plugin_manager_btn.EnableWindow(FALSE);
    // Traffic History, Plugin Manager, Factory Reset, Backup, and Close action live in Other Options below Advanced
    AlignGeneralCombos(this);
    CreateOtherOptionsSection();
    {
        auto tips = LocalizedExtras::GetUiTips();
        auto addTip = [&](CWnd* pW, const wchar_t* txt) {
            if (pW && ::IsWindow(pW->GetSafeHwnd())) m_toolTip.AddTool(pW, txt);
        };
        addTip(&m_quick_netinfo_btn, LocalizedExtras::GetConnectionDetailsTip());
        addTip(&m_quick_history_btn, tips.history);
        addTip(&m_quick_plugins_btn, tips.plugins);
        addTip(&m_quick_icon_btn, tips.icon);
        addTip(&m_reset_factory_btn, tips.reset_factory);
        addTip(&m_backup_btn, tips.backup);
        addTip(&m_close_action_label, tips.close_action);
        addTip(&m_close_action_combo, tips.close_action);
        addTip(GetDlgItem(IDC_CHECK_NOW_BUTTON), tips.gen_check_upd);
        addTip(GetDlgItem(IDC_OPEN_CONFIG_PATH_BUTTON), tips.gen_open_cfg);
        addTip(GetDlgItem(IDC_SELECT_CONNECTIONS_BUTTON), tips.gen_select_conn);
        addTip(GetDlgItem(IDC_LANGUAGE_COMBO), tips.gen_lang);
        addTip(GetDlgItem(IDC_CPU_CHECK), tips.gen_hw_sensor);
        addTip(GetDlgItem(IDC_GPU_CHECK), tips.gen_hw_sensor);
        addTip(GetDlgItem(IDC_HDD_CHECK), tips.gen_hw_sensor);
        addTip(GetDlgItem(IDC_MBD_CHECK), tips.gen_hw_sensor);
    }

    return TRUE;  // return TRUE unless you set the focus to a control
                  // Exception: OCX property pages should return FALSE
}


void CGeneralSettingsDlg::OnBnClickedCheckNowButton()
{
    // TODO: Add control notification handler code here
    theApp.CheckUpdateInThread(true);
}


void CGeneralSettingsDlg::OnBnClickedCheckUpdateCheck()
{
    // TODO: Add control notification handler code here
    m_data.check_update_when_start = (IsDlgButtonChecked(IDC_CHECK_UPDATE_CHECK) != 0);
}


void CGeneralSettingsDlg::OnBnClickedAutoRunCheck()
{
    // TODO: Add control notification handler code here
    m_data.auto_run = (IsDlgButtonChecked(IDC_AUTO_RUN_CHECK) != 0);
    m_auto_run_modified = true;
    SetControlEnable();
}


void CGeneralSettingsDlg::OnOK()
{
    // TODO: Add specialized code here and/or call the base class
    //Get notification message settings
    m_data.traffic_tip_value = m_traffic_tip_edit.GetValue();
    if (m_data.traffic_tip_value < 1) m_data.traffic_tip_value = 1;
    if (m_data.traffic_tip_value > 32767) m_data.traffic_tip_value = 32767;
    m_data.traffic_tip_unit = m_traffic_tip_combo.GetCurSel();

    auto checkTipValue = [](int& value)
    {
        if (value < 1) value = 1;
        if (value > 100) value = 100;
    };
    auto checkTempTipValue = [](int& value)
    {
        if (value < 1) value = 1;
        if (value > 120) value = 120;
    };
    m_data.memory_usage_tip.tip_value = m_memory_tip_edit.GetValue();
    checkTipValue(m_data.memory_usage_tip.tip_value);

    m_data.cpu_temp_tip.tip_value = m_cpu_temp_tip_edit.GetValue();
    checkTempTipValue(m_data.cpu_temp_tip.tip_value);

    m_data.gpu_temp_tip.tip_value = m_gpu_temp_tip_edit.GetValue();
    checkTempTipValue(m_data.gpu_temp_tip.tip_value);

    m_data.hdd_temp_tip.tip_value = m_hdd_temp_tip_edit.GetValue();
    checkTempTipValue(m_data.hdd_temp_tip.tip_value);

    m_data.mainboard_temp_tip.tip_value = m_mbd_temp_tip_edit.GetValue();
    checkTempTipValue(m_data.mainboard_temp_tip.tip_value);

    //Get language settings
    m_data.language = LanguageInfo();
    if (m_language_combo.GetCurSel() > 0)
    {
        //Selection is not "Follow System"
        int current_language_index = m_language_combo.GetCurSel() - 1;
        if (current_language_index >= 0 && current_language_index < static_cast<int>(theApp.m_str_table.GetLanguageList().size()))
        {
            m_data.language = theApp.m_str_table.GetLanguageList()[current_language_index];
        }
    }
    // Language is applied live in OnCbnSelchangeLanguageCombo (no restart prompt)
    m_show_all_interface_modified = (m_data.show_all_interface != theApp.m_general_data.show_all_interface);

    //Get data file save location setting
    m_data.portable_mode = (((CButton*)GetDlgItem(IDC_SAVE_TO_PROGRAM_DIR_RADIO))->GetCheck() != 0);
    if (m_data.portable_mode != theApp.m_general_data.portable_mode && !m_portable_warning_shown)
    {
        m_portable_warning_shown = true;
        CCommon::MessageBoxDark(m_hWnd, CCommon::LoadText(IDS_CFG_DIR_CHANGED_INFO), APP_NAME, MB_ICONINFORMATION | MB_OK);
    }

    //m_taskbar_item_modified = (theApp.m_taskbar_data.display_item != taskbar_displat_item_ori);

    CTabDlg::OnOK();
}


void CGeneralSettingsDlg::OnBnClickedTodayTrafficTipCheck()
{
    // TODO: Add control notification handler code here
    m_data.traffic_tip_enable = (IsDlgButtonChecked(IDC_TODAY_TRAFFIC_TIP_CHECK) != 0);
    SetControlEnable();
}


void CGeneralSettingsDlg::OnBnClickedMemoryUsageTipCheck()
{
    // TODO: Add control notification handler code here
    m_data.memory_usage_tip.enable = (IsDlgButtonChecked(IDC_MEMORY_USAGE_TIP_CHECK) != 0);
    SetControlEnable();
}


void CGeneralSettingsDlg::OnBnClickedOpenConfigPathButton()
{
    // TODO: Add control notification handler code here
    ShellExecute(NULL, _T("explore"), theApp.m_config_dir.c_str(), NULL, NULL, SW_SHOWNORMAL);
}


void CGeneralSettingsDlg::OnBnClickedShowAllConnectionCheck()
{
    // TODO: Add control notification handler code here
    m_data.show_all_interface = (IsDlgButtonChecked(IDC_SHOW_ALL_CONNECTION_CHECK) != 0);
    theApp.m_general_data.show_all_interface = m_data.show_all_interface;
    SetControlEnable();
    if (CMetricsMonitorDlg* pMain = CMetricsMonitorDlg::Instance())
        pMain->IniConnection();
    theApp.SaveConfig();
}


BOOL CGeneralSettingsDlg::PreTranslateMessage(MSG* pMsg)
{
    if (pMsg->message == WM_MOUSEMOVE && m_toolTip.GetSafeHwnd())
    {
        // Win32 routes WM_MOUSEMOVE over disabled children to the parent dialog;
        // detect disabled auto-start controls so their explanations still appear on hover!
        UINT disabledHitId = 0;
        if (pMsg->hwnd == m_hWnd)
        {
            CPoint pt(pMsg->pt);
            ScreenToClient(&pt);
            HWND hChild = ::ChildWindowFromPointEx(m_hWnd, pt, CWP_SKIPINVISIBLE);
            if (hChild && hChild != m_hWnd && !::IsWindowEnabled(hChild))
            {
                UINT cid = static_cast<UINT>(::GetDlgCtrlID(hChild));
                if (cid == IDC_RESET_AUTO_RUN_BUTTON
                    || cid == IDC_AUTO_RUN_METHOD_REGESTRY_RADIO
                    || cid == IDC_AUTO_RUN_METHOD_TASK_SCHEDULE_RADIO)
                {
                    disabledHitId = cid;
                }
            }
        }
        if (disabledHitId != m_last_disabled_tip_id)
        {
            m_last_disabled_tip_id = disabledHitId;
            if (disabledHitId != 0)
            {
                auto arTips = LocalizedExtras::GetAutoRunTips();
                const wchar_t* tip = (disabledHitId == IDC_RESET_AUTO_RUN_BUTTON) ? arTips.btn_reset
                    : (disabledHitId == IDC_AUTO_RUN_METHOD_REGESTRY_RADIO) ? arTips.radio_registry
                    : arTips.radio_task;
                m_toolTip.UpdateTipText(tip, this);
            }
            else
            {
                m_toolTip.UpdateTipText(CString(), this);
                m_toolTip.Pop();
            }
        }
        m_toolTip.RelayEvent(pMsg);
    }

    return CTabDlg::PreTranslateMessage(pMsg);
}

void CGeneralSettingsDlg::OnBnClickedUseCpuTimeRadio()
{
    m_data.cpu_usage_acquire_method = GeneralSettingData::CA_CPU_TIME;
}


void CGeneralSettingsDlg::OnBnClickedUsePdhRadio()
{
    m_data.cpu_usage_acquire_method = GeneralSettingData::CA_PDH;
}

afx_msg LRESULT CGeneralSettingsDlg::OnSpinEditPosChanged(WPARAM wParam, LPARAM lParam)
{
    CSpinButtonCtrl* pSpin = (CSpinButtonCtrl*)wParam;
    if (pSpin == nullptr)
        return 0;
    CWnd* pEdit = pSpin->GetBuddy();
    if (pEdit == &m_monitor_span_edit)       //When the user clicks the spin button for "Monitoring interval"
    {
        LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(lParam);
        if (pNMUpDown->iDelta == -1)
        {
            // User clicked the down arrow of the spin control
            int value = m_monitor_span_edit.GetValue();
            value -= MONITOR_SPAN_STEP;
            value /= MONITOR_SPAN_STEP;
            value *= MONITOR_SPAN_STEP;
            m_monitor_span_edit.SetValue(value);
        }
        else if (pNMUpDown->iDelta == 1)
        {
            // User clicked the up arrow of the spin control
            int value = m_monitor_span_edit.GetValue();
            value += MONITOR_SPAN_STEP;
            value /= MONITOR_SPAN_STEP;
            value *= MONITOR_SPAN_STEP;
            m_monitor_span_edit.SetValue(value);
        }
        pNMUpDown->iDelta = 0;
    }
    return 0;
}



void CGeneralSettingsDlg::OnEnKillfocusMonitorSpanEdit()
{
    // TODO: Add control notification handler code here

    //Restrict monitoring interval input to multiples of 100 here
    CString str;
    GetDlgItemText(IDC_MONITOR_SPAN_EDIT, str);
    str.Replace(_T(","), _T(""));
    int value = _ttoi(str.GetString());
    if (value < MONITOR_TIME_SPAN_MIN || value > MONITOR_TIME_SPAN_MAX)
    {
        value = 1000;
    }
    else
    {
        value /= MONITOR_SPAN_STEP;
        value *= MONITOR_SPAN_STEP;
    }
    m_monitor_span_edit.SetValue(value);
}


void CGeneralSettingsDlg::OnBnClickedCpuTempTipCheck()
{
    // TODO: Add control notification handler code here
    m_data.cpu_temp_tip.enable = (IsDlgButtonChecked(IDC_CPU_TEMP_TIP_CHECK) != 0);
    SetControlEnable();
}


void CGeneralSettingsDlg::OnBnClickedGpuTempTipCheck()
{
    // TODO: Add control notification handler code here
    m_data.gpu_temp_tip.enable = (IsDlgButtonChecked(IDC_GPU_TEMP_TIP_CHECK) != 0);
    SetControlEnable();
}


void CGeneralSettingsDlg::OnBnClickedHddTempTipCheck()
{
    // TODO: Add control notification handler code here
    m_data.hdd_temp_tip.enable = (IsDlgButtonChecked(IDC_HDD_TEMP_TIP_CHECK) != 0);
    SetControlEnable();
}


void CGeneralSettingsDlg::OnBnClickedMbdTempTipCheck()
{
    // TODO: Add control notification handler code here
    m_data.mainboard_temp_tip.enable = (IsDlgButtonChecked(IDC_MBD_TEMP_TIP_CHECK) != 0);
    SetControlEnable();
}


void CGeneralSettingsDlg::OnBnClickedGithubRadio()
{
    m_data.update_source = 0;
    theApp.m_general_data.update_source = 0;
}


void CGeneralSettingsDlg::OnCancel()
{
    // TODO: Add specialized code here and/or call the base class
    theApp.m_general_data.update_source = m_update_source_ori;      //Restore initial "Update source" selection when clicking "Cancel"

    CTabDlg::OnCancel();
}


void CGeneralSettingsDlg::OnBnClickedRestoreDefaultTimeSpanButton()
{
    // TODO: Add control notification handler code here
    m_monitor_span_edit.SetValue(1000);
}


void CGeneralSettingsDlg::OnCbnSelchangeSelectHardDiskCombo()
{
    int sel = m_hard_disk_combo.GetCurSel();
    if (sel >= 0 && sel < static_cast<int>(m_hard_disk_raw_names.size()))
    {
        m_data.hard_disk_name = m_hard_disk_raw_names[sel];
    }
    else
    {
        CString hard_disk_name;
        m_hard_disk_combo.GetWindowText(hard_disk_name);
        m_data.hard_disk_name = hard_disk_name.GetString();
    }
}


void CGeneralSettingsDlg::OnBnClickedCpuCheck()
{
    // TODO: Add control notification handler code here
    bool checked = IsDlgButtonChecked(IDC_CPU_CHECK) != 0;
    if (checked && !ShowHardwareMonitorWarning())
    {
        checked = false;
        CheckDlgButton(IDC_CPU_CHECK, FALSE);
    }
    m_data.SetHardwareEnable(HI_CPU, checked);
    SetControlEnable();
}


void CGeneralSettingsDlg::OnBnClickedGpuCheck()
{
    // TODO: Add control notification handler code here
    bool checked = IsDlgButtonChecked(IDC_GPU_CHECK) != 0;
    if (checked && !ShowHardwareMonitorWarning())
    {
        checked = false;
        CheckDlgButton(IDC_GPU_CHECK, FALSE);
    }
    m_data.SetHardwareEnable(HI_GPU, checked);
}


void CGeneralSettingsDlg::OnBnClickedHddCheck()
{
    // TODO: Add control notification handler code here
    bool checked = IsDlgButtonChecked(IDC_HDD_CHECK) != 0;
    if (checked && !ShowHardwareMonitorWarning())
    {
        checked = false;
        CheckDlgButton(IDC_HDD_CHECK, FALSE);
    }
    m_data.SetHardwareEnable(HI_HDD, checked);
}


void CGeneralSettingsDlg::OnBnClickedMbdCheck()
{
    // TODO: Add control notification handler code here
    bool checked = IsDlgButtonChecked(IDC_MBD_CHECK) != 0;
    if (checked && !ShowHardwareMonitorWarning())
    {
        checked = false;
        CheckDlgButton(IDC_MBD_CHECK, FALSE);
    }
    m_data.SetHardwareEnable(HI_MBD, checked);

}


void CGeneralSettingsDlg::OnCbnSelchangeSelectCpuCombo()
{
    int sel = m_select_cpu_combo.GetCurSel();
    if (sel == 0)
    {
        // Store language-independent canonical key for average CPU temperature
        m_data.cpu_core_name = L"Core Average";
        return;
    }
    CString cpu_core_name;
    m_select_cpu_combo.GetWindowText(cpu_core_name);
    m_data.cpu_core_name = cpu_core_name.GetString();
}


void CGeneralSettingsDlg::OnBnClickedPluginManageButton()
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


void CGeneralSettingsDlg::OnBnClickedShowNotifyIconCheck()
{
    // TODO: Add control notification handler code here
    m_data.show_notify_icon = (IsDlgButtonChecked(IDC_SHOW_NOTIFY_ICON_CHECK) != 0);
}


void CGeneralSettingsDlg::OnBnClickedSelectConnectionsButton()
{
    HWND existing = CBaseDialog::GetUniqueHandel(_T("SelectConnectionsDlg"));
    if (existing != NULL && ::IsWindow(existing))
    {
        ::ShowWindow(existing, SW_RESTORE);
        ::SetForegroundWindow(existing);
        return;
    }
    // Always seed from authoritative live config so stale tab snapshots never re-check hidden connections
    CSelectConnectionsDlg* pDlg = new CSelectConnectionsDlg(theApp.m_general_data.connections_hide, CWnd::GetDesktopWindow());
    pDlg->SetModeless(true);
    pDlg->SetApplyCallback([](const StringSet& hidden) {
        theApp.m_general_data.connections_hide = hidden;
        HWND hOpt = CBaseDialog::GetUniqueHandel(_T("OptionsDlg"));
        if (hOpt != NULL && ::IsWindow(hOpt))
        {
            if (COptionsDlg* pOpt = dynamic_cast<COptionsDlg*>(CWnd::FromHandlePermanent(hOpt)))
            {
                pOpt->m_tab3_dlg.m_data.connections_hide = hidden;
                pOpt->SnapshotSavedData();
            }
        }
        if (CMetricsMonitorDlg* pMain = CMetricsMonitorDlg::Instance())
            pMain->IniConnection();
        theApp.SaveConfig();
    });
    if (pDlg->Create(IDD_SELECT_CONNECTIONS_DIALOG, CWnd::GetDesktopWindow()))
        pDlg->ShowWindow(SW_SHOW);
    else
        delete pDlg;
}


void CGeneralSettingsDlg::OnBnClickedResetAutoRunButton()
{
    //Remove auto-run on boot first
    theApp.SetAutoRunByRegistry(false);
    theApp.SetAutoRunByTaskScheduler(false);
#ifndef WITHOUT_TEMPERATURE
    if (CMetricsMonitorApp::IsUacEnabled())
        m_data.auto_run_by_task_scheduler = true;
#endif
    if (!theApp.SetAutoRun(true, m_data.auto_run_by_task_scheduler))    //Reset auto-run at startup
    {
        CCommon::MessageBoxDark(m_hWnd, CCommon::LoadText(IDS_SET_AUTO_RUN_FAILED_WARNING), APP_NAME, MB_ICONWARNING | MB_OK);
        return;
    }
    //Get auto-start path on boot
    bool auto_run = theApp.GetAutoRun(&m_auto_run_path, m_data.auto_run_by_task_scheduler);
    if (m_data.auto_run_by_task_scheduler)
    {
        CheckDlgButton(IDC_AUTO_RUN_METHOD_TASK_SCHEDULE_RADIO, TRUE);
        CheckDlgButton(IDC_AUTO_RUN_METHOD_REGESTRY_RADIO, FALSE);
    }
    //Re-check the "Run at startup" checkbox
    CheckDlgButton(IDC_AUTO_RUN_CHECK, auto_run);
    //Update tooltip
    AddOrUpdateAutoRunTooltip(false);
}


void CGeneralSettingsDlg::OnEnChangeMonitorSpanEdit()
{
    int span = m_monitor_span_edit.GetValue();
    if (span >= MONITOR_TIME_SPAN_MIN && span <= MONITOR_TIME_SPAN_MAX)
        m_data.monitor_time_span = span;
}

void CGeneralSettingsDlg::OnBnClickedAutoRunMethodRegestryRadio()
{
    m_data.auto_run_by_task_scheduler = false;
    m_auto_run_modified = true;
    SetControlEnable();
}

void CGeneralSettingsDlg::OnBnClickedAutoRunMethodTaskScheduleRadio()
{
    m_data.auto_run_by_task_scheduler = true;
    m_auto_run_modified = true;
    SetControlEnable();
}

void CGeneralSettingsDlg::OnCbnSelchangeLanguageCombo()
{
    if (m_refreshing_lang)
        return;
    m_refreshing_lang = true;

    LanguageInfo new_lang;
    int sel = m_language_combo.GetCurSel();
    if (sel > 0)
    {
        int idx = sel - 1;
        const auto& lang_list = theApp.m_str_table.GetLanguageList();
        if (idx >= 0 && idx < static_cast<int>(lang_list.size()))
            new_lang = lang_list[idx];
    }

    // Cache previous language built-in labels so RefreshLanguageLive() swaps defaults non-destructively
    {
        std::map<DisplayItem, std::pair<std::wstring, std::wstring>> prevDefs;
        for (DisplayItem di : AllDisplayItems)
        {
            CommonDisplayItem ci(di);
            prevDefs[di] = { ci.DefaultString(true), ci.DefaultString(false) };
        }
        LocalizedExtras::CachePrevDefaults(prevDefs);
    }
    m_data.language = new_lang;
    theApp.m_general_data.language = new_lang;
    theApp.m_str_table.Reload();
    CCommon::SetThreadLanguage(theApp.m_str_table.GetLanguageInfo().language_id);
    theApp.ReloadMenusForLanguage();
    DarkColorDlg::RefreshLanguageIfOpen();
    UnifiedMetricsDlg::RefreshAllIfOpen();
    CDarkFontDlg::RefreshAllIfOpen();
    SkinScheduleSettingDlg::RefreshLanguageIfOpen();

    if (COptionsDlg* pOptions = dynamic_cast<COptionsDlg*>(GetParentWindow()))
    {
        // Defer refresh until after the combobox finishes closing its dropdown (eliminates flicker/bleed)
        pOptions->PostMessage(WM_REFRESH_LANG_LIVE, 0, 0);
    }
    theApp.SaveConfig();

    m_refreshing_lang = false;
}

void CGeneralSettingsDlg::RefreshComboTexts()
{
    bool prev = m_refreshing_lang;
    m_refreshing_lang = true;

    int lang_sel = m_language_combo.GetCurSel();
    m_language_combo.ResetContent();
    m_language_combo.AddString(CCommon::LoadText(IDS_FOLLOWING_SYSTEM));
    for (const auto& lang_info : theApp.m_str_table.GetLanguageList())
        m_language_combo.AddString(lang_info.display_name.c_str());
    m_language_combo.SetCurSel(lang_sel >= 0 ? lang_sel : 0);

    if (m_select_cpu_combo.GetCount() > 0)
    {
        int cpu_sel = m_select_cpu_combo.GetCurSel();
        m_select_cpu_combo.DeleteString(0);
        m_select_cpu_combo.InsertString(0, CCommon::LoadText(IDS_AVREAGE_TEMPERATURE));
        m_select_cpu_combo.SetCurSel(cpu_sel >= 0 ? cpu_sel : 0);
    }

    if (m_hard_disk_combo.GetSafeHwnd() && !m_hard_disk_raw_names.empty())
    {
        int hdd_sel = m_hard_disk_combo.GetCurSel();
        m_hard_disk_combo.ResetContent();
        for (const auto& raw : m_hard_disk_raw_names)
            m_hard_disk_combo.AddString(raw == L"_Total" ? LocalizedExtras::GetAllDisksText().GetString() : raw.c_str());
        if (hdd_sel >= 0)
            m_hard_disk_combo.SetCurSel(hdd_sel);
    }

    if (m_toolTip.GetSafeHwnd())
    {
        m_toolTip.UpdateTipText(CCommon::LoadText(IDS_SHOW_ALL_INFO_TIP), GetDlgItem(IDC_SHOW_ALL_CONNECTION_CHECK));
        AddOrUpdateAutoRunTooltip(false);
        auto tips = LocalizedExtras::GetUiTips();
        auto updTip = [&](CWnd* pW, const wchar_t* txt) {
            if (pW && ::IsWindow(pW->GetSafeHwnd())) m_toolTip.UpdateTipText(txt, pW);
        };
        updTip(&m_quick_netinfo_btn, LocalizedExtras::GetConnectionDetailsTip());
        updTip(&m_quick_history_btn, tips.history);
        updTip(&m_quick_plugins_btn, tips.plugins);
        updTip(&m_quick_icon_btn, tips.icon);
        updTip(&m_reset_factory_btn, tips.reset_factory);
        updTip(&m_backup_btn, tips.backup);
        updTip(&m_close_action_label, tips.close_action);
        updTip(&m_close_action_combo, tips.close_action);
        updTip(GetDlgItem(IDC_CHECK_NOW_BUTTON), tips.gen_check_upd);
        updTip(GetDlgItem(IDC_OPEN_CONFIG_PATH_BUTTON), tips.gen_open_cfg);
        updTip(GetDlgItem(IDC_SELECT_CONNECTIONS_BUTTON), tips.gen_select_conn);
        updTip(GetDlgItem(IDC_LANGUAGE_COMBO), tips.gen_lang);
        updTip(GetDlgItem(IDC_CPU_CHECK), tips.gen_hw_sensor);
        updTip(GetDlgItem(IDC_GPU_CHECK), tips.gen_hw_sensor);
        updTip(GetDlgItem(IDC_HDD_CHECK), tips.gen_hw_sensor);
        updTip(GetDlgItem(IDC_MBD_CHECK), tips.gen_hw_sensor);
    }

    m_refreshing_lang = prev;

    UpdateOtherOptionsTexts();
    LayoutOtherOptionsSection();
    AlignGeneralCombos(this);
}

void CGeneralSettingsDlg::OnBnClickedQuickNetInfo()
{
    if (CMetricsMonitorDlg* pMain = CMetricsMonitorDlg::Instance())
        pMain->PostMessage(WM_COMMAND, ID_NETWORK_INFO, 0);
}

void CGeneralSettingsDlg::OnBnClickedQuickHistory()
{
    if (CMetricsMonitorDlg* pMain = CMetricsMonitorDlg::Instance())
        pMain->PostMessage(WM_COMMAND, ID_TRAFFIC_HISTORY, 0);
}

void CGeneralSettingsDlg::OnBnClickedQuickPlugins()
{
    if (CMetricsMonitorDlg* pMain = CMetricsMonitorDlg::Instance())
        pMain->PostMessage(WM_COMMAND, ID_PLUGIN_MANAGE, 0);
}

void CGeneralSettingsDlg::OnBnClickedQuickIcon()
{
    if (CMetricsMonitorDlg* pMain = CMetricsMonitorDlg::Instance())
        pMain->PostMessage(WM_COMMAND, ID_CHANGE_NOTIFY_ICON, 0);
}

void CGeneralSettingsDlg::OnBnClickedBackup()
{
    CBackupManagerDlg::OpenOrFocus();
}

void CGeneralSettingsDlg::OnCbnSelchangeCloseActionCombo()
{
    if (!m_close_action_combo.GetSafeHwnd())
        return;
    bool exits = (m_close_action_combo.GetCurSel() == 1);
    m_data.close_button_exits_app = exits;
    theApp.m_general_data.close_button_exits_app = exits;
    theApp.SaveConfig();
}

void CGeneralSettingsDlg::OnBnClickedResetFactory()
{
    CString btnTxt, confirmTxt, doneTxt;
    GetResetFactoryTexts(btnTxt, confirmTxt, doneTxt);
    if (CCommon::MessageBoxDark(m_hWnd, confirmTxt, APP_NAME, MB_YESNO | MB_ICONWARNING) != IDYES)
        return;

    // Save unified .zip backup inside config-backup\ folder before resetting
    std::wstring backupCfgPath;
    if (!BackupManager::CreateBackup(&backupCfgPath, true))
        backupCfgPath = BackupManager::GetBackupDir() + L"\\backup.zip";
    const __int64 savedBackupUnix = theApp.m_general_data.backup_last_run_unix;

    // Reset runtime settings to clean factory defaults (auto-detect Windows language, default to program directory)
    if (CCommon::FileExist(theApp.m_config_path.c_str()))
        ::DeleteFileW(theApp.m_config_path.c_str());

    CSkinManager::Instance().ClearSkinSettings();
    theApp.m_cfg_data = MainConfigData();
    theApp.m_main_wnd_data = MainWndSettingData();
    theApp.m_taskbar_data = TaskBarSettingData();
    theApp.m_general_data = GeneralSettingData();
    theApp.LoadConfig();
    theApp.m_general_data.backup_last_run_unix = savedBackupUnix;
    theApp.m_general_data.portable_mode = theApp.m_module_dir_writable;
    theApp.m_cfg_data.m_skin_name = L"Skin 00 (Default)";
    theApp.m_cfg_data.m_show_more_info = true;
    theApp.m_cfg_data.m_hide_main_window = false;
    theApp.m_cfg_data.m_show_task_bar_wnd = true;
    theApp.m_main_wnd_data.m_always_on_top = false;
    theApp.m_cfg_data.skin_auto_adapt = true;
    theApp.m_cfg_data.skin_name_dark_mode = L"Skin 00 (Default)";
    theApp.m_cfg_data.skin_name_light_mode = L"Skin 01 (Blue)";
    theApp.m_cfg_data.skin_schedule_enable = false;
    theApp.m_cfg_data.skin_schedule_dark_skin = L"Skin 00 (Default)";
    theApp.m_cfg_data.skin_schedule_light_skin = L"Skin 01 (Blue)";
    theApp.m_cfg_data.skin_schedule_dark_hour = 18;
    theApp.m_cfg_data.skin_schedule_dark_min = 0;
    theApp.m_cfg_data.skin_schedule_light_hour = 6;
    theApp.m_cfg_data.skin_schedule_light_min = 0;
    theApp.m_general_data.abbreviate_metric_names = true;
    theApp.m_general_data.abbreviate_taskbar_metric_names = true;
    theApp.m_cfg_data.m_position_x = -1;
    theApp.m_cfg_data.m_position_y = -1;
    theApp.m_cfg_data.m_widget_default_corner = 0; // Bottom-right corner
    theApp.m_cfg_data.m_widget_corner_margin_mm = 15; // 1.5 cm margin
    theApp.m_cfg_data.m_widget_hidden_items = MainConfigData::GetDefaultWidgetHiddenItems();
    theApp.m_cfg_data.m_widget_item_order.clear();
    theApp.m_taskbar_data.display_item = CTaskbarItemOrderHelper::GetDefaultDisplayItems();
    theApp.m_taskbar_data.item_order.SetOrder(CTaskbarItemOrderHelper::GetDefaultItemOrder());
    theApp.m_taskbar_data.plugin_display_item = StringSet();
    theApp.m_taskbar_data.back_color = 0;
    theApp.m_taskbar_data.transparent_color = 0;
    theApp.m_taskbar_data.specify_each_item_color = false;
    theApp.m_taskbar_data.auto_adapt_light_theme = false;
    theApp.m_taskbar_data.auto_set_background_color = false;
    theApp.m_taskbar_data.SetTaskabrTransparent(true);
    theApp.m_taskbar_data.disable_d2d = !CTaskBarDlgDrawCommonSupport::CheckSupport();
    theApp.m_main_wnd_data.font.size = 10;
    theApp.m_taskbar_data.font.size = 10;
    theApp.m_cfg_data.m_widget_tooltip_opacity = 90;
    theApp.m_taskbar_data.tooltip_opacity = 90;
    theApp.m_taskbar_data.back_opacity = 0; // Matches Transparent background = true (single source of truth)
    theApp.m_taskbar_data.show_status_bar = false;
    theApp.m_taskbar_data.show_netspeed_figure = false;
    theApp.m_cfg_data.m_notify_icon_selected = 0;
    theApp.m_general_data.show_notify_icon = true;
    theApp.m_cfg_data.m_use_log_scale = true;
    theApp.m_cfg_data.m_sunday_first = true;
    theApp.m_cfg_data.m_history_oldest_first = false;
    theApp.m_cfg_data.m_history_sort_col = 0;
    theApp.m_cfg_data.m_history_sort_asc = false;
    theApp.m_cfg_data.m_history_hidden_cols = 0;
    theApp.m_cfg_data.m_view_type = HistoryTrafficViewType::HV_DAY;
    theApp.m_general_data.hardware_monitor_item = HI_CPU | HI_GPU | HI_HDD | HI_MBD;
    theApp.m_general_data.backup_auto_enable = true;
    theApp.m_general_data.backup_max_count = 10;
    theApp.m_general_data.language = LanguageInfo(); // Always follow Windows origin language on reset

    WidgetDisplayItemsDlg::CloseIfOpen();
    UnifiedMetricsDlg::CloseIfOpen();
    CMFCColorDialogEx::CloseActiveModeless();
    CDarkFontDlg::CloseAll();
    SkinScheduleSettingDlg::CloseIfOpen();
    for (const wchar_t* dlgName : { L"SetItemOrderDlg", L"DisplayTextSettingDlg_Taskbar", L"DisplayTextSettingDlg_Main", L"TaskbarColorDlg", L"MainWndColorDlg", L"SkinDlg", L"IconSelectDlg", L"BackupManagerDlg", L"HistoryTrafficDlg" })
    {
        HWND hDlg = CBaseDialog::GetUniqueHandel(dlgName);
        if (hDlg != NULL && ::IsWindow(hDlg))
            ::PostMessageW(hDlg, WM_CLOSE, 0, 0);
    }

#ifndef WITHOUT_TEMPERATURE
    if (theApp.m_pMonitor != nullptr)
        theApp.UpdateOpenHardwareMonitorEnableState();
    else if (CMetricsMonitorDlg::Instance() != nullptr)
        theApp.InitOpenHardwareLibInThread();
#endif

    // Cache previous language built-in labels before reloading for factory reset
    {
        std::map<DisplayItem, std::pair<std::wstring, std::wstring>> prevDefs;
        for (DisplayItem di : AllDisplayItems)
        {
            CommonDisplayItem ci(di);
            prevDefs[di] = { ci.DefaultString(true), ci.DefaultString(false) };
        }
        LocalizedExtras::CachePrevDefaults(prevDefs);
    }
    theApp.m_str_table.Reload();
    CCommon::SetThreadLanguage(theApp.m_str_table.GetLanguageInfo().language_id);
    theApp.ReloadMenusForLanguage();
    DarkColorDlg::RefreshLanguageIfOpen();
    UnifiedMetricsDlg::RefreshAllIfOpen();
    CDarkFontDlg::RefreshAllIfOpen();
    SkinScheduleSettingDlg::RefreshLanguageIfOpen();

    if (CMetricsMonitorDlg* pMain = CMetricsMonitorDlg::Instance())
    {
        int defaultSkin = CSkinManager::Instance().FindSkinIndex(L"Skin 00 (Default)");
        pMain->ApplySkin(defaultSkin, false);
        theApp.m_main_wnd_data.font.size = 10;
        theApp.m_taskbar_data.font.size = 10;
        CSkinManager::Instance().AddSkinSettingData(L"Skin 00 (Default)", theApp.m_main_wnd_data.ToSkinSettingData());
        CSkinManager::Instance().Save();
        pMain->SetTextFont();
        pMain->LoadBackGroundImage();
        pMain->SetItemPosition();
        pMain->MoveToDefaultCorner();
        // Fully recreate the taskbar window so Direct2D transparency starts 100% clean with zero stale background color
        if (pMain->IsTaskbarWndValid())
            pMain->CloseTaskBarWnd();
        if (theApp.m_cfg_data.m_show_task_bar_wnd)
            pMain->OpenTaskBarWnd();
        if (pMain->GetTaskbarWindow())
        {
            pMain->GetTaskbarWindow()->ApplySettings();
            pMain->GetTaskbarWindow()->ApplyWindowTransparentColor();
            pMain->GetTaskbarWindow()->Invalidate(FALSE);
        }
        pMain->SetNotifyIconVisibleLive(true);
        pMain->ApplyNotifyIconSelection(0);
        pMain->ShowWindow(SW_SHOW);
        pMain->SetWidgetTooltipOpacityLive(theApp.m_cfg_data.m_widget_tooltip_opacity, false);
        pMain->RefreshLanguageLive();
    }
    theApp.SaveConfig();

    m_data = theApp.m_general_data;
    if (m_language_combo.GetSafeHwnd())
        m_language_combo.SetCurSel(0);
    if (COptionsDlg* pOpt = dynamic_cast<COptionsDlg*>(GetParentWindow()))
    {
        pOpt->DisableAutoSaveForReset();
        pOpt->m_tab1_dlg.m_data = theApp.m_main_wnd_data;
        pOpt->m_tab2_dlg.m_data = theApp.m_taskbar_data;
        pOpt->m_tab3_dlg.m_data = theApp.m_general_data;
        if (theApp.m_pMainWnd && ::IsWindow(theApp.m_pMainWnd->GetSafeHwnd()))
            ::SendMessage(theApp.m_pMainWnd->GetSafeHwnd(), WM_SETTINGS_APPLIED, (WPARAM)pOpt, 0);
        pOpt->PostMessage(WM_CLOSE, 0, 0);
        if (theApp.m_pMainWnd && ::IsWindow(theApp.m_pMainWnd->GetSafeHwnd()))
            theApp.m_pMainWnd->PostMessage(WM_COMMAND, ID_OPTIONS, 0);
    }
    CString msg = doneTxt + backupCfgPath.c_str();
    // Pass nullptr owner so the restore confirmation popup centers on the desktop instead of the bottom-right widget
    CCommon::MessageBoxDark(nullptr, msg, APP_NAME, MB_OK | MB_ICONINFORMATION);
}

void CGeneralSettingsDlg::SyncFromControlsSilent()
{
    auto clampVal = [](int v, int lo, int hi) { return v < lo ? lo : (v > hi ? hi : v); };
    m_data.traffic_tip_value = clampVal(m_traffic_tip_edit.GetValue(), 1, 32767);
    int unit_sel = m_traffic_tip_combo.GetCurSel();
    if (unit_sel >= 0) m_data.traffic_tip_unit = unit_sel;
    m_data.memory_usage_tip.tip_value = clampVal(m_memory_tip_edit.GetValue(), 1, 100);
    m_data.cpu_temp_tip.tip_value = clampVal(m_cpu_temp_tip_edit.GetValue(), 1, 120);
    m_data.gpu_temp_tip.tip_value = clampVal(m_gpu_temp_tip_edit.GetValue(), 1, 120);
    m_data.hdd_temp_tip.tip_value = clampVal(m_hdd_temp_tip_edit.GetValue(), 1, 120);
    m_data.mainboard_temp_tip.tip_value = clampVal(m_mbd_temp_tip_edit.GetValue(), 1, 120);

    int span = m_monitor_span_edit.GetValue();
    if (span >= MONITOR_TIME_SPAN_MIN && span <= MONITOR_TIME_SPAN_MAX)
        m_data.monitor_time_span = span;

    bool new_portable = (IsDlgButtonChecked(IDC_SAVE_TO_PROGRAM_DIR_RADIO) != 0);
    if (new_portable != m_data.portable_mode)
    {
        m_data.portable_mode = new_portable;
        if (!m_portable_warning_shown)
        {
            m_portable_warning_shown = true;
            CCommon::MessageBoxDark(m_hWnd, CCommon::LoadText(IDS_CFG_DIR_CHANGED_INFO), APP_NAME, MB_ICONINFORMATION | MB_OK);
        }
    }
    m_show_all_interface_modified = (m_data.show_all_interface != theApp.m_general_data.show_all_interface);
}
