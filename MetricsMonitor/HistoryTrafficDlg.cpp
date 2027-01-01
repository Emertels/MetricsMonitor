// HistoryTrafficDlg.cpp : implementation file
//

#include "stdafx.h"
#include "MetricsMonitor.h"
#include "HistoryTrafficDlg.h"
#include "afxdialogex.h"
#include "DarkModeHelper.h"
#include "LocalizedExtras.h"

namespace
{
    constexpr UINT IDC_HIST_OLDEST_FIRST_CHK = 0x7719;
    constexpr UINT IDC_HIST_COLUMNS_BTN      = 0x771E;
}


// CHistoryTrafficDlg dialog

IMPLEMENT_DYNAMIC(CHistoryTrafficDlg, CBaseDialog)

CHistoryTrafficDlg::CHistoryTrafficDlg(deque<HistoryTraffic>& history_traffics, CWnd* pParent /*=NULL*/)
    : CBaseDialog(IDD_HISTORY_TRAFFIC_DIALOG, pParent), m_history_traffics(history_traffics), m_tab1_dlg(history_traffics, this), m_tab2_dlg(history_traffics, this)
{

}

CHistoryTrafficDlg::~CHistoryTrafficDlg()
{
}


CString CHistoryTrafficDlg::GetDialogName() const
{
    return _T("HistoryTrafficDlg");
}

void CHistoryTrafficDlg::DoDataExchange(CDataExchange* pDX)
{
    CBaseDialog::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_TAB1, m_tab);
}

void CHistoryTrafficDlg::SetTabWndSize()
{
    CRect rect;
    m_tab.GetClientRect(rect);
    CRect rcTabItem;
    m_tab.GetItemRect(0, rcTabItem);
    rect.top += rcTabItem.Height() + 4;
    rect.left += 4;
    rect.bottom -= 4;
    rect.right -= 4;
    m_tab1_dlg.MoveWindow(&rect);
    m_tab2_dlg.MoveWindow(&rect);
}


void CHistoryTrafficDlg::LayoutFooterControls()
{
    if (!::IsWindow(m_hWnd) || !::IsWindow(m_chk_oldest_first.GetSafeHwnd()))
        return;
    CWnd* pOk = GetDlgItem(IDOK);
    CRect rcTab{}, rcOk{};
    m_tab.GetWindowRect(&rcTab); ScreenToClient(&rcTab);
    int leftX = rcTab.left;
    int topY = rcTab.bottom + theApp.DPI(8);
    int h = theApp.DPI(22);
    int maxRight = rcTab.right;
    if (pOk && ::IsWindow(pOk->GetSafeHwnd()))
    {
        pOk->GetWindowRect(&rcOk); ScreenToClient(&rcOk);
        topY = rcOk.top + (rcOk.Height() - h) / 2;
        maxRight = rcOk.left - theApp.DPI(10);
    }
    int chkW = (std::min)((std::max)(theApp.DPI(80), maxRight - leftX),
        DarkMode::MeasureControlTextWidth(m_chk_oldest_first.GetSafeHwnd()) + theApp.DPI(28));
    m_chk_oldest_first.SetWindowPos(nullptr, leftX, topY, chkW, h, SWP_NOZORDER | SWP_NOACTIVATE);
    m_chk_oldest_first.ShowWindow(m_tab_selected == 0 ? SW_SHOW : SW_HIDE);

    if (::IsWindow(m_btn_columns.GetSafeHwnd()))
    {
        int btnX = leftX + chkW + theApp.DPI(10);
        int btnW = DarkMode::MeasureControlTextWidth(m_btn_columns.GetSafeHwnd()) + theApp.DPI(22);
        btnW = (std::max)(theApp.DPI(78), btnW);
        int btnH = (pOk && ::IsWindow(pOk->GetSafeHwnd())) ? rcOk.Height() : theApp.DPI(24);
        int btnY = (pOk && ::IsWindow(pOk->GetSafeHwnd())) ? rcOk.top : topY;
        if (btnX + btnW <= maxRight)
            m_btn_columns.SetWindowPos(nullptr, btnX, btnY, btnW, btnH, SWP_NOZORDER | SWP_NOACTIVATE);
        else
            m_btn_columns.SetWindowPos(nullptr, btnX, btnY, (std::max)(theApp.DPI(40), maxRight - btnX), btnH, SWP_NOZORDER | SWP_NOACTIVATE);
        m_btn_columns.ShowWindow(m_tab_selected == 0 ? SW_SHOW : SW_HIDE);
    }
}

BEGIN_MESSAGE_MAP(CHistoryTrafficDlg, CBaseDialog)
    ON_WM_GETMINMAXINFO()
    ON_NOTIFY(TCN_SELCHANGE, IDC_TAB1, &CHistoryTrafficDlg::OnTcnSelchangeTab1)
    ON_WM_SIZE()
    ON_BN_CLICKED(IDC_HIST_OLDEST_FIRST_CHK, &CHistoryTrafficDlg::OnBnClickedOldestFirst)
    ON_BN_CLICKED(IDC_HIST_COLUMNS_BTN, &CHistoryTrafficDlg::OnBnClickedColumns)
END_MESSAGE_MAP()


// CHistoryTrafficDlg message handlers


BOOL CHistoryTrafficDlg::OnInitDialog()
{
    CBaseDialog::OnInitDialog();

    // TODO:  Add extra initialization here
    SetIcon(theApp.GetMenuIcon(IDI_STATISTICS), FALSE);		// Set small icon

    //Insert tab
    m_tab.InsertItem(0, CCommon::LoadText(IDS_LIST_VIEW));
    m_tab.InsertItem(1, CCommon::LoadText(IDS_CALENDAR_VIEW));
    //Create child dialogs
    m_tab1_dlg.Create(IDD_HISTORY_TRAFFIC_LIST_DIALOG, &m_tab);
    m_tab2_dlg.Create(IDD_HISTORY_TRAFFIC_CALENDAR_DIALOG, &m_tab);
    //Adjust size and position of child dialogs
    SetTabWndSize();
    //Set default selected tab
    switch (m_tab_selected)
    {
    case 0:
        m_tab1_dlg.ShowWindow(SW_SHOW);
        break;
    case 1:
        m_tab2_dlg.ShowWindow(SW_SHOW);
        break;
    }
    m_tab.SetCurFocus(m_tab_selected);

    // Persistent bottom-left "Oldest first" checkbox aligned with OK (applies to List view startup order)
    {
        auto tx = LocalizedExtras::GetHistoryOldestFirstTexts();
        m_chk_oldest_first.Create(tx.label, WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_AUTOCHECKBOX,
            CRect(0, 0, 120, 22), this, IDC_HIST_OLDEST_FIRST_CHK);
        if (CFont* pF = GetFont())
            m_chk_oldest_first.SetFont(pF);
        DarkMode::ApplyToControl(m_chk_oldest_first.GetSafeHwnd());
        m_chk_oldest_first.SetCheck(theApp.m_cfg_data.m_history_oldest_first ? BST_CHECKED : BST_UNCHECKED);
        m_toolTip.Create(this);
        DarkMode::ApplyToTooltip(m_toolTip.GetSafeHwnd());
        m_toolTip.SetMaxTipWidth(theApp.DPI(320));
        m_toolTip.AddTool(&m_chk_oldest_first, tx.tip);

        auto colTx = LocalizedExtras::GetHistoryColumnTexts();
        m_btn_columns.Create(colTx.btn_columns, WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
            CRect(0, 0, 92, 24), this, IDC_HIST_COLUMNS_BTN);
        if (CFont* pF = GetFont())
            m_btn_columns.SetFont(pF);
        DarkMode::ApplyToControl(m_btn_columns.GetSafeHwnd());
        m_toolTip.AddTool(&m_btn_columns, colTx.tip_columns);
    }

    // Auto-size initial width & height across all 21 languages so controls and 3 blue tips fit with zero clipping
    {
        int desiredTbW = m_tab1_dlg.GetDesiredToolbarWidth();
        CRect rcWnd{}, rcTab{};
        GetWindowRect(&rcWnd);
        m_tab.GetClientRect(&rcTab);
        int chromeW = rcWnd.Width() - rcTab.Width() + theApp.DPI(24);
        int targetW = (desiredTbW > 0) ? (std::max)(static_cast<int>(rcWnd.Width()), desiredTbW + chromeW) : static_cast<int>(rcWnd.Width());
        int targetH = (std::max)(static_cast<int>(rcWnd.Height()), theApp.DPI(475));
        MONITORINFO mi{ sizeof(mi) };
        if (HMONITOR hMon = ::MonitorFromWindow(m_hWnd, MONITOR_DEFAULTTONEAREST))
        {
            if (::GetMonitorInfoW(hMon, &mi))
            {
                targetW = (std::min)(targetW, static_cast<int>(mi.rcWork.right - mi.rcWork.left - theApp.DPI(24)));
                targetH = (std::min)(targetH, static_cast<int>(mi.rcWork.bottom - mi.rcWork.top - theApp.DPI(24)));
            }
        }
        if (targetW > rcWnd.Width() || targetH > rcWnd.Height())
        {
            int newX = rcWnd.left - (targetW - rcWnd.Width()) / 2;
            int newY = rcWnd.top - (targetH - rcWnd.Height()) / 2;
            if (mi.rcWork.right > mi.rcWork.left)
                newX = (std::max)(static_cast<int>(mi.rcWork.left), (std::min)(static_cast<int>(mi.rcWork.right - targetW), newX));
            if (mi.rcWork.bottom > mi.rcWork.top)
                newY = (std::max)(static_cast<int>(mi.rcWork.top), (std::min)(static_cast<int>(mi.rcWork.bottom - targetH), newY));
            SetWindowPos(nullptr, newX, newY, targetW, targetH, SWP_NOZORDER | SWP_NOACTIVATE);
            SetTabWndSize();
            m_tab1_dlg.LayoutToolbar();
        }
    }
    LayoutFooterControls();

    return TRUE;  // return TRUE unless you set the focus to a control
                  // Exception: OCX property pages should return FALSE
}



BOOL CHistoryTrafficDlg::PreTranslateMessage(MSG* pMsg)
{
    if (m_toolTip.GetSafeHwnd())
        m_toolTip.RelayEvent(pMsg);
    return CBaseDialog::PreTranslateMessage(pMsg);
}

void CHistoryTrafficDlg::OnTcnSelchangeTab1(NMHDR* pNMHDR, LRESULT* pResult)
{
    // TODO: Add control notification handler code here
    m_tab_selected = m_tab.GetCurSel();
    switch (m_tab_selected)
    {
    case 0:
        m_tab1_dlg.ShowWindow(SW_SHOW);
        m_tab2_dlg.ShowWindow(SW_HIDE);
        m_tab1_dlg.SetFocus();
        break;
    case 1:
        m_tab2_dlg.RefreshData();
        m_tab2_dlg.ShowWindow(SW_SHOW);
        m_tab1_dlg.ShowWindow(SW_HIDE);
        m_tab2_dlg.SetFocus();
        break;
    }
    *pResult = 0;
    LayoutFooterControls();
}


void CHistoryTrafficDlg::OnSize(UINT nType, int cx, int cy)
{
    CBaseDialog::OnSize(nType, cx, cy);

    // TODO: Add message handler code here
    if (nType != SIZE_MINIMIZED && m_tab1_dlg.GetSafeHwnd() != NULL && m_tab2_dlg.GetSafeHwnd() != NULL)
    {
        SetTabWndSize();
        LayoutFooterControls();
    }
}

void CHistoryTrafficDlg::OnBnClickedOldestFirst()
{
    bool checked = (m_chk_oldest_first.GetCheck() == BST_CHECKED);
    theApp.m_cfg_data.m_history_oldest_first = checked;
    theApp.SaveConfig();
    m_tab1_dlg.SetOldestFirst(checked);
}

void CHistoryTrafficDlg::OnBnClickedColumns()
{
    CRect rc{};
    m_btn_columns.GetWindowRect(&rc);
    // Open immediately to the right of the button, expanding upward (matches ▸ arrow direction)
    m_tab1_dlg.ShowColumnsPopupMenu(CPoint(rc.right + theApp.DPI(4), rc.bottom), true);
}

void CHistoryTrafficDlg::RefreshLanguage()
{
    CBaseDialog::RefreshLanguage();
    if (::IsWindow(m_tab.GetSafeHwnd()))
    {
        auto setTab = [&](int idx, const wchar_t* strId) {
            CString txt = CCommon::LoadText(strId);
            TCITEMW tci{};
            tci.mask = TCIF_TEXT;
            tci.pszText = const_cast<LPWSTR>(txt.GetString());
            m_tab.SetItem(idx, &tci);
        };
        setTab(0, IDS_LIST_VIEW);
        setTab(1, IDS_CALENDAR_VIEW);
    }
    if (::IsWindow(m_chk_oldest_first.GetSafeHwnd()))
    {
        auto tx = LocalizedExtras::GetHistoryOldestFirstTexts();
        m_chk_oldest_first.SetWindowTextW(tx.label);
        if (m_toolTip.GetSafeHwnd())
            m_toolTip.UpdateTipText(tx.tip, &m_chk_oldest_first);
    }
    if (::IsWindow(m_btn_columns.GetSafeHwnd()))
    {
        auto colTx = LocalizedExtras::GetHistoryColumnTexts();
        m_btn_columns.SetWindowTextW(colTx.btn_columns);
        if (m_toolTip.GetSafeHwnd())
            m_toolTip.UpdateTipText(colTx.tip_columns, &m_btn_columns);
    }
    if (::IsWindow(m_tab1_dlg.GetSafeHwnd()))
        m_tab1_dlg.RefreshLanguage();
    if (::IsWindow(m_tab2_dlg.GetSafeHwnd()))
        m_tab2_dlg.RefreshLanguage();
    LayoutFooterControls();
    Invalidate(TRUE);
}
