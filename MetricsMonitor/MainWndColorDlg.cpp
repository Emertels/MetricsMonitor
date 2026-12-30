// MainWndColorDlg.cpp : implementation file
//

#include "stdafx.h"
#include "MetricsMonitor.h"
#include "MainWndColorDlg.h"
#include "afxdialogex.h"
#include "CMFCColorDialogEx.h"
#include "MetricsMonitorDlg.h"
#include "DarkModeHelper.h"
#include "LocalizedExtras.h"


// CMainWndColorDlg dialog

IMPLEMENT_DYNAMIC(CMainWndColorDlg, CBaseDialog)

CMainWndColorDlg::CMainWndColorDlg(const std::map<CommonDisplayItem, COLORREF>& colors, CWnd* pParent /*=NULL*/)
	: CBaseDialog(IDD_MAIN_COLOR_DIALOG, pParent), m_colors(colors)
{
}

CMainWndColorDlg::~CMainWndColorDlg()
{
}

CString CMainWndColorDlg::GetDialogName() const
{
    return _T("MainWndColorDlg");
}

void CMainWndColorDlg::DoDataExchange(CDataExchange* pDX)
{
    CBaseDialog::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_LIST1, m_list_ctrl);
}


namespace
{
    constexpr UINT_PTR TIMER_MW_FLASH_ROW = 0x7742;
}

BEGIN_MESSAGE_MAP(CMainWndColorDlg, CBaseDialog)
    ON_BN_CLICKED(IDC_RESTORE_DEFAULT_BUTTON, &CMainWndColorDlg::OnBnClickedRestoreDefaultButton)
    ON_NOTIFY(NM_CLICK, IDC_LIST1, &CMainWndColorDlg::OnNMClickList1)
    ON_WM_TIMER()
    ON_WM_SIZE()
    ON_WM_DESTROY()
END_MESSAGE_MAP()


// CMainWndColorDlg message handlers


BOOL CMainWndColorDlg::OnInitDialog()
{
	CBaseDialog::OnInitDialog();

	// TODO:  Add extra initialization here

    SetIcon(theApp.GetMenuIcon(IDI_MAIN_WINDOW), FALSE);		// Set small icon
    SetWindowTextW(LocalizedExtras::GetMetricColorsTitle(true));

    //Initialize list control
    CRect rect;
    m_list_ctrl.GetClientRect(rect);
    m_list_ctrl.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_LABELTIP);
    int width0, width1;
    width0 = rect.Width() * 2 / 3;
    width1 = rect.Width() - width0 - theApp.DPI(20) - 1;
    m_list_ctrl.InsertColumn(0, CCommon::LoadText(IDS_ITEM), LVCFMT_LEFT, width0);		//Insert column 0
    m_list_ctrl.InsertColumn(1, CCommon::LoadText(IDS_COLOR), LVCFMT_LEFT, width1);		//Insert column 1
    m_list_ctrl.SetDrawItemRangMargin(theApp.DPI(2));
    m_list_ctrl.SetActiveCallback([this](int row) -> bool {
        if (row < 0 || row >= static_cast<int>(m_ordered_items.size()))
            return false;
        return CMetricsMonitorDlg::IsWidgetMetricInUse(m_ordered_items[row]);
    });

    std::set<CommonDisplayItem> all_skin_items;
    CMetricsMonitorDlg::Instance()->GetCurSkin().GetSkinDisplayItems(all_skin_items);

    //Insert row into the list in the exact canonical Widget order (matching Displayed Metrics & Metric Texts)
    m_ordered_items.clear();
    static const DisplayItem kWidgetOrder[] = {
        TDI_UP, TDI_DOWN, TDI_TOTAL_SPEED, TDI_TODAY_TRAFFIC,
        TDI_CPU, TDI_GPU_USAGE, TDI_MEMORY, TDI_HDD_USAGE,
        TDI_CPU_TEMP, TDI_GPU_TEMP, TDI_MAIN_BOARD_TEMP, TDI_HDD_TEMP, TDI_CPU_FREQ
    };
    auto appendItem = [&](const CommonDisplayItem& item) {
        CString item_name = item.GetItemName();
        if (item_name.IsEmpty())
            return;
        int index = m_list_ctrl.GetItemCount();
        m_ordered_items.push_back(item);
        COLORREF clr = (m_colors.count(item) > 0) ? m_colors[item] : RGB(255, 255, 255);
        m_colors[item] = clr;
        m_list_ctrl.InsertItem(index, item_name);
        m_list_ctrl.SetItemColor(index, 1, clr);
        m_list_ctrl.SetItemData(index, static_cast<DWORD_PTR>(index));
    };
    for (DisplayItem di : kWidgetOrder)
    {
        CommonDisplayItem ci(di);
        if (all_skin_items.find(ci) != all_skin_items.end())
            appendItem(ci);
    }
    for (const auto& item : all_skin_items)
    {
        if (std::find(m_ordered_items.begin(), m_ordered_items.end(), item) == m_ordered_items.end())
            appendItem(item);
    }

    if (IsModeless())
    {
        if (CWnd* pOk = GetDlgItem(IDOK))
        {
            pOk->ShowWindow(SW_HIDE);
            pOk->EnableWindow(FALSE);
        }
        if (CWnd* pCancel = GetDlgItem(IDCANCEL))
            pCancel->SetWindowTextW(theApp.m_str_table.LoadText(L"TXT_CLOSE").c_str());
    }

    // Create "Restore Default" button bottom-left (resets all main window item colors to white)
    if (!m_restore_btn.GetSafeHwnd())
    {
        std::wstring rstTxt = theApp.m_str_table.LoadText(L"TXT_RESTORE_DEFAULT_BUTTON");
        if (rstTxt.empty()) rstTxt = theApp.m_str_table.LoadText(L"IDS_RESTORE_DEFAULT");
        if (rstTxt.empty()) rstTxt = L"Restaurar padrão";
        m_restore_btn.Create(rstTxt.c_str(), WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
            CRect(0, 0, 100, 26), this, IDC_RESTORE_DEFAULT_BUTTON);
        if (CFont* pFont = GetFont())
            m_restore_btn.SetFont(pFont);
        DarkMode::ApplyToControl(m_restore_btn.GetSafeHwnd());
    }

    // Create centered accent-blue quick-tip label directly below the list box
    if (!m_tip_label.GetSafeHwnd())
    {
        m_tip_label.Create(LocalizedExtras::GetMetricColorsTip(),
            WS_CHILD | WS_VISIBLE | SS_CENTER,
            CRect(0, 0, 100, 28), this, 0x77E2);
        if (CFont* pFont = GetFont())
            m_tip_label.SetFont(pFont);
        DarkMode::ApplyBlueTipLabel(m_tip_label.GetSafeHwnd());
    }
    // Apply exact unified Widget sizing matching Displayed Metrics & Metric Texts (same W x H)
    int rowCount = (std::max)(5, m_list_ctrl.GetItemCount());
    int dpi = static_cast<int>(::GetDpiForWindow(m_hWnd));
    if (dpi <= 0) dpi = 96;
    SetMinSize(260, 180);
    SIZE sz = CMetricsMonitorDlg::ApplyPairedMetricDialogSize(m_hWnd, true, rowCount);
    if (sz.cx > 0 && sz.cy > 0)
        SetMinSize(::MulDiv(sz.cx, 96, dpi), ::MulDiv(sz.cy, 96, dpi));
    LayoutControls();

	return TRUE;  // return TRUE unless you set the focus to a control
				  // Exception: OCX property pages should return FALSE
}

void CMainWndColorDlg::LayoutControls()
{
    if (!::IsWindow(m_hWnd) || !::IsWindow(m_list_ctrl.GetSafeHwnd()))
        return;
    CRect rcClient{};
    GetClientRect(&rcClient);
    int padL = theApp.DPI(12), padR = theApp.DPI(12), padT = theApp.DPI(12), padB = theApp.DPI(12);
    CWnd* pCancel = GetDlgItem(IDCANCEL);
    CWnd* pOk = GetDlgItem(IDOK);
    int footerH = theApp.DPI(26);
    int footerY = rcClient.bottom - padB - footerH;
    int listW = (std::max)(theApp.DPI(160), rcClient.Width() - padL - padR);
    int maxListH = (std::max)(theApp.DPI(80), footerY - theApp.DPI(38) - padT);
    int rowCount = (std::max)(5, m_list_ctrl.GetItemCount());
    int tightListH = DarkMode::MeasureListViewTightHeight(m_list_ctrl.GetSafeHwnd(), rowCount);
    int listH = (std::min)(maxListH, tightListH);
    m_list_ctrl.SetWindowPos(nullptr, padL, padT, listW, listH, SWP_NOZORDER | SWP_NOACTIVATE);
    if (m_tip_label.GetSafeHwnd())
    {
        int tipTop = padT + listH + theApp.DPI(4);
        int tipH = (std::max)(theApp.DPI(20), footerY - theApp.DPI(4) - tipTop);
        m_tip_label.SetWindowPos(nullptr, padL, tipTop, listW, tipH, SWP_NOZORDER | SWP_NOACTIVATE);
        m_tip_label.Invalidate(FALSE);
    }
    if (m_restore_btn.GetSafeHwnd())
    {
        int restW = (std::max)(theApp.DPI(96), DarkMode::MeasureControlTextWidth(m_restore_btn.GetSafeHwnd()) + theApp.DPI(24));
        m_restore_btn.SetWindowPos(nullptr, padL, footerY, restW, footerH, SWP_NOZORDER | SWP_NOACTIVATE);
    }
    if (pCancel)
    {
        int cancelW = (std::max)(theApp.DPI(76), DarkMode::MeasureControlTextWidth(pCancel->GetSafeHwnd()) + theApp.DPI(28));
        int cancelX = rcClient.right - padR - cancelW;
        pCancel->SetWindowPos(nullptr, cancelX, footerY, cancelW, footerH, SWP_NOZORDER | SWP_NOACTIVATE);
        if (pOk && !IsModeless())
        {
            CRect rcO = GetControlRect(pOk);
            int okX = cancelX - theApp.DPI(8) - rcO.Width();
            pOk->SetWindowPos(nullptr, okX, footerY, rcO.Width(), footerH, SWP_NOZORDER | SWP_NOACTIVATE);
        }
    }
    CRect rect{};
    m_list_ctrl.GetClientRect(&rect);
    if (rect.Width() > 40)
    {
        int col0 = rect.Width() * 2 / 3;
        int col1 = rect.Width() - col0 - 1;
        m_list_ctrl.SetColumnWidth(0, col0);
        m_list_ctrl.SetColumnWidth(1, col1);
    }
}

void CMainWndColorDlg::OnSize(UINT nType, int cx, int cy)
{
    CBaseDialog::OnSize(nType, cx, cy);
    if (nType != SIZE_MINIMIZED)
        LayoutControls();
}

void CMainWndColorDlg::ReloadColors(const std::map<CommonDisplayItem, COLORREF>& colors)
{
    m_colors = colors;
    for (int i = 0; i < static_cast<int>(m_ordered_items.size()); ++i)
    {
        COLORREF clr = (m_colors.count(m_ordered_items[i]) > 0) ? m_colors[m_ordered_items[i]] : RGB(255, 255, 255);
        m_list_ctrl.SetItemColor(i, 1, clr);
    }
    if (::IsWindow(m_list_ctrl.GetSafeHwnd()))
    {
        m_list_ctrl.Invalidate(FALSE);
        m_list_ctrl.UpdateWindow();
    }
}

void CMainWndColorDlg::OnBnClickedRestoreDefaultButton()
{
    constexpr COLORREF kWhite = RGB(255, 255, 255);
    for (auto& kv : m_colors)
        kv.second = kWhite;
    for (int i = 0; i < static_cast<int>(m_ordered_items.size()); ++i)
    {
        m_colors[m_ordered_items[i]] = kWhite;
        m_list_ctrl.SetItemColor(i, 1, kWhite);
    }
    m_list_ctrl.Invalidate(FALSE);
    m_list_ctrl.UpdateWindow();
    if (IsModeless() && m_apply_cb)
        m_apply_cb(m_colors);
}



void CMainWndColorDlg::PickColorAt(int index, int col)
{
    if (m_picking_color)
        return;
    if (index < 0 || index >= static_cast<int>(m_ordered_items.size()) || col != 1)
        return;
    CommonDisplayItem item = m_ordered_items[index];

    m_picking_color = true;
    COLORREF color = m_list_ctrl.GetItemColor(index, 1);
    CMFCColorDialogEx colorDlg(color, 0, this);
    if (colorDlg.DoModal() == IDOK)
    {
        color = colorDlg.GetColor();
        m_list_ctrl.SetItemColor(index, 1, color);
        m_list_ctrl.RedrawItems(index, index);
        m_list_ctrl.UpdateWindow();
        m_colors[item] = color;
        if (IsModeless() && m_apply_cb)
            m_apply_cb(m_colors);
    }
    m_picking_color = false;
}

void CMainWndColorDlg::OnNMClickList1(NMHDR *pNMHDR, LRESULT *pResult)
{
    LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
    int index = pNMItemActivate->iItem;
    int col = pNMItemActivate->iSubItem;
    if (index < 0)
    {
        LVHITTESTINFO hit{};
        hit.pt = pNMItemActivate->ptAction;
        m_list_ctrl.SubItemHitTest(&hit);
        index = hit.iItem;
        col = hit.iSubItem;
    }
    if (index >= 0 && index < static_cast<int>(m_ordered_items.size()))
    {
        m_list_ctrl.SetItemState(index, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
        if (col == 0)
            FlashItem(m_ordered_items[index]);
        CMetricsMonitorDlg::HighlightWidgetMetricRow(m_ordered_items[index], m_hWnd);
    }
    PickColorAt(index, col);
    *pResult = 0;
}

void CMainWndColorDlg::FlashItem(CommonDisplayItem item)
{
    if (!::IsWindow(m_hWnd) || !::IsWindow(m_list_ctrl.GetSafeHwnd()))
        return;
    int targetRow = -1;
    for (int i = 0; i < static_cast<int>(m_ordered_items.size()); ++i)
    {
        if (m_ordered_items[i] == item) { targetRow = i; break; }
    }
    if (targetRow < 0) return;
    m_list_ctrl.EnsureVisible(targetRow, FALSE);
    m_flash_row = targetRow;
    m_flash_ticks = 6; // 3 crisp #60CDFF highlight pulses (~660 ms)
    m_flash_on = true;
    m_list_ctrl.SetFlashRow(m_flash_row, true);
    KillTimer(TIMER_MW_FLASH_ROW);
    SetTimer(TIMER_MW_FLASH_ROW, 110, nullptr);
}

void CMainWndColorDlg::OnTimer(UINT_PTR nIDEvent)
{
    if (nIDEvent == TIMER_MW_FLASH_ROW)
    {
        m_flash_ticks--;
        if (m_flash_ticks <= 0)
        {
            KillTimer(TIMER_MW_FLASH_ROW);
            m_list_ctrl.SetFlashRow(-1, false);
            m_flash_on = false;
            m_flash_row = -1;
        }
        else
        {
            bool on = ((m_flash_ticks % 2) == 0);
            m_flash_on = on;
            m_list_ctrl.SetFlashRow(m_flash_row, on);
        }
        return;
    }
    CBaseDialog::OnTimer(nIDEvent);
}

void CMainWndColorDlg::OnDestroy()
{
    KillTimer(TIMER_MW_FLASH_ROW);
    CBaseDialog::OnDestroy();
}

void CMainWndColorDlg::OnNMDblclkList1(NMHDR *pNMHDR, LRESULT *pResult)
{
    OnNMClickList1(pNMHDR, pResult);
}
