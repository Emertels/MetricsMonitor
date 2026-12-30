// MainWndSettingsDlg.cpp : implementation file
//

#include "stdafx.h"
#include "TrafficMonitor.h"
#include "MainWndSettingsDlg.h"
#include "afxdialogex.h"
#include "CMFCColorDialogEx.h"
#include "DisplayTextSettingDlg.h"
#include "FileDialogEx.h"
#include "TrafficMonitorDlg.h"
#include "OptionsDlg.h"
#include "LocalizedExtras.h"
#include "SkinManager.h"
#include "DarkModeHelper.h"
#include "BackupDlg.h"

// CMainWndSettingsDlg dialog

IMPLEMENT_DYNAMIC(CMainWndSettingsDlg, CTabDlg)

CMainWndSettingsDlg::CMainWndSettingsDlg(CWnd* pParent /*=NULL*/)
    : CTabDlg(IDD_MAIN_WND_SETTINGS_DIALOG, pParent)
{

}

CMainWndSettingsDlg::~CMainWndSettingsDlg()
{
}

void CMainWndSettingsDlg::SetControlMouseWheelEnable(bool enable)
{
    m_unit_combo.SetMouseWheelEnable(enable);
    m_double_click_combo.SetMouseWheelEnable(enable);
    m_font_size_edit.SetMouseWheelEnable(enable);
    m_memory_display_combo.SetMouseWheelEnable(enable);
}

bool CMainWndSettingsDlg::InitializeControls()
{
    RepositionTextBasedControls({
        { CtrlTextInfo::L4, IDC_FONT_STATIC },
        { CtrlTextInfo::C0, IDC_FONT_NAME_EDIT },
        { CtrlTextInfo::R1, IDC_FONT_SIZE_STATIC },
        { CtrlTextInfo::R2, IDC_FONT_SIZE_EDIT },
        { CtrlTextInfo::R3, IDC_SET_FONT_BUTTON, CtrlTextInfo::W16 }
        });
    RepositionTextBasedControls({
        { CtrlTextInfo::L2, IDC_TXT_COLOR_LABEL_STATIC },
        { CtrlTextInfo::L1, IDC_TEXT_COLOR_STATIC },
        { CtrlTextInfo::C0, IDC_SPECIFY_EACH_ITEM_COLOR_CHECK, CtrlTextInfo::W16 },
        { CtrlTextInfo::R1, IDC_RESOTRE_SKIN_DEFAULT_BUTTON, CtrlTextInfo::W16 }
    });

    RepositionTextBasedControls({
        { CtrlTextInfo::L4, IDC_DISPLAY_TEXT_SETTING_BUTTON, CtrlTextInfo::W16 }
    });

    RepositionTextBasedControls({
        { CtrlTextInfo::L1, IDC_MEMORY_DISPLAY_MODE_STATIC },
        { CtrlTextInfo::C0, IDC_MEMORY_DISPLAY_COMBO }
    });

    RepositionTextBasedControls({
        { CtrlTextInfo::L1, IDC_DOUBLE_CLICK_ACTION_STATIC },
        { CtrlTextInfo::C0, IDC_DOUBLE_CLICK_COMBO },
        { CtrlTextInfo::L1, IDC_EXE_PATH_STATIC },
        { CtrlTextInfo::C0, IDC_EXE_PATH_EDIT },
        { CtrlTextInfo::R1, IDC_BROWSE_BUTTON }
    });
    auto AlignMainCombos = [this]() {
        int dpi = static_cast<int>(::GetDpiForWindow(m_hWnd));
        if (dpi <= 0) dpi = 96;
        auto pushBelow = [&](UINT chkId, UINT lblId, UINT cmbId) {
            CWnd* pChk = GetDlgItem(chkId);
            CWnd* pLbl = GetDlgItem(lblId);
            CWnd* pCmb = GetDlgItem(cmbId);
            if (!pChk || !pLbl || !pCmb) return;
            CRect rcChk{}, rcLbl{}, rcCmb{};
            pChk->GetWindowRect(&rcChk); ScreenToClient(&rcChk);
            pLbl->GetWindowRect(&rcLbl); ScreenToClient(&rcLbl);
            pCmb->GetWindowRect(&rcCmb); ScreenToClient(&rcCmb);
            int minTop = rcChk.bottom + ::MulDiv(5, dpi, 96);
            if (rcCmb.top < minTop)
            {
                int dy = minTop - rcCmb.top;
                pCmb->SetWindowPos(nullptr, rcCmb.left, rcCmb.top + dy, 0, 0, SWP_NOZORDER | SWP_NOSIZE | SWP_NOACTIVATE);
                pLbl->SetWindowPos(nullptr, rcLbl.left, rcLbl.top + dy, 0, 0, SWP_NOZORDER | SWP_NOSIZE | SWP_NOACTIVATE);
            }
        };
        pushBelow(IDC_SHOW_TOOL_TIP_CHK, IDC_MEMORY_DISPLAY_MODE_STATIC, IDC_MEMORY_DISPLAY_COMBO);
        pushBelow(IDC_FULLSCREEN_HIDE_CHECK, IDC_DOUBLE_CLICK_ACTION_STATIC, IDC_DOUBLE_CLICK_COMBO);
        DarkMode::AlignLabelAndCombo(this, IDC_MEMORY_DISPLAY_MODE_STATIC, IDC_MEMORY_DISPLAY_COMBO, dpi, 90);
        DarkMode::AlignLabelAndCombo(this, IDC_DOUBLE_CLICK_ACTION_STATIC, IDC_DOUBLE_CLICK_COMBO, dpi, 100);
        DarkMode::AutoSizeTogglesSafe(this, dpi);
    };
    AlignMainCombos();

    return true;
}

namespace
{
    constexpr UINT IDC_MAIN_OTHER_FUNCS_GROUP = 0x7600;
    constexpr UINT IDC_MAIN_QUICK_SKIN_BTN    = 0x7601;
    constexpr UINT IDC_MAIN_QUICK_ICON_BTN    = 0x7602;
    constexpr UINT IDC_MAIN_QUICK_HISTORY_BTN  = 0x7603;
    constexpr UINT IDC_MAIN_QUICK_PLUGINS_BTN  = 0x7604;
    constexpr UINT IDC_MAIN_CLOSE_ACTION_LBL   = 0x7605;
    constexpr UINT IDC_MAIN_CLOSE_ACTION_CMB   = 0x7606;
    constexpr UINT IDC_MAIN_RESET_FACTORY_BTN  = 0x7607;
    constexpr UINT IDC_MAIN_BACKUP_BTN         = 0x7608;
    constexpr UINT IDC_MAIN_CLOSE_ACTION_ICON  = 0x7609;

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
}

void CMainWndSettingsDlg::CreateOtherFunctionsSection()
{
    if (m_other_funcs_group.GetSafeHwnd())
        return;

    CFont* pFont = GetFont();
    DWORD btnStyle = WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON;
    CRect rcZero(0, 0, 10, 10);

    m_other_funcs_group.Create(L"", WS_CHILD | WS_VISIBLE | BS_GROUPBOX, rcZero, this, IDC_MAIN_OTHER_FUNCS_GROUP);
    m_quick_skin_btn.Create(L"", btnStyle, rcZero, this, IDC_MAIN_QUICK_SKIN_BTN);
    m_quick_icon_btn.Create(L"", btnStyle, rcZero, this, IDC_MAIN_QUICK_ICON_BTN);
    m_quick_history_btn.Create(L"", btnStyle, rcZero, this, IDC_MAIN_QUICK_HISTORY_BTN);
    m_quick_plugins_btn.Create(L"", btnStyle, rcZero, this, IDC_MAIN_QUICK_PLUGINS_BTN);
    m_close_action_icon.Create(L"", WS_CHILD | WS_VISIBLE | SS_ICON | SS_CENTERIMAGE, rcZero, this, IDC_MAIN_CLOSE_ACTION_ICON);
    m_close_action_label.Create(L"", WS_CHILD | WS_VISIBLE | SS_LEFT | SS_CENTERIMAGE, rcZero, this, IDC_MAIN_CLOSE_ACTION_LBL);
    m_close_action_combo.Create(WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_VSCROLL | CBS_DROPDOWNLIST, CRect(0, 0, 220, 120), this, IDC_MAIN_CLOSE_ACTION_CMB);
    m_reset_factory_btn.Create(L"", btnStyle, rcZero, this, IDC_MAIN_RESET_FACTORY_BTN);
    m_backup_btn.Create(L"", btnStyle, rcZero, this, IDC_MAIN_BACKUP_BTN);

    if (pFont)
    {
        m_other_funcs_group.SetFont(pFont);
        m_quick_skin_btn.SetFont(pFont);
        m_quick_icon_btn.SetFont(pFont);
        m_quick_history_btn.SetFont(pFont);
        m_quick_plugins_btn.SetFont(pFont);
        m_close_action_label.SetFont(pFont);
        m_close_action_combo.SetFont(pFont);
        m_reset_factory_btn.SetFont(pFont);
        m_backup_btn.SetFont(pFont);
    }

    m_quick_skin_btn.SetIcon(theApp.GetMenuIcon(IDI_SKIN));
    m_quick_icon_btn.SetIcon(theApp.GetMenuIcon(IDI_NOTIFY));
    m_quick_history_btn.SetIcon(theApp.GetMenuIcon(IDI_STATISTICS));
    m_quick_plugins_btn.SetIcon(theApp.GetMenuIcon(IDI_PLUGINS));
    m_reset_factory_btn.SetIcon(DarkMode::CreateMonochromeMenuIcon(9, theApp.DPI(16)));
    m_backup_btn.SetIcon(DarkMode::CreateMonochromeMenuIcon(8, theApp.DPI(16)));
    m_close_action_icon.SetIcon(DarkMode::CreateMonochromeMenuIcon(10, theApp.DPI(16)));
    m_close_action_combo.SetMouseWheelEnable(false);

    DarkMode::ApplyToControl(m_other_funcs_group.GetSafeHwnd());
    DarkMode::ApplyToControl(m_quick_skin_btn.GetSafeHwnd());
    DarkMode::ApplyToControl(m_quick_icon_btn.GetSafeHwnd());
    DarkMode::ApplyToControl(m_quick_history_btn.GetSafeHwnd());
    DarkMode::ApplyToControl(m_quick_plugins_btn.GetSafeHwnd());
    DarkMode::ApplyToControl(m_close_action_combo.GetSafeHwnd());
    DarkMode::ApplyToControl(m_reset_factory_btn.GetSafeHwnd());
    DarkMode::ApplyToControl(m_backup_btn.GetSafeHwnd());

    UpdateOtherFunctionsTexts();
    LayoutOtherFunctionsSection();
}

void CMainWndSettingsDlg::UpdateOtherFunctionsTexts()
{
    if (!m_other_funcs_group.GetSafeHwnd())
        return;
    m_other_funcs_group.SetWindowTextW(StripMenuMnemonic(theApp.m_str_table.LoadMenuText(L"TXT_OTHER_FUNCTIONS")));
    m_quick_skin_btn.SetWindowTextW(L" " + StripMenuMnemonic(theApp.m_str_table.LoadMenuText(L"TXT_CHANGE_SKIN")));
    m_quick_icon_btn.SetWindowTextW(L" " + StripMenuMnemonic(theApp.m_str_table.LoadMenuText(L"TXT_CHANGE_NOTIFY_ICON")));
    m_quick_history_btn.SetWindowTextW(L" " + StripMenuMnemonic(theApp.m_str_table.LoadMenuText(L"TXT_HISTORY_TRAFFIC_STATISTICS")));
    m_quick_plugins_btn.SetWindowTextW(StripMenuMnemonic(theApp.m_str_table.LoadMenuText(L"TXT_PLUGIN_MANAGE")));

    CString closeLbl, toTrayTxt, exitAppTxt;
    LocalizedExtras::GetCloseActionTexts(closeLbl, toTrayTxt, exitAppTxt);
    m_close_action_label.SetWindowTextW(closeLbl);
    m_close_action_combo.ResetContent();
    m_close_action_combo.AddString(toTrayTxt);
    m_close_action_combo.AddString(exitAppTxt);
    m_close_action_combo.SetCurSel(theApp.m_general_data.close_button_exits_app ? 1 : 0);

    CString resetTxt, dummy1, dummy2;
    LocalizedExtras::GetResetFactoryTexts(resetTxt, dummy1, dummy2);
    m_reset_factory_btn.SetWindowTextW(L" " + resetTxt);
    m_backup_btn.SetWindowTextW(CString(L" ") + LocalizedExtras::GetBackupTexts().btn_label);
}

void CMainWndSettingsDlg::LayoutOtherFunctionsSection()
{
    if (!m_other_funcs_group.GetSafeHwnd() || !::IsWindow(m_hWnd))
        return;
    CWnd* pAnchor = GetDlgItem(IDC_DOUBLE_CLICK_COMBO);
    CWnd* pAnchorLbl = GetDlgItem(IDC_DOUBLE_CLICK_ACTION_STATIC);
    CWnd* pRightRef = GetDlgItem(IDC_SET_FONT_BUTTON);
    if (!pAnchor || !pAnchorLbl)
        return;

    int dpi = static_cast<int>(::GetDpiForWindow(m_hWnd));
    if (dpi <= 0) dpi = 96;
    auto S = [dpi](int v) { return ::MulDiv(v, dpi, 96); };

    CRect rcClient{}, rcAnchor{}, rcLbl{}, rcRight{};
    GetClientRect(&rcClient);
    pAnchor->GetWindowRect(&rcAnchor); ScreenToClient(&rcAnchor);
    pAnchorLbl->GetWindowRect(&rcLbl); ScreenToClient(&rcLbl);

    int grpLeft = (std::max)(S(6), static_cast<int>(rcLbl.left) - S(6));
    int grpRight = rcClient.right - S(10);
    if (pRightRef)
    {
        pRightRef->GetWindowRect(&rcRight); ScreenToClient(&rcRight);
        if (rcRight.right + S(8) > grpLeft + S(260))
            grpRight = (std::max)(grpRight, static_cast<int>(rcRight.right) + S(8));
        if (grpRight > rcClient.right - S(6))
            grpRight = rcClient.right - S(6);
    }
    int grpTop = rcAnchor.bottom + S(18);
    int padX = S(10);
    int padTop = S(26);
    int colGap = S(12);
    int rowGap = S(10);
    int btnH = S(28);
    int minBtnW = S(160);

    // Paired 3x2 grid: all 6 buttons share the exact same width and height, with icons.
    // Row 1: Change Skin | Change Icon
    // Row 2: Traffic History | Manage Plugins
    // Row 3: Restore Factory Defaults | Backup
    // Row 4 (last): [icon] Close button (x): [combo]
    int colW = (std::max)({ minBtnW,
        DarkMode::MeasureControlTextWidth(m_quick_skin_btn.GetSafeHwnd()) + S(46),
        DarkMode::MeasureControlTextWidth(m_quick_icon_btn.GetSafeHwnd()) + S(46),
        DarkMode::MeasureControlTextWidth(m_quick_history_btn.GetSafeHwnd()) + S(46),
        DarkMode::MeasureControlTextWidth(m_quick_plugins_btn.GetSafeHwnd()) + S(46),
        DarkMode::MeasureControlTextWidth(m_reset_factory_btn.GetSafeHwnd()) + S(46),
        DarkMode::MeasureControlTextWidth(m_backup_btn.GetSafeHwnd()) + S(46) });

    int availW = (grpRight - grpLeft) - padX * 2 - colGap;
    if (availW > 160 && colW * 2 > availW)
        colW = availW / 2;

    int x1 = grpLeft + padX;
    int x2 = x1 + colW + colGap;
    int y1 = grpTop + padTop;
    int y2 = y1 + btnH + rowGap;
    int y3 = y2 + btnH + rowGap;

    // Close button row placed last: "Botão Fechar" [x] [combo]
    int closeY = y3 + btnH + S(16);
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
    m_other_funcs_group.SetWindowPos(nullptr, grpLeft, grpTop, grpRight - grpLeft, grpH, SWP_NOZORDER | SWP_NOACTIVATE);

    m_quick_skin_btn.SetWindowPos(nullptr, x1, y1, colW, btnH, SWP_NOZORDER | SWP_NOACTIVATE);
    m_quick_icon_btn.SetWindowPos(nullptr, x2, y1, colW, btnH, SWP_NOZORDER | SWP_NOACTIVATE);
    m_quick_history_btn.SetWindowPos(nullptr, x1, y2, colW, btnH, SWP_NOZORDER | SWP_NOACTIVATE);
    m_quick_plugins_btn.SetWindowPos(nullptr, x2, y2, colW, btnH, SWP_NOZORDER | SWP_NOACTIVATE);
    m_reset_factory_btn.SetWindowPos(nullptr, x1, y3, colW, btnH, SWP_NOZORDER | SWP_NOACTIVATE);
    m_backup_btn.SetWindowPos(nullptr, x2, y3, colW, btnH, SWP_NOZORDER | SWP_NOACTIVATE);
    m_close_action_label.SetWindowPos(nullptr, x1, closeY + (cmbH - lblH) / 2, lblW, lblH, SWP_NOZORDER | SWP_NOACTIVATE);
    m_close_action_icon.SetWindowPos(nullptr, iconX, closeY + (cmbH - iconSz) / 2, iconSz, iconSz, SWP_NOZORDER | SWP_NOACTIVATE);
    m_close_action_combo.SetWindowPos(nullptr, cmbX, closeY, cmbW, cmbH + S(80), SWP_NOZORDER | SWP_NOACTIVATE);
    m_other_funcs_group.Invalidate(FALSE);
}

void CMainWndSettingsDlg::PostResizeLayout()
{
    if (!::IsWindow(m_hWnd))
        return;
    int dpi = static_cast<int>(::GetDpiForWindow(m_hWnd));
    if (dpi <= 0) dpi = 96;
    // Hide redundant Textos das Métricas button on Main Window tab (kept on Taskbar tab)
    // and shift the Display Text controls up idempotently to start at the button's top.
    if (CWnd* pBtn = GetDlgItem(IDC_DISPLAY_TEXT_SETTING_BUTTON))
    {
        pBtn->ShowWindow(SW_HIDE);
        pBtn->EnableWindow(FALSE);
        pBtn->ModifyStyle(WS_TABSTOP, 0);

        CRect rcBtn{}, rcSwap{};
        pBtn->GetWindowRect(&rcBtn); ScreenToClient(&rcBtn);
        if (CWnd* pSwap = GetDlgItem(IDC_SWITCH_UP_DOWN_CHECK))
        {
            pSwap->GetWindowRect(&rcSwap); ScreenToClient(&rcSwap);
            int curY = rcBtn.top;
            int rowStep = ::MulDiv(20, dpi, 96);
            UINT rowIds[4] = {
                IDC_SWITCH_UP_DOWN_CHECK,
                IDC_SPEED_SHORT_MODE_CHECK2,
                IDC_SEPARATE_VALUE_UNIT_CHECK,
                IDC_SHOW_TOOL_TIP_CHK
            };
            for (UINT id : rowIds)
            {
                if (CWnd* pRow = GetDlgItem(id))
                {
                    CRect rcR{};
                    pRow->GetWindowRect(&rcR); ScreenToClient(&rcR);
                    pRow->SetWindowPos(nullptr, rcR.left, curY, 0, 0, SWP_NOZORDER | SWP_NOSIZE | SWP_NOACTIVATE);
                    curY += rowStep;
                }
            }
        }
    }
    DarkMode::PushRowBelow(this, IDC_SHOW_TOOL_TIP_CHK, IDC_MEMORY_DISPLAY_MODE_STATIC, IDC_MEMORY_DISPLAY_COMBO, dpi, 6);
    DarkMode::PushRowBelow(this, IDC_FULLSCREEN_HIDE_CHECK, IDC_DOUBLE_CLICK_ACTION_STATIC, IDC_DOUBLE_CLICK_COMBO, dpi, 6);
    DarkMode::AlignLabelAndCombo(this, IDC_MEMORY_DISPLAY_MODE_STATIC, IDC_MEMORY_DISPLAY_COMBO, dpi, 90, IDC_HIDE_PERCENTAGE_CHECK);
    DarkMode::AlignLabelAndCombo(this, IDC_DOUBLE_CLICK_ACTION_STATIC, IDC_DOUBLE_CLICK_COMBO, dpi, 100);
    DarkMode::AutoSizeTogglesSafe(this, dpi);
    if (CWnd* pEditWnd = GetDlgItem(IDC_FONT_NAME_EDIT))
    {
        CEdit* pEdit = static_cast<CEdit*>(pEditWnd);
        pEdit->SetSel(0, 0);
        pEdit->SendMessage(EM_SCROLLCARET, 0, 0);
    }
    LayoutOtherFunctionsSection();
}

void CMainWndSettingsDlg::DrawStaticColor()
{
    //CCommon::FillStaticColor(m_color_static, m_data.text_color);
    if (m_data.text_colors.empty())
        return;
    if (m_data.specify_each_item_color)
    {
        int color_num{ static_cast<int>(m_data.text_colors.size()) };
        if (color_num > 16)
            color_num = 16;
        m_color_static.SetColorNum(color_num);
        int index{};
        for (const auto& item : m_data.text_colors)
        {
            m_color_static.SetFillColor(index, item.second);
            index++;
        }
        m_color_static.Invalidate();
    }
    else
    {
        m_color_static.SetColorNum(1);
        m_color_static.SetFillColor(m_data.text_colors.begin()->second);
        m_color_static.Invalidate();
    }
}

void CMainWndSettingsDlg::ApplyMainWndColorsLive(const std::map<CommonDisplayItem, COLORREF>& colors)
{
    m_data.text_colors = colors;
    DrawStaticColor();
}

void CMainWndSettingsDlg::SyncSkinSettings(const SkinSettingData& data)
{
    m_data.FormSkinSettingData(data);
    if (!GetSafeHwnd() || !::IsWindow(GetSafeHwnd()))
        return;
    CheckDlgButton(IDC_SPECIFY_EACH_ITEM_COLOR_CHECK, m_data.specify_each_item_color ? BST_CHECKED : BST_UNCHECKED);
    DrawStaticColor();
    CString curFont;
    GetDlgItemText(IDC_FONT_NAME_EDIT, curFont);
    if (curFont != m_data.font.name)
        SetDlgItemText(IDC_FONT_NAME_EDIT, m_data.font.name);
    if (m_font_size_edit.GetValue() != m_data.font.size)
        m_font_size_edit.SetValue(m_data.font.size);
}

void CMainWndSettingsDlg::IniUnitCombo()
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

void CMainWndSettingsDlg::EnableControl()
{
    bool exe_path_enable = (m_data.double_click_action == DoubleClickAction::SEPCIFIC_APP);
    CWnd* pWnd{};
    pWnd = GetDlgItem(IDC_EXE_PATH_STATIC);
    if (pWnd != nullptr)
        pWnd->ShowWindow(exe_path_enable ? SW_SHOW : SW_HIDE);
    pWnd = GetDlgItem(IDC_EXE_PATH_EDIT);
    if (pWnd != nullptr)
        pWnd->ShowWindow(exe_path_enable ? SW_SHOW : SW_HIDE);
    pWnd = GetDlgItem(IDC_BROWSE_BUTTON);
    if (pWnd != nullptr)
        pWnd->ShowWindow(exe_path_enable ? SW_SHOW : SW_HIDE);
}

void CMainWndSettingsDlg::DoDataExchange(CDataExchange* pDX)
{
    DDX_Control(pDX, IDC_TEXT_COLOR_STATIC, m_color_static);
    CTabDlg::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_HIDE_UNIT_CHECK, m_hide_unit_chk);
    DDX_Control(pDX, IDC_UNIT_COMBO, m_unit_combo);
    DDX_Control(pDX, IDC_FONT_SIZE_EDIT, m_font_size_edit);
    DDX_Control(pDX, IDC_DOUBLE_CLICK_COMBO, m_double_click_combo);
    DDX_Control(pDX, IDC_MEMORY_DISPLAY_COMBO, m_memory_display_combo);
}


BEGIN_MESSAGE_MAP(CMainWndSettingsDlg, CTabDlg)
    //ON_EN_CHANGE(IDC_UPLOAD_EDIT, &CMainWndSettingsDlg::OnEnChangeUploadEdit)
    //ON_EN_CHANGE(IDC_DOWNLOAD_EDIT, &CMainWndSettingsDlg::OnEnChangeDownloadEdit)
    //ON_EN_CHANGE(IDC_CPU_EDIT, &CMainWndSettingsDlg::OnEnChangeCpuEdit)
    //ON_EN_CHANGE(IDC_MEMORY_EDIT, &CMainWndSettingsDlg::OnEnChangeMemoryEdit)
    //ON_BN_CLICKED(IDC_SET_COLOR_BUTTON1, &CMainWndSettingsDlg::OnBnClickedSetColorButton1)
    //ON_BN_CLICKED(IDC_SET_DEFAULT_BUTTON, &CMainWndSettingsDlg::OnBnClickedSetDefaultButton)
    ON_BN_CLICKED(IDC_SET_FONT_BUTTON, &CMainWndSettingsDlg::OnBnClickedSetFontButton)
    ON_BN_CLICKED(IDC_SWITCH_UP_DOWN_CHECK, &CMainWndSettingsDlg::OnBnClickedSwitchUpDownCheck)
    ON_BN_CLICKED(IDC_FULLSCREEN_HIDE_CHECK, &CMainWndSettingsDlg::OnBnClickedFullscreenHideCheck)
    ON_BN_CLICKED(IDC_SPEED_SHORT_MODE_CHECK2, &CMainWndSettingsDlg::OnBnClickedSpeedShortModeCheck2)
    ON_CBN_SELCHANGE(IDC_UNIT_COMBO, &CMainWndSettingsDlg::OnCbnSelchangeUnitCombo)
    ON_BN_CLICKED(IDC_HIDE_UNIT_CHECK, &CMainWndSettingsDlg::OnBnClickedHideUnitCheck)
    ON_BN_CLICKED(IDC_HIDE_PERCENTAGE_CHECK, &CMainWndSettingsDlg::OnBnClickedHidePercentageCheck)
    ON_MESSAGE(WM_STATIC_CLICKED, &CMainWndSettingsDlg::OnStaticClicked)
    ON_BN_CLICKED(IDC_SPECIFY_EACH_ITEM_COLOR_CHECK, &CMainWndSettingsDlg::OnBnClickedSpecifyEachItemColorCheck)
    ON_CBN_SELCHANGE(IDC_DOUBLE_CLICK_COMBO, &CMainWndSettingsDlg::OnCbnSelchangeDoubleClickCombo)
    ON_BN_CLICKED(IDC_SEPARATE_VALUE_UNIT_CHECK, &CMainWndSettingsDlg::OnBnClickedSeparateValueUnitCheck)
    ON_BN_CLICKED(IDC_UNIT_BYTE_RADIO, &CMainWndSettingsDlg::OnBnClickedUnitByteRadio)
    ON_BN_CLICKED(IDC_UNIT_BIT_RADIO, &CMainWndSettingsDlg::OnBnClickedUnitBitRadio)
    ON_BN_CLICKED(IDC_SHOW_TOOL_TIP_CHK, &CMainWndSettingsDlg::OnBnClickedShowToolTipChk)
    ON_BN_CLICKED(IDC_BROWSE_BUTTON, &CMainWndSettingsDlg::OnBnClickedBrowseButton)
    ON_BN_CLICKED(IDC_DISPLAY_TEXT_SETTING_BUTTON, &CMainWndSettingsDlg::OnBnClickedDisplayTextSettingButton)
    ON_CBN_SELCHANGE(IDC_MEMORY_DISPLAY_COMBO, &CMainWndSettingsDlg::OnCbnSelchangeMemoryDisplayCombo)
    ON_BN_CLICKED(IDC_ALWAYS_ON_TOP_CHECK, &CMainWndSettingsDlg::OnBnClickedAlwaysOnTopCheck)
    ON_BN_CLICKED(IDC_MOUSE_PENETRATE_CHECK, &CMainWndSettingsDlg::OnBnClickedMousePenetrateCheck)
    ON_BN_CLICKED(IDC_LOCK_WINDOW_POS_CHECK, &CMainWndSettingsDlg::OnBnClickedLockWindowPosCheck)
    ON_BN_CLICKED(IDC_ALOW_OUT_OF_BORDER_CHECK, &CMainWndSettingsDlg::OnBnClickedAlowOutOfBorderCheck)
    ON_BN_CLICKED(IDC_RESOTRE_SKIN_DEFAULT_BUTTON, &CMainWndSettingsDlg::OnBnClickedResotreSkinDefaultButton)
    ON_EN_CHANGE(IDC_FONT_SIZE_EDIT, &CMainWndSettingsDlg::OnEnChangeFontSizeEdit)
    ON_BN_CLICKED(IDC_MAIN_QUICK_SKIN_BTN, &CMainWndSettingsDlg::OnBnClickedQuickSkin)
    ON_BN_CLICKED(IDC_MAIN_QUICK_ICON_BTN, &CMainWndSettingsDlg::OnBnClickedQuickIcon)
    ON_BN_CLICKED(IDC_MAIN_QUICK_HISTORY_BTN, &CMainWndSettingsDlg::OnBnClickedQuickHistory)
    ON_BN_CLICKED(IDC_MAIN_QUICK_PLUGINS_BTN, &CMainWndSettingsDlg::OnBnClickedQuickPlugins)
    ON_CBN_SELCHANGE(IDC_MAIN_CLOSE_ACTION_CMB, &CMainWndSettingsDlg::OnCbnSelchangeMainCloseAction)
    ON_BN_CLICKED(IDC_MAIN_RESET_FACTORY_BTN, &CMainWndSettingsDlg::OnBnClickedMainResetFactory)
    ON_BN_CLICKED(IDC_MAIN_BACKUP_BTN, &CMainWndSettingsDlg::OnBnClickedMainBackup)
END_MESSAGE_MAP()


// CMainWndSettingsDlg message handlers


BOOL CMainWndSettingsDlg::OnInitDialog()
{
    CTabDlg::OnInitDialog();

    // TODO:  Add extra initialization here

    //Initialize states of all controls
    SetDlgItemText(IDC_FONT_NAME_EDIT, m_data.font.name);
    if (CEdit* pEdit = static_cast<CEdit*>(GetDlgItem(IDC_FONT_NAME_EDIT)))
        pEdit->SetSel(0, 0);
    //wchar_t buff[16];
    //swprintf_s(buff, L"%d", m_data.font_size);
    //SetDlgItemText(IDC_FONT_SIZE_EDIT, buff);
    m_font_size_edit.SetRange(5, 72);
    m_font_size_edit.SetValue(m_data.font.size);

    //SetDlgItemText(IDC_UPLOAD_EDIT, m_data.disp_str.Get(TDI_UP).c_str());
    //SetDlgItemText(IDC_DOWNLOAD_EDIT, m_data.disp_str.Get(TDI_DOWN).c_str());
    //SetDlgItemText(IDC_CPU_EDIT, m_data.disp_str.Get(TDI_CPU).c_str());
    //SetDlgItemText(IDC_MEMORY_EDIT, m_data.disp_str.Get(TDI_MEMORY).c_str());

    ((CButton*)GetDlgItem(IDC_SWITCH_UP_DOWN_CHECK))->SetCheck(m_data.swap_up_down);
    ((CButton*)GetDlgItem(IDC_FULLSCREEN_HIDE_CHECK))->SetCheck(m_data.hide_main_wnd_when_fullscreen);
    ((CButton*)GetDlgItem(IDC_SPEED_SHORT_MODE_CHECK2))->SetCheck(m_data.speed_short_mode);
    ((CButton*)GetDlgItem(IDC_SEPARATE_VALUE_UNIT_CHECK))->SetCheck(m_data.separate_value_unit_with_space);
    ((CButton*)GetDlgItem(IDC_SHOW_TOOL_TIP_CHK))->SetCheck(m_data.show_tool_tip);

    if (CWnd* pBtn = GetDlgItem(IDC_DISPLAY_TEXT_SETTING_BUTTON))
    {
        pBtn->ShowWindow(SW_HIDE);
        pBtn->EnableWindow(FALSE);
        pBtn->ModifyStyle(WS_TABSTOP, 0);
    }
    m_color_static.SetLinkCursor();
    DrawStaticColor();

    m_toolTip.Create(this);
    DarkMode::ApplyToTooltip(m_toolTip.GetSafeHwnd());
    m_toolTip.SetMaxTipWidth(theApp.DPI(300));
    m_toolTip.AddTool(GetDlgItem(IDC_SPEED_SHORT_MODE_CHECK2), CCommon::LoadText(IDS_SPEED_SHORT_MODE_TIP));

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

    if (m_text_disable)
    {
        //GetDlgItem(IDC_UPLOAD_EDIT)->EnableWindow(FALSE);
        //GetDlgItem(IDC_DOWNLOAD_EDIT)->EnableWindow(FALSE);
        //GetDlgItem(IDC_CPU_EDIT)->EnableWindow(FALSE);
        //GetDlgItem(IDC_MEMORY_EDIT)->EnableWindow(FALSE);
        m_data.swap_up_down = false;
        ((CButton*)GetDlgItem(IDC_SWITCH_UP_DOWN_CHECK))->SetCheck(FALSE);
        GetDlgItem(IDC_SWITCH_UP_DOWN_CHECK)->EnableWindow(FALSE);
        //GetDlgItem(IDC_SET_DEFAULT_BUTTON)->EnableWindow(FALSE);
    }

    CheckDlgButton(IDC_SPECIFY_EACH_ITEM_COLOR_CHECK, m_data.specify_each_item_color);

    m_double_click_combo.AddString(CCommon::LoadText(IDS_OPEN_CONNECTION_DETIAL));
    m_double_click_combo.AddString(CCommon::LoadText(IDS_OPEN_HISTORICAL_TRAFFIC));
    m_double_click_combo.AddString(CCommon::LoadText(IDS_SHOW_HIDE_MORE_INFO));
    m_double_click_combo.AddString(CCommon::LoadText(IDS_OPEN_OPTION_SETTINGS));
    m_double_click_combo.AddString(CCommon::LoadText(IDS_OPEN_TASK_MANAGER));
    m_double_click_combo.AddString(CCommon::LoadText(IDS_SPECIFIC_APP));
    m_double_click_combo.AddString(CCommon::LoadText(IDS_CHANGE_SKIN));
    m_double_click_combo.AddString(CCommon::LoadText(IDS_NONE));
    m_double_click_combo.SetCurSel(static_cast<int>(m_data.double_click_action));

    SetDlgItemText(IDC_EXE_PATH_EDIT, m_data.double_click_exe.c_str());
    EnableControl();

    //Initialize memory display mode dropdown list
    m_memory_display_combo.AddString(CCommon::LoadText(IDS_USAGE_PERCENTAGE));
    m_memory_display_combo.AddString(CCommon::LoadText(IDS_MEMORY_USED));
    m_memory_display_combo.AddString(CCommon::LoadText(IDS_MEMORY_AVAILABLE));
    m_memory_display_combo.SetCurSel(static_cast<int>(m_data.memory_display));

    CheckDlgButton(IDC_ALWAYS_ON_TOP_CHECK, m_data.m_always_on_top);
    CheckDlgButton(IDC_MOUSE_PENETRATE_CHECK, m_data.m_mouse_penetrate);
    CheckDlgButton(IDC_LOCK_WINDOW_POS_CHECK, m_data.m_lock_window_pos);
    CheckDlgButton(IDC_ALOW_OUT_OF_BORDER_CHECK, m_data.m_alow_out_of_border);

    {
        int dpi = static_cast<int>(::GetDpiForWindow(m_hWnd));
        if (dpi <= 0) dpi = 96;
        DarkMode::AlignLabelAndCombo(this, IDC_MEMORY_DISPLAY_MODE_STATIC, IDC_MEMORY_DISPLAY_COMBO, dpi, 90);
        DarkMode::AlignLabelAndCombo(this, IDC_DOUBLE_CLICK_ACTION_STATIC, IDC_DOUBLE_CLICK_COMBO, dpi, 100);
        DarkMode::AutoSizeTogglesSafe(this, dpi);
    }
    CreateOtherFunctionsSection();

    ////Make control ignore mouse wheel messages
    //m_unit_combo.SetMouseWheelEnable(false);
    //m_double_click_combo.SetMouseWheelEnable(false);

    return TRUE;  // return TRUE unless you set the focus to a control
                  // Exception: OCX property pages should return FALSE
}


//void CMainWndSettingsDlg::OnEnChangeUploadEdit()
//{
//  // TODO:  If this is a RICHEDIT control, the control will not
//  // send this notification unless you override CTabDlg::OnInitDialog()
//  // function and call CRichEditCtrl().SetEventMask()
//  // with the ENM_CHANGE flag ORed into the mask.
//
//  // TODO:  Add your control notification handler code here
//  CString tmp;
//  GetDlgItemText(IDC_UPLOAD_EDIT, tmp);
//  m_data.disp_str.Get(TDI_UP) = tmp;
//}
//
//
//void CMainWndSettingsDlg::OnEnChangeDownloadEdit()
//{
//  // TODO:  If this is a RICHEDIT control, the control will not
//  // send this notification unless you override CTabDlg::OnInitDialog()
//  // function and call CRichEditCtrl().SetEventMask()
//  // with the ENM_CHANGE flag ORed into the mask.
//
//  // TODO:  Add your control notification handler code here
//  CString tmp;
//  GetDlgItemText(IDC_DOWNLOAD_EDIT, tmp);
//  m_data.disp_str.Get(TDI_DOWN) = tmp;
//}
//
//
//void CMainWndSettingsDlg::OnEnChangeCpuEdit()
//{
//  // TODO:  If this is a RICHEDIT control, the control will not
//  // send this notification unless you override CTabDlg::OnInitDialog()
//  // function and call CRichEditCtrl().SetEventMask()
//  // with the ENM_CHANGE flag ORed into the mask.
//
//  // TODO:  Add your control notification handler code here
//  CString tmp;
//  GetDlgItemText(IDC_CPU_EDIT, tmp);
//  m_data.disp_str.Get(TDI_CPU) = tmp;
//}
//
//
//void CMainWndSettingsDlg::OnEnChangeMemoryEdit()
//{
//  // TODO:  If this is a RICHEDIT control, the control will not
//  // send this notification unless you override CTabDlg::OnInitDialog()
//  // function and call CRichEditCtrl().SetEventMask()
//  // with the ENM_CHANGE flag ORed into the mask.
//
//  // TODO:  Add your control notification handler code here
//  CString tmp;
//  GetDlgItemText(IDC_MEMORY_EDIT, tmp);
//  m_data.disp_str.Get(TDI_MEMORY) = tmp;
//}


//void CMainWndSettingsDlg::OnBnClickedSetDefaultButton()
//{
//  // TODO: Add your control notification handler code here
//  m_data.disp_str.Get(TDI_UP) = CCommon::LoadText(IDS_UPLOAD_DISP, _T(": "));
//  m_data.disp_str.Get(TDI_DOWN) = CCommon::LoadText(IDS_DOWNLOAD_DISP, _T(": "));
//  m_data.disp_str.Get(TDI_CPU) = L"CPU: ";
//  m_data.disp_str.Get(TDI_MEMORY) = CCommon::LoadText(IDS_MEMORY_DISP, _T(": "));
//  SetDlgItemText(IDC_UPLOAD_EDIT, m_data.disp_str.Get(TDI_UP).c_str());
//  SetDlgItemText(IDC_DOWNLOAD_EDIT, m_data.disp_str.Get(TDI_DOWN).c_str());
//  SetDlgItemText(IDC_CPU_EDIT, m_data.disp_str.Get(TDI_CPU).c_str());
//  SetDlgItemText(IDC_MEMORY_EDIT, m_data.disp_str.Get(TDI_MEMORY).c_str());
//}


void CMainWndSettingsDlg::OnBnClickedSetFontButton()
{
    // TODO: Add control notification handler code here
    LOGFONT lf{};
    lf.lfHeight = FontSizeToLfHeight(m_data.font.size);
    lf.lfWeight = (m_data.font.bold ? FW_BOLD : FW_NORMAL);
    lf.lfItalic = m_data.font.italic;
    lf.lfUnderline = m_data.font.underline;
    lf.lfStrikeOut = m_data.font.strike_out;
    lf.lfPitchAndFamily = DEFAULT_PITCH | FF_SWISS;
    //wcsncpy_s(lf.lfFaceName, m_data.font.name.GetString(), 32);
    CCommon::WStringCopy(lf.lfFaceName, 32, m_data.font.name.GetString());
    CCommon::NormalizeFont(lf);
    CFontDialog fontDlg(&lf);   //Construct font dialog initialized with the previous font
    fontDlg.m_cf.Flags |= CF_NOVERTFONTS;   //Filter out vertical fonts starting with "@"
    if (IDOK == fontDlg.DoModal())     // Show font dialog
    {
        //Get font info
        m_data.font.name = fontDlg.GetFaceName();
        m_data.font.size = fontDlg.GetSize() / 10;
        m_data.font.bold = (fontDlg.IsBold() != FALSE);
        m_data.font.italic = (fontDlg.IsItalic() != FALSE);
        m_data.font.underline = (fontDlg.IsUnderline() != FALSE);
        m_data.font.strike_out = (fontDlg.IsStrikeOut() != FALSE);
        //Display font info
        SetDlgItemText(IDC_FONT_NAME_EDIT, m_data.font.name);
    if (CEdit* pEdit = static_cast<CEdit*>(GetDlgItem(IDC_FONT_NAME_EDIT)))
        pEdit->SetSel(0, 0);
        SetDlgItemText(IDC_FONT_SIZE_EDIT, std::to_wstring(m_data.font.size).c_str());
    }
}


void CMainWndSettingsDlg::OnBnClickedSwitchUpDownCheck()
{
    // TODO: Add control notification handler code here
    m_data.swap_up_down = (((CButton*)GetDlgItem(IDC_SWITCH_UP_DOWN_CHECK))->GetCheck() != 0);
}


void CMainWndSettingsDlg::OnBnClickedFullscreenHideCheck()
{
    // TODO: Add control notification handler code here
    m_data.hide_main_wnd_when_fullscreen = (((CButton*)GetDlgItem(IDC_FULLSCREEN_HIDE_CHECK))->GetCheck() != 0);
}


void CMainWndSettingsDlg::OnBnClickedSpeedShortModeCheck2()
{
    // TODO: Add control notification handler code here
    m_data.speed_short_mode = (((CButton*)GetDlgItem(IDC_SPEED_SHORT_MODE_CHECK2))->GetCheck() != 0);
}


void CMainWndSettingsDlg::OnCbnSelchangeUnitCombo()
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


void CMainWndSettingsDlg::OnBnClickedHideUnitCheck()
{
    // TODO: Add control notification handler code here
    m_data.hide_unit = (m_hide_unit_chk.GetCheck() != 0);
}


BOOL CMainWndSettingsDlg::PreTranslateMessage(MSG* pMsg)
{
    // TODO: Add specialized code here and/or call the base class
    if (pMsg->message == WM_MOUSEMOVE)
        m_toolTip.RelayEvent(pMsg);

    return CTabDlg::PreTranslateMessage(pMsg);
}


void CMainWndSettingsDlg::OnOK()
{
    // TODO: Add specialized code here and/or call the base class
    //Get font settings
    int font_size;
    font_size = m_font_size_edit.GetValue();
    if (font_size > MAX_FONT_SIZE || font_size < MIN_FONT_SIZE)
    {
        CString info;
        info.Format(CCommon::LoadText(IDS_FONT_SIZE_WARNING), MIN_FONT_SIZE, MAX_FONT_SIZE);
        CCommon::MessageBoxDark(m_hWnd, info, APP_NAME, MB_OK | MB_ICONWARNING);
    }
    else
    {
        m_data.font.size = font_size;
    }
    GetDlgItemText(IDC_FONT_NAME_EDIT, m_data.font.name);

    CTabDlg::OnOK();
}


void CMainWndSettingsDlg::OnBnClickedHidePercentageCheck()
{
    // TODO: Add control notification handler code here
    m_data.hide_percent = (((CButton*)GetDlgItem(IDC_HIDE_PERCENTAGE_CHECK))->GetCheck() != 0);
}


afx_msg LRESULT CMainWndSettingsDlg::OnStaticClicked(WPARAM wParam, LPARAM lParam)
{
    switch (::GetDlgCtrlID(((CWnd*)wParam)->m_hWnd))
    {
    case IDC_TEXT_COLOR_STATIC:
    {
        //Set text color
        if (m_data.specify_each_item_color)
        {
            HWND existing = CBaseDialog::GetUniqueHandel(_T("MainWndColorDlg"));
            if (existing != NULL && ::IsWindow(existing))
            {
                ::ShowWindow(existing, SW_RESTORE);
                ::SetForegroundWindow(existing);
                break;
            }
            CMainWndColorDlg* pDlg = new CMainWndColorDlg(m_data.text_colors, CWnd::GetDesktopWindow());
            pDlg->SetModeless(true);
            pDlg->SetApplyCallback([](const std::map<CommonDisplayItem, COLORREF>& colors) {
                theApp.m_main_wnd_data.text_colors = colors;
                HWND hOpt = CBaseDialog::GetUniqueHandel(_T("OptionsDlg"));
                if (hOpt != NULL && ::IsWindow(hOpt))
                {
                    if (COptionsDlg* pOpt = dynamic_cast<COptionsDlg*>(CWnd::FromHandlePermanent(hOpt)))
                    {
                        pOpt->m_tab1_dlg.ApplyMainWndColorsLive(colors);
                        pOpt->SnapshotSavedData();
                    }
                }
                if (CTrafficMonitorDlg* pMain = CTrafficMonitorDlg::Instance())
                {
                    pMain->SetTextFont();
                    pMain->Invalidate(FALSE);
                }
                theApp.SaveConfig();
            });
            if (pDlg->Create(IDD_MAIN_COLOR_DIALOG, CWnd::GetDesktopWindow()))
                pDlg->ShowWindow(SW_SHOW);
            else
                delete pDlg;
        }
        else if (!m_data.text_colors.empty())
        {
            CMFCColorDialogEx colorDlg(m_data.text_colors.begin()->second, 0, this);
            if (colorDlg.DoModal() == IDOK)
            {
                m_data.text_colors.begin()->second = colorDlg.GetColor();
                DrawStaticColor();
            }
        }
        break;
    }
    default:
        break;
    }
    return 0;
}


void CMainWndSettingsDlg::OnBnClickedSpecifyEachItemColorCheck()
{
    m_data.specify_each_item_color = (((CButton*)GetDlgItem(IDC_SPECIFY_EACH_ITEM_COLOR_CHECK))->GetCheck() != 0);
    if (m_data.specify_each_item_color)
    {
        // Default every item color to pure white when enabling per-item colors
        constexpr COLORREF kWhite = RGB(255, 255, 255);
        for (auto& kv : m_data.text_colors)
            kv.second = kWhite;
        if (CTrafficMonitorDlg* pMainWnd = CTrafficMonitorDlg::Instance())
        {
            std::set<CommonDisplayItem> all_skin_items;
            pMainWnd->GetCurSkin().GetSkinDisplayItems(all_skin_items);
            for (const auto& it : all_skin_items)
                m_data.text_colors[it] = kWhite;
        }
        HWND hCol = CBaseDialog::GetUniqueHandel(_T("MainWndColorDlg"));
        if (hCol != NULL && ::IsWindow(hCol))
        {
            if (auto* pCol = dynamic_cast<CMainWndColorDlg*>(CWnd::FromHandlePermanent(hCol)))
                pCol->ReloadColors(m_data.text_colors);
        }
    }
    DrawStaticColor();
}


void CMainWndSettingsDlg::OnCbnSelchangeDoubleClickCombo()
{
    // TODO: Add control notification handler code here
    m_data.double_click_action = static_cast<DoubleClickAction>(m_double_click_combo.GetCurSel());
    EnableControl();
}


void CMainWndSettingsDlg::OnBnClickedSeparateValueUnitCheck()
{
    // TODO: Add control notification handler code here
    m_data.separate_value_unit_with_space = (((CButton*)GetDlgItem(IDC_SEPARATE_VALUE_UNIT_CHECK))->GetCheck() != 0);
}


void CMainWndSettingsDlg::OnBnClickedUnitByteRadio()
{
    // TODO: Add control notification handler code here
    m_data.unit_byte = true;
    IniUnitCombo();
}


void CMainWndSettingsDlg::OnBnClickedUnitBitRadio()
{
    // TODO: Add control notification handler code here
    m_data.unit_byte = false;
    IniUnitCombo();
}


void CMainWndSettingsDlg::OnBnClickedShowToolTipChk()
{
    // TODO: Add control notification handler code here
    m_data.show_tool_tip = (((CButton*)GetDlgItem(IDC_SHOW_TOOL_TIP_CHK))->GetCheck() != 0);
}


void CMainWndSettingsDlg::OnBnClickedBrowseButton()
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


void CMainWndSettingsDlg::OnBnClickedDisplayTextSettingButton()
{
    HWND existing = CBaseDialog::GetUniqueHandel(_T("DisplayTextSettingDlg_Main"));
    if (existing != NULL && ::IsWindow(existing))
    {
        ::ShowWindow(existing, SW_RESTORE);
        ::SetForegroundWindow(existing);
        return;
    }
    CDisplayTextSettingDlg* pDlg = new CDisplayTextSettingDlg(m_data.disp_str, true, CWnd::GetDesktopWindow());
    pDlg->SetModeless(true);
    pDlg->SetApplyCallback([](const DispStrings& updated) {
        theApp.m_main_wnd_data.disp_str = updated;
        HWND hOpt = CBaseDialog::GetUniqueHandel(_T("OptionsDlg"));
        if (hOpt != NULL && ::IsWindow(hOpt))
        {
            if (COptionsDlg* pOpt = dynamic_cast<COptionsDlg*>(CWnd::FromHandlePermanent(hOpt)))
                pOpt->m_tab1_dlg.m_data.disp_str = updated;
        }
        if (CTrafficMonitorDlg* pMain = CTrafficMonitorDlg::Instance())
        {
            pMain->SetTextFont();
            pMain->Invalidate(FALSE);
        }
        theApp.SaveConfig();
    });
    if (pDlg->Create(IDD_DISPLAY_TEXT_SETTINGS_DIALOG, CWnd::GetDesktopWindow()))
        pDlg->ShowWindow(SW_SHOW);
    else
        delete pDlg;
}


void CMainWndSettingsDlg::OnCbnSelchangeMemoryDisplayCombo()
{
    // TODO: Add control notification handler code here
    m_data.memory_display = static_cast<MemoryDisplay>(m_memory_display_combo.GetCurSel());
}


void CMainWndSettingsDlg::OnBnClickedAlwaysOnTopCheck()
{
    // TODO: Add control notification handler code here
    m_data.m_always_on_top = IsDlgButtonChecked(IDC_ALWAYS_ON_TOP_CHECK) != 0;
}


void CMainWndSettingsDlg::OnBnClickedMousePenetrateCheck()
{
    // TODO: Add control notification handler code here
    m_data.m_mouse_penetrate = IsDlgButtonChecked(IDC_MOUSE_PENETRATE_CHECK) != 0;
}


void CMainWndSettingsDlg::OnBnClickedLockWindowPosCheck()
{
    // TODO: Add control notification handler code here
    m_data.m_lock_window_pos = IsDlgButtonChecked(IDC_LOCK_WINDOW_POS_CHECK) != 0;
}


void CMainWndSettingsDlg::OnBnClickedAlowOutOfBorderCheck()
{
    // TODO: Add control notification handler code here
    m_data.m_alow_out_of_border = IsDlgButtonChecked(IDC_ALOW_OUT_OF_BORDER_CHECK) != 0;
}


void CMainWndSettingsDlg::OnBnClickedResotreSkinDefaultButton()
{
    SkinSettingData skin_setting_data;
    CTrafficMonitorDlg* pMainWnd = CTrafficMonitorDlg::Instance();
    if (pMainWnd != nullptr)
    {
        CSkinManager::SkinSettingDataFronSkin(skin_setting_data, pMainWnd->GetCurSkin());
        // Restore the skin's own default colors and specify_each_item_color flag from skin.xml
        m_data.text_colors = skin_setting_data.text_colors;
        std::set<CommonDisplayItem> all_skin_items;
        pMainWnd->GetCurSkin().GetSkinDisplayItems(all_skin_items);
        COLORREF fallbackClr = m_data.text_colors.empty() ? RGB(255, 255, 255) : m_data.text_colors.begin()->second;
        for (const auto& it : all_skin_items)
        {
            if (m_data.text_colors.find(it) == m_data.text_colors.end())
                m_data.text_colors[it] = fallbackClr;
        }
        m_data.specify_each_item_color = skin_setting_data.specify_each_item_color;
        m_data.font = skin_setting_data.font;

        SetDlgItemText(IDC_FONT_NAME_EDIT, m_data.font.name);
        if (CEdit* pEdit = static_cast<CEdit*>(GetDlgItem(IDC_FONT_NAME_EDIT)))
            pEdit->SetSel(0, 0);
        SetDlgItemText(IDC_FONT_SIZE_EDIT, std::to_wstring(m_data.font.size).c_str());
        CheckDlgButton(IDC_SPECIFY_EACH_ITEM_COLOR_CHECK, m_data.specify_each_item_color);
        DrawStaticColor();
        HWND hCol = CBaseDialog::GetUniqueHandel(_T("MainWndColorDlg"));
        if (hCol != NULL && ::IsWindow(hCol))
        {
            if (auto* pCol = dynamic_cast<CMainWndColorDlg*>(CWnd::FromHandlePermanent(hCol)))
                pCol->ReloadColors(m_data.text_colors);
        }
    }
}


void CMainWndSettingsDlg::OnEnChangeFontSizeEdit()
{
    m_data.font.size = m_font_size_edit.GetValue();
}

void CMainWndSettingsDlg::RefreshComboTexts()
{
    IniUnitCombo();

    int dc_sel = m_double_click_combo.GetCurSel();
    m_double_click_combo.ResetContent();
    m_double_click_combo.AddString(CCommon::LoadText(IDS_OPEN_CONNECTION_DETIAL));
    m_double_click_combo.AddString(CCommon::LoadText(IDS_OPEN_HISTORICAL_TRAFFIC));
    m_double_click_combo.AddString(CCommon::LoadText(IDS_SHOW_HIDE_MORE_INFO));
    m_double_click_combo.AddString(CCommon::LoadText(IDS_OPEN_OPTION_SETTINGS));
    m_double_click_combo.AddString(CCommon::LoadText(IDS_OPEN_TASK_MANAGER));
    m_double_click_combo.AddString(CCommon::LoadText(IDS_SPECIFIC_APP));
    m_double_click_combo.AddString(CCommon::LoadText(IDS_CHANGE_SKIN));
    m_double_click_combo.AddString(CCommon::LoadText(IDS_NONE));
    m_double_click_combo.SetCurSel(dc_sel >= 0 ? dc_sel : static_cast<int>(m_data.double_click_action));
    int dpi = static_cast<int>(::GetDpiForWindow(m_hWnd));
    if (dpi <= 0) dpi = 96;
    DarkMode::AlignLabelAndCombo(this, IDC_MEMORY_DISPLAY_MODE_STATIC, IDC_MEMORY_DISPLAY_COMBO, dpi, 90);
    DarkMode::AlignLabelAndCombo(this, IDC_DOUBLE_CLICK_ACTION_STATIC, IDC_DOUBLE_CLICK_COMBO, dpi, 100);
    DarkMode::AutoSizeTogglesSafe(this, dpi);

    int mem_sel = m_memory_display_combo.GetCurSel();
    m_memory_display_combo.ResetContent();
    m_memory_display_combo.AddString(CCommon::LoadText(IDS_USAGE_PERCENTAGE));
    m_memory_display_combo.AddString(CCommon::LoadText(IDS_MEMORY_USED));
    m_memory_display_combo.AddString(CCommon::LoadText(IDS_MEMORY_AVAILABLE));
    m_memory_display_combo.SetCurSel(mem_sel >= 0 ? mem_sel : static_cast<int>(m_data.memory_display));

    if (m_toolTip.GetSafeHwnd())
        m_toolTip.UpdateTipText(CCommon::LoadText(IDS_SPEED_SHORT_MODE_TIP), GetDlgItem(IDC_SPEED_SHORT_MODE_CHECK2));
    UpdateOtherFunctionsTexts();
    LayoutOtherFunctionsSection();
}

void CMainWndSettingsDlg::OnBnClickedQuickSkin()
{
    if (CTrafficMonitorDlg* pMain = CTrafficMonitorDlg::Instance())
        pMain->PostMessage(WM_COMMAND, ID_CHANGE_SKIN, 0);
}

void CMainWndSettingsDlg::OnBnClickedQuickIcon()
{
    if (CTrafficMonitorDlg* pMain = CTrafficMonitorDlg::Instance())
        pMain->PostMessage(WM_COMMAND, ID_CHANGE_NOTIFY_ICON, 0);
}

void CMainWndSettingsDlg::OnBnClickedQuickHistory()
{
    if (CTrafficMonitorDlg* pMain = CTrafficMonitorDlg::Instance())
        pMain->PostMessage(WM_COMMAND, ID_TRAFFIC_HISTORY, 0);
}

void CMainWndSettingsDlg::OnBnClickedQuickPlugins()
{
    if (CTrafficMonitorDlg* pMain = CTrafficMonitorDlg::Instance())
        pMain->PostMessage(WM_COMMAND, ID_PLUGIN_MANAGE, 0);
}

void CMainWndSettingsDlg::OnCbnSelchangeMainCloseAction()
{
    if (!m_close_action_combo.GetSafeHwnd())
        return;
    bool exits = (m_close_action_combo.GetCurSel() == 1);
    theApp.m_general_data.close_button_exits_app = exits;
    if (COptionsDlg* pOpt = dynamic_cast<COptionsDlg*>(GetParentWindow()))
        pOpt->m_tab3_dlg.m_data.close_button_exits_app = exits;
    theApp.SaveConfig();
}

void CMainWndSettingsDlg::OnBnClickedMainBackup()
{
    CBackupManagerDlg::OpenOrFocus();
}

void CMainWndSettingsDlg::OnBnClickedMainResetFactory()
{
    CString btnTxt, confirmTxt, doneTxt;
    LocalizedExtras::GetResetFactoryTexts(btnTxt, confirmTxt, doneTxt);
    if (CCommon::MessageBoxDark(m_hWnd, confirmTxt, APP_NAME, MB_YESNO | MB_ICONWARNING) != IDYES)
        return;

    std::wstring backupCfgPath;
    if (!BackupManager::CreateBackup(&backupCfgPath, true))
        backupCfgPath = BackupManager::GetBackupDir() + L"\\backup.env";

    if (CCommon::FileExist(theApp.m_config_path.c_str()))
        ::DeleteFileW(theApp.m_config_path.c_str());

    CSkinManager::Instance().ClearSkinSettings();
    theApp.m_cfg_data = MainConfigData();
    theApp.m_main_wnd_data = MainWndSettingData();
    theApp.m_taskbar_data = TaskBarSettingData();
    theApp.m_general_data = GeneralSettingData();
    theApp.LoadConfig();
    theApp.m_general_data.portable_mode = theApp.m_module_dir_writable;
    theApp.m_cfg_data.m_skin_name = L"Skin 00 (Default)";
    theApp.m_cfg_data.m_show_more_info = true;
    theApp.m_cfg_data.m_hide_main_window = false;
    theApp.m_cfg_data.m_show_task_bar_wnd = true;
    theApp.m_main_wnd_data.m_always_on_top = false;
    theApp.m_cfg_data.skin_auto_adapt = true;
    theApp.m_cfg_data.skin_name_dark_mode = L"Skin 00 (Default)";
    theApp.m_cfg_data.skin_name_light_mode = L"Skin 01 (Blue)";
    theApp.m_general_data.abbreviate_metric_names = true;
    theApp.m_taskbar_data.show_status_bar = false;
    theApp.m_taskbar_data.show_netspeed_figure = false;
    theApp.m_general_data.hardware_monitor_item = HI_CPU | HI_GPU | HI_HDD | HI_MBD;
    theApp.m_general_data.backup_auto_enable = true;
    theApp.m_general_data.backup_max_count = 10;
    theApp.m_general_data.language = LanguageInfo(); // Always follow Windows origin language on reset

    for (const wchar_t* dlgName : { L"SetItemOrderDlg", L"DisplayTextSettingDlg_Taskbar", L"DisplayTextSettingDlg_MainWnd", L"TaskbarColorDlg", L"MainWndColorDlg", L"SkinDlg" })
    {
        HWND hDlg = CBaseDialog::GetUniqueHandel(dlgName);
        if (hDlg != NULL && ::IsWindow(hDlg))
            ::PostMessageW(hDlg, WM_CLOSE, 0, 0);
    }

#ifndef WITHOUT_TEMPERATURE
    if (theApp.m_pMonitor != nullptr)
        theApp.UpdateOpenHardwareMonitorEnableState();
    else if (CTrafficMonitorDlg::Instance() != nullptr)
        theApp.InitOpenHardwareLibInThread();
#endif

    theApp.m_str_table.Reload();
    CCommon::SetThreadLanguage(theApp.m_str_table.GetLanguageInfo().language_id);
    theApp.ReloadMenusForLanguage();

    if (CTrafficMonitorDlg* pMain = CTrafficMonitorDlg::Instance())
    {
        int defaultSkin = CSkinManager::Instance().FindSkinIndex(L"Skin 00 (Default)");
        pMain->ApplySkin(defaultSkin, false);
        pMain->MoveToDefaultCorner();
        if (theApp.m_cfg_data.m_show_task_bar_wnd && !pMain->IsTaskbarWndValid())
            pMain->OpenTaskBarWnd();
        else if (!theApp.m_cfg_data.m_show_task_bar_wnd && pMain->IsTaskbarWndValid())
            pMain->CloseTaskBarWnd();
        pMain->ShowWindow(SW_SHOW);
        pMain->RefreshLanguageLive();
    }
    theApp.SaveConfig();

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

void CMainWndSettingsDlg::SyncFromControlsSilent()
{
    int font_size = m_font_size_edit.GetValue();
    if (font_size >= MIN_FONT_SIZE && font_size <= MAX_FONT_SIZE)
        m_data.font.size = font_size;
    CString font_name;
    GetDlgItemText(IDC_FONT_NAME_EDIT, font_name);
    if (!font_name.IsEmpty())
        m_data.font.name = font_name;
}
