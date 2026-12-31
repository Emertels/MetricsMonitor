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

void CTaskBarSettingsDlg::PostResizeLayout()
{
    // Update unified metric button text to "Opções de Métricas..." (unquoted, no scope suffix) and hide legacy second button
    CWnd* pOrdBtn = GetDlgItem(IDC_SET_ORDER_BUTTON);
    if (CWnd* pTxtBtn = GetDlgItem(IDC_DISPLAY_TEXT_SETTING_BUTTON))
    {
        pTxtBtn->ShowWindow(SW_HIDE);
        pTxtBtn->EnableWindow(FALSE);
        pTxtBtn->ModifyStyle(WS_TABSTOP, 0);
    }
    if (pOrdBtn)
    {
        int dpi = static_cast<int>(::GetDpiForWindow(m_hWnd));
        if (dpi <= 0) dpi = 96;
        auto S = [dpi](int v) { return ::MulDiv(v, dpi, 96); };

        CString targetLbl = LocalizedExtras::StripQuotedScope(LocalizedExtras::GetMetricOptionsMenuLabel(false)) + L"...";
        CString curLbl;
        pOrdBtn->GetWindowTextW(curLbl);
        if (curLbl != targetLbl)
            pOrdBtn->SetWindowTextW(targetLbl);

        DarkMode::AutoSizePushButton(this, IDC_SET_ORDER_BUTTON, dpi, 42);
        CRect rcOrd{};
        pOrdBtn->GetWindowRect(&rcOrd); ScreenToClient(&rcOrd);
        int btnH = (std::max)(static_cast<int>(rcOrd.Height()), S(24));
        pOrdBtn->SetWindowPos(nullptr, rcOrd.left, rcOrd.top, rcOrd.Width(), btnH, SWP_NOZORDER | SWP_NOACTIVATE);
        rcOrd.bottom = rcOrd.top + btnH;

        // Ensure crisp vertical clearance below the unified button above "Modo compacto para velocidade de rede" (idempotent)
        if (CWnd* pSpeedChk = GetDlgItem(IDC_SPEED_SHORT_MODE_CHECK))
        {
            CRect rcSpd{};
            pSpeedChk->GetWindowRect(&rcSpd); ScreenToClient(&rcSpd);
            int minSpdTop = rcOrd.bottom + S(8);
            if (rcSpd.top < minSpdTop)
            {
                int dy = minSpdTop - rcSpd.top;
                const UINT shiftIds[] = {
                    IDC_SPEED_SHORT_MODE_CHECK,
                    IDC_VALUE_RIGHT_ALIGN_CHECK,
                    IDC_NET_SPEED_WIDTH_STATIC,
                    IDC_DIGIT_NUMBER_COMBO,
                    IDC_CHARACTOR_STATIC,
                    IDC_HORIZONTAL_ARRANGE_CHECK,
                    IDC_SEPARATE_VALUE_UNIT_CHECK,
                    IDC_SHOW_TOOL_TIP_CHK,
                    TXT_MEMORY_DISPLAY_MODE,
                    IDC_MEMORY_DISPLAY_COMBO,
                    IDC_ITEM_SPACING_STATIC,
                    IDC_ITEM_SPACE_EDIT,
                    IDC_PIXELS_STATIC,
                    IDC_VERTICAL_MARGIN_STATIC,
                    IDC_VERTICAL_MARGIN_EDIT,
                    IDC_PIXELS_STATIC1
                };
                for (UINT id : shiftIds)
                {
                    if (CWnd* pW = GetDlgItem(id))
                    {
                        CRect rc{};
                        pW->GetWindowRect(&rc); ScreenToClient(&rc);
                        pW->SetWindowPos(nullptr, rc.left, rc.top + dy, 0, 0, SWP_NOZORDER | SWP_NOSIZE | SWP_NOACTIVATE);
                    }
                }
            }
        }
    }

    AlignTaskbarCombos(this);

    // Ensure "Aparência e Layout" and "Configurações de Unidade" groupboxes enclose shifted rows without clipping lower groups
    if (pOrdBtn)
    {
        int dpi = static_cast<int>(::GetDpiForWindow(m_hWnd));
        if (dpi <= 0) dpi = 96;
        auto S = [dpi](int v) { return ::MulDiv(v, dpi, 96); };

        auto findContainingGroup = [&](HWND hChild) -> HWND {
            if (!hChild || !::IsWindow(hChild)) return nullptr;
            CRect rcC{}; ::GetWindowRect(hChild, &rcC); ScreenToClient(&rcC);
            for (HWND h = ::GetWindow(m_hWnd, GW_CHILD); h != nullptr; h = ::GetWindow(h, GW_HWNDNEXT))
            {
                if ((::GetWindowLongW(h, GWL_STYLE) & WS_VISIBLE) == 0) continue;
                wchar_t cls[32]{}; ::GetClassNameW(h, cls, 32);
                if (_wcsicmp(cls, L"Button") != 0) continue;
                if ((::GetWindowLongW(h, GWL_STYLE) & BS_TYPEMASK) != BS_GROUPBOX) continue;
                CRect rcG{}; ::GetWindowRect(h, &rcG); ScreenToClient(&rcG);
                if (rcG.left <= rcC.left && rcG.right >= rcC.left && rcG.top <= rcC.top && rcG.bottom >= rcC.top)
                    return h;
            }
            return nullptr;
        };

        HWND hDispGrp = findContainingGroup(pOrdBtn->GetSafeHwnd());
        HWND hUnitGrp = findContainingGroup(GetDlgItem(IDC_UNIT_BYTE_RADIO) ? GetDlgItem(IDC_UNIT_BYTE_RADIO)->GetSafeHwnd() : nullptr);
        if (hDispGrp)
        {
            CRect rcG{}; ::GetWindowRect(hDispGrp, &rcG); ScreenToClient(&rcG);
            int maxBottom = rcG.top;
            const UINT bottomIds[] = { IDC_VERTICAL_MARGIN_STATIC, IDC_VERTICAL_MARGIN_EDIT, IDC_PIXELS_STATIC1, IDC_ITEM_SPACE_EDIT };
            for (UINT id : bottomIds)
            {
                if (CWnd* pW = GetDlgItem(id))
                {
                    CRect rc{}; pW->GetWindowRect(&rc); ScreenToClient(&rc);
                    maxBottom = (std::max)(maxBottom, static_cast<int>(rc.bottom));
                }
            }
            int needBottom = maxBottom + S(10);
            if (needBottom > rcG.bottom)
            {
                int dy2 = needBottom - rcG.bottom;
                int oldBottom = rcG.bottom;
                ::SetWindowPos(hDispGrp, nullptr, 0, 0, rcG.Width(), rcG.Height() + dy2, SWP_NOZORDER | SWP_NOMOVE | SWP_NOACTIVATE);
                if (hUnitGrp)
                {
                    CRect rcU{}; ::GetWindowRect(hUnitGrp, &rcU); ScreenToClient(&rcU);
                    ::SetWindowPos(hUnitGrp, nullptr, 0, 0, rcU.Width(), rcU.Height() + dy2, SWP_NOZORDER | SWP_NOMOVE | SWP_NOACTIVATE);
                }
                for (HWND h = ::GetWindow(m_hWnd, GW_CHILD); h != nullptr; h = ::GetWindow(h, GW_HWNDNEXT))
                {
                    if (h == hDispGrp || h == hUnitGrp) continue;
                    CRect rc{}; ::GetWindowRect(h, &rc); ScreenToClient(&rc);
                    if (rc.top >= oldBottom - S(2))
                        ::SetWindowPos(h, nullptr, rc.left, rc.top + dy2, 0, 0, SWP_NOZORDER | SWP_NOSIZE | SWP_NOACTIVATE);
                }
            }
        }
    }

    // Modular single-row font layout: keep full font name unclipped across all 21 languages
    CWnd* pFontLbl  = GetDlgItem(IDC_FONT_STATIC);
    CWnd* pEditWnd  = GetDlgItem(IDC_FONT_NAME_EDIT1);
    CWnd* pSizeLbl  = GetDlgItem(IDC_FONT_SIZE_STATIC);
    CWnd* pSizeEdit = GetDlgItem(IDC_FONT_SIZE_EDIT1);
    CWnd* pSetBtn   = GetDlgItem(IDC_SET_FONT_BUTTON1);
    if (pFontLbl && pEditWnd && pSizeLbl && pSizeEdit && pSetBtn)
    {
        int dpi = static_cast<int>(::GetDpiForWindow(m_hWnd));
        if (dpi <= 0) dpi = 96;
        auto S = [dpi](int v) { return ::MulDiv(v, dpi, 96); };

        CRect rcClient{}, rcLbl{}, rcEdit{}, rcSizeLbl{}, rcSizeEdit{}, rcBtn{};
        GetClientRect(&rcClient);
        pFontLbl->GetWindowRect(&rcLbl);      ScreenToClient(&rcLbl);
        pEditWnd->GetWindowRect(&rcEdit);     ScreenToClient(&rcEdit);
        pSizeLbl->GetWindowRect(&rcSizeLbl);  ScreenToClient(&rcSizeLbl);
        pSizeEdit->GetWindowRect(&rcSizeEdit); ScreenToClient(&rcSizeEdit);
        pSetBtn->GetWindowRect(&rcBtn);       ScreenToClient(&rcBtn);

        int fontLblW  = DarkMode::MeasureControlTextWidth(pFontLbl->GetSafeHwnd()) + S(4);
        int editTextW = DarkMode::MeasureControlTextWidth(pEditWnd->GetSafeHwnd()) + S(20);
        int sizeLblW  = DarkMode::MeasureControlTextWidth(pSizeLbl->GetSafeHwnd()) + S(4);
        int sizeEditW = (std::max)(S(48), rcSizeEdit.Width());
        int btnW      = (std::max)(S(76), DarkMode::MeasureControlTextWidth(pSetBtn->GetSafeHwnd()) + S(22));
        int gap       = S(6);

        // Right limit stays cleanly inside the font group box (or client right edge)
        int rightLimit = rcClient.right - S(16);
        if (rcBtn.right > rightLimit - S(4))
            rightLimit = rcBtn.right;

        int editX = rcLbl.left + fontLblW + gap;
        int fixedTailW = gap + sizeLblW + gap + sizeEditW + gap + btnW;
        int maxEditW = (std::max)(S(90), rightLimit - editX - fixedTailW);
        int editW = (std::min)(maxEditW, (std::max)(S(120), editTextW));

        int sizeLblX  = editX + editW + gap;
        int sizeEditX = sizeLblX + sizeLblW + gap;
        int btnX      = sizeEditX + sizeEditW + gap;

        pFontLbl->SetWindowPos(nullptr, rcLbl.left, rcLbl.top, fontLblW, rcLbl.Height(), SWP_NOZORDER | SWP_NOACTIVATE);
        pEditWnd->SetWindowPos(nullptr, editX, rcEdit.top, editW, rcEdit.Height(), SWP_NOZORDER | SWP_NOACTIVATE);
        pSizeLbl->SetWindowPos(nullptr, sizeLblX, rcSizeLbl.top, sizeLblW, rcSizeLbl.Height(), SWP_NOZORDER | SWP_NOACTIVATE);
        pSizeEdit->SetWindowPos(nullptr, sizeEditX, rcSizeEdit.top, sizeEditW, rcSizeEdit.Height(), SWP_NOZORDER | SWP_NOACTIVATE);
        pSetBtn->SetWindowPos(nullptr, btnX, rcBtn.top, btnW, rcBtn.Height(), SWP_NOZORDER | SWP_NOACTIVATE);

        CEdit* pEdit = static_cast<CEdit*>(pEditWnd);
        pEdit->SetSel(0, 0);
        pEdit->SendMessage(EM_SCROLLCARET, 0, 0);
    }
    // Enforce exact color swatch size (44x21 at 96 DPI, matching Widget tab) and flush aligned columns without clipping
    {
        int dpi = static_cast<int>(::GetDpiForWindow(m_hWnd));
        if (dpi <= 0) dpi = 96;
        auto S = [dpi](int v) { return ::MulDiv(v, dpi, 96); };
        CWnd* pTxtLbl = GetDlgItem(IDC_TXT_COLOR_STATIC);
        CWnd* pSw1 = GetDlgItem(IDC_TEXT_COLOR_STATIC1);
        CWnd* pEachChk = GetDlgItem(IDC_SPECIFY_EACH_ITEM_COLOR_CHECK);
        CWnd* pBgLbl = GetDlgItem(IDC_BACK_COLOR_STATIC);
        CWnd* pSw2 = GetDlgItem(IDC_TEXT_COLOR_STATIC2);
        CWnd* pTransChk = GetDlgItem(IDC_BACKGROUND_TRANSPARENT_CHECK);
        CWnd* pSw3 = GetDlgItem(IDC_TEXT_COLOR_STATIC3);
        int swW = S(44);
        int swH = S(21);
        if (pTxtLbl && pSw1 && pBgLbl && pSw2)
        {
            CRect rcT{}, rcS1{}, rcB{}, rcS2{};
            pTxtLbl->GetWindowRect(&rcT); pBgLbl->GetWindowRect(&rcB);
            pSw1->GetWindowRect(&rcS1);   pSw2->GetWindowRect(&rcS2);
            ScreenToClient(&rcT); ScreenToClient(&rcB);
            ScreenToClient(&rcS1); ScreenToClient(&rcS2);
            int txtLblW = DarkMode::MeasureControlTextWidth(pTxtLbl->GetSafeHwnd()) + S(4);
            int bgLblW = DarkMode::MeasureControlTextWidth(pBgLbl->GetSafeHwnd()) + S(4);
            int swX = (std::max)(rcT.left + txtLblW, rcB.left + bgLblW) + S(8);
            pTxtLbl->SetWindowPos(nullptr, rcT.left, rcT.top, txtLblW, rcT.Height(), SWP_NOZORDER | SWP_NOACTIVATE);
            pBgLbl->SetWindowPos(nullptr, rcB.left, rcB.top, bgLblW, rcB.Height(), SWP_NOZORDER | SWP_NOACTIVATE);
            pSw1->SetWindowPos(nullptr, swX, rcS1.top, swW, swH, SWP_NOZORDER | SWP_NOACTIVATE);
            pSw2->SetWindowPos(nullptr, swX, rcS2.top, swW, swH, SWP_NOZORDER | SWP_NOACTIVATE);
            if (pEachChk)
            {
                CRect rcChk{};
                pEachChk->GetWindowRect(&rcChk); ScreenToClient(&rcChk);
                int chkW = DarkMode::MeasureControlTextWidth(pEachChk->GetSafeHwnd()) + S(24);
                pEachChk->SetWindowPos(nullptr, swX + swW + S(10), rcChk.top, chkW, rcChk.Height(), SWP_NOZORDER | SWP_NOACTIVATE);
            }
            if (pTransChk)
            {
                CRect rcChk{};
                pTransChk->GetWindowRect(&rcChk); ScreenToClient(&rcChk);
                int chkW = DarkMode::MeasureControlTextWidth(pTransChk->GetSafeHwnd()) + S(24);
                pTransChk->SetWindowPos(nullptr, swX + swW + S(10), rcChk.top, chkW, rcChk.Height(), SWP_NOZORDER | SWP_NOACTIVATE);
            }
            // Stack both Taskbar opacity sliders cleanly below "Cor de fundo:" inside "Cor e Fonte" (matching Widget tab)
            if (m_sep_tb_bg_opacity.GetSafeHwnd())
                m_sep_tb_bg_opacity.ShowWindow(SW_HIDE);
            if (m_lbl_tb_bg_opacity.GetSafeHwnd() && m_slider_tb_bg_opacity.GetSafeHwnd() && m_lbl_tb_bg_opacity_val.GetSafeHwnd()
                && m_lbl_tb_tip_opacity.GetSafeHwnd() && m_slider_tb_tip_opacity.GetSafeHwnd() && m_lbl_tb_tip_opacity_val.GetSafeHwnd())
            {
                HWND hColorGrp = nullptr;
                for (HWND h = ::GetWindow(m_hWnd, GW_CHILD); h != nullptr; h = ::GetWindow(h, GW_HWNDNEXT))
                {
                    if ((::GetWindowLongW(h, GWL_STYLE) & WS_VISIBLE) == 0) continue;
                    wchar_t cls[32]{}; ::GetClassNameW(h, cls, 32);
                    if (_wcsicmp(cls, L"Button") != 0) continue;
                    if ((::GetWindowLongW(h, GWL_STYLE) & BS_TYPEMASK) != BS_GROUPBOX) continue;
                    CRect rcG{}; ::GetWindowRect(h, &rcG); ScreenToClient(&rcG);
                    if (rcG.left <= rcB.left && rcG.right >= rcB.left && rcG.top <= rcB.top && rcG.bottom >= rcB.top)
                    {
                        hColorGrp = h;
                        break;
                    }
                }
                int leftX = rcB.left;
                int rightEdge = rcS2.right + S(320);
                if (CWnd* pDefBtn = GetDlgItem(IDC_DEFAULT_STYLE_BUTTON))
                {
                    CRect rcDef{};
                    pDefBtn->GetWindowRect(&rcDef); ScreenToClient(&rcDef);
                    rightEdge = rcDef.right;
                }
                else if (hColorGrp)
                {
                    CRect rcCG{}; ::GetWindowRect(hColorGrp, &rcCG); ScreenToClient(&rcCG);
                    rightEdge = rcCG.right - S(12);
                }
                int bgRowBot = rcS2.top + swH;
                if (pTransChk)
                {
                    CRect rcChk{}; pTransChk->GetWindowRect(&rcChk); ScreenToClient(&rcChk);
                    bgRowBot = (std::max)(bgRowBot, static_cast<int>(rcChk.bottom));
                }
                int row1Y = bgRowBot + S(10);
                int row2Y = row1Y + S(26);
                int rowH = S(22);
                int valW = S(42);
                int availW = (std::max)(S(160), rightEdge - leftX);
                int bgLblW = DarkMode::MeasureControlTextWidth(m_lbl_tb_bg_opacity.GetSafeHwnd()) + S(8);
                int tipLblW = DarkMode::MeasureControlTextWidth(m_lbl_tb_tip_opacity.GetSafeHwnd()) + S(8);
                int sharedLblW = (std::max)(bgLblW, tipLblW);
                int maxLblW = (std::max)(S(120), availW - S(100) - valW - S(12));
                if (sharedLblW > maxLblW) sharedLblW = maxLblW;
                int sldrX = leftX + sharedLblW + S(8);
                int sldrW = (std::max)(S(80), rightEdge - sldrX - valW - S(6));

                m_lbl_tb_bg_opacity.SetWindowPos(nullptr, leftX, row1Y, sharedLblW, rowH, SWP_NOZORDER | SWP_NOACTIVATE);
                m_slider_tb_bg_opacity.SetWindowPos(nullptr, sldrX, row1Y, sldrW, rowH, SWP_NOZORDER | SWP_NOACTIVATE);
                m_lbl_tb_bg_opacity_val.SetWindowPos(nullptr, sldrX + sldrW + S(6), row1Y, valW, rowH, SWP_NOZORDER | SWP_NOACTIVATE);
                m_lbl_tb_tip_opacity.SetWindowPos(nullptr, leftX, row2Y, sharedLblW, rowH, SWP_NOZORDER | SWP_NOACTIVATE);
                m_slider_tb_tip_opacity.SetWindowPos(nullptr, sldrX, row2Y, sldrW, rowH, SWP_NOZORDER | SWP_NOACTIVATE);
                m_lbl_tb_tip_opacity_val.SetWindowPos(nullptr, sldrX + sldrW + S(6), row2Y, valW, rowH, SWP_NOZORDER | SWP_NOACTIVATE);

                if (hColorGrp)
                {
                    CRect rcCG{}; ::GetWindowRect(hColorGrp, &rcCG); ScreenToClient(&rcCG);
                    int needBottom = row2Y + rowH + S(12);
                    if (needBottom > rcCG.bottom)
                    {
                        int dy = needBottom - rcCG.bottom;
                        int oldBottom = rcCG.bottom;
                        ::SetWindowPos(hColorGrp, nullptr, 0, 0, rcCG.Width(), rcCG.Height() + dy, SWP_NOZORDER | SWP_NOMOVE | SWP_NOACTIVATE);
                        HWND hBgLbl = m_lbl_tb_bg_opacity.GetSafeHwnd();
                        HWND hBgSld = m_slider_tb_bg_opacity.GetSafeHwnd();
                        HWND hBgVal = m_lbl_tb_bg_opacity_val.GetSafeHwnd();
                        HWND hTipLbl = m_lbl_tb_tip_opacity.GetSafeHwnd();
                        HWND hTipSld = m_slider_tb_tip_opacity.GetSafeHwnd();
                        HWND hTipVal = m_lbl_tb_tip_opacity_val.GetSafeHwnd();
                        HWND hSep = m_sep_tb_bg_opacity.GetSafeHwnd();
                        for (HWND h = ::GetWindow(m_hWnd, GW_CHILD); h != nullptr; h = ::GetWindow(h, GW_HWNDNEXT))
                        {
                            if (h == hColorGrp || h == hBgLbl || h == hBgSld || h == hBgVal
                                || h == hTipLbl || h == hTipSld || h == hTipVal || h == hSep)
                                continue;
                            CRect rc{}; ::GetWindowRect(h, &rc); ScreenToClient(&rc);
                            if (rc.top >= oldBottom - S(2))
                                ::SetWindowPos(h, nullptr, rc.left, rc.top + dy, 0, 0, SWP_NOZORDER | SWP_NOSIZE | SWP_NOACTIVATE);
                        }
                    }
                }
            }
        }
        if (pSw3)
        {
            CRect rcS3{};
            pSw3->GetWindowRect(&rcS3); ScreenToClient(&rcS3);
            pSw3->SetWindowPos(nullptr, rcS3.left, rcS3.top, swW, swH, SWP_NOZORDER | SWP_NOACTIVATE);
        }
    }

    // Keep single unified "Opções de Métricas..." button with IDI_ITEM icon (legacy second button is hidden above)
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
    m_toolTip.SetMaxTipWidth(theApp.DPI(900));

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
    AlignTaskbarCombos(this);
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
                bool background_transparent = m_data.IsTaskbarTransparent();
                COLORREF newBack = picked;
                COLORREF newTrans = m_data.transparent_color;
                if (background_transparent)
                {
                    TaskBarSettingData tmp = m_data;
                    tmp.back_color = newBack;
                    tmp.SetTaskabrTransparent(true);
                    newBack = tmp.back_color;
                    newTrans = tmp.transparent_color;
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
    // TODO: Add control notification handler code here
    bool checked = (m_background_transparent_chk.GetCheck() != 0);
    m_data.SetTaskabrTransparent(checked);
    m_style_modified = true;
    EnableControl();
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
    AlignTaskbarCombos(this);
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
        // Auto-turn off Transparent (for >0%) and auto-enable Direct2D (for <100%) so the slider always works visibly for any color
        if (m_data.IsTaskbarTransparent() && bgPct > 0)
        {
            m_data.SetTaskabrTransparent(false);
            theApp.m_taskbar_data.SetTaskabrTransparent(false);
            m_background_transparent_chk.SetCheck(BST_UNCHECKED);
        }
        if (bgPct < 100 && m_data.disable_d2d)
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
