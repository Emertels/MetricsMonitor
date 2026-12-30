// SkinDlg.cpp : implementation file
//

#include "stdafx.h"
#include "DarkModeHelper.h"
#include "MetricsMonitor.h"
#include "MetricsMonitorDlg.h"
#include "SkinDlg.h"
#include "afxdialogex.h"
#include "SkinAutoAdaptSettingDlg.h"
#include "SkinManager.h"
#include "LocalizedExtras.h"

namespace
{
    constexpr UINT IDC_SKIN_ABBREV_CHECK     = 0x7711;
    constexpr UINT IDC_SKIN_SCHED_CHECK      = 0x7712;
    constexpr UINT IDC_SKIN_SCHED_DARK_LBL   = 0x7713;
    constexpr UINT IDC_SKIN_SCHED_DARK_CMB   = 0x7714;
    constexpr UINT IDC_SKIN_SCHED_LIGHT_LBL  = 0x7715;
    constexpr UINT IDC_SKIN_SCHED_LIGHT_CMB  = 0x7716;

    void PopulateHalfHourTimes(CComboBox& cmb)
    {
        cmb.ResetContent();
        wchar_t buf[16]{};
        for (int h = 0; h < 24; ++h)
        {
            for (int m = 0; m < 60; m += 30)
            {
                swprintf_s(buf, L"%02d:%02d", h, m);
                cmb.AddString(buf);
            }
        }
    }
    int TimeToIndex(int h, int m) { return (std::max)(0, (std::min)(47, h * 2 + (m >= 30 ? 1 : 0))); }
    void IndexToTime(int idx, int& h, int& m)
    {
        idx = (std::max)(0, (std::min)(47, idx));
        h = idx / 2;
        m = (idx % 2) ? 30 : 0;
    }
}


// CSkinDlg dialog

IMPLEMENT_DYNAMIC(CSkinDlg, CBaseDialog)

CSkinDlg::CSkinDlg(CWnd* pParent /*=NULL*/)
    : CBaseDialog(IDD_SKIN_DIALOG, pParent)
{

}

CSkinDlg::~CSkinDlg()
{
}

CString CSkinDlg::GetDialogName() const
{
    return _T("SkinDlg");
}

bool CSkinDlg::InitializeControls()
{
    RepositionTextBasedControls({
        { CtrlTextInfo::L4, IDC_SKIN_AUTO_ADAPT_CHECK, CtrlTextInfo::W32 },
        { CtrlTextInfo::L3, IDC_SKIN_AUTO_ADAPT_BUTTON, CtrlTextInfo::W16 }
    });
    RepositionTextBasedControls({
        { CtrlTextInfo::L4, IDC_SKIN_DOWNLOAD_STATIC },
        { CtrlTextInfo::L3, IDC_SKIN_COURSE_STATIC },
        { CtrlTextInfo::L2, IDC_OPEN_SKIN_DIR_STATIC }
    });

    return true;
}

void CSkinDlg::DoDataExchange(CDataExchange* pDX)
{
    CBaseDialog::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_SKIN_COURSE_STATIC, m_skin_course);
    DDX_Control(pDX, IDC_SKIN_DOWNLOAD_STATIC, m_skin_download);
    DDX_Control(pDX, IDC_PREVIEW_GROUP_STATIC, m_preview_static);
    DDX_Control(pDX, IDC_NOTIFY_STATIC, m_notify_static);
    DDX_Control(pDX, IDC_OPEN_SKIN_DIR_STATIC, m_open_skin_dir_lnk);
    DDX_Control(pDX, IDC_LIST1, m_skin_list_box);
}


void CSkinDlg::ShowPreview()
{
    //Load layout data
    m_skin_data.Load(CSkinManager::Instance().GetSkinName(m_skin_selected));
    //Get user-customized font for the current skin
    SkinSettingData cur_skin_data;
    if (CSkinManager::Instance().GetSkinSettingDataByIndex(m_skin_selected, cur_skin_data))
    {
        m_skin_data.SetSettingData(cur_skin_data);
    }
    //Get preview area size
    m_view->SetSize(m_skin_data.GetPreviewInfo().width, m_skin_data.GetPreviewInfo().height);
    //Refresh preview image
    m_view->Invalidate();

    // Hide skin author line (credits removed)
    if (CWnd* pInfo = GetDlgItem(IDC_SKIN_INFO))
        pInfo->ShowWindow(SW_HIDE);
    ////Set tooltip text
    //bool cover_font_setting{ !m_skin_data.GetSkinInfo().font_info.name.IsEmpty() || (m_skin_data.GetSkinInfo().font_info.size >= MIN_FONT_SIZE && m_skin_data.GetSkinInfo().font_info.size <= MAX_FONT_SIZE) };
    //bool cover_str_setting{ !m_skin_data.GetSkinInfo().display_text.IsInvalid() };
    //cover_font_setting = cover_font_setting && theApp.m_general_data.allow_skin_cover_font;
    //cover_str_setting = cover_str_setting && theApp.m_general_data.allow_skin_cover_text;
    //if (cover_font_setting && cover_str_setting)
    //    m_notify_static.SetWindowTextEx(CCommon::LoadText(IDS_OVERWRITE_FONT_TEXT_WARNING));
    //else if (cover_font_setting)
    //    m_notify_static.SetWindowTextEx(CCommon::LoadText(IDS_OVERWRITE_FONT_WARNING));
    //else if (cover_str_setting)
    //    m_notify_static.SetWindowTextEx(CCommon::LoadText(IDS_OVERWRITE_TEXT_WARNING));
    //else
    //m_notify_static.SetWindowTextEx(_T(""));
}


CRect CSkinDlg::CalculateViewRect()
{
    CRect rect;
    m_preview_static.GetWindowRect(rect);		//Get the position of the "Preview" group box
    ScreenToClient(&rect);
    CRect scroll_view_rect{ rect };
    scroll_view_rect.DeflateRect(DPI(12), DPI(40));
    scroll_view_rect.top = rect.top + DPI(28);
    return scroll_view_rect;
}


BEGIN_MESSAGE_MAP(CSkinDlg, CBaseDialog)
    ON_LBN_SELCHANGE(IDC_LIST1, &CSkinDlg::OnLbnSelchangeList1)
    ON_WM_SIZE()
    ON_WM_GETMINMAXINFO()
    ON_WM_TIMER()
    ON_WM_DESTROY()
    ON_MESSAGE(WM_LINK_CLICKED, &CSkinDlg::OnLinkClicked)
    ON_BN_CLICKED(IDC_SKIN_AUTO_ADAPT_BUTTON, &CSkinDlg::OnBnClickedSkinAutoAdaptButton)
    ON_BN_CLICKED(IDC_SKIN_AUTO_ADAPT_CHECK, &CSkinDlg::OnBnClickedSkinAutoAdaptCheck)
    ON_BN_CLICKED(IDC_SKIN_ABBREV_CHECK, &CSkinDlg::OnBnClickedAbbrevMetricsCheck)
    ON_BN_CLICKED(IDC_SKIN_SCHED_CHECK, &CSkinDlg::OnBnClickedSkinScheduleCheck)
    ON_CBN_SELCHANGE(IDC_SKIN_SCHED_DARK_CMB, &CSkinDlg::OnCbnSelchangeSkinScheduleTime)
    ON_CBN_SELCHANGE(IDC_SKIN_SCHED_LIGHT_CMB, &CSkinDlg::OnCbnSelchangeSkinScheduleTime)
END_MESSAGE_MAP()


// CSkinDlg message handlers

BOOL CSkinDlg::OnInitDialog()
{
    CBaseDialog::OnInitDialog();

    // TODO:  Add extra initialization here
    SetIcon(theApp.GetMenuIcon(IDI_SKIN), FALSE);		// Set small icon
    //Initialize checkbox
    m_skin_list_box.SetItemHeight(0, DPI(18));
    for (const auto& skin_name : CSkinManager::Instance().GetSkinNames())
    {
        m_skin_list_box.AddString(skin_name.c_str());
    }
    m_skin_list_box.SetCurSel(m_skin_selected);
    //Initialize preview view
    m_view = (CSkinPreviewView*)RUNTIME_CLASS(CSkinPreviewView)->CreateObject();
    m_view->Create(NULL, NULL, WS_CHILD | WS_VISIBLE | WS_VSCROLL | WS_HSCROLL, CalculateViewRect(), this, 3000);
    m_view->InitialUpdate();
    m_view->SetSkinData(&m_skin_data);
    m_view->ShowWindow(SW_SHOW);

    //Set tooltip text
    m_notify_static.SetTextColor(RGB(252, 128, 45));
    m_notify_static.SetBackColor(DarkMode::BG_COLOR);
    m_notify_static.SetWindowTextEx(_T(""));

    //Show preview image
    ShowPreview();

    //Initialize controls
    CheckDlgButton(IDC_SKIN_AUTO_ADAPT_CHECK, theApp.m_cfg_data.skin_auto_adapt);
    EnableDlgCtrl(IDC_SKIN_AUTO_ADAPT_BUTTON, theApp.m_cfg_data.skin_auto_adapt);

    // Keep only our GitHub skin tutorial and local skin directory shortcut (no external skin downloads)
    m_skin_course.SetURL(_T("https://github.com/Emertels/MetricsMonitor/blob/master/TutorialDeSkins.md"));
    m_skin_download.ShowWindow(SW_HIDE);
    m_skin_download.EnableWindow(FALSE);
    m_open_skin_dir_lnk.SetLinkIsURL(false);

    // Real-time auto-apply on keyboard/mouse selection: hide the redundant Apply button, keep only Close
    if (CWnd* pOk = GetDlgItem(IDOK))
    {
        pOk->ShowWindow(SW_HIDE);
        pOk->EnableWindow(FALSE);
    }

    // Add "Abbreviate metric names" checkbox above the auto-adapt checkbox
    const wchar_t* showCompact = nullptr;
    const wchar_t* showExpanded = nullptr;
    const wchar_t* chkLbl = nullptr;
    LocalizedExtras::GetCompactTextToggleLabels(showCompact, showExpanded, chkLbl);
    m_abbrev_metrics_chk.Create(chkLbl, WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_AUTOCHECKBOX, CRect(0, 0, 220, 20), this, IDC_SKIN_ABBREV_CHECK);

    // Add mutually exclusive "Switch by scheduled time" row with Dark / Light half-hour time selectors
    auto stx = LocalizedExtras::GetSkinScheduleTexts();
    m_skin_sched_chk.Create(stx.chk_schedule, WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_AUTOCHECKBOX | WS_CLIPSIBLINGS, CRect(0, 0, 220, 20), this, IDC_SKIN_SCHED_CHECK);
    m_lbl_sched_dark.Create(stx.lbl_dark_at, WS_CHILD | WS_VISIBLE | SS_LEFT | SS_CENTERIMAGE | WS_CLIPSIBLINGS, CRect(0, 0, 50, 20), this, IDC_SKIN_SCHED_DARK_LBL);
    m_cmb_sched_dark.Create(WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_VSCROLL | CBS_DROPDOWNLIST | WS_CLIPSIBLINGS, CRect(0, 0, 74, 180), this, IDC_SKIN_SCHED_DARK_CMB);
    m_lbl_sched_light.Create(stx.lbl_light_at, WS_CHILD | WS_VISIBLE | SS_LEFT | SS_CENTERIMAGE | WS_CLIPSIBLINGS, CRect(0, 0, 50, 20), this, IDC_SKIN_SCHED_LIGHT_LBL);
    m_cmb_sched_light.Create(WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_VSCROLL | CBS_DROPDOWNLIST | WS_CLIPSIBLINGS, CRect(0, 0, 74, 180), this, IDC_SKIN_SCHED_LIGHT_CMB);

    if (CFont* pF = GetFont())
    {
        m_abbrev_metrics_chk.SetFont(pF);
        m_skin_sched_chk.SetFont(pF);
        m_lbl_sched_dark.SetFont(pF);
        m_cmb_sched_dark.SetFont(pF);
        m_lbl_sched_light.SetFont(pF);
        m_cmb_sched_light.SetFont(pF);
    }
    PopulateHalfHourTimes(m_cmb_sched_dark);
    PopulateHalfHourTimes(m_cmb_sched_light);
    m_cmb_sched_dark.SetCurSel(TimeToIndex(theApp.m_cfg_data.skin_schedule_dark_hour, theApp.m_cfg_data.skin_schedule_dark_min));
    m_cmb_sched_light.SetCurSel(TimeToIndex(theApp.m_cfg_data.skin_schedule_light_hour, theApp.m_cfg_data.skin_schedule_light_min));

    DarkMode::ApplyToControl(m_abbrev_metrics_chk.GetSafeHwnd());
    DarkMode::ApplyToControl(m_skin_sched_chk.GetSafeHwnd());
    DarkMode::ApplyToControl(m_cmb_sched_dark.GetSafeHwnd());
    DarkMode::ApplyToControl(m_cmb_sched_light.GetSafeHwnd());

    if (theApp.m_cfg_data.skin_schedule_enable && theApp.m_cfg_data.skin_auto_adapt)
        theApp.m_cfg_data.skin_auto_adapt = false;
    CheckDlgButton(IDC_SKIN_AUTO_ADAPT_CHECK, theApp.m_cfg_data.skin_auto_adapt ? BST_CHECKED : BST_UNCHECKED);
    m_skin_sched_chk.SetCheck(theApp.m_cfg_data.skin_schedule_enable ? BST_CHECKED : BST_UNCHECKED);
    m_cmb_sched_dark.EnableWindow(theApp.m_cfg_data.skin_schedule_enable);
    m_cmb_sched_light.EnableWindow(theApp.m_cfg_data.skin_schedule_enable);
    m_lbl_sched_dark.EnableWindow(theApp.m_cfg_data.skin_schedule_enable);
    m_lbl_sched_light.EnableWindow(theApp.m_cfg_data.skin_schedule_enable);
    EnableDlgCtrl(IDC_SKIN_AUTO_ADAPT_BUTTON, theApp.m_cfg_data.skin_auto_adapt || theApp.m_cfg_data.skin_schedule_enable);

    m_abbrev_metrics_chk.SetCheck(theApp.m_general_data.abbreviate_metric_names ? BST_CHECKED : BST_UNCHECKED);
    // Add WS_CLIPSIBLINGS so checkbox and button never overdraw each other on hover
    if (CWnd* pAutoChk = GetDlgItem(IDC_SKIN_AUTO_ADAPT_CHECK))
        pAutoChk->ModifyStyle(0, WS_CLIPSIBLINGS);
    if (CWnd* pAutoBtn = GetDlgItem(IDC_SKIN_AUTO_ADAPT_BUTTON))
        pAutoBtn->ModifyStyle(0, WS_CLIPSIBLINGS);
    m_abbrev_metrics_chk.ModifyStyle(0, WS_CLIPSIBLINGS);
    EnsureMinimumSizeForLanguage();
    LayoutSkinControls();
    m_skin_list_box.SetFocus();

    return FALSE; // Focus placed directly on skin list so Up/Down arrow keys work immediately
}


void CSkinDlg::ApplyCurrentSkin(bool save_config)
{
    if (m_skin_selected < 0)
        return;
    theApp.m_cfg_data.skin_auto_adapt = (IsDlgButtonChecked(IDC_SKIN_AUTO_ADAPT_CHECK) != FALSE);
    if (IsModeless())
    {
        if (CMetricsMonitorDlg* pMain = CMetricsMonitorDlg::Instance())
            pMain->ApplySkin(m_skin_selected, save_config);
    }
}

void CSkinDlg::OnLbnSelchangeList1()
{
    int sel = m_skin_list_box.GetCurSel();
    if (sel == LB_ERR)
        return;
    m_skin_selected = sel;
    ShowPreview();
    // Apply immediately in real time without stealing keyboard focus from the listbox
    ApplyCurrentSkin(false);
    m_dirty_save = true;
    KillTimer(1);
    SetTimer(1, 300, nullptr);
    if (::GetFocus() != m_skin_list_box.GetSafeHwnd())
        m_skin_list_box.SetFocus();
}


void CSkinDlg::OnTimer(UINT_PTR nIDEvent)
{
    if (nIDEvent == 1)
    {
        KillTimer(1);
        if (m_dirty_save)
        {
            m_dirty_save = false;
            ApplyCurrentSkin(true);
        }
        return;
    }
    CBaseDialog::OnTimer(nIDEvent);
}


void CSkinDlg::OnDestroy()
{
    KillTimer(1);
    CBaseDialog::OnDestroy();
}


void CSkinDlg::SyncCompactCheckbox()
{
    if (m_abbrev_metrics_chk.GetSafeHwnd())
        m_abbrev_metrics_chk.SetCheck(theApp.m_general_data.abbreviate_metric_names ? BST_CHECKED : BST_UNCHECKED);
}

void CSkinDlg::RefreshLanguage()
{
    CBaseDialog::RefreshLanguage();
    if (m_abbrev_metrics_chk.GetSafeHwnd())
    {
        const wchar_t* showCompact = nullptr;
        const wchar_t* showExpanded = nullptr;
        const wchar_t* chkLbl = nullptr;
        LocalizedExtras::GetCompactTextToggleLabels(showCompact, showExpanded, chkLbl);
        m_abbrev_metrics_chk.SetWindowTextW(chkLbl);
    }
    if (m_skin_sched_chk.GetSafeHwnd())
    {
        auto stx = LocalizedExtras::GetSkinScheduleTexts();
        m_skin_sched_chk.SetWindowTextW(stx.chk_schedule);
        m_lbl_sched_dark.SetWindowTextW(stx.lbl_dark_at);
        m_lbl_sched_light.SetWindowTextW(stx.lbl_light_at);
    }
    if (IsModeless())
    {
        if (CWnd* pCancel = GetDlgItem(IDCANCEL))
            pCancel->SetWindowTextW(theApp.m_str_table.LoadText(L"TXT_CLOSE").c_str());
    }
    EnsureMinimumSizeForLanguage();
    LayoutSkinControls();
    ShowPreview();
    Invalidate(TRUE);
}

void CSkinDlg::OnBnClickedAbbrevMetricsCheck()
{
    if (!m_abbrev_metrics_chk.GetSafeHwnd())
        return;
    theApp.m_general_data.abbreviate_metric_names = (m_abbrev_metrics_chk.GetCheck() == BST_CHECKED);
    if (CMetricsMonitorDlg* pMain = CMetricsMonitorDlg::Instance())
        pMain->ApplyMetricLabelMode(true);
    ShowPreview();
}

void CSkinDlg::EnsureMinimumSizeForLanguage()
{
    if (!::IsWindow(m_hWnd) || !::IsWindow(m_abbrev_metrics_chk.GetSafeHwnd()))
        return;
    CWnd* pCancel = GetDlgItem(IDCANCEL);
    CWnd* pAutoChk = GetDlgItem(IDC_SKIN_AUTO_ADAPT_CHECK);
    CWnd* pAutoBtn = GetDlgItem(IDC_SKIN_AUTO_ADAPT_BUTTON);
    if (!pCancel || !pAutoChk)
        return;

    int padL = DPI(12);
    int padR = DPI(12);
    int colGap = DPI(16);

    CRect rcCancel{}, rcPrev{};
    pCancel->GetWindowRect(&rcCancel); ScreenToClient(&rcCancel);
    m_preview_static.GetWindowRect(&rcPrev); ScreenToClient(&rcPrev);

    int autoChkW = DarkMode::MeasureControlTextWidth(pAutoChk->GetSafeHwnd()) + DPI(28);
    int abW = pAutoBtn ? (std::max)(DPI(140), DarkMode::MeasureControlTextWidth(pAutoBtn->GetSafeHwnd()) + DPI(26)) : 0;
    int autoRowW = padL + autoChkW + (pAutoBtn ? (colGap + abW) : 0) + padR;

    int abbrevW = DarkMode::MeasureControlTextWidth(m_abbrev_metrics_chk.GetSafeHwnd()) + DPI(28);
    int abbrevRowW = padL + abbrevW + padR;

    int schedRowW = 0;
    if (m_skin_sched_chk.GetSafeHwnd())
    {
        int sChkW = DarkMode::MeasureControlTextWidth(m_skin_sched_chk.GetSafeHwnd()) + DPI(28);
        int dLblW = DarkMode::MeasureControlTextWidth(m_lbl_sched_dark.GetSafeHwnd()) + DPI(6);
        int lLblW = DarkMode::MeasureControlTextWidth(m_lbl_sched_light.GetSafeHwnd()) + DPI(6);
        schedRowW = padL + sChkW + DPI(16) + dLblW + DPI(4) + DPI(68) + DPI(12) + lLblW + DPI(4) + DPI(68) + padR;
    }

    int courseW = DarkMode::MeasureControlTextWidth(m_skin_course.GetSafeHwnd()) + DPI(6);
    int openW = DarkMode::MeasureControlTextWidth(m_open_skin_dir_lnk.GetSafeHwnd()) + DPI(6);
    int bottomRowW = padL + courseW + DPI(16) + openW + DPI(24) + rcCancel.Width() + padR;

    int prevMinW = rcPrev.left + DPI(320) + padR;
    int reqClientW = (std::max)({ autoRowW, abbrevRowW, schedRowW, bottomRowW, prevMinW });
    int reqClientH = DPI(390);

    RECT rcCalc{ 0, 0, reqClientW, reqClientH };
    ::AdjustWindowRectEx(&rcCalc, GetStyle(), FALSE, GetExStyle());
    m_min_win_w = rcCalc.right - rcCalc.left;
    m_min_win_h = rcCalc.bottom - rcCalc.top;

    CRect rcWnd{};
    GetWindowRect(&rcWnd);
    int newW = (std::max)(static_cast<int>(rcWnd.Width()), m_min_win_w);
    int newH = (std::max)(static_cast<int>(rcWnd.Height()), m_min_win_h);
    if (newW != rcWnd.Width() || newH != rcWnd.Height())
    {
        HMONITOR hMon = ::MonitorFromWindow(m_hWnd, MONITOR_DEFAULTTONEAREST);
        MONITORINFO mi{ sizeof(mi) };
        int posX = rcWnd.left;
        int posY = rcWnd.top;
        if (hMon && ::GetMonitorInfoW(hMon, &mi))
        {
            if (posX + newW > mi.rcWork.right)
                posX = (std::max)(static_cast<int>(mi.rcWork.left), static_cast<int>(mi.rcWork.right) - newW);
            if (posY + newH > mi.rcWork.bottom)
                posY = (std::max)(static_cast<int>(mi.rcWork.top), static_cast<int>(mi.rcWork.bottom) - newH);
        }
        SetWindowPos(nullptr, posX, posY, newW, newH, SWP_NOZORDER | SWP_NOACTIVATE);
    }
}

void CSkinDlg::OnGetMinMaxInfo(MINMAXINFO* lpMMI)
{
    CBaseDialog::OnGetMinMaxInfo(lpMMI);
    if (lpMMI != nullptr && m_min_win_w > 0 && m_min_win_h > 0)
    {
        lpMMI->ptMinTrackSize.x = (std::max)(lpMMI->ptMinTrackSize.x, static_cast<LONG>(m_min_win_w));
        lpMMI->ptMinTrackSize.y = (std::max)(lpMMI->ptMinTrackSize.y, static_cast<LONG>(m_min_win_h));
    }
}

void CSkinDlg::LayoutSkinControls()
{
    if (!::IsWindow(m_hWnd) || !::IsWindow(m_abbrev_metrics_chk.GetSafeHwnd()))
        return;
    CRect rcClient{};
    GetClientRect(&rcClient);
    CWnd* pCancel = GetDlgItem(IDCANCEL);
    CWnd* pAutoChk = GetDlgItem(IDC_SKIN_AUTO_ADAPT_CHECK);
    CWnd* pAutoBtn = GetDlgItem(IDC_SKIN_AUTO_ADAPT_BUTTON);
    if (!pCancel || !pAutoChk)
        return;

    int padL = DPI(12);
    int padR = DPI(12);
    int padB = DPI(12);
    CRect rcCancel{}, rcAutoBtn{}, rcAutoChk{}, rcList{}, rcPrev{};
    pCancel->GetWindowRect(&rcCancel); ScreenToClient(&rcCancel);
    pAutoChk->GetWindowRect(&rcAutoChk); ScreenToClient(&rcAutoChk);
    m_skin_list_box.GetWindowRect(&rcList); ScreenToClient(&rcList);
    m_preview_static.GetWindowRect(&rcPrev); ScreenToClient(&rcPrev);

    int btnY = rcClient.bottom - padB - rcCancel.Height();
    int btnX = rcClient.right - padR - rcCancel.Width();
    pCancel->SetWindowPos(nullptr, btnX, btnY, rcCancel.Width(), rcCancel.Height(), SWP_NOZORDER | SWP_NOACTIVATE);

    // Move "Tutorial de criação de skins" and "Abrir pasta de skins" to the bottom-left corner
    int linkH = DPI(16);
    int linkY = btnY + (rcCancel.Height() - linkH) / 2;
    int courseW = DarkMode::MeasureControlTextWidth(m_skin_course.GetSafeHwnd()) + DPI(6);
    int openW = DarkMode::MeasureControlTextWidth(m_open_skin_dir_lnk.GetSafeHwnd()) + DPI(6);
    m_skin_course.SetWindowPos(nullptr, padL, linkY, courseW, linkH, SWP_NOZORDER | SWP_NOACTIVATE);
    m_open_skin_dir_lnk.SetWindowPos(nullptr, padL + courseW + DPI(16), linkY, openW, linkH, SWP_NOZORDER | SWP_NOACTIVATE);

    // Stack: Abbreviate -> Windows theme auto-adapt (+ Config button) -> Scheduled time (+ Dark/Light combos)
    int autoH = DPI(20);
    int autoBtnH = DPI(22);
    int schedH = DPI(22);
    int schedY = btnY - DPI(10) - schedH;
    if (m_skin_sched_chk.GetSafeHwnd())
    {
        int sChkW = DarkMode::MeasureControlTextWidth(m_skin_sched_chk.GetSafeHwnd()) + DPI(28);
        int dLblW = DarkMode::MeasureControlTextWidth(m_lbl_sched_dark.GetSafeHwnd()) + DPI(6);
        int lLblW = DarkMode::MeasureControlTextWidth(m_lbl_sched_light.GetSafeHwnd()) + DPI(6);
        int cmbW = DPI(68);
        m_skin_sched_chk.SetWindowPos(nullptr, padL, schedY + (schedH - autoH) / 2, sChkW, autoH, SWP_NOZORDER | SWP_NOACTIVATE);
        int tx = padL + sChkW + DPI(16);
        m_lbl_sched_dark.SetWindowPos(nullptr, tx, schedY + (schedH - autoH) / 2, dLblW, autoH, SWP_NOZORDER | SWP_NOACTIVATE);
        tx += dLblW + DPI(4);
        m_cmb_sched_dark.SetWindowPos(nullptr, tx, schedY, cmbW, DPI(180), SWP_NOZORDER | SWP_NOACTIVATE);
        tx += cmbW + DPI(12);
        m_lbl_sched_light.SetWindowPos(nullptr, tx, schedY + (schedH - autoH) / 2, lLblW, autoH, SWP_NOZORDER | SWP_NOACTIVATE);
        tx += lLblW + DPI(4);
        m_cmb_sched_light.SetWindowPos(nullptr, tx, schedY, cmbW, DPI(180), SWP_NOZORDER | SWP_NOACTIVATE);
    }

    int autoY = schedY - DPI(6) - autoBtnH;
    int colGap = DPI(16);
    int abW = 0;
    if (pAutoBtn)
    {
        abW = (std::max)(DPI(140), DarkMode::MeasureControlTextWidth(pAutoBtn->GetSafeHwnd()) + DPI(26));
        int abX = rcClient.right - padR - abW;
        pAutoBtn->SetWindowPos(nullptr, abX, autoY, abW, autoBtnH, SWP_NOZORDER | SWP_NOACTIVATE);
    }
    int maxChkW = rcClient.right - padL - padR - (pAutoBtn ? (abW + colGap) : 0);
    int autoChkW = (std::max)(DPI(80), (std::min)(DarkMode::MeasureControlTextWidth(pAutoChk->GetSafeHwnd()) + DPI(28), maxChkW));
    pAutoChk->SetWindowPos(nullptr, padL, autoY + (autoBtnH - autoH) / 2, autoChkW, autoH, SWP_NOZORDER | SWP_NOACTIVATE);

    int abbrevY = autoY - DPI(4) - autoH;
    int abbrevW = (std::min)(DarkMode::MeasureControlTextWidth(m_abbrev_metrics_chk.GetSafeHwnd()) + DPI(28), rcClient.Width() - padL - padR);
    m_abbrev_metrics_chk.SetWindowPos(nullptr, padL, abbrevY, abbrevW, autoH, SWP_NOZORDER | SWP_NOACTIVATE);

    // Keep listbox and preview group box cleanly above the two checkbox rows
    int areaBottom = abbrevY - DPI(10);
    int listH = (std::max)(DPI(80), static_cast<int>(areaBottom - rcList.top));
    m_skin_list_box.SetWindowPos(nullptr, rcList.left, rcList.top, rcList.Width(), listH, SWP_NOZORDER | SWP_NOACTIVATE);
    int prevH = (std::max)(DPI(80), static_cast<int>(areaBottom - rcPrev.top));
    int prevW = (std::max)(DPI(120), static_cast<int>(rcClient.right - padR - rcPrev.left));
    m_preview_static.SetWindowPos(nullptr, rcPrev.left, rcPrev.top, prevW, prevH, SWP_NOZORDER | SWP_NOACTIVATE);
    if (m_view != nullptr && ::IsWindow(m_view->GetSafeHwnd()))
        m_view->MoveWindow(CalculateViewRect());

    pAutoChk->Invalidate(FALSE);
    if (pAutoBtn) pAutoBtn->Invalidate(FALSE);
}

void CSkinDlg::OnSize(UINT nType, int cx, int cy)
{
    CBaseDialog::OnSize(nType, cx, cy);

    // TODO: Add message handler code here
    if (m_preview_static.m_hWnd != NULL && nType != SIZE_MINIMIZED && m_view != nullptr)
    {
        if (m_abbrev_metrics_chk.GetSafeHwnd())
            LayoutSkinControls();
        else
            m_view->MoveWindow(CalculateViewRect());
    }
}


afx_msg LRESULT CSkinDlg::OnLinkClicked(WPARAM wParam, LPARAM lParam)
{
    CWnd* pCtrl = (CWnd*)wParam;
    //"Open skin folder" clicked
    if (pCtrl == &m_open_skin_dir_lnk)
    {
        CreateDirectory(theApp.m_skin_path.c_str(), NULL);       //Create the skin directory if it does not exist
        ShellExecute(NULL, _T("open"), _T("explorer"), theApp.m_skin_path.c_str(), NULL, SW_SHOWNORMAL);
    }
    return 0;
}


void CSkinDlg::OnBnClickedSkinAutoAdaptButton()
{
    HWND existing = CBaseDialog::GetUniqueHandel(_T("SkinAutoAdaptSettingDlg"));
    if (existing != NULL && ::IsWindow(existing))
    {
        ::ShowWindow(existing, SW_RESTORE);
        ::SetForegroundWindow(existing);
        return;
    }
    CSkinAutoAdaptSettingDlg* pDlg = new CSkinAutoAdaptSettingDlg(CWnd::GetDesktopWindow());
    pDlg->SetModeless(true);
    pDlg->SetAnchorWindow(m_hWnd);
    pDlg->SetApplyCallback([](int dark_mode_skin, int light_mode_skin) {
        const auto& skins{ CSkinManager::Instance().GetSkinNames() };
        if (dark_mode_skin >= 0 && dark_mode_skin < static_cast<int>(skins.size()))
            theApp.m_cfg_data.skin_name_dark_mode = skins[dark_mode_skin];
        if (light_mode_skin >= 0 && light_mode_skin < static_cast<int>(skins.size()))
            theApp.m_cfg_data.skin_name_light_mode = skins[light_mode_skin];
        theApp.SaveConfig();
    });
    if (pDlg->Create(IDD_SKIN_AUTO_ADAPT_DLG, CWnd::GetDesktopWindow()))
        pDlg->ShowWindow(SW_SHOW);
    else
        delete pDlg;
}


void CSkinDlg::OnOK()
{
    // Enter key: flush pending save and keep the dialog open
    KillTimer(1);
    m_dirty_save = false;
    ApplyCurrentSkin(true);
}


void CSkinDlg::OnCancel()
{
    // "Close" button: persist current live skin and close cleanly
    KillTimer(1);
    m_dirty_save = false;
    ApplyCurrentSkin(true);
    CBaseDialog::OnCancel();
}


void CSkinDlg::OnBnClickedSkinAutoAdaptCheck()
{
    bool autoChecked = (IsDlgButtonChecked(IDC_SKIN_AUTO_ADAPT_CHECK) != FALSE);
    theApp.m_cfg_data.skin_auto_adapt = autoChecked;
    // Mutually exclusive with scheduled switching so the two never conflict
    if (autoChecked && theApp.m_cfg_data.skin_schedule_enable)
    {
        theApp.m_cfg_data.skin_schedule_enable = false;
        if (m_skin_sched_chk.GetSafeHwnd()) m_skin_sched_chk.SetCheck(BST_UNCHECKED);
    }
    bool schedEn = theApp.m_cfg_data.skin_schedule_enable;
    if (m_cmb_sched_dark.GetSafeHwnd()) m_cmb_sched_dark.EnableWindow(schedEn);
    if (m_cmb_sched_light.GetSafeHwnd()) m_cmb_sched_light.EnableWindow(schedEn);
    if (m_lbl_sched_dark.GetSafeHwnd()) m_lbl_sched_dark.EnableWindow(schedEn);
    if (m_lbl_sched_light.GetSafeHwnd()) m_lbl_sched_light.EnableWindow(schedEn);
    EnableDlgCtrl(IDC_SKIN_AUTO_ADAPT_BUTTON, autoChecked || schedEn);
    theApp.SaveConfig();
}

void CSkinDlg::OnBnClickedSkinScheduleCheck()
{
    bool schedChecked = (m_skin_sched_chk.GetSafeHwnd() && m_skin_sched_chk.GetCheck() == BST_CHECKED);
    theApp.m_cfg_data.skin_schedule_enable = schedChecked;
    // Mutually exclusive with Windows light/dark theme auto-switch
    if (schedChecked && theApp.m_cfg_data.skin_auto_adapt)
    {
        theApp.m_cfg_data.skin_auto_adapt = false;
        CheckDlgButton(IDC_SKIN_AUTO_ADAPT_CHECK, BST_UNCHECKED);
    }
    if (m_cmb_sched_dark.GetSafeHwnd()) m_cmb_sched_dark.EnableWindow(schedChecked);
    if (m_cmb_sched_light.GetSafeHwnd()) m_cmb_sched_light.EnableWindow(schedChecked);
    if (m_lbl_sched_dark.GetSafeHwnd()) m_lbl_sched_dark.EnableWindow(schedChecked);
    if (m_lbl_sched_light.GetSafeHwnd()) m_lbl_sched_light.EnableWindow(schedChecked);
    EnableDlgCtrl(IDC_SKIN_AUTO_ADAPT_BUTTON, schedChecked || theApp.m_cfg_data.skin_auto_adapt);
    theApp.SaveConfig();
    if (schedChecked)
    {
        if (CMetricsMonitorDlg* pMain = CMetricsMonitorDlg::Instance())
        {
            pMain->CheckScheduledSkin();
            ShowPreview();
        }
    }
}

void CSkinDlg::OnCbnSelchangeSkinScheduleTime()
{
    if (!m_cmb_sched_dark.GetSafeHwnd() || !m_cmb_sched_light.GetSafeHwnd())
        return;
    IndexToTime(m_cmb_sched_dark.GetCurSel(), theApp.m_cfg_data.skin_schedule_dark_hour, theApp.m_cfg_data.skin_schedule_dark_min);
    IndexToTime(m_cmb_sched_light.GetCurSel(), theApp.m_cfg_data.skin_schedule_light_hour, theApp.m_cfg_data.skin_schedule_light_min);
    theApp.SaveConfig();
    if (theApp.m_cfg_data.skin_schedule_enable)
    {
        if (CMetricsMonitorDlg* pMain = CMetricsMonitorDlg::Instance())
        {
            pMain->CheckScheduledSkin();
            ShowPreview();
        }
    }
}
