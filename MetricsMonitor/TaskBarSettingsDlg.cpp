// TaskBarSettingsDlg.cpp : implementation file
//

#include "stdafx.h"
#include "MetricsMonitor.h"
#include "TaskBarSettingsDlg.h"
#include "UnifiedMetricsDlg.h"
#include "afxdialogex.h"
#include "CMFCColorDialogEx.h"
#include "DisplayTextSettingDlg.h"
#include "SetItemOrderDlg.h"
#include "WindowsSettingHelper.h"
#include "MetricsMonitorDlg.h"
#include "FileDialogEx.h"
#include "Win11TaskbarSettingDlg.h"
#include "TaskbarHelper.h"
#include "DarkModeHelper.h"
#include "DarkFontDlg.h"
#include "LocalizedExtras.h"
#include "OptionsDlg.h"

// CTaskBarSettingsDlg dialog

namespace
{
    constexpr UINT IDC_TB_TIP_OPACITY_LBL  = 0x7620;
    constexpr UINT IDC_TB_TIP_OPACITY_SLDR = 0x7621;
    constexpr UINT IDC_TB_TIP_OPACITY_VAL  = 0x7622;
    constexpr UINT IDC_TB_BG_OPACITY_SEP   = 0x7623;
    constexpr UINT IDC_TB_BG_OPACITY_LBL   = 0x7624;
    constexpr UINT IDC_TB_BG_OPACITY_SLDR  = 0x7625;
    constexpr UINT IDC_TB_BG_OPACITY_VAL   = 0x7626;
}

IMPLEMENT_DYNAMIC(CTaskBarSettingsDlg, CTabDlg)

CTaskBarSettingsDlg::CTaskBarSettingsDlg(CWnd* pParent /*=NULL*/)
    : CTabDlg(IDD_TASKBAR_SETTINGS_DIALOG, pParent)
{

}

CTaskBarSettingsDlg::~CTaskBarSettingsDlg()
{
}

bool CTaskBarSettingsDlg::IsStyleModified()
{
    bool modified{};
    modified |= (theApp.m_taskbar_data.text_colors != m_data.text_colors);
    modified |= (theApp.m_taskbar_data.back_color != m_data.back_color);
    modified |= (theApp.m_taskbar_data.transparent_color != m_data.transparent_color);
    modified |= (theApp.m_taskbar_data.status_bar_color != m_data.status_bar_color);
    modified |= (theApp.m_taskbar_data.specify_each_item_color != m_data.specify_each_item_color);
    return modified && m_style_modified;
}

void CTaskBarSettingsDlg::DrawStaticColor()
{
    //CCommon::FillStaticColor(m_text_color_static, m_data.text_color);
    //CCommon::FillStaticColor(m_back_color_static, m_data.back_color);
    if (m_data.specify_each_item_color)
    {
        int color_num{ static_cast<int>(m_data.text_colors.size()) * 2 };
        if (color_num > 16)
            color_num = 16;
        int i{};
        m_text_color_static.SetColorNum(color_num);
        for (const auto& item : m_data.text_colors)
        {
            m_text_color_static.SetFillColor(i, item.second.label);
            m_text_color_static.SetFillColor(i + 1, item.second.value);
            i += 2;
        }
        m_text_color_static.Invalidate();
    }
    else if (!m_data.text_colors.empty())
    {
        m_text_color_static.SetFillColor(m_data.text_colors.begin()->second.label);
    }
    m_back_color_static.SetFillColor(m_data.back_color);
    //m_trans_color_static.SetFillColor(m_data.transparent_color);
    m_status_bar_color_static.SetFillColor(m_data.GetUsageGraphColor());
}

void CTaskBarSettingsDlg::IniUnitCombo()
{
    m_unit_combo.ResetContent();
    m_unit_combo.AddString(CCommon::LoadText(IDS_AUTO));
    if (m_data.unit_byte)
    {
        m_unit_combo.AddString(CCommon::LoadText(IDS_FIXED_AS, _T(" KB/s")));
        m_unit_combo.AddString(CCommon::LoadText(IDS_FIXED_AS, _T(" MB/s")));
    }
    else
    {
        m_unit_combo.AddString(CCommon::LoadText(IDS_FIXED_AS, _T(" Kb/s")));
        m_unit_combo.AddString(CCommon::LoadText(IDS_FIXED_AS, _T(" Mb/s")));
    }
    m_unit_combo.SetCurSel(static_cast<int>(m_data.speed_unit));
}

void CTaskBarSettingsDlg::ApplyDefaultStyle(int index)
{
    theApp.m_taskbar_default_style.ApplyDefaultStyle(index, m_data);
    DrawStaticColor();
    ((CButton*)GetDlgItem(IDC_SPECIFY_EACH_ITEM_COLOR_CHECK))->SetCheck(m_data.specify_each_item_color);
    m_background_transparent_chk.SetCheck(m_data.IsTaskbarTransparent());
    EnableControl();
}

void CTaskBarSettingsDlg::ModifyDefaultStyle(int index)
{
    theApp.m_taskbar_default_style.ModifyDefaultStyle(index, m_data);
}

void CTaskBarSettingsDlg::EnableControl()
{
    bool exe_path_enable = (m_data.double_click_action == DoubleClickAction::SEPCIFIC_APP);
    ShowDlgCtrl(IDC_EXE_PATH_STATIC, exe_path_enable);
    ShowDlgCtrl(IDC_EXE_PATH_EDIT, exe_path_enable);
    ShowDlgCtrl(IDC_BROWSE_BUTTON, exe_path_enable);
    EnableDlgCtrl(IDC_SHOW_DASHED_BOX, m_data.show_status_bar || m_data.show_netspeed_figure);
    m_status_bar_color_static.EnableWindow(m_data.show_status_bar || m_data.show_netspeed_figure);
    EnableDlgCtrl(IDC_CM_GRAPH_BAR_RADIO, m_data.show_status_bar || m_data.show_netspeed_figure);
    EnableDlgCtrl(IDC_CM_GRAPH_PLOT_RADIO, m_data.show_status_bar || m_data.show_netspeed_figure);
    EnableDlgCtrl(IDC_NET_SPEED_FIGURE_MAX_VALUE_EDIT, m_data.show_netspeed_figure);
    EnableDlgCtrl(IDC_NET_SPEED_FIGURE_MAX_VALUE_UNIT_COMBO, m_data.show_netspeed_figure);
    //On Win11, disable "Display taskbar window on left side of taskbar" when taskbar is left-aligned
    EnableDlgCtrl(IDC_TASKBAR_WND_ON_LEFT_CHECK, !theApp.IsWindows11Taskbar() || CWindowsSettingHelper::IsTaskbarCenterAlign());
    EnableDlgCtrl(IDC_ENABLE_COLOR_EMOJI_CHECK, !m_data.disable_d2d);
    // Keep background opacity slider always enabled (sharp label, draggable even while Transparent or GDI is active)
    if (m_lbl_tb_bg_opacity.GetSafeHwnd()) m_lbl_tb_bg_opacity.EnableWindow(TRUE);
    if (m_slider_tb_bg_opacity.GetSafeHwnd()) m_slider_tb_bg_opacity.EnableWindow(TRUE);
    if (m_lbl_tb_bg_opacity_val.GetSafeHwnd()) m_lbl_tb_bg_opacity_val.EnableWindow(TRUE);
    EnableDlgCtrl(IDC_WIN11_SETTINGS_BUTTON, theApp.IsWindows11Taskbar());
}


void CTaskBarSettingsDlg::SetControlMouseWheelEnable(bool enable)
{
    m_unit_combo.SetMouseWheelEnable(enable);
    m_double_click_combo.SetMouseWheelEnable(enable);
    m_digit_number_combo.SetMouseWheelEnable(enable);
    m_font_size_edit.SetMouseWheelEnable(enable);
    m_memory_display_combo.SetMouseWheelEnable(enable);
    m_item_space_edit.SetMouseWheelEnable(enable);
    m_vertical_margin_edit.SetMouseWheelEnable(enable);
    m_net_speed_figure_max_val_edit.SetMouseWheelEnable(enable);
    m_net_speed_figure_max_val_unit_combo.SetMouseWheelEnable(enable);
    m_displays_combo.SetMouseWheelEnable(enable);
}

namespace
{
    void AlignTaskbarCombos(CWnd* pDlg)
    {
        if (!pDlg || !::IsWindow(pDlg->GetSafeHwnd()))
            return;
        int dpi = static_cast<int>(::GetDpiForWindow(pDlg->GetSafeHwnd()));
        if (dpi <= 0) dpi = 96;

        // Ensure slight vertical clearance between "Show mouse tooltip" checkbox and memory display combo
        if (CWnd* pChk = pDlg->GetDlgItem(IDC_SHOW_TOOL_TIP_CHK))
        {
            CWnd* pMemLbl = pDlg->GetDlgItem(TXT_MEMORY_DISPLAY_MODE);
            CWnd* pMemCmb = pDlg->GetDlgItem(IDC_MEMORY_DISPLAY_COMBO);
            if (pMemLbl && pMemCmb)
            {
                CRect rcChk{}, rcLbl{}, rcCmb{};
                pChk->GetWindowRect(&rcChk); pDlg->ScreenToClient(&rcChk);
                pMemLbl->GetWindowRect(&rcLbl); pDlg->ScreenToClient(&rcLbl);
                pMemCmb->GetWindowRect(&rcCmb); pDlg->ScreenToClient(&rcCmb);
                int minTop = rcChk.bottom + ::MulDiv(4, dpi, 96);
                if (rcCmb.top < minTop)
                {
                    int dy = minTop - rcCmb.top;
                    pMemCmb->SetWindowPos(nullptr, rcCmb.left, rcCmb.top + dy, 0, 0, SWP_NOZORDER | SWP_NOSIZE | SWP_NOACTIVATE);
                    pMemLbl->SetWindowPos(nullptr, rcLbl.left, rcLbl.top + dy, 0, 0, SWP_NOZORDER | SWP_NOSIZE | SWP_NOACTIVATE);
                }
            }
        }

        DarkMode::PushRowBelow(pDlg, IDC_SHOW_TOOL_TIP_CHK, TXT_MEMORY_DISPLAY_MODE, IDC_MEMORY_DISPLAY_COMBO, dpi, 6);
        DarkMode::AlignLabelAndCombo(pDlg, TXT_MEMORY_DISPLAY_MODE, IDC_MEMORY_DISPLAY_COMBO, dpi, 90, IDC_HIDE_PERCENTAGE_CHECK);
        DarkMode::AlignLabelAndCombo(pDlg, IDC_DISPLAY_TO_SHOW_TASKBAR_WND_STATIC, IDC_DISPLAY_TO_SHOW_TASKBAR_WND_COMBO, dpi, 100);
        DarkMode::AlignLabelAndCombo(pDlg, IDC_DOUBLE_CLICK_ACTION_STATIC, IDC_DOUBLE_CLICK_COMBO, dpi, 100);
        // Modular sizing for resource-usage graph toggles & Barras/Contínuo radios across all 21 languages
        DarkMode::LayoutInlineRow(pDlg, IDC_SHOW_STATUS_BAR_CHECK, IDC_SHOW_DASHED_BOX, 0, dpi);
        DarkMode::LayoutInlineRow(pDlg, IDC_GRAPH_DISPLAY_MODE_STATIC, IDC_CM_GRAPH_BAR_RADIO, IDC_CM_GRAPH_PLOT_RADIO, dpi);
        DarkMode::AutoSizeTogglesSafe(pDlg, dpi);
    }
}

void CTaskBarSettingsDlg::CaptureStaticGroupHandles()
{
    if (m_grp_taskbar && ::IsWindow(m_grp_taskbar))
        return;

    auto findContainingGroup = [this](UINT childId) -> HWND {
        CWnd* pChild = GetDlgItem(childId);
        if (!pChild || !::IsWindow(pChild->GetSafeHwnd())) return nullptr;
        CRect rcC{}; pChild->GetWindowRect(&rcC); ScreenToClient(&rcC);
        for (HWND h = ::GetWindow(m_hWnd, GW_CHILD); h != nullptr; h = ::GetWindow(h, GW_HWNDNEXT))
        {
            wchar_t cls[32]{}; ::GetClassNameW(h, cls, 32);
            if (_wcsicmp(cls, L"Button") != 0) continue;
            if ((::GetWindowLongW(h, GWL_STYLE) & BS_TYPEMASK) != BS_GROUPBOX) continue;
            CRect rcG{}; ::GetWindowRect(h, &rcG); ScreenToClient(&rcG);
            if (rcG.left <= rcC.left && rcG.right >= rcC.left && rcG.top <= rcC.top && rcG.bottom >= rcC.top)
                return h;
        }
        return nullptr;
    };

    m_grp_taskbar = findContainingGroup(IDC_TASKBAR_WND_ON_LEFT_CHECK);
    m_grp_color   = findContainingGroup(IDC_FONT_STATIC);
    m_grp_display = findContainingGroup(IDC_SET_ORDER_BUTTON);
    m_grp_unit    = findContainingGroup(IDC_UNIT_BYTE_RADIO);
    m_grp_graph   = findContainingGroup(IDC_SHOW_STATUS_BAR_CHECK);
    m_grp_render  = findContainingGroup(IDC_GDI_RADIO);

    // Capture IDC_STATIC inner labels inside Unit Settings and Rendering Settings once before any repositioning
    auto collectStaticLabelsIn = [this](HWND hGrp) -> std::vector<std::pair<int, HWND>> {
        std::vector<std::pair<int, HWND>> out;
        if (!hGrp) return out;
        CRect rcG{}; ::GetWindowRect(hGrp, &rcG); ScreenToClient(&rcG);
        for (HWND h = ::GetWindow(m_hWnd, GW_CHILD); h != nullptr; h = ::GetWindow(h, GW_HWNDNEXT))
        {
            if (::GetDlgCtrlID(h) != IDC_STATIC) continue;
            wchar_t cls[32]{}; ::GetClassNameW(h, cls, 32);
            if (_wcsicmp(cls, L"Static") != 0) continue;
            CRect rc{}; ::GetWindowRect(h, &rc); ScreenToClient(&rc);
            if (rc.left >= rcG.left && rc.right <= rcG.right && rc.top >= rcG.top && rc.bottom <= rcG.bottom)
                out.emplace_back(rc.top, h);
        }
        std::sort(out.begin(), out.end());
        return out;
    };

    auto unitStatics = collectStaticLabelsIn(m_grp_unit);
    if (unitStatics.size() >= 1) m_lbl_netspeed_unit = unitStatics[0].second;
    if (unitStatics.size() >= 2) m_lbl_unit_selection = unitStatics[1].second;

    auto renderStatics = collectStaticLabelsIn(m_grp_render);
    if (!renderStatics.empty()) m_lbl_render_note = renderStatics[0].second;
}

int CTaskBarSettingsDlg::GetDesiredHeight() const
{
    if (m_desired_height > 0)
        return m_desired_height;
    int dpi = ::IsWindow(m_hWnd) ? static_cast<int>(::GetDpiForWindow(m_hWnd)) : 96;
    if (dpi <= 0) dpi = 96;
    if (m_grp_render && ::IsWindow(m_grp_render))
    {
        RECT rc{};
        ::GetWindowRect(m_grp_render, &rc);
        ::MapWindowPoints(nullptr, m_hWnd, reinterpret_cast<LPPOINT>(&rc), 2);
        return rc.bottom + m_last_pos + ::MulDiv(16, dpi, 96);
    }
    RECT rc{};
    if (::IsWindow(m_hWnd))
        ::GetWindowRect(m_hWnd, &rc);
    return (rc.bottom - rc.top) + ::MulDiv(160, dpi, 96);
}

void CTaskBarSettingsDlg::PostResizeLayout()
{
    if (!::IsWindow(m_hWnd))
        return;

    CaptureStaticGroupHandles();

    // Hide legacy second button; unified button opens the single Metric Options window
    if (CWnd* pTxtBtn = GetDlgItem(IDC_DISPLAY_TEXT_SETTING_BUTTON))
    {
        pTxtBtn->ShowWindow(SW_HIDE);
        pTxtBtn->EnableWindow(FALSE);
        pTxtBtn->ModifyStyle(WS_TABSTOP, 0);
    }
    if (m_sep_tb_bg_opacity.GetSafeHwnd())
        m_sep_tb_bg_opacity.ShowWindow(SW_HIDE);

    int dpi = static_cast<int>(::GetDpiForWindow(m_hWnd));
    if (dpi <= 0) dpi = 96;
    auto S = [dpi](int v) { return ::MulDiv(v, dpi, 96); };

    CRect rcClient{};
    GetClientRect(&rcClient);
    // Match the exact (7, 7) DLU top/left margin used by General Settings and Desktop Widget tabs
    CRect rcDlu(7, 7, 0, 0);
    MapDialogRect(&rcDlu);
    int leftX = rcDlu.left;
    // Reserve clean clearance left of the 10px ThinScroll overlay so right-side controls/percentages never clip
    int rightLimit = (std::max)(leftX + S(360), static_cast<int>(rcClient.right) - S(16));
    int totalW = rightLimit - leftX;
    int innerPadX = S(12);
    int grpInnerL = leftX + innerPadX;
    int grpInnerR = rightLimit - innerPadX;
    int grpInnerW = grpInnerR - grpInnerL;
    int grpTopPad = S(18);
    int grpBotPad = S(8);
    int grpGap = S(6);
    int rowGap = S(5);
    int chkH = S(20);
    int lblH = S(18);
    int ctrlH = S(23);
    int btnH = S(24);
    int swW = S(44);
    int swH = S(21);

    auto measW = [](HWND h) -> int {
        return (h && ::IsWindow(h)) ? DarkMode::MeasureControlTextWidth(h) : 0;
    };
    auto place = [](HWND h, int x, int y, int w, int hh) {
        if (h && ::IsWindow(h))
            ::SetWindowPos(h, nullptr, x, y, w, hh, SWP_NOZORDER | SWP_NOACTIVATE);
    };
    auto hwndOf = [this](UINT id) -> HWND {
        CWnd* p = GetDlgItem(id);
        return p ? p->GetSafeHwnd() : nullptr;
    };
    auto placeChk = [&](HWND h, int x, int y, int maxW) -> int {
        if (!h || !::IsWindow(h)) return 0;
        int w = (std::min)(maxW, (std::max)(S(60), measW(h) + S(26)));
        place(h, x, y, w, chkH);
        return w;
    };
    auto placeBtn = [&](HWND h, int x, int y, int minW, int maxW, int extra = 22) -> int {
        if (!h || !::IsWindow(h)) return 0;
        int w = (std::min)(maxW, (std::max)(S(minW), measW(h) + S(extra)));
        place(h, x, y, w, btnH);
        return w;
    };

    // Deterministic top-to-bottom layout starting from scroll offset (zero cumulative drift!)
    int y = rcDlu.top - m_last_pos;

    // ------------------------------------------------------------------
    // 1. Barra de Tarefas
    // ------------------------------------------------------------------
    {
        int grpTop = y;
        int cy = grpTop + grpTopPad;

        HWND hLeftChk = hwndOf(IDC_TASKBAR_WND_ON_LEFT_CHECK);
        placeChk(hLeftChk, grpInnerL, cy, grpInnerW);
        cy += chkH + rowGap;

        HWND hMonLbl = hwndOf(IDC_DISPLAY_TO_SHOW_TASKBAR_WND_STATIC);
        HWND hMonCmb = hwndOf(IDC_DISPLAY_TO_SHOW_TASKBAR_WND_COMBO);
        HWND hDblLbl = hwndOf(IDC_DOUBLE_CLICK_ACTION_STATIC);
        HWND hDblCmb = hwndOf(IDC_DOUBLE_CLICK_COMBO);
        HWND hExeLbl = hwndOf(IDC_EXE_PATH_STATIC);
        HWND hExeEdit = hwndOf(IDC_EXE_PATH_EDIT);
        HWND hBrowse = hwndOf(IDC_BROWSE_BUTTON);
        auto measureComboW = [&](HWND hCmb, int minW, int maxW) -> int {
            int best = S(minW);
            if (hCmb && ::IsWindow(hCmb))
            {
                if (HDC hdc = ::GetDC(hCmb))
                {
                    HFONT hF = reinterpret_cast<HFONT>(::SendMessageW(hCmb, WM_GETFONT, 0, 0));
                    HGDIOBJ oldF = hF ? ::SelectObject(hdc, hF) : nullptr;
                    int cnt = static_cast<int>(::SendMessageW(hCmb, CB_GETCOUNT, 0, 0));
                    for (int i = 0; i < cnt; ++i)
                    {
                        int len = static_cast<int>(::SendMessageW(hCmb, CB_GETLBTEXTLEN, i, 0));
                        if (len > 0 && len < 256)
                        {
                            wchar_t buf[256]{};
                            ::SendMessageW(hCmb, CB_GETLBTEXT, i, reinterpret_cast<LPARAM>(buf));
                            RECT rcM{};
                            ::DrawTextW(hdc, buf, len, &rcM, DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX);
                            best = (std::max)(best, static_cast<int>(rcM.right - rcM.left) + S(34));
                        }
                    }
                    if (oldF) ::SelectObject(hdc, oldF);
                    ::ReleaseDC(hCmb, hdc);
                }
            }
            return (std::min)(maxW, best);
        };
        int sharedLblW = (std::max)({ measW(hMonLbl), measW(hDblLbl), measW(hExeLbl) }) + S(10);
        int maxLblW = (std::max)(S(120), grpInnerW - S(150));
        if (sharedLblW > maxLblW) sharedLblW = maxLblW;
        int fieldX = grpInnerL + sharedLblW + S(8);
        int maxFieldW = (std::max)(S(110), grpInnerR - fieldX);

        place(hMonLbl, grpInnerL, cy + (ctrlH - lblH) / 2, sharedLblW, lblH);
        place(hMonCmb, fieldX, cy, measureComboW(hMonCmb, 110, maxFieldW), ctrlH);
        cy += ctrlH + rowGap;

        HWND hWin11 = hwndOf(IDC_WIN11_SETTINGS_BUTTON);
        placeBtn(hWin11, grpInnerL, cy, 120, grpInnerW, 24);
        cy += btnH + rowGap;

        place(hDblLbl, grpInnerL, cy + (ctrlH - lblH) / 2, sharedLblW, lblH);
        place(hDblCmb, fieldX, cy, measureComboW(hDblCmb, 120, maxFieldW), ctrlH);
        if (m_data.double_click_action == DoubleClickAction::SEPCIFIC_APP)
        {
            cy += ctrlH + rowGap;
            int browseW = (std::min)(S(120), (std::max)(S(72), measW(hBrowse) + S(20)));
            int exeW = (std::max)(S(80), grpInnerR - fieldX - browseW - S(6));
            place(hExeLbl, grpInnerL, cy + (ctrlH - lblH) / 2, sharedLblW, lblH);
            place(hExeEdit, fieldX, cy, exeW, ctrlH);
            place(hBrowse, fieldX + exeW + S(6), cy, browseW, btnH);
            cy += btnH + grpBotPad;
        }
        else
        {
            cy += ctrlH + grpBotPad;
        }

        place(m_grp_taskbar, leftX, grpTop, totalW, cy - grpTop);
        y = cy + grpGap;
    }

    // ------------------------------------------------------------------
    // 2. Cor e Fonte (tightly wraps font, swatches, and both opacity sliders)
    // ------------------------------------------------------------------
    {
        int grpTop = y;
        int cy = grpTop + grpTopPad;

        // Row 1: Fonte: [edit] Tamanho da fonte: [edit] [Escolher Fonte...]
        HWND hFontLbl  = hwndOf(IDC_FONT_STATIC);
        HWND hFontEdit = hwndOf(IDC_FONT_NAME_EDIT1);
        HWND hSizeLbl  = hwndOf(IDC_FONT_SIZE_STATIC);
        HWND hSizeEdit = hwndOf(IDC_FONT_SIZE_EDIT1);
        HWND hSetBtn   = hwndOf(IDC_SET_FONT_BUTTON1);
        int fLblW = measW(hFontLbl) + S(6);
        int sLblW = measW(hSizeLbl) + S(6);
        int sEditW = S(50);
        int setBtnW = (std::min)(S(150), (std::max)(S(84), measW(hSetBtn) + S(22)));
        int gap = S(6);
        int editX = grpInnerL + fLblW + gap;
        int maxEditW = (std::max)(S(72), grpInnerR - editX - gap - sLblW - gap - sEditW - gap - setBtnW);
        int fEditW = (std::min)(maxEditW, (std::max)(S(90), measW(hFontEdit) + S(20)));
        int sLblX = editX + fEditW + gap;
        int sEditX = sLblX + sLblW + gap;
        int btnX = grpInnerR - setBtnW;
        if (sEditX + sEditW + gap > btnX)
            sEditX = btnX - gap - sEditW;
        if (sLblX + sLblW + gap > sEditX)
            sLblX = sEditX - gap - sLblW;

        place(hFontLbl, grpInnerL, cy + (ctrlH - lblH) / 2, fLblW, lblH);
        place(hFontEdit, editX, cy, (std::max)(S(60), sLblX - gap - editX), ctrlH);
        place(hSizeLbl, sLblX, cy + (ctrlH - lblH) / 2, sLblW, lblH);
        place(hSizeEdit, sEditX, cy, sEditW, ctrlH);
        place(hSetBtn, btnX, cy, setBtnW, btnH);
        if (hFontEdit)
        {
            CEdit* pEdit = static_cast<CEdit*>(CWnd::FromHandle(hFontEdit));
            pEdit->SetSel(0, 0);
            pEdit->SendMessage(EM_SCROLLCARET, 0, 0);
        }
        cy += btnH + rowGap + S(2);

        // Row 2 & 3: Cor do texto / Cor de fundo + swatches + checkboxes + Predefinição flush right
        HWND hTxtLbl = hwndOf(IDC_TXT_COLOR_STATIC);
        HWND hSw1 = hwndOf(IDC_TEXT_COLOR_STATIC1);
        HWND hEachChk = hwndOf(IDC_SPECIFY_EACH_ITEM_COLOR_CHECK);
        HWND hDefBtn = hwndOf(IDC_DEFAULT_STYLE_BUTTON);
        HWND hBgLbl = hwndOf(IDC_BACK_COLOR_STATIC);
        HWND hSw2 = hwndOf(IDC_TEXT_COLOR_STATIC2);
        HWND hTransChk = hwndOf(IDC_BACKGROUND_TRANSPARENT_CHECK);

        int cLblW = (std::max)(measW(hTxtLbl), measW(hBgLbl)) + S(6);
        int swX = grpInnerL + cLblW + S(6);
        int chkX = swX + swW + S(10);
        int defBtnW = (std::min)(S(136), (std::max)(S(82), measW(hDefBtn) + S(22)));
        int defBtnX = grpInnerR - defBtnW;

        place(hTxtLbl, grpInnerL, cy + (swH - lblH) / 2, cLblW, lblH);
        place(hSw1, swX, cy, swW, swH);
        placeChk(hEachChk, chkX, cy + (swH - chkH) / 2, (std::max)(S(80), defBtnX - chkX - S(6)));
        place(hDefBtn, defBtnX, cy + (swH - btnH) / 2, defBtnW, btnH);
        cy += (std::max)(swH, btnH) + rowGap;

        place(hBgLbl, grpInnerL, cy + (swH - lblH) / 2, cLblW, lblH);
        place(hSw2, swX, cy, swW, swH);
        placeChk(hTransChk, chkX, cy + (swH - chkH) / 2, (std::max)(S(80), grpInnerR - chkX));
        cy += (std::max)(swH, chkH) + rowGap + S(4);

        // Row 4 & 5: Opacidade do fundo & Opacidade das sobreposições (Barra de tarefas) — right edge strictly inside grpInnerR
        if (m_lbl_tb_bg_opacity.GetSafeHwnd() && m_slider_tb_bg_opacity.GetSafeHwnd() && m_lbl_tb_bg_opacity_val.GetSafeHwnd()
            && m_lbl_tb_tip_opacity.GetSafeHwnd() && m_slider_tb_tip_opacity.GetSafeHwnd() && m_lbl_tb_tip_opacity_val.GetSafeHwnd())
        {
            int rowH = S(22);
            int valW = S(42);
            int bgLblW = measW(m_lbl_tb_bg_opacity.GetSafeHwnd()) + S(8);
            int tipLblW = measW(m_lbl_tb_tip_opacity.GetSafeHwnd()) + S(8);
            int sharedOpW = (std::max)(bgLblW, tipLblW);
            int maxOpLblW = (std::max)(S(120), grpInnerW - S(110) - valW - S(14));
            if (sharedOpW > maxOpLblW) sharedOpW = maxOpLblW;
            int sldrX = grpInnerL + sharedOpW + S(8);
            int sldrW = (std::max)(S(90), grpInnerR - sldrX - valW - S(6));

            m_lbl_tb_bg_opacity.SetWindowPos(nullptr, grpInnerL, cy, sharedOpW, rowH, SWP_NOZORDER | SWP_NOACTIVATE);
            m_slider_tb_bg_opacity.SetWindowPos(nullptr, sldrX, cy, sldrW, rowH, SWP_NOZORDER | SWP_NOACTIVATE);
            m_lbl_tb_bg_opacity_val.SetWindowPos(nullptr, grpInnerR - valW, cy, valW, rowH, SWP_NOZORDER | SWP_NOACTIVATE);
            cy += rowH + S(4);

            m_lbl_tb_tip_opacity.SetWindowPos(nullptr, grpInnerL, cy, sharedOpW, rowH, SWP_NOZORDER | SWP_NOACTIVATE);
            m_slider_tb_tip_opacity.SetWindowPos(nullptr, sldrX, cy, sldrW, rowH, SWP_NOZORDER | SWP_NOACTIVATE);
            m_lbl_tb_tip_opacity_val.SetWindowPos(nullptr, grpInnerR - valW, cy, valW, rowH, SWP_NOZORDER | SWP_NOACTIVATE);
            cy += rowH + grpBotPad;
        }
        else
        {
            cy += grpBotPad;
        }

        place(m_grp_color, leftX, grpTop, totalW, cy - grpTop);
        y = cy + grpGap;
    }

    // ------------------------------------------------------------------
    // 3. Aparência e Layout (left ~62%) & Configurações de Unidade (right ~38%)
    // ------------------------------------------------------------------
    {
        int grpTop = y;
        int colGap = S(10);
        int rightNeedW = measW(hwndOf(IDC_HIDE_UNIT_CHECK)) + S(32) + innerPadX * 2;
        int rightW = (std::max)(S(178), (std::min)(S(260), (std::max)(rightNeedW, totalW * 38 / 100)));
        int leftW = totalW - colGap - rightW;
        int rightX = leftX + leftW + colGap;

        auto measureComboColW = [&](HWND hCmb, int minW, int maxW) -> int {
            int best = S(minW);
            if (hCmb && ::IsWindow(hCmb))
            {
                if (HDC hdc = ::GetDC(hCmb))
                {
                    HFONT hF = reinterpret_cast<HFONT>(::SendMessageW(hCmb, WM_GETFONT, 0, 0));
                    HGDIOBJ oldF = hF ? ::SelectObject(hdc, hF) : nullptr;
                    int cnt = static_cast<int>(::SendMessageW(hCmb, CB_GETCOUNT, 0, 0));
                    for (int i = 0; i < cnt; ++i)
                    {
                        int len = static_cast<int>(::SendMessageW(hCmb, CB_GETLBTEXTLEN, i, 0));
                        if (len > 0 && len < 256)
                        {
                            wchar_t buf[256]{};
                            ::SendMessageW(hCmb, CB_GETLBTEXT, i, reinterpret_cast<LPARAM>(buf));
                            RECT rcM{};
                            ::DrawTextW(hdc, buf, len, &rcM, DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX);
                            best = (std::max)(best, static_cast<int>(rcM.right - rcM.left) + S(34));
                        }
                    }
                    if (oldF) ::SelectObject(hdc, oldF);
                    ::ReleaseDC(hCmb, hdc);
                }
            }
            return (std::min)(maxW, best);
        };

        int lInL = leftX + innerPadX;
        int lInR = leftX + leftW - innerPadX;
        int lInW = lInR - lInL;

        int rInL = rightX + innerPadX;
        int rInR = rightX + rightW - innerPadX;
        int rInW = rInR - rInL;

        // Left column: Aparência e Layout
        int ly = grpTop + grpTopPad;
        HWND hOrdBtn = hwndOf(IDC_SET_ORDER_BUTTON);
        if (hOrdBtn)
        {
            CString targetLbl = LocalizedExtras::StripQuotedScope(LocalizedExtras::GetMetricOptionsMenuLabel(false)) + L"...";
            CString curLbl;
            CWnd::FromHandle(hOrdBtn)->GetWindowTextW(curLbl);
            if (curLbl != targetLbl)
                CWnd::FromHandle(hOrdBtn)->SetWindowTextW(targetLbl);
            placeBtn(hOrdBtn, lInL, ly, 120, lInW, 42);
            ly += btnH + rowGap;
        }

        placeChk(hwndOf(IDC_SPEED_SHORT_MODE_CHECK), lInL, ly, lInW); ly += chkH + S(2);
        placeChk(hwndOf(IDC_VALUE_RIGHT_ALIGN_CHECK), lInL, ly, lInW); ly += chkH + rowGap;

        // Largura dos dados de velocidade: [combo] caracteres
        {
            HWND hWLbl = hwndOf(IDC_NET_SPEED_WIDTH_STATIC);
            HWND hWCmb = hwndOf(IDC_DIGIT_NUMBER_COMBO);
            HWND hCLbl = hwndOf(IDC_CHARACTOR_STATIC);
            int cmbW = S(48);
            int charW = measW(hCLbl) + S(4);
            int wLblW = (std::min)(lInW - cmbW - charW - S(12), measW(hWLbl) + S(4));
            if (wLblW < S(60)) wLblW = S(60);
            int cx = lInL;
            place(hWLbl, cx, ly + (ctrlH - lblH) / 2, wLblW, lblH); cx += wLblW + S(6);
            place(hWCmb, cx, ly, cmbW, ctrlH); cx += cmbW + S(6);
            place(hCLbl, cx, ly + (ctrlH - lblH) / 2, (std::max)(S(30), lInR - cx), lblH);
            ly += ctrlH + rowGap;
        }

        placeChk(hwndOf(IDC_HORIZONTAL_ARRANGE_CHECK), lInL, ly, lInW); ly += chkH + S(2);
        placeChk(hwndOf(IDC_SEPARATE_VALUE_UNIT_CHECK), lInL, ly, lInW); ly += chkH + S(2);
        placeChk(hwndOf(IDC_SHOW_TOOL_TIP_CHK), lInL, ly, lInW); ly += chkH + rowGap;

        // Modo de exibição de memória: [combo] (modular width hugging widest localized item)
        {
            HWND hMemLbl = hwndOf(TXT_MEMORY_DISPLAY_MODE);
            HWND hMemCmb = hwndOf(IDC_MEMORY_DISPLAY_COMBO);
            int lblW = measW(hMemLbl) + S(6);
            int maxLbl = lInW * 55 / 100;
            if (lblW > maxLbl) lblW = maxLbl;
            int cmbX = lInL + lblW + S(6);
            int maxCmbW = (std::max)(S(88), lInR - cmbX);
            int cmbW = measureComboColW(hMemCmb, 96, maxCmbW);
            place(hMemLbl, lInL, ly + (ctrlH - lblH) / 2, lblW, lblH);
            place(hMemCmb, cmbX, ly, cmbW, ctrlH);
            ly += ctrlH + rowGap;
        }

        // Espaçamento entre itens & Margem vertical (shared label width)
        {
            HWND hSpLbl = hwndOf(IDC_ITEM_SPACING_STATIC);
            HWND hSpEdit = hwndOf(IDC_ITEM_SPACE_EDIT);
            HWND hPx0 = hwndOf(IDC_PIXELS_STATIC);
            HWND hVmLbl = hwndOf(IDC_VERTICAL_MARGIN_STATIC);
            HWND hVmEdit = hwndOf(IDC_VERTICAL_MARGIN_EDIT);
            HWND hPx1 = hwndOf(IDC_PIXELS_STATIC1);
            int editW = S(48);
            int pxW = (std::max)(measW(hPx0), measW(hPx1)) + S(6);
            int maxLblW = (std::max)(S(60), lInW - editW - pxW - S(12));
            int sharedW = (std::min)(maxLblW, (std::max)(measW(hSpLbl), measW(hVmLbl)) + S(6));
            int eX = lInL + sharedW + S(6);
            int pX = eX + editW + S(6);

            place(hSpLbl, lInL, ly + (ctrlH - lblH) / 2, sharedW, lblH);
            place(hSpEdit, eX, ly, editW, ctrlH);
            place(hPx0, pX, ly + (ctrlH - lblH) / 2, (std::max)(S(28), lInR - pX), lblH);
            ly += ctrlH + rowGap;

            place(hVmLbl, lInL, ly + (ctrlH - lblH) / 2, sharedW, lblH);
            place(hVmEdit, eX, ly, editW, ctrlH);
            place(hPx1, pX, ly + (ctrlH - lblH) / 2, (std::max)(S(28), lInR - pX), lblH);
            ly += ctrlH + grpBotPad;
        }

        // Right column: Configurações de Unidade
        int ry = grpTop + grpTopPad;
        if (m_lbl_netspeed_unit)
        {
            place(m_lbl_netspeed_unit, rInL, ry, rInW, lblH);
            ry += lblH + S(4);
        }
        placeChk(hwndOf(IDC_UNIT_BYTE_RADIO), rInL + S(2), ry, rInW - S(2)); ry += chkH + S(2);
        placeChk(hwndOf(IDC_UNIT_BIT_RADIO), rInL + S(2), ry, rInW - S(2)); ry += chkH + rowGap;

        if (m_lbl_unit_selection)
        {
            place(m_lbl_unit_selection, rInL, ry, rInW, lblH);
            ry += lblH + S(4);
        }
        place(hwndOf(IDC_UNIT_COMBO), rInL, ry, measureComboColW(hwndOf(IDC_UNIT_COMBO), 96, rInW), ctrlH); ry += ctrlH + rowGap;

        placeChk(hwndOf(IDC_HIDE_UNIT_CHECK), rInL, ry, rInW); ry += chkH + S(4);
        placeChk(hwndOf(IDC_HIDE_PERCENTAGE_CHECK), rInL, ry, rInW); ry += chkH + grpBotPad;

        int sharedBottom = (std::max)(ly, ry);
        place(m_grp_display, leftX, grpTop, leftW, sharedBottom - grpTop);
        place(m_grp_unit, rightX, grpTop, rightW, sharedBottom - grpTop);
        y = sharedBottom + grpGap;
    }

    // ------------------------------------------------------------------
    // 4. Gráfico de Uso de Recursos (strictly below Aparência e Layout — zero overlap!)
    // ------------------------------------------------------------------
    {
        int grpTop = y;
        int cy = grpTop + grpTopPad;

        HWND hShowG = hwndOf(IDC_SHOW_STATUS_BAR_CHECK);
        HWND hDash = hwndOf(IDC_SHOW_DASHED_BOX);
        int wShowG = (std::min)(grpInnerW, measW(hShowG) + S(26));
        int wDash = (std::min)(grpInnerW, measW(hDash) + S(26));
        place(hShowG, grpInnerL, cy, wShowG, chkH);
        if (wShowG + S(16) + wDash <= grpInnerW)
        {
            place(hDash, grpInnerL + wShowG + S(16), cy, wDash, chkH);
            cy += chkH + S(2);
        }
        else
        {
            cy += chkH + S(2);
            place(hDash, grpInnerL, cy, wDash, chkH);
            cy += chkH + S(2);
        }

        placeChk(hwndOf(IDC_SHOW_NET_SPEED_FIGURE_CHECK), grpInnerL, cy, grpInnerW);
        cy += chkH + rowGap;

        // Valor máximo do gráfico de velocidade: [edit] [combo MB]
        {
            HWND hMaxLbl = hwndOf(IDC_NET_SPEED_MAX_VALUE_STATIC);
            HWND hMaxEdit = hwndOf(IDC_NET_SPEED_FIGURE_MAX_VALUE_EDIT);
            HWND hMaxUnit = hwndOf(IDC_NET_SPEED_FIGURE_MAX_VALUE_UNIT_COMBO);
            int editW = S(56);
            int unitW = S(62);
            int maxLblW = (std::min)(grpInnerW - editW - unitW - S(16), measW(hMaxLbl) + S(6));
            if (maxLblW < S(80)) maxLblW = S(80);
            int cx = grpInnerL;
            place(hMaxLbl, cx, cy + (ctrlH - lblH) / 2, maxLblW, lblH); cx += maxLblW + S(6);
            place(hMaxEdit, cx, cy, editW, ctrlH); cx += editW + S(6);
            place(hMaxUnit, cx, cy, unitW, ctrlH);
            cy += ctrlH + rowGap;
        }

        // Cor do gráfico: [swatch] [x] Seguir cor do tema do Windows
        {
            HWND hClrLbl = hwndOf(IDC_USAGE_GRAPH_COLOR_STATIC);
            HWND hSw3 = hwndOf(IDC_TEXT_COLOR_STATIC3);
            HWND hFollow = hwndOf(IDC_USAGE_GRAPH_FOLLOW_SYSTEM_CHECK);
            int lblW = (std::min)(grpInnerW / 2, measW(hClrLbl) + S(6));
            int cx = grpInnerL;
            place(hClrLbl, cx, cy + (swH - lblH) / 2, lblW, lblH); cx += lblW + S(6);
            place(hSw3, cx, cy, swW, swH); cx += swW + S(12);
            placeChk(hFollow, cx, cy + (swH - chkH) / 2, (std::max)(S(80), grpInnerR - cx));
            cy += (std::max)(swH, chkH) + rowGap;
        }

        // Modo de exibição de gráfico: (o) Barras  ( ) Contínuo
        {
            HWND hModeLbl = hwndOf(IDC_GRAPH_DISPLAY_MODE_STATIC);
            HWND hBar = hwndOf(IDC_CM_GRAPH_BAR_RADIO);
            HWND hPlot = hwndOf(IDC_CM_GRAPH_PLOT_RADIO);
            int lblW = measW(hModeLbl) + S(6);
            int wBar = measW(hBar) + S(26);
            int wPlot = measW(hPlot) + S(26);
            int cx = grpInnerL;
            place(hModeLbl, cx, cy + (chkH - lblH) / 2, lblW, lblH); cx += lblW + S(10);
            if (cx + wBar + S(12) + wPlot <= grpInnerR)
            {
                place(hBar, cx, cy, wBar, chkH); cx += wBar + S(12);
                place(hPlot, cx, cy, wPlot, chkH);
            }
            else
            {
                place(hBar, cx, cy, (std::min)(wBar, grpInnerR - cx), chkH);
                cy += chkH + S(2);
                place(hPlot, cx, cy, (std::min)(wPlot, grpInnerR - cx), chkH);
            }
            cy += chkH + grpBotPad;
        }

        place(m_grp_graph, leftX, grpTop, totalW, cy - grpTop);
        y = cy + grpGap;
    }

    // ------------------------------------------------------------------
    // 5. Configurações de Renderização (wrapped note + color emoji)
    // ------------------------------------------------------------------
    {
        int grpTop = y;
        int cy = grpTop + grpTopPad;

        HWND hGdi = hwndOf(IDC_GDI_RADIO);
        HWND hD2d = hwndOf(IDC_D2D_RADIO);
        int wGdi = (std::max)(S(58), measW(hGdi) + S(26));
        int wD2d = (std::max)(S(82), measW(hD2d) + S(26));
        place(hGdi, grpInnerL, cy, wGdi, chkH);
        place(hD2d, grpInnerL + wGdi + S(16), cy, wD2d, chkH);
        cy += chkH + S(4);

        if (m_lbl_render_note && ::IsWindow(m_lbl_render_note))
        {
            CString noteTxt;
            CWnd::FromHandle(m_lbl_render_note)->GetWindowTextW(noteTxt);
            int noteH = S(36);
            if (HDC hdc = ::GetDC(m_hWnd))
            {
                HFONT hF = reinterpret_cast<HFONT>(::SendMessageW(m_lbl_render_note, WM_GETFONT, 0, 0));
                HGDIOBJ oldF = hF ? ::SelectObject(hdc, hF) : nullptr;
                RECT rcM{ 0, 0, grpInnerW, 0 };
                ::DrawTextW(hdc, noteTxt, noteTxt.GetLength(), &rcM, DT_CALCRECT | DT_WORDBREAK | DT_NOPREFIX);
                if (oldF) ::SelectObject(hdc, oldF);
                ::ReleaseDC(m_hWnd, hdc);
                noteH = (std::max)(S(20), static_cast<int>(rcM.bottom - rcM.top) + S(4));
            }
            place(m_lbl_render_note, grpInnerL, cy, grpInnerW, noteH);
            cy += noteH + rowGap;
        }

        placeChk(hwndOf(IDC_ENABLE_COLOR_EMOJI_CHECK), grpInnerL, cy, grpInnerW);
        cy += chkH + grpBotPad;

        place(m_grp_render, leftX, grpTop, totalW, cy - grpTop);
        y = cy;
    }

    m_desired_height = y + m_last_pos + S(8);
    RedrawWindow(nullptr, nullptr, RDW_ERASE | RDW_INVALIDATE | RDW_ALLCHILDREN);
}

bool CTaskBarSettingsDlg::InitializeControls()
{
    RepositionTextBasedControls({
        { CtrlTextInfo::L1, IDC_FONT_STATIC },
        { CtrlTextInfo::C0, IDC_FONT_NAME_EDIT1 },
        { CtrlTextInfo::R1, IDC_FONT_SIZE_STATIC },
        { CtrlTextInfo::R2, IDC_FONT_SIZE_EDIT1 },
        { CtrlTextInfo::R3, IDC_SET_FONT_BUTTON1, CtrlTextInfo::W16 }
    });
    RepositionTextBasedControls({
        { CtrlTextInfo::L2, IDC_TXT_COLOR_STATIC },
        { CtrlTextInfo::L1, IDC_TEXT_COLOR_STATIC1 },
        { CtrlTextInfo::C0, IDC_SPECIFY_EACH_ITEM_COLOR_CHECK, CtrlTextInfo::W16 },
        { CtrlTextInfo::R1, IDC_DEFAULT_STYLE_BUTTON, CtrlTextInfo::W16 },
        { CtrlTextInfo::L2, IDC_BACK_COLOR_STATIC },
        { CtrlTextInfo::L1, IDC_TEXT_COLOR_STATIC2 },
        { CtrlTextInfo::C0, IDC_BACKGROUND_TRANSPARENT_CHECK, CtrlTextInfo::W16 }
    });
    RepositionTextBasedControls({
        { CtrlTextInfo::L4, IDC_NET_SPEED_WIDTH_STATIC },
        { CtrlTextInfo::L3, IDC_DIGIT_NUMBER_COMBO },
        { CtrlTextInfo::L2, IDC_CHARACTOR_STATIC }
    });
    RepositionTextBasedControls({
        { CtrlTextInfo::L1, TXT_MEMORY_DISPLAY_MODE },
        { CtrlTextInfo::C0, IDC_MEMORY_DISPLAY_COMBO }
    });
    RepositionTextBasedControls({
        { CtrlTextInfo::L4, IDC_ITEM_SPACING_STATIC },
        { CtrlTextInfo::L3, IDC_ITEM_SPACE_EDIT },
        { CtrlTextInfo::L2, IDC_PIXELS_STATIC },
        { CtrlTextInfo::L4, IDC_VERTICAL_MARGIN_STATIC },
        { CtrlTextInfo::L3, IDC_VERTICAL_MARGIN_EDIT },
        { CtrlTextInfo::L2, IDC_PIXELS_STATIC1 }
    });
    RepositionTextBasedControls({
        { CtrlTextInfo::L1, IDC_DISPLAY_TO_SHOW_TASKBAR_WND_STATIC },
        { CtrlTextInfo::C0, IDC_DISPLAY_TO_SHOW_TASKBAR_WND_COMBO }
    });
    RepositionTextBasedControls({
        { CtrlTextInfo::L4, IDC_WIN11_SETTINGS_BUTTON, CtrlTextInfo::W16 }
    });
    RepositionTextBasedControls({
        { CtrlTextInfo::L1, IDC_DOUBLE_CLICK_ACTION_STATIC },
        { CtrlTextInfo::C0, IDC_DOUBLE_CLICK_COMBO },
        { CtrlTextInfo::L1, IDC_EXE_PATH_STATIC },
        { CtrlTextInfo::C0, IDC_EXE_PATH_EDIT },
        { CtrlTextInfo::R1, IDC_BROWSE_BUTTON }
    });
    RepositionTextBasedControls({
    { CtrlTextInfo::L4, IDC_NET_SPEED_MAX_VALUE_STATIC },
    { CtrlTextInfo::L3, IDC_NET_SPEED_FIGURE_MAX_VALUE_EDIT },
    { CtrlTextInfo::L2, IDC_NET_SPEED_FIGURE_MAX_VALUE_UNIT_COMBO }
        });
    RepositionTextBasedControls({
        { CtrlTextInfo::L2, IDC_USAGE_GRAPH_COLOR_STATIC },
        { CtrlTextInfo::L1, IDC_TEXT_COLOR_STATIC3 },
        { CtrlTextInfo::C0, IDC_USAGE_GRAPH_FOLLOW_SYSTEM_CHECK, CtrlTextInfo::W16 }
        });
    RepositionTextBasedControls({
        { CtrlTextInfo::L4, IDC_GRAPH_DISPLAY_MODE_STATIC },
        { CtrlTextInfo::L3, IDC_CM_GRAPH_BAR_RADIO, CtrlTextInfo::W16 },
        { CtrlTextInfo::L2, IDC_CM_GRAPH_PLOT_RADIO, CtrlTextInfo::W16 }
        });
    AlignTaskbarCombos(this);

    return true;
}

void CTaskBarSettingsDlg::DoDataExchange(CDataExchange* pDX)
{
    DDX_Control(pDX, IDC_TEXT_COLOR_STATIC1, m_text_color_static);
    DDX_Control(pDX, IDC_TEXT_COLOR_STATIC2, m_back_color_static);
    DDX_Control(pDX, IDC_TEXT_COLOR_STATIC3, m_status_bar_color_static);
    CTabDlg::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_UNIT_COMBO, m_unit_combo);
    DDX_Control(pDX, IDC_HIDE_UNIT_CHECK, m_hide_unit_chk);
    DDX_Control(pDX, IDC_FONT_SIZE_EDIT1, m_font_size_edit);
    DDX_Control(pDX, IDC_DOUBLE_CLICK_COMBO, m_double_click_combo);
    DDX_Control(pDX, IDC_DIGIT_NUMBER_COMBO, m_digit_number_combo);
    //DDX_Control(pDX, IDC_TRANSPARENT_COLOR_STATIC, m_trans_color_static);
    DDX_Control(pDX, IDC_BACKGROUND_TRANSPARENT_CHECK, m_background_transparent_chk);
    DDX_Control(pDX, IDC_MEMORY_DISPLAY_COMBO, m_memory_display_combo);
    DDX_Control(pDX, IDC_ITEM_SPACE_EDIT, m_item_space_edit);
    DDX_Control(pDX, IDC_VERTICAL_MARGIN_EDIT, m_vertical_margin_edit);
    DDX_Control(pDX, IDC_NET_SPEED_FIGURE_MAX_VALUE_EDIT, m_net_speed_figure_max_val_edit);
    DDX_Control(pDX, IDC_NET_SPEED_FIGURE_MAX_VALUE_UNIT_COMBO, m_net_speed_figure_max_val_unit_combo);
    DDX_Control(pDX, IDC_DISPLAY_TO_SHOW_TASKBAR_WND_COMBO, m_displays_combo);
}


BEGIN_MESSAGE_MAP(CTaskBarSettingsDlg, CTabDlg)
    ON_BN_CLICKED(IDC_SET_FONT_BUTTON1, &CTaskBarSettingsDlg::OnBnClickedSetFontButton1)
    ON_BN_CLICKED(IDC_TASKBAR_WND_ON_LEFT_CHECK, &CTaskBarSettingsDlg::OnBnClickedTaskbarWndOnLeftCheck)
    ON_BN_CLICKED(IDC_SPEED_SHORT_MODE_CHECK, &CTaskBarSettingsDlg::OnBnClickedSpeedShortModeCheck)
    ON_CBN_SELCHANGE(IDC_UNIT_COMBO, &CTaskBarSettingsDlg::OnCbnSelchangeUnitCombo)
    ON_BN_CLICKED(IDC_HIDE_UNIT_CHECK, &CTaskBarSettingsDlg::OnBnClickedHideUnitCheck)
    ON_BN_CLICKED(IDC_VALUE_RIGHT_ALIGN_CHECK, &CTaskBarSettingsDlg::OnBnClickedValueRightAlignCheck)
    ON_BN_CLICKED(IDC_HIDE_PERCENTAGE_CHECK, &CTaskBarSettingsDlg::OnBnClickedHidePercentageCheck)
    ON_MESSAGE(WM_STATIC_CLICKED, &CTaskBarSettingsDlg::OnStaticClicked)
    ON_BN_CLICKED(IDC_SPECIFY_EACH_ITEM_COLOR_CHECK, &CTaskBarSettingsDlg::OnBnClickedSpecifyEachItemColorCheck)
    ON_CBN_SELCHANGE(IDC_DOUBLE_CLICK_COMBO, &CTaskBarSettingsDlg::OnCbnSelchangeDoubleClickCombo)
    ON_CBN_CLOSEUP(IDC_DOUBLE_CLICK_COMBO, &CTaskBarSettingsDlg::OnCbnCloseupDoubleClickCombo)
    ON_BN_CLICKED(IDC_HORIZONTAL_ARRANGE_CHECK, &CTaskBarSettingsDlg::OnBnClickedHorizontalArrangeCheck)
    ON_BN_CLICKED(IDC_SHOW_STATUS_BAR_CHECK, &CTaskBarSettingsDlg::OnBnClickedShowStatusBarCheck)
    ON_BN_CLICKED(IDC_SEPARATE_VALUE_UNIT_CHECK, &CTaskBarSettingsDlg::OnBnClickedSeparateValueUnitCheck)
    ON_BN_CLICKED(IDC_UNIT_BYTE_RADIO, &CTaskBarSettingsDlg::OnBnClickedUnitByteRadio)
    ON_BN_CLICKED(IDC_UNIT_BIT_RADIO, &CTaskBarSettingsDlg::OnBnClickedUnitBitRadio)
    ON_BN_CLICKED(IDC_SHOW_TOOL_TIP_CHK, &CTaskBarSettingsDlg::OnBnClickedShowToolTipChk)
    ON_BN_CLICKED(IDC_DEFAULT_STYLE_BUTTON, &CTaskBarSettingsDlg::OnBnClickedDefaultStyleButton)
    ON_WM_DESTROY()
    ON_BN_CLICKED(IDC_BROWSE_BUTTON, &CTaskBarSettingsDlg::OnBnClickedBrowseButton)
    ON_BN_CLICKED(IDC_CM_GRAPH_BAR_RADIO, &CTaskBarSettingsDlg::OnBnClickedCMGraphBarRadio)
    ON_BN_CLICKED(IDC_CM_GRAPH_PLOT_RADIO, &CTaskBarSettingsDlg::OnBnClickedCMGraphPLOTRadio)
    ON_BN_CLICKED(IDC_BACKGROUND_TRANSPARENT_CHECK, &CTaskBarSettingsDlg::OnBnClickedBackgroundTransparentCheck)
    ON_BN_CLICKED(IDC_DISPLAY_TEXT_SETTING_BUTTON, &CTaskBarSettingsDlg::OnBnClickedDisplayTextSettingButton)
    ON_CBN_SELCHANGE(IDC_MEMORY_DISPLAY_COMBO, &CTaskBarSettingsDlg::OnCbnSelchangeMemoryDisplayCombo)
    ON_BN_CLICKED(IDC_SHOW_DASHED_BOX, &CTaskBarSettingsDlg::OnBnClickedShowDashedBox)
    ON_BN_CLICKED(IDC_SET_ORDER_BUTTON, &CTaskBarSettingsDlg::OnBnClickedSetOrderButton)
    ON_EN_CHANGE(IDC_ITEM_SPACE_EDIT, &CTaskBarSettingsDlg::OnEnChangeItemSpaceEdit)
    ON_EN_CHANGE(IDC_VERTICAL_MARGIN_EDIT, &CTaskBarSettingsDlg::OnEnChangeVerticalMarginEdit)
    ON_BN_CLICKED(IDC_SHOW_NET_SPEED_FIGURE_CHECK, &CTaskBarSettingsDlg::OnBnClickedShowNetSpeedFigureCheck)
    ON_CBN_SELCHANGE(IDC_NET_SPEED_FIGURE_MAX_VALUE_UNIT_COMBO, &CTaskBarSettingsDlg::OnCbnSelchangeNetSpeedFigureMaxValueUnitCombo)
    ON_EN_CHANGE(IDC_NET_SPEED_FIGURE_MAX_VALUE_EDIT, &CTaskBarSettingsDlg::OnEnChangeNetSpeedFigureMaxValueEdit)
    ON_BN_CLICKED(IDC_GDI_RADIO, &CTaskBarSettingsDlg::OnBnClickedGdiRadio)
    ON_BN_CLICKED(IDC_D2D_RADIO, &CTaskBarSettingsDlg::OnBnClickedD2dRadio)
    ON_BN_CLICKED(IDC_ENABLE_COLOR_EMOJI_CHECK, &CTaskBarSettingsDlg::OnBnClickedEnableColorEmojiCheck)
    ON_CBN_SELCHANGE(IDC_DIGIT_NUMBER_COMBO, &CTaskBarSettingsDlg::OnCbnSelchangeDigitNumberCombo)
    ON_BN_CLICKED(IDC_WIN11_SETTINGS_BUTTON, &CTaskBarSettingsDlg::OnBnClickedWin11SettingsButton)
    ON_BN_CLICKED(IDC_TASKBAR_WND_IN_SECONDARY_DISPLAY_CHECK, &CTaskBarSettingsDlg::OnBnClickedTaskbarWndInSecondaryDisplayCheck)
    ON_CBN_SELCHANGE(IDC_DISPLAY_TO_SHOW_TASKBAR_WND_COMBO, &CTaskBarSettingsDlg::OnCbnSelchangeDisplayToShowTaskbarWndCombo)
    ON_WM_HSCROLL()
    ON_BN_CLICKED(IDC_USAGE_GRAPH_FOLLOW_SYSTEM_CHECK, &CTaskBarSettingsDlg::OnBnClickedUsageGraphFollowSystemCheck)
    ON_EN_CHANGE(IDC_FONT_SIZE_EDIT1, &CTaskBarSettingsDlg::OnEnChangeFontSizeEdit1)
END_MESSAGE_MAP()


// CTaskBarSettingsDlg message handlers


BOOL CTaskBarSettingsDlg::OnInitDialog()
{
    CTabDlg::OnInitDialog();

    // TODO:  Add extra initialization here

    theApp.m_taskbar_default_style.LoadConfig();

    //Initialize states of all controls
    SetDlgItemText(IDC_FONT_NAME_EDIT1, m_data.font.name);
    if (CEdit* pEdit = static_cast<CEdit*>(GetDlgItem(IDC_FONT_NAME_EDIT1)))
        pEdit->SetSel(0, 0);
    //wchar_t buff[16];
    //swprintf_s(buff, L"%d", m_data.font_size);
    //SetDlgItemText(IDC_FONT_SIZE_EDIT1, buff);
    m_font_size_edit.SetRange(MIN_FONT_SIZE, MAX_TASKBAR_FONT_SIZE);
    m_font_size_edit.SetValue(m_data.font.size);

    //SetDlgItemText(IDC_UPLOAD_EDIT1, m_data.disp_str.Get(TDI_UP).c_str());
    //SetDlgItemText(IDC_DOWNLOAD_EDIT1, m_data.disp_str.Get(TDI_DOWN).c_str());
    //SetDlgItemText(IDC_CPU_EDIT1, m_data.disp_str.Get(TDI_CPU).c_str());
    //SetDlgItemText(IDC_MEMORY_EDIT1, m_data.disp_str.Get(TDI_MEMORY).c_str());

    //((CButton*)GetDlgItem(IDC_SWITCH_UP_DOWN_CHECK1))->SetCheck(m_data.swap_up_down);
    ((CButton*)GetDlgItem(IDC_TASKBAR_WND_ON_LEFT_CHECK))->SetCheck(m_data.tbar_wnd_on_left);
    ((CButton*)GetDlgItem(IDC_SPEED_SHORT_MODE_CHECK))->SetCheck(m_data.speed_short_mode);
    ((CButton*)GetDlgItem(IDC_VALUE_RIGHT_ALIGN_CHECK))->SetCheck(m_data.value_right_align);
    ((CButton*)GetDlgItem(IDC_HORIZONTAL_ARRANGE_CHECK))->SetCheck(m_data.horizontal_arrange);
    ((CButton*)GetDlgItem(IDC_SHOW_STATUS_BAR_CHECK))->SetCheck(m_data.show_status_bar);
    ((CButton*)GetDlgItem(IDC_SEPARATE_VALUE_UNIT_CHECK))->SetCheck(m_data.separate_value_unit_with_space);
    ((CButton*)GetDlgItem(IDC_SHOW_TOOL_TIP_CHK))->SetCheck(m_data.show_tool_tip);

    CheckDlgButton(IDC_TASKBAR_WND_IN_SECONDARY_DISPLAY_CHECK, m_data.show_taskbar_wnd_in_secondary_display);

    m_text_color_static.SetLinkCursor();
    m_back_color_static.SetLinkCursor();
    //m_trans_color_static.SetLinkCursor();
    m_status_bar_color_static.SetLinkCursor();
    DrawStaticColor();

#ifdef COMPILE_FOR_WINXP
    m_background_transparent_chk.EnableWindow(FALSE);
#endif // COMPILE_FOR_WINXP

    if (theApp.m_win_version.IsWindows7())
        m_background_transparent_chk.EnableWindow(FALSE);

    m_toolTip.Create(this);
    DarkMode::ApplyToTooltip(m_toolTip.GetSafeHwnd());
    m_toolTip.SetMaxTipWidth(theApp.DPI(320));

    // Create independent Taskbar hover-tooltip opacity slider inside "Unit Settings" lower area
    {
        CRect rcZ(0, 0, 10, 10);
        CFont* pF = GetFont();
        auto tipTx = LocalizedExtras::GetTooltipOpacityTexts();
        m_lbl_tb_tip_opacity.Create(tipTx.lbl_taskbar, WS_CHILD | WS_VISIBLE | SS_LEFT | SS_CENTERIMAGE, rcZ, this, IDC_TB_TIP_OPACITY_LBL);
        m_slider_tb_tip_opacity.Create(WS_CHILD | WS_VISIBLE | WS_TABSTOP | TBS_HORZ | TBS_NOTICKS, rcZ, this, IDC_TB_TIP_OPACITY_SLDR);
        m_lbl_tb_tip_opacity_val.Create(L"", WS_CHILD | WS_VISIBLE | SS_RIGHT | SS_CENTERIMAGE, rcZ, this, IDC_TB_TIP_OPACITY_VAL);
        m_slider_tb_tip_opacity.SetRange(10, 100, FALSE);
        if (pF)
        {
            m_lbl_tb_tip_opacity.SetFont(pF);
            m_lbl_tb_tip_opacity_val.SetFont(pF);
        }
        DarkMode::ApplyToControl(m_slider_tb_tip_opacity.GetSafeHwnd());
        int pct = (std::max)(10, (std::min)(100, theApp.m_taskbar_data.tooltip_opacity));
        m_updating_tb_tip_opacity = true;
        m_slider_tb_tip_opacity.SetPos(pct);
        wchar_t b[16]{};
        swprintf_s(b, L"%d%%", pct);
        m_lbl_tb_tip_opacity_val.SetWindowTextW(b);
        m_updating_tb_tip_opacity = false;
    }
    // Create Taskbar background opacity slider (0..100%) stacked cleanly below "Cor de fundo:" in "Cor e Fonte"
    {
        CRect rcZ(0, 0, 0, 0);
        CFont* pF = GetFont();
        auto bgTx = LocalizedExtras::GetTaskbarBackOpacityTexts();
        std::wstring bgFullLbl = bgTx.lbl_menu;
        if (!bgFullLbl.empty() && bgFullLbl.back() != L':' && bgFullLbl.back() != L'\xFF1A')
            bgFullLbl.push_back(L':');
        m_sep_tb_bg_opacity.Create(L"", WS_CHILD, rcZ, this, IDC_TB_BG_OPACITY_SEP);
        m_lbl_tb_bg_opacity.Create(bgFullLbl.c_str(), WS_CHILD | WS_VISIBLE | SS_LEFT | SS_CENTERIMAGE, rcZ, this, IDC_TB_BG_OPACITY_LBL);
        m_slider_tb_bg_opacity.Create(WS_CHILD | WS_VISIBLE | WS_TABSTOP | TBS_HORZ | TBS_NOTICKS, rcZ, this, IDC_TB_BG_OPACITY_SLDR);
        m_lbl_tb_bg_opacity_val.Create(L"", WS_CHILD | WS_VISIBLE | SS_RIGHT | SS_CENTERIMAGE, rcZ, this, IDC_TB_BG_OPACITY_VAL);
        m_slider_tb_bg_opacity.SetRange(0, 100, FALSE);
        if (pF)
        {
            m_lbl_tb_bg_opacity.SetFont(pF);
            m_lbl_tb_bg_opacity_val.SetFont(pF);
        }
        ::SetWindowSubclass(m_sep_tb_bg_opacity.GetSafeHwnd(), DarkMode::DarkDividerSubclassProc, 0x77C2, 0);
        DarkMode::ApplyToControl(m_slider_tb_bg_opacity.GetSafeHwnd());
        int bgPct = (std::max)(0, (std::min)(100, theApp.m_taskbar_data.back_opacity));
        m_updating_tb_tip_opacity = true;
        m_slider_tb_bg_opacity.SetPos(bgPct);
        wchar_t b[16]{};
        swprintf_s(b, L"%d%%", bgPct);
        m_lbl_tb_bg_opacity_val.SetWindowTextW(b);
        m_updating_tb_tip_opacity = false;
    }
    m_toolTip.AddTool(GetDlgItem(IDC_SPEED_SHORT_MODE_CHECK), CCommon::LoadText(IDS_SPEED_SHORT_MODE_TIP));
    m_toolTip.AddTool(GetDlgItem(IDC_SHOW_STATUS_BAR_CHECK), CCommon::LoadText(IDS_SHOW_RESOURCE_USAGE_GRAPH_TIP));
    m_toolTip.AddTool(GetDlgItem(IDC_SHOW_NET_SPEED_FIGURE_CHECK), CCommon::LoadText(IDS_SHOW_NET_SPEED_GRAPH_TIP));
    {
        auto tips = LocalizedExtras::GetUiTips();
        auto addTip = [&](CWnd* pW, const wchar_t* txt) {
            if (pW && ::IsWindow(pW->GetSafeHwnd())) m_toolTip.AddTool(pW, txt);
        };
        addTip(GetDlgItem(IDC_SET_FONT_BUTTON1), tips.tb_font);
        addTip(GetDlgItem(IDC_FONT_SIZE_EDIT1), tips.tb_font_sz);
        addTip(GetDlgItem(IDC_SET_ORDER_BUTTON), tips.tb_items);
        addTip(GetDlgItem(IDC_WIN11_SETTINGS_BUTTON), tips.tb_win11);
        addTip(GetDlgItem(IDC_HORIZONTAL_ARRANGE_CHECK), tips.tb_horiz);
        auto tipTx = LocalizedExtras::GetTooltipOpacityTexts();
        addTip(&m_lbl_tb_tip_opacity, tipTx.tip_taskbar);
        addTip(&m_slider_tb_tip_opacity, tipTx.tip_taskbar);
        auto bgTx = LocalizedExtras::GetTaskbarBackOpacityTexts();
        addTip(&m_lbl_tb_bg_opacity, bgTx.tip);
        addTip(&m_slider_tb_bg_opacity, bgTx.tip);
    }


    if (m_data.unit_byte)
        ((CButton*)GetDlgItem(IDC_UNIT_BYTE_RADIO))->SetCheck(TRUE);
    else
        ((CButton*)GetDlgItem(IDC_UNIT_BIT_RADIO))->SetCheck(TRUE);

    IniUnitCombo();

    m_hide_unit_chk.SetCheck(m_data.hide_unit);
    if (m_data.speed_unit == SpeedUnit::AUTO)
    {
        m_hide_unit_chk.SetCheck(FALSE);
        m_data.hide_unit = false;
        m_hide_unit_chk.EnableWindow(FALSE);
    }
    ((CButton*)GetDlgItem(IDC_HIDE_PERCENTAGE_CHECK))->SetCheck(m_data.hide_percent);
    ((CButton*)GetDlgItem(IDC_SPECIFY_EACH_ITEM_COLOR_CHECK))->SetCheck(m_data.specify_each_item_color);
    m_background_transparent_chk.SetCheck(m_data.IsTaskbarTransparent());
    m_data.auto_adapt_light_theme = false;
    m_data.auto_set_background_color = false;

    m_double_click_combo.AddString(CCommon::LoadText(IDS_OPEN_CONNECTION_DETIAL));
    m_double_click_combo.AddString(CCommon::LoadText(IDS_OPEN_HISTORICAL_TRAFFIC));
    m_double_click_combo.AddString(CCommon::LoadText(IDS_SHOW_HIDE_CPU_MEMORY));
    m_double_click_combo.AddString(CCommon::LoadText(IDS_OPEN_OPTION_SETTINGS));
    m_double_click_combo.AddString(CCommon::LoadText(IDS_OPEN_TASK_MANAGER));
    m_double_click_combo.AddString(CCommon::LoadText(IDS_SPECIFIC_APP));
    m_double_click_combo.AddString(CCommon::LoadText(IDS_NONE));
    m_double_click_combo.SetCurSel(static_cast<int>(m_data.double_click_action));

    m_digit_number_combo.AddString(_T("3"));
    m_digit_number_combo.AddString(_T("4"));
    m_digit_number_combo.AddString(_T("5"));
    m_digit_number_combo.AddString(_T("6"));
    m_digit_number_combo.AddString(_T("7"));
    m_digit_number_combo.SetCurSel(m_data.digits_number - 3);

    SetDlgItemText(IDC_EXE_PATH_EDIT, m_data.double_click_exe.c_str());

    //m_default_style_menu.LoadMenu(IDR_TASKBAR_STYLE_MENU);

    if (m_data.cm_graph_type)
        CheckDlgButton(IDC_CM_GRAPH_PLOT_RADIO, TRUE);
    else
        CheckDlgButton(IDC_CM_GRAPH_BAR_RADIO, TRUE);
    CheckDlgButton(IDC_SHOW_DASHED_BOX, m_data.show_graph_dashed_box);
    CheckDlgButton(IDC_USAGE_GRAPH_FOLLOW_SYSTEM_CHECK, m_data.graph_color_following_system);

    m_item_space_edit.SetRange(0, 32);
    m_item_space_edit.SetValue(m_data.item_space);
    CTaskBarDlg* taskbar_dlg{ CMetricsMonitorDlg::Instance()->GetTaskbarWindow() };
    m_vertical_margin_edit.SetRange(-10, 10);
    m_vertical_margin_edit.SetValue(m_data.vertical_margin);
    if (taskbar_dlg != nullptr)
        m_vertical_margin_edit.EnableWindow(taskbar_dlg->IsTasksbarOnTopOrBottom());

    //Initialize memory display mode dropdown list
    m_memory_display_combo.AddString(CCommon::LoadText(IDS_USAGE_PERCENTAGE));
    m_memory_display_combo.AddString(CCommon::LoadText(IDS_MEMORY_USED));
    m_memory_display_combo.AddString(CCommon::LoadText(IDS_MEMORY_AVAILABLE));
    m_memory_display_combo.SetCurSel(static_cast<int>(m_data.memory_display));

    CheckDlgButton(IDC_SHOW_NET_SPEED_FIGURE_CHECK, m_data.show_netspeed_figure);
    m_net_speed_figure_max_val_edit.SetRange(1, 1024);
    m_net_speed_figure_max_val_edit.SetValue(m_data.netspeed_figure_max_value);
    m_net_speed_figure_max_val_unit_combo.AddString(_T("KB"));
    m_net_speed_figure_max_val_unit_combo.AddString(_T("MB"));
    m_net_speed_figure_max_val_unit_combo.SetCurSel(m_data.netspeed_figure_max_value_unit);

    if (CWnd* pTxtBtn = GetDlgItem(IDC_DISPLAY_TEXT_SETTING_BUTTON))
    {
        pTxtBtn->ShowWindow(SW_HIDE);
        pTxtBtn->EnableWindow(FALSE);
        pTxtBtn->ModifyStyle(WS_TABSTOP, 0);
    }
    if (CButton* pOrdBtn = static_cast<CButton*>(GetDlgItem(IDC_SET_ORDER_BUTTON)))
    {
        pOrdBtn->SetWindowTextW(LocalizedExtras::StripQuotedScope(LocalizedExtras::GetMetricOptionsMenuLabel(false)) + L"...");
        pOrdBtn->SetIcon(theApp.GetMenuIcon(IDI_ITEM));
    }

    //Initialize the "Presets" menu
    m_default_style_menu.CreatePopupMenu();
    m_modify_default_style_menu.CreatePopupMenu();
    for (int i{ 0 }; i < TASKBAR_DEFAULT_STYLE_NUM; i++)
    {
        CString item_name;
        item_name.Format(_T("%s %d"), CCommon::LoadText(IDS_PRESET).GetString(), i + 1);
        m_default_style_menu.AppendMenu(MF_STRING | MF_ENABLED, ID_DEFAULT_STYLE1 + i, item_name);
        m_modify_default_style_menu.AppendMenu(MF_STRING | MF_ENABLED, ID_MODIFY_DEFAULT_STYLE1 + i, item_name);
    }
    m_default_style_menu.AppendMenu(MF_SEPARATOR);
    m_default_style_menu.AppendMenu(MF_POPUP | MF_STRING, reinterpret_cast<UINT_PTR>(m_modify_default_style_menu.m_hMenu), CCommon::LoadText(IDS_MODIFY_PRESET));

    //Get number of secondary monitors
    std::vector<HWND> secondary_displays;
    CTaskbarHelper::GetAllSecondaryDisplayTaskbar(secondary_displays);
    //Initialize the "Monitor for taskbar window" dropdown list
    m_displays_combo.AddString(CCommon::LoadText(IDS_PRIMARY_DISPLAY));
    for (size_t i = 0; i < secondary_displays.size(); i++)
    {
        m_displays_combo.AddString(CCommon::LoadTextFormat(IDS_SECONDARY_DISPLAY, { i + 1 }));
    }
    if (!m_data.show_taskbar_wnd_in_secondary_display)
    {
        m_displays_combo.SetCurSel(0);
    }
    else
    {
        int combo_index = m_data.secondary_display_index + 1;
        int combo_item_count = m_displays_combo.GetCount();
        if (combo_index >= combo_item_count)
            combo_index = combo_item_count - 1;
        m_displays_combo.SetCurSel(combo_index);
    }

    //Set whether to disable D2D
    if (!CTaskBarDlgDrawCommonSupport::CheckSupport())
    {
        m_data.disable_d2d = true;
        //Disable option when unsupported
        EnableDlgCtrl(IDC_D2D_RADIO, false);
    }

    if (m_data.disable_d2d)
        CheckDlgButton(IDC_GDI_RADIO, true);
    else
        CheckDlgButton(IDC_D2D_RADIO, true);

    CheckDlgButton(IDC_ENABLE_COLOR_EMOJI_CHECK, m_data.enable_colorful_emoji);

    EnableControl();
    PostResizeLayout();

    return TRUE;  // return TRUE unless you set the focus to a control
                  // Exception: OCX property pages should return FALSE
}


void CTaskBarSettingsDlg::OnBnClickedSetFontButton1()
{
    std::wstring suffix = LocalizedExtras::GetScopeName(false);
    CDarkFontDlg::OpenOrFocus(L"FontDlg_Taskbar", m_data.font, MIN_FONT_SIZE, MAX_TASKBAR_FONT_SIZE, suffix,
        [](const FontInfo& picked) {
            theApp.m_taskbar_data.font = picked;
            HWND hOpt = CBaseDialog::GetUniqueHandel(_T("OptionsDlg"));
            if (hOpt != NULL && ::IsWindow(hOpt))
            {
                if (COptionsDlg* pOpt = dynamic_cast<COptionsDlg*>(CWnd::FromHandlePermanent(hOpt)))
                {
                    auto& tab = pOpt->m_tab2_dlg;
                    tab.m_data.font = picked;
                    tab.SetDlgItemText(IDC_FONT_NAME_EDIT1, picked.name);
                    if (CEdit* pEdit = static_cast<CEdit*>(tab.GetDlgItem(IDC_FONT_NAME_EDIT1)))
                        pEdit->SetSel(0, 0);
                    wchar_t buff[16]{};
                    swprintf_s(buff, L"%d", picked.size);
                    tab.SetDlgItemText(IDC_FONT_SIZE_EDIT1, buff);
                    tab.PostResizeLayout();
                    pOpt->SnapshotSavedData();
                }
            }
            if (CMetricsMonitorDlg* pMain = CMetricsMonitorDlg::Instance())
            {
                if (pMain->GetTaskbarWindow())
                {
                    pMain->GetTaskbarWindow()->SetTextFont();
                    pMain->GetTaskbarWindow()->WidthChanged();
                }
            }
            theApp.SaveConfig();
        });
}


void CTaskBarSettingsDlg::OnBnClickedTaskbarWndOnLeftCheck()
{
    // TODO: Add control notification handler code here
    m_data.tbar_wnd_on_left = (((CButton*)GetDlgItem(IDC_TASKBAR_WND_ON_LEFT_CHECK))->GetCheck() != 0);
    EnableControl();
}


void CTaskBarSettingsDlg::OnBnClickedSpeedShortModeCheck()
{
    // TODO: Add control notification handler code here
    m_data.speed_short_mode = (((CButton*)GetDlgItem(IDC_SPEED_SHORT_MODE_CHECK))->GetCheck() != 0);
}


BOOL CTaskBarSettingsDlg::PreTranslateMessage(MSG* pMsg)
{
    // TODO: Add specialized code here and/or call the base class
    if (pMsg->message == WM_MOUSEMOVE)
        m_toolTip.RelayEvent(pMsg);

    return CTabDlg::PreTranslateMessage(pMsg);
}


void CTaskBarSettingsDlg::OnCbnSelchangeUnitCombo()
{
    // TODO: Add control notification handler code here
    m_data.speed_unit = static_cast<SpeedUnit>(m_unit_combo.GetCurSel());
    if (m_data.speed_unit == SpeedUnit::AUTO)
    {
        m_hide_unit_chk.SetCheck(FALSE);
        m_data.hide_unit = false;
        m_hide_unit_chk.EnableWindow(FALSE);
    }
    else
    {
        m_hide_unit_chk.EnableWindow(TRUE);
    }
}


void CTaskBarSettingsDlg::OnBnClickedHideUnitCheck()
{
    // TODO: Add control notification handler code here
    m_data.hide_unit = (m_hide_unit_chk.GetCheck() != 0);
}


void CTaskBarSettingsDlg::OnOK()
{
    // TODO: Add specialized code here and/or call the base class
    //Get font settings
    int font_size;
    font_size = m_font_size_edit.GetValue();
    if (font_size > MAX_TASKBAR_FONT_SIZE || font_size < MIN_FONT_SIZE)
    {
        CString info;
        info.Format(CCommon::LoadText(IDS_FONT_SIZE_WARNING), MIN_FONT_SIZE, MAX_TASKBAR_FONT_SIZE);
        CCommon::MessageBoxDark(m_hWnd, info, APP_NAME, MB_OK | MB_ICONWARNING);
    }
    else
    {
        m_data.font.size = font_size;
    }
    GetDlgItemText(IDC_FONT_NAME_EDIT1, m_data.font.name);

    bool is_taskbar_transparent_checked = (m_background_transparent_chk.GetCheck() != 0);
    m_data.SetTaskabrTransparent(is_taskbar_transparent_checked);

    SaveColorSettingToDefaultStyle();

    CTabDlg::OnOK();
}


void CTaskBarSettingsDlg::SaveColorSettingToDefaultStyle()
{
    //When auto-adaptation to Windows 10 dark/light mode is enabled, automatically save the current config to the corresponding preset
    if (theApp.m_taskbar_data.auto_save_taskbar_color_settings_to_preset && m_data.auto_adapt_light_theme && IsStyleModified())
    {
        int default_style_saved{ CWindowsSettingHelper::IsWindows10LightTheme() ? m_data.light_default_style : m_data.dark_default_style };
        ModifyDefaultStyle(default_style_saved);
    }
}

void CTaskBarSettingsDlg::OnBnClickedValueRightAlignCheck()
{
    // TODO: Add control notification handler code here
    m_data.value_right_align = (((CButton*)GetDlgItem(IDC_VALUE_RIGHT_ALIGN_CHECK))->GetCheck() != 0);
}


void CTaskBarSettingsDlg::OnBnClickedHidePercentageCheck()
{
    // TODO: Add control notification handler code here
    m_data.hide_percent = (((CButton*)GetDlgItem(IDC_HIDE_PERCENTAGE_CHECK))->GetCheck() != 0);
}


afx_msg LRESULT CTaskBarSettingsDlg::OnStaticClicked(WPARAM wParam, LPARAM lParam)
{
    switch (::GetDlgCtrlID(((CWnd*)wParam)->m_hWnd))
    {
    case IDC_TEXT_COLOR_STATIC1:        //When "Text color" is clicked
    {
        //Set text color
        if (m_data.specify_each_item_color)
        {
            UnifiedMetricsDlg::OpenOrFocus(false);
            break;
        }
        else if (!m_data.text_colors.empty())
        {
            HWND hSelf = GetSafeHwnd();
            struct PreviewState { COLORREF color; bool dirty; };
            auto st = std::make_shared<PreviewState>(PreviewState{ m_data.text_colors.begin()->second.label, false });
            auto applyLive = [this, hSelf](COLORREF clr) {
                if (!::IsWindow(hSelf) || m_data.text_colors.empty()) return;
                theApp.m_taskbar_data.text_colors.begin()->second.label = clr;
                m_text_color_static.SetFillColor(clr);
                if (CMetricsMonitorDlg* pMain = CMetricsMonitorDlg::Instance())
                    if (CTaskBarDlg* pTB = pMain->GetTaskbarWindow())
                    {
                        pTB->Invalidate(FALSE);
                        pTB->UpdateWindow();
                    }
            };
            CMFCColorDialogEx::OpenModeless(st->color, hSelf,
                [this, hSelf, st, applyLive](COLORREF picked) {
                    if (!::IsWindow(hSelf) || m_data.text_colors.empty())
                        return;
                    st->color = picked;
                    st->dirty = false;
                    m_data.text_colors.begin()->second.label = picked;
                    applyLive(picked);
                    if (m_data.back_color == m_data.text_colors.begin()->second.label)
                        CCommon::MessageBoxDark(m_hWnd, CCommon::LoadText(IDS_SAME_TEXT_BACK_COLOR_WARNING), APP_NAME, MB_ICONWARNING);
                    DrawStaticColor();
                    m_style_modified = true;
                    theApp.SaveConfig();
                },
                [st, applyLive]() {
                    if (!st->dirty) return;
                    st->dirty = false;
                    applyLive(st->color);
                },
                m_data.back_color,
                [st, applyLive](COLORREF clr) {
                    st->dirty = true;
                    applyLive(clr);
                },
                L"TB_OPT:TEXT");
        }
        break;
    }
    case IDC_TEXT_COLOR_STATIC2:        //When "Background color" is clicked
    {
        //Set background color with real-time hover preview (commits only on click)
        HWND hSelf = GetSafeHwnd();
        struct BgPreviewState { COLORREF back; COLORREF trans; bool dirty; };
        auto st = std::make_shared<BgPreviewState>(BgPreviewState{ m_data.back_color, m_data.transparent_color, false });
        auto applyLive = [this, hSelf](COLORREF backClr, COLORREF transClr) {
            if (!::IsWindow(hSelf)) return;
            theApp.m_taskbar_data.back_color = backClr;
            theApp.m_taskbar_data.transparent_color = transClr;
            m_back_color_static.SetFillColor(backClr);
            if (CMetricsMonitorDlg* pMain = CMetricsMonitorDlg::Instance())
                if (CTaskBarDlg* pTB = pMain->GetTaskbarWindow())
                {
                    pTB->ApplyWindowTransparentColor();
                    pTB->Invalidate(FALSE);
                    pTB->UpdateWindow();
                }
        };
        COLORREF companion = (!m_data.text_colors.empty() ? m_data.text_colors.begin()->second.label : CLR_INVALID);
        CMFCColorDialogEx::OpenModeless(st->back, hSelf,
            [this, hSelf, st, applyLive](COLORREF picked) {
                if (!::IsWindow(hSelf))
                    return;
                COLORREF newBack = picked;
                COLORREF newTrans = m_data.transparent_color;
                // Explicitly picking a background color makes it visible immediately (uncheck Transparent if it was active)
                if (m_data.IsTaskbarTransparent() || m_data.back_opacity == 0)
                {
                    m_data.SetTaskabrTransparent(false);
                    theApp.m_taskbar_data.SetTaskabrTransparent(false);
                    m_data.back_opacity = 100;
                    theApp.m_taskbar_data.back_opacity = 100;
                    m_background_transparent_chk.SetCheck(BST_UNCHECKED);
                    if (::IsWindow(m_slider_tb_bg_opacity.GetSafeHwnd()))
                    {
                        m_updating_tb_tip_opacity = true;
                        m_slider_tb_bg_opacity.SetPos(100);
                        m_lbl_tb_bg_opacity_val.SetWindowTextW(L"100%");
                        m_lbl_tb_bg_opacity_val.RedrawWindow(nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW);
                        m_updating_tb_tip_opacity = false;
                    }
                }
                st->back = newBack;
                st->trans = newTrans;
                st->dirty = false;
                m_data.back_color = newBack;
                m_data.transparent_color = newTrans;
                applyLive(newBack, newTrans);
                if (!m_data.text_colors.empty() && m_data.back_color == m_data.text_colors.begin()->second.label)
                    CCommon::MessageBoxDark(m_hWnd, CCommon::LoadText(IDS_SAME_BACK_TEXT_COLOR_WARNING), APP_NAME, MB_ICONWARNING);
                DrawStaticColor();
                m_style_modified = true;
                theApp.SaveConfig();
                if (COptionsDlg* pOpt = dynamic_cast<COptionsDlg*>(GetParentWindow()))
                    pOpt->SnapshotSavedData();
            },
            [st, applyLive]() {
                if (!st->dirty) return;
                st->dirty = false;
                applyLive(st->back, st->trans);
            },
            companion,
            [this, st, applyLive](COLORREF clr) {
                st->dirty = true;
                COLORREF previewBack = clr;
                COLORREF previewTrans = st->trans;
                if (m_data.IsTaskbarTransparent())
                {
                    TaskBarSettingData tmp = m_data;
                    tmp.back_color = previewBack;
                    tmp.SetTaskabrTransparent(true);
                    previewBack = tmp.back_color;
                    previewTrans = tmp.transparent_color;
                }
                applyLive(previewBack, previewTrans);
            },
            L"TB_OPT:BACK");
        break;
    }
    //case IDC_TRANSPARENT_COLOR_STATIC:        //When clicking "Transparent Color"
    //{
    //  CMFCColorDialogEx colorDlg(m_data.transparent_color, 0, this);
    //  if (colorDlg.DoModal() == IDOK)
    //  {
    //      m_data.transparent_color = colorDlg.GetColor();
    //      DrawStaticColor();
    //  }
    //  break;
    //}
    case IDC_TEXT_COLOR_STATIC3:        //When "Status bar color" is clicked
    {
        HWND hSelf = GetSafeHwnd();
        struct BarPreviewState { COLORREF color; bool followSys; bool dirty; };
        auto st = std::make_shared<BarPreviewState>(BarPreviewState{ m_data.status_bar_color, m_data.graph_color_following_system, false });
        auto applyLive = [this, hSelf](COLORREF clr, bool followSys) {
            if (!::IsWindow(hSelf)) return;
            theApp.m_taskbar_data.status_bar_color = clr;
            theApp.m_taskbar_data.graph_color_following_system = followSys;
            m_status_bar_color_static.SetFillColor(followSys ? theApp.m_taskbar_data.GetUsageGraphColor() : clr);
            if (CMetricsMonitorDlg* pMain = CMetricsMonitorDlg::Instance())
                if (CTaskBarDlg* pTB = pMain->GetTaskbarWindow())
                {
                    pTB->Invalidate(FALSE);
                    pTB->UpdateWindow();
                }
        };
        CMFCColorDialogEx::OpenModeless(m_data.GetUsageGraphColor(), hSelf,
            [this, hSelf, st, applyLive](COLORREF picked) {
                if (!::IsWindow(hSelf))
                    return;
                st->color = picked;
                st->followSys = false;
                st->dirty = false;
                m_data.status_bar_color = picked;
                //Uncheck "Follow Windows theme color" after changing the resource usage graph color
                CheckDlgButton(IDC_USAGE_GRAPH_FOLLOW_SYSTEM_CHECK, FALSE);
                m_data.graph_color_following_system = false;
                applyLive(picked, false);
                DrawStaticColor();
                m_style_modified = true;
                theApp.SaveConfig();
            },
            [st, applyLive]() {
                if (!st->dirty) return;
                st->dirty = false;
                applyLive(st->color, st->followSys);
            },
            CLR_INVALID,
            [st, applyLive](COLORREF clr) {
                st->dirty = true;
                applyLive(clr, false);
            },
            L"TB_OPT:GRAPH");
        break;
    }
    default:
        break;
    }
    return 0;
}


void CTaskBarSettingsDlg::OnBnClickedSpecifyEachItemColorCheck()
{
    m_data.specify_each_item_color = (((CButton*)GetDlgItem(IDC_SPECIFY_EACH_ITEM_COLOR_CHECK))->GetCheck() != 0);
    if (m_data.specify_each_item_color)
    {
        // Fill any missing built-in entries with white instead of black while keeping existing custom colors
        constexpr COLORREF kWhite = RGB(255, 255, 255);
        CTaskbarItemOrderHelper orderHelper(false);
        orderHelper.Init();
        for (const auto& item : orderHelper.GetAllDisplayItemsWithOrder())
        {
            if (m_data.text_colors.find(item) == m_data.text_colors.end())
                m_data.text_colors[item] = TaskbarItemColor{ kWhite, kWhite };
        }
    }
    DrawStaticColor();
    m_style_modified = true;
}


void CTaskBarSettingsDlg::OnCbnSelchangeDoubleClickCombo()
{
    // TODO: Add control notification handler code here
    m_data.double_click_action = static_cast<DoubleClickAction>(m_double_click_combo.GetCurSel());
    EnableControl();
    PostResizeLayout();
    SetScrollbarInfo(m_last_page, m_desired_height);
    RedrawWindow(nullptr, nullptr, RDW_ERASE | RDW_INVALIDATE | RDW_ALLCHILDREN);
}

void CTaskBarSettingsDlg::OnCbnCloseupDoubleClickCombo()
{
    RedrawWindow(nullptr, nullptr, RDW_ERASE | RDW_INVALIDATE | RDW_UPDATENOW | RDW_ALLCHILDREN);
}


void CTaskBarSettingsDlg::OnBnClickedHorizontalArrangeCheck()
{
    // TODO: Add control notification handler code here
    m_data.horizontal_arrange = (((CButton*)GetDlgItem(IDC_HORIZONTAL_ARRANGE_CHECK))->GetCheck() != 0);
}


void CTaskBarSettingsDlg::OnBnClickedShowStatusBarCheck()
{
    // TODO: Add control notification handler code here
    m_data.show_status_bar = (((CButton*)GetDlgItem(IDC_SHOW_STATUS_BAR_CHECK))->GetCheck() != 0);
    EnableControl();
    if (COptionsDlg* pOpt = dynamic_cast<COptionsDlg*>(GetParentWindow()))
        pOpt->AutoSaveIfChanged(false);
}


void CTaskBarSettingsDlg::OnBnClickedSeparateValueUnitCheck()
{
    // TODO: Add control notification handler code here
    m_data.separate_value_unit_with_space = (((CButton*)GetDlgItem(IDC_SEPARATE_VALUE_UNIT_CHECK))->GetCheck() != 0);
}


void CTaskBarSettingsDlg::OnBnClickedUnitByteRadio()
{
    // TODO: Add control notification handler code here
    m_data.unit_byte = true;
    IniUnitCombo();
}


void CTaskBarSettingsDlg::OnBnClickedUnitBitRadio()
{
    // TODO: Add control notification handler code here
    m_data.unit_byte = false;
    IniUnitCombo();
}


void CTaskBarSettingsDlg::OnBnClickedShowToolTipChk()
{
    // TODO: Add control notification handler code here
    m_data.show_tool_tip = (((CButton*)GetDlgItem(IDC_SHOW_TOOL_TIP_CHK))->GetCheck() != 0);
}


void CTaskBarSettingsDlg::OnBnClickedDefaultStyleButton()
{
    // TODO: Add control notification handler code here
    CWnd* pBtn = GetDlgItem(IDC_DEFAULT_STYLE_BUTTON);
    CPoint point;
    if (pBtn != nullptr)
    {
        CRect rect;
        pBtn->GetWindowRect(rect);
        point.x = rect.left;
        point.y = rect.bottom;
        m_default_style_menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, point.x, point.y, this);
    }
}


void CTaskBarSettingsDlg::OnDestroy()
{
    CTabDlg::OnDestroy();

    // TODO: Add message handler code here
    theApp.m_taskbar_default_style.SaveConfig();
}


void CTaskBarSettingsDlg::OnBnClickedBrowseButton()
{
    // TODO: Add control notification handler code here
    CString szFilter = CCommon::LoadText(IDS_EXE_FILTER);
    CFileDialogEx fileDlg(TRUE, NULL, szFilter);
    if (IDOK == fileDlg.DoModal())
    {
        m_data.double_click_exe = fileDlg.GetPathName();
        SetDlgItemText(IDC_EXE_PATH_EDIT, m_data.double_click_exe.c_str());
    }
}

void CTaskBarSettingsDlg::OnBnClickedCMGraphPLOTRadio()
{
    m_data.cm_graph_type = true;
    if (COptionsDlg* pOpt = dynamic_cast<COptionsDlg*>(GetParentWindow()))
        pOpt->AutoSaveIfChanged(false);
}

void CTaskBarSettingsDlg::OnBnClickedCMGraphBarRadio()
{
    m_data.cm_graph_type = false;
    if (COptionsDlg* pOpt = dynamic_cast<COptionsDlg*>(GetParentWindow()))
        pOpt->AutoSaveIfChanged(false);
}


void CTaskBarSettingsDlg::OnBnClickedBackgroundTransparentCheck()
{
    // Single source of truth linking Transparent background <-> Background opacity slider (0% = transparent, >0% = visible color)
    bool checked = (m_background_transparent_chk.GetCheck() != 0);
    m_data.SetTaskabrTransparent(checked);
    theApp.m_taskbar_data.SetTaskabrTransparent(checked);
    int newBgPct = checked ? 0 : ((m_data.back_opacity <= 0) ? 100 : m_data.back_opacity);
    m_data.back_opacity = newBgPct;
    theApp.m_taskbar_data.back_opacity = newBgPct;
    if (::IsWindow(m_slider_tb_bg_opacity.GetSafeHwnd()))
    {
        m_updating_tb_tip_opacity = true;
        m_slider_tb_bg_opacity.SetPos(newBgPct);
        wchar_t b[16]{};
        swprintf_s(b, L"%d%%", newBgPct);
        m_lbl_tb_bg_opacity_val.SetWindowTextW(b);
        m_lbl_tb_bg_opacity_val.RedrawWindow(nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW);
        m_updating_tb_tip_opacity = false;
    }
    // Auto-select Direct2D whenever transparent or translucent so clicks never pass through to Windows taskbar
    if ((checked || newBgPct < 100) && m_data.disable_d2d && CTaskBarDlgDrawCommonSupport::CheckSupport())
    {
        m_data.disable_d2d = false;
        theApp.m_taskbar_data.disable_d2d = false;
        CheckRadioButton(IDC_GDI_RADIO, IDC_D2D_RADIO, IDC_D2D_RADIO);
        EnableDlgCtrl(IDC_ENABLE_COLOR_EMOJI_CHECK, TRUE);
    }
    m_style_modified = true;
    EnableControl();
    if (CMetricsMonitorDlg* pMain = CMetricsMonitorDlg::Instance())
    {
        if (CTaskBarDlg* pTB = pMain->GetTaskbarWindow())
            pTB->SetBackOpacityLive(newBgPct, true);
        else
            theApp.SaveConfig();
    }
}


void CTaskBarSettingsDlg::OnBnClickedDisplayTextSettingButton()
{
    UnifiedMetricsDlg::OpenOrFocus(false);
}


void CTaskBarSettingsDlg::OnCbnSelchangeMemoryDisplayCombo()
{
    // TODO: Add control notification handler code here
    m_data.memory_display = static_cast<MemoryDisplay>(m_memory_display_combo.GetCurSel());
}


void CTaskBarSettingsDlg::OnBnClickedShowDashedBox()
{
    // TODO: Add control notification handler code here
    m_data.show_graph_dashed_box = (IsDlgButtonChecked(IDC_SHOW_DASHED_BOX) != 0);
    if (COptionsDlg* pOpt = dynamic_cast<COptionsDlg*>(GetParentWindow()))
        pOpt->AutoSaveIfChanged(false);
}


void CTaskBarSettingsDlg::OnBnClickedSetOrderButton()
{
    UnifiedMetricsDlg::OpenOrFocus(false);
}


void CTaskBarSettingsDlg::OnEnChangeItemSpaceEdit()
{
    // TODO:  If this is a RICHEDIT control, the control will not
    // Sends this notification unless CTabDlg::OnInitDialog() is overridden
    // and call CRichEditCtrl().SetEventMask(),
    // Also OR the ENM_CHANGE flag into the mask.

    // TODO:  Add control notification handler code here
    m_data.item_space = m_item_space_edit.GetValue();
    m_data.ValidItemSpace();
}

void CTaskBarSettingsDlg::OnEnChangeVerticalMarginEdit()
{
    m_data.vertical_margin = m_vertical_margin_edit.GetValue();
    m_data.ValidVerticalMargin();
}

BOOL CTaskBarSettingsDlg::OnCommand(WPARAM wParam, LPARAM lParam)
{
    // TODO: Add specialized code here and/or call the base class
    UINT cmd = LOWORD(wParam);

    if (cmd >= ID_DEFAULT_STYLE1 && cmd < ID_DEFAULT_STYLE_MAX)
    {
        int default_style = cmd - ID_DEFAULT_STYLE1;
        ApplyDefaultStyle(default_style);
    }
    if (cmd >= ID_MODIFY_DEFAULT_STYLE1 && cmd < ID_MODIFY_DEFAULT_STYLE_MAX)
    {
        int default_style = cmd - ID_MODIFY_DEFAULT_STYLE1;
        if (CCommon::MessageBoxDark(m_hWnd, CCommon::LoadTextFormat(IDS_SAVE_DEFAULT_STYLE_INQUIRY, { default_style + 1 }), APP_NAME, MB_ICONQUESTION | MB_YESNO) == IDYES)
        {
            ModifyDefaultStyle(default_style);
        }
    }

    return CTabDlg::OnCommand(wParam, lParam);
}


void CTaskBarSettingsDlg::OnBnClickedShowNetSpeedFigureCheck()
{
    m_data.show_netspeed_figure = (IsDlgButtonChecked(IDC_SHOW_NET_SPEED_FIGURE_CHECK) != 0);
    EnableControl();
    if (COptionsDlg* pOpt = dynamic_cast<COptionsDlg*>(GetParentWindow()))
        pOpt->AutoSaveIfChanged(false);
}


void CTaskBarSettingsDlg::OnCbnSelchangeNetSpeedFigureMaxValueUnitCombo()
{
    m_data.netspeed_figure_max_value_unit = m_net_speed_figure_max_val_unit_combo.GetCurSel();
}


void CTaskBarSettingsDlg::OnEnChangeNetSpeedFigureMaxValueEdit()
{
    int v = m_net_speed_figure_max_val_edit.GetValue();
    if (v >= 1 && v <= 1024)
        m_data.netspeed_figure_max_value = v;
}


void CTaskBarSettingsDlg::OnBnClickedGdiRadio()
{
    m_data.disable_d2d = true;
    EnableControl();
}


void CTaskBarSettingsDlg::OnBnClickedD2dRadio()
{
    m_data.disable_d2d = false;
    // Match CMetricsMonitorDlg::ApplySettings behavior immediately so UI checkboxes stay in sync
    m_data.SetTaskabrTransparent(true);
    m_data.auto_set_background_color = false;
    m_background_transparent_chk.SetCheck(BST_CHECKED);
    EnableControl();
}


void CTaskBarSettingsDlg::OnBnClickedEnableColorEmojiCheck()
{
    m_data.enable_colorful_emoji = (IsDlgButtonChecked(IDC_ENABLE_COLOR_EMOJI_CHECK) != FALSE);
}


void CTaskBarSettingsDlg::OnCbnSelchangeDigitNumberCombo()
{
    //Get digit count setting
    m_data.digits_number = m_digit_number_combo.GetCurSel() + 3;
}


void CTaskBarSettingsDlg::OnBnClickedWin11SettingsButton()
{
    HWND existing = CBaseDialog::GetUniqueHandel(_T("Win11TaskbarSettingDlg"));
    if (existing != NULL && ::IsWindow(existing))
    {
        ::ShowWindow(existing, SW_RESTORE);
        ::SetForegroundWindow(existing);
        return;
    }
    CWin11TaskbarSettingDlg* pDlg = new CWin11TaskbarSettingDlg(m_data, CWnd::GetDesktopWindow());
    pDlg->SetModeless(true);
    pDlg->SetApplyCallback([](bool snap, int off_top, int off_left, bool avoid_widgets, int left_space) {
        theApp.m_taskbar_data.tbar_wnd_snap = snap;
        theApp.m_taskbar_data.window_offset_top = off_top;
        theApp.m_taskbar_data.window_offset_left = off_left;
        theApp.m_taskbar_data.avoid_overlap_with_widgets = avoid_widgets;
        theApp.m_taskbar_data.taskbar_left_space_win11 = left_space;
        HWND hOpt = CBaseDialog::GetUniqueHandel(_T("OptionsDlg"));
        if (hOpt != NULL && ::IsWindow(hOpt))
        {
            if (COptionsDlg* pOpt = dynamic_cast<COptionsDlg*>(CWnd::FromHandlePermanent(hOpt)))
            {
                pOpt->m_tab2_dlg.m_data.tbar_wnd_snap = snap;
                pOpt->m_tab2_dlg.m_data.window_offset_top = off_top;
                pOpt->m_tab2_dlg.m_data.window_offset_left = off_left;
                pOpt->m_tab2_dlg.m_data.avoid_overlap_with_widgets = avoid_widgets;
                pOpt->m_tab2_dlg.m_data.taskbar_left_space_win11 = left_space;
                pOpt->SnapshotSavedData();
            }
        }
        if (CMetricsMonitorDlg* pMain = CMetricsMonitorDlg::Instance())
        {
            if (pMain->GetTaskbarWindow())
                pMain->GetTaskbarWindow()->AdjustWindowPos(true);
        }
        theApp.SaveConfig();
    });
    if (pDlg->Create(IDD_WIN11_TASKBAR_SETTING_DLG, CWnd::GetDesktopWindow()))
        pDlg->ShowWindow(SW_SHOW);
    else
        delete pDlg;
}

void CTaskBarSettingsDlg::ApplyTaskbarColorsLive(const std::map<CommonDisplayItem, TaskbarItemColor>& colors)
{
    m_data.specify_each_item_color = true;
    m_data.text_colors = colors;
    if (::IsWindow(GetSafeHwnd()))
        CheckDlgButton(IDC_SPECIFY_EACH_ITEM_COLOR_CHECK, BST_CHECKED);
    DrawStaticColor();
    m_style_modified = true;
}


void CTaskBarSettingsDlg::OnBnClickedTaskbarWndInSecondaryDisplayCheck()
{
    m_data.show_taskbar_wnd_in_secondary_display = (IsDlgButtonChecked(IDC_TASKBAR_WND_IN_SECONDARY_DISPLAY_CHECK) != FALSE);
}


void CTaskBarSettingsDlg::OnCbnSelchangeDisplayToShowTaskbarWndCombo()
{
    
    int combo_index = m_displays_combo.GetCurSel();
    if (combo_index == 0)
    {
        m_data.show_taskbar_wnd_in_secondary_display = false;
    }
    else
    {
        m_data.show_taskbar_wnd_in_secondary_display = true;
        m_data.secondary_display_index = combo_index - 1;

    }
}


void CTaskBarSettingsDlg::OnBnClickedUsageGraphFollowSystemCheck()
{
    m_data.graph_color_following_system = (IsDlgButtonChecked(IDC_USAGE_GRAPH_FOLLOW_SYSTEM_CHECK) != FALSE);
    DrawStaticColor();
}


void CTaskBarSettingsDlg::OnEnChangeFontSizeEdit1()
{
    int font_size = m_font_size_edit.GetValue();
    if (font_size >= MIN_FONT_SIZE && font_size <= MAX_TASKBAR_FONT_SIZE)
        m_data.font.size = font_size;
}

void CTaskBarSettingsDlg::RefreshComboTexts()
{
    IniUnitCombo();

    int dc_sel = m_double_click_combo.GetCurSel();
    m_double_click_combo.ResetContent();
    m_double_click_combo.AddString(CCommon::LoadText(IDS_OPEN_CONNECTION_DETIAL));
    m_double_click_combo.AddString(CCommon::LoadText(IDS_OPEN_HISTORICAL_TRAFFIC));
    m_double_click_combo.AddString(CCommon::LoadText(IDS_SHOW_HIDE_CPU_MEMORY));
    m_double_click_combo.AddString(CCommon::LoadText(IDS_OPEN_OPTION_SETTINGS));
    m_double_click_combo.AddString(CCommon::LoadText(IDS_OPEN_TASK_MANAGER));
    m_double_click_combo.AddString(CCommon::LoadText(IDS_SPECIFIC_APP));
    m_double_click_combo.AddString(CCommon::LoadText(IDS_NONE));
    m_double_click_combo.SetCurSel(dc_sel >= 0 ? dc_sel : static_cast<int>(m_data.double_click_action));

    int mem_sel = m_memory_display_combo.GetCurSel();
    m_memory_display_combo.ResetContent();
    m_memory_display_combo.AddString(CCommon::LoadText(IDS_USAGE_PERCENTAGE));
    m_memory_display_combo.AddString(CCommon::LoadText(IDS_MEMORY_USED));
    m_memory_display_combo.AddString(CCommon::LoadText(IDS_MEMORY_AVAILABLE));
    m_memory_display_combo.SetCurSel(mem_sel >= 0 ? mem_sel : static_cast<int>(m_data.memory_display));

    int disp_sel = m_displays_combo.GetCurSel();
    std::vector<HWND> secondary_displays;
    CTaskbarHelper::GetAllSecondaryDisplayTaskbar(secondary_displays);
    m_displays_combo.ResetContent();
    m_displays_combo.AddString(CCommon::LoadText(IDS_PRIMARY_DISPLAY));
    for (size_t i = 0; i < secondary_displays.size(); i++)
        m_displays_combo.AddString(CCommon::LoadTextFormat(IDS_SECONDARY_DISPLAY, { i + 1 }));
    if (disp_sel >= 0 && disp_sel < m_displays_combo.GetCount())
        m_displays_combo.SetCurSel(disp_sel);
    else
        m_displays_combo.SetCurSel(0);

    if (m_default_style_menu.GetSafeHmenu())
        m_default_style_menu.DestroyMenu();
    if (m_modify_default_style_menu.GetSafeHmenu())
        m_modify_default_style_menu.DestroyMenu();
    m_default_style_menu.CreatePopupMenu();
    m_modify_default_style_menu.CreatePopupMenu();
    for (int i{ 0 }; i < TASKBAR_DEFAULT_STYLE_NUM; i++)
    {
        CString item_name;
        item_name.Format(_T("%s %d"), CCommon::LoadText(IDS_PRESET).GetString(), i + 1);
        m_default_style_menu.AppendMenu(MF_STRING | MF_ENABLED, ID_DEFAULT_STYLE1 + i, item_name);
        m_modify_default_style_menu.AppendMenu(MF_STRING | MF_ENABLED, ID_MODIFY_DEFAULT_STYLE1 + i, item_name);
    }
    m_default_style_menu.AppendMenu(MF_SEPARATOR);
    m_default_style_menu.AppendMenu(MF_POPUP | MF_STRING, reinterpret_cast<UINT_PTR>(m_modify_default_style_menu.m_hMenu), CCommon::LoadText(IDS_MODIFY_PRESET));

    if (m_toolTip.GetSafeHwnd())
    {
        m_toolTip.UpdateTipText(CCommon::LoadText(IDS_SPEED_SHORT_MODE_TIP), GetDlgItem(IDC_SPEED_SHORT_MODE_CHECK));
        m_toolTip.UpdateTipText(CCommon::LoadText(IDS_SHOW_RESOURCE_USAGE_GRAPH_TIP), GetDlgItem(IDC_SHOW_STATUS_BAR_CHECK));
        m_toolTip.UpdateTipText(CCommon::LoadText(IDS_SHOW_NET_SPEED_GRAPH_TIP), GetDlgItem(IDC_SHOW_NET_SPEED_FIGURE_CHECK));
        auto tips = LocalizedExtras::GetUiTips();
        auto updTip = [&](CWnd* pW, const wchar_t* txt) {
            if (pW && ::IsWindow(pW->GetSafeHwnd())) m_toolTip.UpdateTipText(txt, pW);
        };
        updTip(GetDlgItem(IDC_SET_FONT_BUTTON1), tips.tb_font);
        updTip(GetDlgItem(IDC_FONT_SIZE_EDIT1), tips.tb_font_sz);
        updTip(GetDlgItem(IDC_SET_ORDER_BUTTON), tips.tb_items);
        updTip(GetDlgItem(IDC_WIN11_SETTINGS_BUTTON), tips.tb_win11);
        updTip(GetDlgItem(IDC_HORIZONTAL_ARRANGE_CHECK), tips.tb_horiz);
        auto tipTx = LocalizedExtras::GetTooltipOpacityTexts();
        if (m_lbl_tb_tip_opacity.GetSafeHwnd())
            m_lbl_tb_tip_opacity.SetWindowTextW(tipTx.lbl_taskbar);
        if (m_slider_tb_tip_opacity.GetSafeHwnd() && m_lbl_tb_tip_opacity_val.GetSafeHwnd())
        {
            int pct = (std::max)(10, (std::min)(100, theApp.m_taskbar_data.tooltip_opacity));
            m_updating_tb_tip_opacity = true;
            m_slider_tb_tip_opacity.SetPos(pct);
            wchar_t b[16]{};
            swprintf_s(b, L"%d%%", pct);
            m_lbl_tb_tip_opacity_val.SetWindowTextW(b);
            m_updating_tb_tip_opacity = false;
        }
        updTip(&m_lbl_tb_tip_opacity, tipTx.tip_taskbar);
        updTip(&m_slider_tb_tip_opacity, tipTx.tip_taskbar);
        auto bgTx = LocalizedExtras::GetTaskbarBackOpacityTexts();
        if (m_lbl_tb_bg_opacity.GetSafeHwnd())
        {
            std::wstring bgFullLbl = bgTx.lbl_menu;
            if (!bgFullLbl.empty() && bgFullLbl.back() != L':' && bgFullLbl.back() != L'\xFF1A')
                bgFullLbl.push_back(L':');
            m_lbl_tb_bg_opacity.SetWindowTextW(bgFullLbl.c_str());
        }
        updTip(&m_lbl_tb_bg_opacity, bgTx.tip);
        updTip(&m_slider_tb_bg_opacity, bgTx.tip);
        SyncTooltipOpacityLive();
    }
    if (CWnd* pOrdBtn = GetDlgItem(IDC_SET_ORDER_BUTTON))
        pOrdBtn->SetWindowTextW(LocalizedExtras::StripQuotedScope(LocalizedExtras::GetMetricOptionsMenuLabel(false)) + L"...");
    PostResizeLayout();
}

void CTaskBarSettingsDlg::SyncFromControlsSilent()
{
    int font_size = m_font_size_edit.GetValue();
    if (font_size > 0)
    {
        if (font_size < MIN_FONT_SIZE) font_size = MIN_FONT_SIZE;
        else if (font_size > MAX_TASKBAR_FONT_SIZE) font_size = MAX_TASKBAR_FONT_SIZE;
        m_data.font.size = font_size;
    }
    CString font_name;
    GetDlgItemText(IDC_FONT_NAME_EDIT1, font_name);
    if (!font_name.IsEmpty())
        m_data.font.name = font_name;
    bool is_taskbar_transparent_checked = (m_background_transparent_chk.GetCheck() != 0);
    m_data.SetTaskabrTransparent(is_taskbar_transparent_checked);
}

void CTaskBarSettingsDlg::SyncTooltipOpacityLive()
{
    m_updating_tb_tip_opacity = true;
    int pct = (std::max)(10, (std::min)(100, theApp.m_taskbar_data.tooltip_opacity));
    m_data.tooltip_opacity = pct;
    if (m_slider_tb_tip_opacity.GetSafeHwnd() && m_lbl_tb_tip_opacity_val.GetSafeHwnd())
    {
        if (m_slider_tb_tip_opacity.GetPos() != pct)
            m_slider_tb_tip_opacity.SetPos(pct);
        wchar_t b[16]{};
        swprintf_s(b, L"%d%%", pct);
        m_lbl_tb_tip_opacity_val.SetWindowTextW(b);
    }
    int bgPct = (std::max)(0, (std::min)(100, theApp.m_taskbar_data.back_opacity));
    m_data.back_opacity = bgPct;
    m_data.disable_d2d = theApp.m_taskbar_data.disable_d2d;
    CheckRadioButton(IDC_GDI_RADIO, IDC_D2D_RADIO, m_data.disable_d2d ? IDC_GDI_RADIO : IDC_D2D_RADIO);
    m_data.transparent_color = theApp.m_taskbar_data.transparent_color;
    m_background_transparent_chk.SetCheck(m_data.IsTaskbarTransparent());
    if (m_slider_tb_bg_opacity.GetSafeHwnd() && m_lbl_tb_bg_opacity_val.GetSafeHwnd())
    {
        if (m_slider_tb_bg_opacity.GetPos() != bgPct)
            m_slider_tb_bg_opacity.SetPos(bgPct);
        wchar_t b[16]{};
        swprintf_s(b, L"%d%%", bgPct);
        m_lbl_tb_bg_opacity_val.SetWindowTextW(b);
    }
    m_updating_tb_tip_opacity = false;
    EnableControl();
}

void CTaskBarSettingsDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
    if (pScrollBar && pScrollBar->GetSafeHwnd() == m_slider_tb_tip_opacity.GetSafeHwnd() && !m_updating_tb_tip_opacity)
    {
        int pct = (std::max)(10, (std::min)(100, m_slider_tb_tip_opacity.GetPos()));
        wchar_t b[16]{};
        swprintf_s(b, L"%d%%", pct);
        m_lbl_tb_tip_opacity_val.SetWindowTextW(b);
        m_lbl_tb_tip_opacity_val.RedrawWindow(nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW);
        theApp.m_taskbar_data.tooltip_opacity = pct;
        m_data.tooltip_opacity = pct;
        if (CMetricsMonitorDlg* pMain = CMetricsMonitorDlg::Instance())
        {
            if (CTaskBarDlg* pTB = pMain->GetTaskbarWindow())
                pTB->SetTooltipOpacityLive(pct, nSBCode != TB_THUMBTRACK);
            else if (nSBCode != TB_THUMBTRACK)
                theApp.SaveConfig();
        }
    }
    else if (pScrollBar && pScrollBar->GetSafeHwnd() == m_slider_tb_bg_opacity.GetSafeHwnd() && !m_updating_tb_tip_opacity)
    {
        int bgPct = (std::max)(0, (std::min)(100, m_slider_tb_bg_opacity.GetPos()));
        wchar_t b[16]{};
        swprintf_s(b, L"%d%%", bgPct);
        m_lbl_tb_bg_opacity_val.SetWindowTextW(b);
        m_lbl_tb_bg_opacity_val.RedrawWindow(nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW);
        // Single source of truth: 0% automatically checks Transparent, >0% unchecks it, <100% activates Direct2D
        const bool nowTrans = (bgPct == 0);
        if (m_data.IsTaskbarTransparent() != nowTrans)
        {
            m_data.SetTaskabrTransparent(nowTrans);
            theApp.m_taskbar_data.SetTaskabrTransparent(nowTrans);
            m_background_transparent_chk.SetCheck(nowTrans ? BST_CHECKED : BST_UNCHECKED);
        }
        if (bgPct < 100 && m_data.disable_d2d && CTaskBarDlgDrawCommonSupport::CheckSupport())
        {
            m_data.disable_d2d = false;
            theApp.m_taskbar_data.disable_d2d = false;
            CheckRadioButton(IDC_GDI_RADIO, IDC_D2D_RADIO, IDC_D2D_RADIO);
            EnableDlgCtrl(IDC_ENABLE_COLOR_EMOJI_CHECK, TRUE);
        }
        theApp.m_taskbar_data.back_opacity = bgPct;
        m_data.back_opacity = bgPct;
        if (CMetricsMonitorDlg* pMain = CMetricsMonitorDlg::Instance())
        {
            if (CTaskBarDlg* pTB = pMain->GetTaskbarWindow())
                pTB->SetBackOpacityLive(bgPct, nSBCode != TB_THUMBTRACK);
            else if (nSBCode != TB_THUMBTRACK)
                theApp.SaveConfig();
        }
    }
    CTabDlg::OnHScroll(nSBCode, nPos, pScrollBar);
}
