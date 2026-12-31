// SetItemOrderDlg.cpp: implementation file
//

#include "stdafx.h"
#include "MetricsMonitor.h"
#include "SetItemOrderDlg.h"
#include "DarkModeHelper.h"
#include "MetricsMonitorDlg.h"
#include "LocalizedExtras.h"
#include "afxdialogex.h"

BEGIN_MESSAGE_MAP(CDarkCheckListBox, CCheckListBox)
    ON_WM_ERASEBKGND()
    ON_WM_NCPAINT()
    ON_WM_LBUTTONDOWN()
    ON_WM_LBUTTONDBLCLK()
END_MESSAGE_MAP()

void CDarkCheckListBox::SetFlashRow(int row, bool on)
{
    int prev = m_flash_row;
    m_flash_row = on ? row : -1;
    m_flash_on = on;
    if (prev >= 0 && prev < GetCount())
    {
        CRect rcPrev{};
        if (GetItemRect(prev, &rcPrev) != LB_ERR)
            InvalidateRect(&rcPrev, FALSE);
    }
    if (row >= 0 && row < GetCount())
    {
        CRect rcRow{};
        if (GetItemRect(row, &rcRow) != LB_ERR)
            InvalidateRect(&rcRow, FALSE);
    }
    UpdateWindow();
}

void CDarkCheckListBox::OnLButtonDown(UINT nFlags, CPoint point)
{
    BOOL bOutside = FALSE;
    UINT idx = ItemFromPoint(point, bOutside);
    if (!bOutside && idx < static_cast<UINT>(GetCount()))
    {
        CRect rcItem{};
        GetItemRect(static_cast<int>(idx), &rcItem);
        if (rcItem.PtInRect(point))
        {
            int dpi = static_cast<int>(::GetDpiForWindow(m_hWnd));
            if (dpi <= 0) dpi = 96;
            // Generous hit zone covering left gutter, full drawn Fluent checkbox (6..20), and gap before text (27)
            int checkRight = rcItem.left + ::MulDiv(27, dpi, 96);
            SetFocus();
            SetCurSel(static_cast<int>(idx));
            if (CWnd* pParent = GetParent())
                pParent->SendMessage(WM_COMMAND, MAKEWPARAM(GetDlgCtrlID(), LBN_SELCHANGE), reinterpret_cast<LPARAM>(m_hWnd));
            if (point.x <= checkRight)
            {
                int nextCheck = GetCheck(static_cast<int>(idx)) ? BST_UNCHECKED : BST_CHECKED;
                SetCheck(static_cast<int>(idx), nextCheck);
                InvalidateRect(&rcItem, FALSE);
                if (CWnd* pParent = GetParent())
                    pParent->SendMessage(WM_COMMAND, MAKEWPARAM(GetDlgCtrlID(), CLBN_CHKCHANGE), reinterpret_cast<LPARAM>(m_hWnd));
            }
            return;
        }
    }
    CCheckListBox::OnLButtonDown(nFlags, point);
}

void CDarkCheckListBox::OnLButtonDblClk(UINT /*nFlags*/, CPoint point)
{
    // Double-clicking the text toggles once; ignore double-click on the checkbox itself because OnLButtonDown already toggled it
    BOOL bOutside = FALSE;
    UINT idx = ItemFromPoint(point, bOutside);
    if (!bOutside && idx < static_cast<UINT>(GetCount()))
    {
        CRect rcItem{};
        GetItemRect(static_cast<int>(idx), &rcItem);
        if (rcItem.PtInRect(point))
        {
            int dpi = static_cast<int>(::GetDpiForWindow(m_hWnd));
            if (dpi <= 0) dpi = 96;
            int checkRight = rcItem.left + ::MulDiv(27, dpi, 96);
            SetFocus();
            SetCurSel(static_cast<int>(idx));
            if (CWnd* pParent = GetParent())
                pParent->SendMessage(WM_COMMAND, MAKEWPARAM(GetDlgCtrlID(), LBN_SELCHANGE), reinterpret_cast<LPARAM>(m_hWnd));
            if (point.x > checkRight)
            {
                int nextCheck = GetCheck(static_cast<int>(idx)) ? BST_UNCHECKED : BST_CHECKED;
                SetCheck(static_cast<int>(idx), nextCheck);
                InvalidateRect(&rcItem, FALSE);
                if (CWnd* pParent = GetParent())
                    pParent->SendMessage(WM_COMMAND, MAKEWPARAM(GetDlgCtrlID(), CLBN_CHKCHANGE), reinterpret_cast<LPARAM>(m_hWnd));
            }
            return;
        }
    }
}

BOOL CDarkCheckListBox::PreTranslateMessage(MSG* pMsg)
{
    if (pMsg->message == WM_KEYDOWN && pMsg->wParam == VK_RETURN)
    {
        int idx = GetCurSel();
        if (idx >= 0 && idx < GetCount())
        {
            CRect rcItem{};
            GetItemRect(idx, &rcItem);
            int nextCheck = GetCheck(idx) ? BST_UNCHECKED : BST_CHECKED;
            SetCheck(idx, nextCheck);
            InvalidateRect(&rcItem, FALSE);
            if (CWnd* pParent = GetParent())
                pParent->SendMessage(WM_COMMAND, MAKEWPARAM(GetDlgCtrlID(), CLBN_CHKCHANGE), reinterpret_cast<LPARAM>(m_hWnd));
            return TRUE; // Toggle selection and keep dialog open
        }
    }
    return CCheckListBox::PreTranslateMessage(pMsg);
}

void CDarkCheckListBox::OnNcPaint()
{
    Default();
    if (HDC hdc = ::GetWindowDC(m_hWnd))
    {
        CRect rc{};
        ::GetWindowRect(m_hWnd, &rc);
        rc.OffsetRect(-rc.left, -rc.top);
        // Replace harsh native white border with subtle #464646 matching CListCtrlEx
        HBRUSH outerBr = ::CreateSolidBrush(DarkMode::BORDER_COLOR);
        ::FrameRect(hdc, &rc, outerBr);
        ::DeleteObject(outerBr);
        rc.DeflateRect(1, 1);
        HBRUSH innerBr = ::CreateSolidBrush(DarkMode::CTRL_BG_COLOR);
        ::FrameRect(hdc, &rc, innerBr);
        ::DeleteObject(innerBr);
        ::ReleaseDC(m_hWnd, hdc);
    }
}

BOOL CDarkCheckListBox::OnEraseBkgnd(CDC* pDC)
{
    CRect rc;
    GetClientRect(&rc);
    pDC->FillSolidRect(rc, DarkMode::CTRL_BG_COLOR);
    return TRUE;
}

BOOL CDarkCheckListBox::OnChildNotify(UINT message, WPARAM wParam, LPARAM lParam, LRESULT* pResult)
{
    if (message == WM_DRAWITEM)
    {
        // Intercept WM_DRAWITEM before CCheckListBox::PreDrawItem draws a duplicate white native checkbox
        LPDRAWITEMSTRUCT lpDIS = reinterpret_cast<LPDRAWITEMSTRUCT>(lParam);
        if (lpDIS && lpDIS->itemID != static_cast<UINT>(-1))
            DrawItem(lpDIS);
        if (pResult)
            *pResult = TRUE;
        return TRUE;
    }
    return CCheckListBox::OnChildNotify(message, wParam, lParam, pResult);
}

void CDarkCheckListBox::DrawCheck(CDC* /*pDC*/, CRect /*rect*/, INT /*nCheck*/)
{
    // Handled inside DrawItem for crisp anti-aliased dark-mode Fluent checkboxes
}

void CDarkCheckListBox::DrawItem(LPDRAWITEMSTRUCT lpDIS)
{
    if (!lpDIS || lpDIS->itemID == static_cast<UINT>(-1))
        return;

    CDC* pDC = CDC::FromHandle(lpDIS->hDC);
    CRect rcItem(lpDIS->rcItem);
    bool isSelected = (lpDIS->itemState & ODS_SELECTED) != 0;
    bool isChecked = (GetCheck(lpDIS->itemID) != 0);
    bool isFlashing = (m_flash_on && static_cast<int>(lpDIS->itemID) == m_flash_row);

    COLORREF bgCol = isFlashing ? RGB(34, 92, 130) : (isSelected ? RGB(58, 70, 84) : DarkMode::CTRL_BG_COLOR);
    pDC->FillSolidRect(rcItem, bgCol);

    int h = rcItem.Height();
    int dpi = static_cast<int>(::GetDpiForWindow(m_hWnd));
    if (dpi <= 0) dpi = 96;
    auto S = [dpi](int px) { return ::MulDiv(px, dpi, 96); };
    int boxSz = S(14);
    int boxX = rcItem.left + S(6);
    int boxY = rcItem.top + (h - boxSz) / 2;

    {
        Gdiplus::Graphics g(pDC->GetSafeHdc());
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        float fx = static_cast<float>(boxX);
        float fy = static_cast<float>(boxY);
        float sz = static_cast<float>(boxSz - 1);
        float rad = static_cast<float>(S(2));
        Gdiplus::GraphicsPath path;
        path.AddArc(fx, fy, rad * 2, rad * 2, 180, 90);
        path.AddArc(fx + sz - rad * 2, fy, rad * 2, rad * 2, 270, 90);
        path.AddArc(fx + sz - rad * 2, fy + sz - rad * 2, rad * 2, rad * 2, 0, 90);
        path.AddArc(fx, fy + sz - rad * 2, rad * 2, rad * 2, 90, 90);
        path.CloseFigure();

        if (isChecked)
        {
            Gdiplus::SolidBrush fillBr(Gdiplus::Color(255, 96, 205, 255));
            g.FillPath(&fillBr, &path);
            Gdiplus::Pen tickPen(Gdiplus::Color(255, 18, 18, 18), (std::max)(1.5f, static_cast<float>(S(2)) * 0.85f));
            tickPen.SetLineCap(Gdiplus::LineCapRound, Gdiplus::LineCapRound, Gdiplus::DashCapRound);
            tickPen.SetLineJoin(Gdiplus::LineJoinRound);
            Gdiplus::PointF pts[3] = {
                { fx + sz * 0.23f, fy + sz * 0.53f },
                { fx + sz * 0.43f, fy + sz * 0.72f },
                { fx + sz * 0.78f, fy + sz * 0.30f }
            };
            g.DrawLines(&tickPen, pts, 3);
        }
        else
        {
            Gdiplus::SolidBrush fillBr(Gdiplus::Color(255, 34, 34, 34));
            g.FillPath(&fillBr, &path);
            Gdiplus::Pen borderPen(Gdiplus::Color(255, 148, 148, 148), 1.2f);
            g.DrawPath(&borderPen, &path);
        }
    }

    CString text;
    GetText(lpDIS->itemID, text);
    bool showDot = (m_show_active_dot && isChecked);
    int dotReserve = showDot ? (S(6) + S(10)) : 0;
    CRect rcText = rcItem;
    rcText.left = boxX + boxSz + S(7);
    rcText.right -= (S(4) + dotReserve);
    pDC->SetBkMode(TRANSPARENT);
    pDC->SetTextColor(DarkMode::TEXT_COLOR);
    CFont* pFont = GetFont();
    CFont* pOldFont = pFont ? pDC->SelectObject(pFont) : nullptr;
    pDC->DrawTextW(text, &rcText, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
    if (pOldFont)
        pDC->SelectObject(pOldFont);
    if (showDot)
        DarkMode::DrawActiveDot(pDC->GetSafeHdc(), rcText.left, rcItem.top, rcItem.bottom, text, pFont ? static_cast<HFONT>(pFont->GetSafeHandle()) : nullptr, rcItem.right - S(2), m_hWnd);

    if (isFlashing)
    {
        CPen flashPen(PS_SOLID, 1, RGB(96, 205, 255));
        CPen* oldPen = pDC->SelectObject(&flashPen);
        CBrush* oldBr = static_cast<CBrush*>(pDC->SelectStockObject(NULL_BRUSH));
        pDC->Rectangle(rcItem);
        pDC->SelectObject(oldPen);
        pDC->SelectObject(oldBr);
    }
    else if (lpDIS->itemState & ODS_FOCUS)
    {
        CPen focusPen(PS_SOLID, 1, DarkMode::ACCENT_COLOR);
        CPen* oldPen = pDC->SelectObject(&focusPen);
        CBrush* oldBr = static_cast<CBrush*>(pDC->SelectStockObject(NULL_BRUSH));
        pDC->Rectangle(rcItem);
        pDC->SelectObject(oldPen);
        pDC->SelectObject(oldBr);
    }
}


// CSetItemOrderDlg dialog

IMPLEMENT_DYNAMIC(CSetItemOrderDlg, CBaseDialog)

CSetItemOrderDlg::CSetItemOrderDlg(CWnd* pParent /*=nullptr*/)
    : CBaseDialog(IDD_SELECT_ORDER_DIALOG, pParent), m_item_order(false)
{
    m_item_order.Init();
}

CSetItemOrderDlg::~CSetItemOrderDlg()
{
}

void CSetItemOrderDlg::SetItemOrder(const std::vector<int>& item_order)
{
    m_item_order.SetOrder(item_order);
}

const std::vector<int>& CSetItemOrderDlg::GetItemOrder() const
{
    return m_item_order.GetItemOrderConst();
}

void CSetItemOrderDlg::SetDisplayItem(const DisplayItemSet& display_item)
{
    m_display_item = display_item;
}

DisplayItemSet CSetItemOrderDlg::GetDisplayItem() const
{
    return m_display_item;
}

void CSetItemOrderDlg::SetPluginDisplayItem(const StringSet& plugin_item)
{
    m_plugin_item = plugin_item;
}

const StringSet& CSetItemOrderDlg::GetPluginDisplayItem() const
{
    return m_plugin_item;
}

void CSetItemOrderDlg::DoDataExchange(CDataExchange* pDX)
{
    CBaseDialog::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_LIST1, m_list_ctrl);
}


BEGIN_MESSAGE_MAP(CSetItemOrderDlg, CBaseDialog)
    ON_BN_CLICKED(IDC_MOVE_UP_BUTTON, &CSetItemOrderDlg::OnBnClickedMoveUpButton)
    ON_BN_CLICKED(IDC_MOVE_DOWN_BUTTON, &CSetItemOrderDlg::OnBnClickedMoveDownButton)
    ON_BN_CLICKED(IDC_RESTORE_DEFAULT_BUTTON, &CSetItemOrderDlg::OnBnClickedRestoreDefaultButton)
    ON_LBN_SELCHANGE(IDC_LIST1, &CSetItemOrderDlg::OnLbnSelchangeList1)
    ON_CLBN_CHKCHANGE(IDC_LIST1, &CSetItemOrderDlg::OnCheckChanged)
    ON_WM_CTLCOLOR()
    ON_WM_SIZE()
    ON_WM_TIMER()
    ON_WM_DESTROY()
END_MESSAGE_MAP()


// CSetItemOrderDlg message handlers


BOOL CSetItemOrderDlg::OnInitDialog()
{
    CBaseDialog::OnInitDialog();

    // TODO:  Add extra initialization here
    SetIcon(theApp.GetMenuIcon(IDI_ITEM), FALSE);		// Set small icon
    SetWindowTextW(LocalizedExtras::GetDisplayedMetricsTitle(false));

    m_list_ctrl.SetItemHeight(0, DPI(22));
    m_list_ctrl.SetShowActiveDot(true);
    EnableCtrl(-1);
    ShowItem();
    // Live auto-apply when modeless: hide OK button and rename Cancel to Close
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
    // Create centered accent-blue quick-tip label directly below the list box
    if (!m_tip_label.GetSafeHwnd())
    {
        m_tip_label.Create(LocalizedExtras::GetMetricDisplayedTip(),
            WS_CHILD | WS_VISIBLE | SS_CENTER,
            CRect(0, 0, 100, 28), this, 0x77E2);
        if (CFont* pFont = GetFont())
            m_tip_label.SetFont(pFont);
        DarkMode::ApplyBlueTipLabel(m_tip_label.GetSafeHwnd());
    }
    AutoSizeRightButtons();

    return TRUE;  // return TRUE unless you set the focus to a control
                  // Exception: OCX property pages should return FALSE
}

void CSetItemOrderDlg::AutoSizeRightButtons()
{
    const UINT btnIds[2] = { IDC_MOVE_UP_BUTTON, IDC_MOVE_DOWN_BUTTON };
    CDC* pDC = GetDC();
    if (!pDC) return;
    CFont* pFont = GetFont();
    CFont* pOldFont = pFont ? pDC->SelectObject(pFont) : nullptr;

    int maxW = DPI(92);
    for (UINT id : btnIds)
    {
        CWnd* pBtn = GetDlgItem(id);
        if (!pBtn) continue;
        CString txt;
        pBtn->GetWindowTextW(txt);
        CRect rcTxt{};
        pDC->DrawTextW(txt, &rcTxt, DT_CALCRECT | DT_SINGLELINE);
        int need = rcTxt.Width() + DPI(28);
        if (need > maxW)
            maxW = need;
    }
    if (pOldFont)
        pDC->SelectObject(pOldFont);
    ReleaseDC(pDC);

    m_right_btn_w = maxW;
    // Apply exact mathematical paired size matching all 3 Taskbar dialogs and center on active monitor
    int rowCount = (std::max)(13, m_list_ctrl.GetCount());
    int dpi = static_cast<int>(::GetDpiForWindow(m_hWnd));
    if (dpi <= 0) dpi = 96;
    SetMinSize(260, 180);
    SIZE sz = CMetricsMonitorDlg::ApplyPairedMetricDialogSize(m_hWnd, false, rowCount);
    if (sz.cx > 0 && sz.cy > 0)
        SetMinSize(::MulDiv(sz.cx, 96, dpi), ::MulDiv(sz.cy, 96, dpi));
    LayoutOrderControls();
}

void CSetItemOrderDlg::LayoutOrderControls()
{
    if (!::IsWindow(m_hWnd) || !::IsWindow(m_list_ctrl.GetSafeHwnd()) || m_right_btn_w <= 0)
        return;

    CRect rcClient{};
    GetClientRect(&rcClient);
    int padL = DPI(12);
    int padR = DPI(12);
    int padT = DPI(12);
    int padB = DPI(12);
    int gap = DPI(12);

    CWnd* pCancel = GetDlgItem(IDCANCEL);
    CWnd* pOk = GetDlgItem(IDOK);
    CWnd* pRest = GetDlgItem(IDC_RESTORE_DEFAULT_BUTTON);
    int footerH = DPI(26);
    int footerY = rcClient.bottom - padB - footerH;
    int maxListH = (std::max)(DPI(100), footerY - DPI(38) - padT);
    int rowCount = (std::max)(13, m_list_ctrl.GetCount());
    int itemH = (std::max)(DPI(18), m_list_ctrl.GetItemHeight(0));
    int tightListH = rowCount * itemH + DPI(4);
    int listH = (std::min)(maxListH, tightListH);
    int btnX = rcClient.right - padR - m_right_btn_w;
    int listW = (std::max)(DPI(140), btnX - gap - padL);
    m_list_ctrl.SetWindowPos(nullptr, padL, padT, listW, listH, SWP_NOZORDER | SWP_NOACTIVATE);

    if (m_tip_label.GetSafeHwnd())
    {
        int tipTop = padT + listH + DPI(4);
        int tipH = (std::max)(DPI(20), footerY - DPI(4) - tipTop);
        int tipW = (std::max)(DPI(140), rcClient.Width() - padL - padR);
        m_tip_label.SetWindowPos(nullptr, padL, tipTop, tipW, tipH, SWP_NOZORDER | SWP_NOACTIVATE);
        m_tip_label.Invalidate(FALSE);
    }

    const UINT btnIds[2] = { IDC_MOVE_UP_BUTTON, IDC_MOVE_DOWN_BUTTON };
    int btnY = padT;
    for (UINT id : btnIds)
    {
        if (CWnd* pBtn = GetDlgItem(id))
        {
            CRect rb = GetControlRect(pBtn);
            pBtn->SetWindowPos(nullptr, btnX, btnY, m_right_btn_w, rb.Height(), SWP_NOZORDER | SWP_NOACTIVATE);
            btnY += rb.Height() + DPI(8);
        }
    }

    // Bottom-left: Restore Default (matching "Metric texts")
    if (pRest)
    {
        int restW = (std::max)(DPI(96), DarkMode::MeasureControlTextWidth(pRest->GetSafeHwnd()) + DPI(24));
        pRest->SetWindowPos(nullptr, padL, footerY, restW, footerH, SWP_NOZORDER | SWP_NOACTIVATE);
    }

    // Bottom-right: Close (OK hidden in modeless mode)
    if (pCancel)
    {
        int cancelW = (std::max)(DPI(76), DarkMode::MeasureControlTextWidth(pCancel->GetSafeHwnd()) + DPI(28));
        int cancelX = rcClient.right - padR - cancelW;
        pCancel->SetWindowPos(nullptr, cancelX, footerY, cancelW, footerH, SWP_NOZORDER | SWP_NOACTIVATE);
        if (pOk && !IsModeless())
        {
            CRect rcO = GetControlRect(pOk);
            int okX = cancelX - DPI(8) - rcO.Width();
            pOk->SetWindowPos(nullptr, okX, footerY, rcO.Width(), footerH, SWP_NOZORDER | SWP_NOACTIVATE);
        }
    }
}

void CSetItemOrderDlg::OnSize(UINT nType, int cx, int cy)
{
    CBaseDialog::OnSize(nType, cx, cy);
    if (nType != SIZE_MINIMIZED)
        LayoutOrderControls();
}

HBRUSH CSetItemOrderDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
    if (pWnd && pWnd->GetSafeHwnd() == m_list_ctrl.GetSafeHwnd())
    {
        pDC->SetTextColor(DarkMode::TEXT_COLOR);
        pDC->SetBkColor(DarkMode::CTRL_BG_COLOR);
        return DarkMode::GetCtrlBrush();
    }
    return CBaseDialog::OnCtlColor(pDC, pWnd, nCtlColor);
}

void CSetItemOrderDlg::ShowItem()
{
    //Add item to the list
    m_list_ctrl.ResetContent();
    m_all_displayed_item = m_item_order.GetAllDisplayItemsWithOrder();
    for (const auto& item : m_all_displayed_item)
    {
        m_list_ctrl.AddString(CTaskbarItemOrderHelper::GetItemDisplayName(item));
        if (GetItemChecked(item))
            m_list_ctrl.SetCheck(m_list_ctrl.GetCount() - 1, TRUE);
        else
            m_list_ctrl.SetCheck(m_list_ctrl.GetCount() - 1, FALSE);
    }
}

void CSetItemOrderDlg::EnableCtrl(int list_selected)
{
    EnableDlgCtrl(IDC_MOVE_UP_BUTTON, list_selected > 0 && list_selected < static_cast<int>(m_all_displayed_item.size()));
    EnableDlgCtrl(IDC_MOVE_DOWN_BUTTON, list_selected >= 0 && list_selected < static_cast<int>(m_all_displayed_item.size()) - 1);
}

void CSetItemOrderDlg::EnableDlgCtrl(UINT id, bool enable)
{
    CWnd* pCtrl = GetDlgItem(id);
    if (pCtrl != nullptr)
        pCtrl->EnableWindow(enable);
}

bool CSetItemOrderDlg::GetItemChecked(CommonDisplayItem item)
{
    if (item.IsPlugin())
    {
        if (item.PluginItem() != nullptr)
            return m_plugin_item.Contains(item.PluginItem()->GetItemId());
    }
    else
    {
        return m_display_item.Contains(item.ItemType());
    }
    return false;
}

void CSetItemOrderDlg::SaveItemChecked(CommonDisplayItem item, bool checked)
{
    if (item.IsPlugin())
    {
        if (item.PluginItem() != nullptr)
            m_plugin_item.SetStrContained(item.PluginItem()->GetItemId(), checked);
    }
    else
    {
        if (checked)
            m_display_item.Add(item.ItemType());
        else
            m_display_item.Remove(item.ItemType());
    }
}


void CSetItemOrderDlg::ApplyLive()
{
    if (IsModeless() && m_apply_cb)
        m_apply_cb(m_item_order.GetItemOrderConst(), m_display_item, m_plugin_item);
    CMetricsMonitorDlg::RefreshMetricActiveDots(false);
}

void CSetItemOrderDlg::OnBnClickedMoveUpButton()
{
    // TODO: Add control notification handler code here
    auto& item_list{ m_item_order.GetItemOrder() };
    int cur_index{ m_list_ctrl.GetCurSel() };
    int item_count{ static_cast<int>(item_list.size()) };
    if (cur_index > 0 && cur_index < item_count)
    {
        std::swap(item_list[cur_index], item_list[cur_index - 1]);
        ShowItem();
        m_list_ctrl.SetCurSel(cur_index - 1);
        EnableCtrl(cur_index - 1);
        ApplyLive();
    }
}


void CSetItemOrderDlg::OnBnClickedMoveDownButton()
{
    // TODO: Add control notification handler code here
    auto& item_list{ m_item_order.GetItemOrder() };
    int cur_index{ m_list_ctrl.GetCurSel() };
    int item_count{ static_cast<int>(item_list.size()) };
    if (cur_index >= 0 && cur_index < item_count - 1)
    {
        std::swap(item_list[cur_index], item_list[cur_index + 1]);
        ShowItem();
        m_list_ctrl.SetCurSel(cur_index + 1);
        EnableCtrl(cur_index + 1);
        ApplyLive();
    }
}


void CSetItemOrderDlg::OnBnClickedRestoreDefaultButton()
{
    // Restore canonical default order, default 6 checked items, and uncheck plugins
    m_item_order.SetOrder(CTaskbarItemOrderHelper::GetDefaultItemOrder());
    m_display_item = CTaskbarItemOrderHelper::GetDefaultDisplayItems();
    m_plugin_item = StringSet();
    ShowItem();
    ApplyLive();
}

CString CSetItemOrderDlg::GetDialogName() const
{
    return _T("SetItemOrderDlg");
}


void CSetItemOrderDlg::OnLbnSelchangeList1()
{
    int cur_index{ m_list_ctrl.GetCurSel() };
    EnableCtrl(cur_index);
    if (cur_index >= 0 && cur_index < static_cast<int>(m_all_displayed_item.size()))
        CMetricsMonitorDlg::HighlightTaskbarMetricRow(m_all_displayed_item[cur_index], m_hWnd);
}

namespace
{
    constexpr UINT_PTR TIMER_ORD_FLASH_ROW = 0x7742;
}

void CSetItemOrderDlg::FlashItem(CommonDisplayItem item)
{
    if (!::IsWindow(m_hWnd) || !::IsWindow(m_list_ctrl.GetSafeHwnd()))
        return;
    int targetRow = -1;
    for (int i = 0; i < static_cast<int>(m_all_displayed_item.size()); ++i)
    {
        if (m_all_displayed_item[i] == item)
        {
            targetRow = i;
            break;
        }
    }
    if (targetRow < 0)
        return;
    // Scroll target row into view if needed
    int topIdx = m_list_ctrl.GetTopIndex();
    CRect rcList{};
    m_list_ctrl.GetClientRect(&rcList);
    int itemH = (std::max)(1, m_list_ctrl.GetItemHeight(0));
    int visCount = (std::max)(1, rcList.Height() / itemH);
    if (targetRow < topIdx || targetRow >= topIdx + visCount)
        m_list_ctrl.SetTopIndex(targetRow);
    m_flash_row = targetRow;
    m_flash_ticks = 6; // 3 crisp blue highlight pulses (~660 ms)
    m_list_ctrl.SetFlashRow(m_flash_row, true);
    KillTimer(TIMER_ORD_FLASH_ROW);
    SetTimer(TIMER_ORD_FLASH_ROW, 110, nullptr);
}

void CSetItemOrderDlg::OnTimer(UINT_PTR nIDEvent)
{
    if (nIDEvent == TIMER_ORD_FLASH_ROW)
    {
        m_flash_ticks--;
        if (m_flash_ticks <= 0)
        {
            KillTimer(TIMER_ORD_FLASH_ROW);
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

void CSetItemOrderDlg::OnDestroy()
{
    KillTimer(TIMER_ORD_FLASH_ROW);
    CBaseDialog::OnDestroy();
}


void CSetItemOrderDlg::OnCheckChanged()
{
    // Sync every checkbox row reliably (works whether clicked row was selected or not) and apply live
    int count = m_list_ctrl.GetCount();
    int maxItems = static_cast<int>(m_all_displayed_item.size());
    for (int i = 0; i < count && i < maxItems; ++i)
    {
        bool is_checked = (m_list_ctrl.GetCheck(i) != 0);
        SaveItemChecked(m_all_displayed_item[i], is_checked);
    }
    ApplyLive();
}

void CSetItemOrderDlg::OnOK()
{
    // TODO: Add specialized code here and/or call the base class

    //Store checked state of each item
    //auto item_list = m_item_order.GetAllDisplayItemsWithOrder();
    //int i = 0;
    //for (; i < static_cast<int>(item_list.size()); i++)
    //{
    //    bool is_checked = (m_list_ctrl.GetCheck(i) != 0);
    //    CommonDisplayItem item = item_list[i];
    //    SaveItemChecked(item, is_checked);
    //}

    if (m_display_item.IsEmpty() && m_plugin_item.data().empty())
        m_display_item.Add(TDI_UP);

    if (IsModeless() && m_apply_cb)
        m_apply_cb(m_item_order.GetItemOrderConst(), m_display_item, m_plugin_item);

    CBaseDialog::OnOK();
}
