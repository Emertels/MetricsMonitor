// TaskbarColorDlg.cpp : implementation file
//

#include "stdafx.h"
#include "MetricsMonitor.h"
#include "TaskbarColorDlg.h"
#include "afxdialogex.h"
#include "CMFCColorDialogEx.h"
#include "DarkModeHelper.h"
#include "MetricsMonitorDlg.h"
#include "LocalizedExtras.h"


// CTaskbarColorDlg dialog

IMPLEMENT_DYNAMIC(CTaskbarColorDlg, CBaseDialog)

CTaskbarColorDlg::CTaskbarColorDlg(const std::map<CommonDisplayItem, TaskbarItemColor>& colors, CWnd* pParent /*=NULL*/)
	: CBaseDialog(IDD_TASKBAR_COLOR_DIALOG, pParent), m_colors(colors)
{
}

CTaskbarColorDlg::~CTaskbarColorDlg()
{
}

CString CTaskbarColorDlg::GetDialogName() const
{
    return _T("TaskbarColorDlg");
}

void CTaskbarColorDlg::DoDataExchange(CDataExchange* pDX)
{
    CBaseDialog::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_LIST1, m_list_ctrl);
}


namespace
{
    constexpr UINT_PTR TIMER_FLASH_ROW = 9001;
}

BEGIN_MESSAGE_MAP(CTaskbarColorDlg, CBaseDialog)
    ON_WM_DESTROY()
    ON_WM_TIMER()
    ON_WM_SIZE()
    ON_BN_CLICKED(IDC_RESTORE_DEFAULT_BUTTON, &CTaskbarColorDlg::OnBnClickedRestoreDefaultButton)
    ON_NOTIFY(NM_CLICK, IDC_LIST1, &CTaskbarColorDlg::OnNMClickList1)
END_MESSAGE_MAP()


// CTaskbarColorDlg message handlers


BOOL CTaskbarColorDlg::OnInitDialog()
{
	CBaseDialog::OnInitDialog();

	// TODO:  Add extra initialization here

    SetIcon(theApp.GetMenuIcon(IDI_TASKBAR_WINDOW), FALSE);		// Set small icon
    SetWindowTextW(LocalizedExtras::GetMetricColorsTitle(false));

    //Initialize list control
    CRect rect;
    m_list_ctrl.GetClientRect(rect);
    m_list_ctrl.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_LABELTIP);
    int width0 = rect.Width() /2;
    int width1 = (rect.Width() - width0 - theApp.DPI(20) - 1) / 2;
    int width2 = rect.Width() - width0 - width1 - theApp.DPI(20) - 1;
    m_list_ctrl.InsertColumn(0, CCommon::LoadText(IDS_ITEM), LVCFMT_LEFT, width0);
    m_list_ctrl.InsertColumn(1, CCommon::LoadText(IDS_COLOR_LABEL), LVCFMT_LEFT, width1);
    m_list_ctrl.InsertColumn(2, CCommon::LoadText(IDS_COLOR_VALUE), LVCFMT_LEFT, width2);
    m_list_ctrl.SetDrawItemRangMargin(theApp.DPI(2));
    m_list_ctrl.SetActiveCallback([this](int row) -> bool {
        if (row < 0 || row >= static_cast<int>(m_ordered_items.size()))
            return false;
        return CMetricsMonitorDlg::IsTaskbarMetricInUse(m_ordered_items[row]);
    });

    //Insert row into the list (matching canonical/taskbar order for 3-window parity)
    PopulateList(nullptr);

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

    // Create "Restore Default" button bottom-left (resets ONLY taskbar colors to all white)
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
    AutoFitHeightAndColumns();

	return TRUE;  // return TRUE unless you set the focus to a control
				  // Exception: OCX property pages should return FALSE
}

void CTaskbarColorDlg::PopulateList(const std::vector<int>* override_order)
{
    int selIdx = m_list_ctrl.GetNextItem(-1, LVNI_SELECTED);
    bool hasSelected = false;
    CommonDisplayItem selectedItem{};
    if (selIdx >= 0 && selIdx < static_cast<int>(m_ordered_items.size()))
    {
        hasSelected = true;
        selectedItem = m_ordered_items[selIdx];
    }

    m_list_ctrl.SetRedraw(FALSE);
    m_list_ctrl.DeleteAllItems();
    m_list_ctrl.ClearColors();
    m_ordered_items.clear();

    CTaskbarItemOrderHelper orderHelper(false);
    orderHelper.Init();
    orderHelper.SetOrder(override_order ? *override_order : theApp.m_taskbar_data.item_order.GetItemOrderConst());
    std::vector<CommonDisplayItem> ordered = orderHelper.GetAllDisplayItemsWithOrder();

    for (const auto& item : ordered)
    {
        CString item_name = item.GetItemName();
        if (!item_name.IsEmpty())
        {
            int index = m_list_ctrl.GetItemCount();
            m_ordered_items.push_back(item);
            m_list_ctrl.InsertItem(index, item_name);
            m_list_ctrl.SetItemColor(index, 1, m_colors[item].label);
            m_list_ctrl.SetItemColor(index, 2, m_colors[item].value);
            m_list_ctrl.SetItemData(index, static_cast<DWORD_PTR>(index));
        }
    }

    if (hasSelected)
    {
        for (int i = 0; i < static_cast<int>(m_ordered_items.size()); ++i)
        {
            if (m_ordered_items[i] == selectedItem)
            {
                m_list_ctrl.SetItemState(i, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
                break;
            }
        }
    }

    m_list_ctrl.SetRedraw(TRUE);
    m_list_ctrl.Invalidate(FALSE);
}

void CTaskbarColorDlg::ReloadOrder(const std::vector<int>& item_order)
{
    if (!::IsWindow(m_list_ctrl.GetSafeHwnd()))
        return;
    PopulateList(&item_order);
}

void CTaskbarColorDlg::LayoutControls()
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
    int rowCount = (std::max)(13, m_list_ctrl.GetItemCount());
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
        int width0 = rect.Width() / 2;
        int width1 = (rect.Width() - width0) / 2;
        int width2 = rect.Width() - width0 - width1;
        m_list_ctrl.SetColumnWidth(0, width0);
        m_list_ctrl.SetColumnWidth(1, width1);
        m_list_ctrl.SetColumnWidth(2, width2);
    }
}

void CTaskbarColorDlg::AutoFitHeightAndColumns()
{
    int dpi = static_cast<int>(::GetDpiForWindow(m_hWnd));
    if (dpi <= 0) dpi = 96;
    SetMinSize(260, 180);
    SIZE sz = CMetricsMonitorDlg::ApplyPairedMetricDialogSize(m_hWnd, false, 13);
    if (sz.cx > 0 && sz.cy > 0)
        SetMinSize(::MulDiv(sz.cx, 96, dpi), ::MulDiv(sz.cy, 96, dpi));
    LayoutControls();
}

void CTaskbarColorDlg::OnSize(UINT nType, int cx, int cy)
{
    CBaseDialog::OnSize(nType, cx, cy);
    if (nType != SIZE_MINIMIZED)
        LayoutControls();
}

void CTaskbarColorDlg::OnDestroy()
{
    KillTimer(TIMER_FLASH_ROW);
    CBaseDialog::OnDestroy();
}

void CTaskbarColorDlg::FlashItem(CommonDisplayItem item, bool singlePulse)
{
    if (!::IsWindow(m_hWnd) || !::IsWindow(m_list_ctrl.GetSafeHwnd()))
        return;
    int targetRow = -1;
    for (int i = 0; i < static_cast<int>(m_ordered_items.size()); ++i)
    {
        if (m_ordered_items[i] == item)
        {
            targetRow = i;
            break;
        }
    }
    if (targetRow < 0)
        return;
    m_list_ctrl.EnsureVisible(targetRow, FALSE);
    m_flash_row = targetRow;
    m_flash_ticks = singlePulse ? 1 : 6; // 1 crisp pulse on source click, 3 pulses on sibling dialogs
    m_list_ctrl.SetFlashRow(m_flash_row, true);
    KillTimer(TIMER_FLASH_ROW);
    SetTimer(TIMER_FLASH_ROW, singlePulse ? 180 : 110, nullptr);
}

void CTaskbarColorDlg::OnTimer(UINT_PTR nIDEvent)
{
    if (nIDEvent == TIMER_FLASH_ROW)
    {
        m_flash_ticks--;
        if (m_flash_ticks <= 0)
        {
            KillTimer(TIMER_FLASH_ROW);
            m_list_ctrl.SetFlashRow(-1, false);
            m_flash_row = -1;
        }
        else
        {
            bool on = ((m_flash_ticks % 2) == 0);
            m_list_ctrl.SetFlashRow(m_flash_row, on);
        }
        return;
    }
    CBaseDialog::OnTimer(nIDEvent);
}

void CTaskbarColorDlg::OnBnClickedRestoreDefaultButton()
{
    CMFCColorDialogEx::CloseActiveModeless();
    // Reset ONLY taskbar colors to all white RGB(255, 255, 255)
    constexpr COLORREF kWhite = RGB(255, 255, 255);
    for (auto& kv : m_colors)
    {
        kv.second.label = kWhite;
        kv.second.value = kWhite;
    }
    for (int i = 0; i < static_cast<int>(m_ordered_items.size()); ++i)
    {
        m_colors[m_ordered_items[i]].label = kWhite;
        m_colors[m_ordered_items[i]].value = kWhite;
        m_list_ctrl.SetItemColor(i, 1, kWhite);
        m_list_ctrl.SetItemColor(i, 2, kWhite);
    }
    m_list_ctrl.Invalidate(FALSE);
    m_list_ctrl.UpdateWindow();
    if (IsModeless() && m_apply_cb)
        m_apply_cb(m_colors);
}

void CTaskbarColorDlg::PickColorAt(int index, int col)
{
    if (index < 0 || index >= static_cast<int>(m_ordered_items.size()) || (col != 1 && col != 2))
        return;
    CommonDisplayItem item = m_ordered_items[index];

    COLORREF color = m_list_ctrl.GetItemColor(index, col);
    COLORREF companion = m_list_ctrl.GetItemColor(index, col == 1 ? 2 : 1);
    struct Snap { COLORREF c; bool previewDirty; };
    auto committed = std::make_shared<Snap>(Snap{ color, false });
    HWND hSelf = GetSafeHwnd();
    auto previewCb = [this, hSelf, index, col, item](COLORREF clr) {
        if (!::IsWindow(hSelf)) return;
        if (index >= 0 && index < m_list_ctrl.GetItemCount())
        {
            m_list_ctrl.SetItemColor(index, col, clr);
            m_list_ctrl.RedrawItems(index, index);
            m_list_ctrl.UpdateWindow();
        }
        if (col == 1) m_colors[item].label = clr;
        else m_colors[item].value = clr;
        if (IsModeless() && m_apply_cb) m_apply_cb(m_colors);
    };
    std::wstring targetKey = L"TC:" + std::wstring(item.GetItemIniKeyName() ? item.GetItemIniKeyName() : L"") + (col == 1 ? L":L" : L":V");
    CMFCColorDialogEx::OpenModeless(color, hSelf,
        [this, hSelf, previewCb, committed](COLORREF clr) {
            if (!::IsWindow(hSelf)) return;
            committed->c = clr;
            committed->previewDirty = false;
            previewCb(clr);
        },
        [previewCb, committed]() {
            if (!committed->previewDirty) return;
            committed->previewDirty = false;
            previewCb(committed->c);
        },
        companion,
        [previewCb, committed](COLORREF clr) {
            committed->previewDirty = true;
            previewCb(clr);
        },
        targetKey);
}

void CTaskbarColorDlg::OnNMClickList1(NMHDR *pNMHDR, LRESULT *pResult)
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
            FlashItem(m_ordered_items[index], true);
        CMetricsMonitorDlg::HighlightTaskbarMetricRow(m_ordered_items[index], m_hWnd);
    }
    PickColorAt(index, col);
    *pResult = 0;
}

void CTaskbarColorDlg::OnNMDblclkList1(NMHDR *pNMHDR, LRESULT *pResult)
{
    OnNMClickList1(pNMHDR, pResult);
}
