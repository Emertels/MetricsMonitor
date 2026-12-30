#include "stdafx.h"
#include "TabDlg.h"
#include "TrafficMonitor.h"
#include "DarkModeHelper.h"

IMPLEMENT_DYNAMIC(CTabDlg, CBaseDialog)

CTabDlg::CTabDlg(UINT nIDTemplate, CWnd * pParent) : CBaseDialog(nIDTemplate, pParent)
{
    m_pParent = pParent;
}


CTabDlg::~CTabDlg()
{
}


BOOL CTabDlg::PreTranslateMessage(MSG* pMsg)
{
    // TODO: Add specialized code here and/or call the base class
    //Since this is a child dialog inside a tab control, pressing Enter or ESC should not trigger IDOK or IDCANCEL on this dialog,
    //instead handle IDOK or IDCANCEL from the tab control's parent window
    if (pMsg->message == WM_KEYDOWN && pMsg->wParam == VK_ESCAPE)
    {
        if (m_pParent != nullptr)
            m_pParent->SendMessage(WM_COMMAND, IDCANCEL);
        return TRUE;
    }
    if (pMsg->message == WM_KEYDOWN && pMsg->wParam == VK_RETURN)
    {
        // Pressing Enter on a focused checkbox or radio toggles it instead of closing the parent dialog
        if (HWND hFocus = ::GetFocus())
        {
            wchar_t cls[32]{};
            ::GetClassNameW(hFocus, cls, 32);
            if (_wcsicmp(cls, L"Button") == 0)
            {
                DWORD btype = static_cast<DWORD>(::GetWindowLongPtrW(hFocus, GWL_STYLE)) & BS_TYPEMASK;
                if (btype == BS_CHECKBOX || btype == BS_AUTOCHECKBOX || btype == BS_RADIOBUTTON || btype == BS_AUTORADIOBUTTON)
                {
                    ::SendMessageW(hFocus, BM_CLICK, 0, 0);
                    return TRUE;
                }
            }
        }
        if (m_pParent != nullptr)
            m_pParent->SendMessage(WM_COMMAND, IDOK);
        return TRUE;
    }

    return CBaseDialog::PreTranslateMessage(pMsg);
}


BOOL CTabDlg::OnInitDialog()
{
    CBaseDialog::OnInitDialog();

    // TODO:  Add extra initialization here
    // Use consistent dark background for tab pages
    SetBackgroundColor(DarkMode::BG_COLOR);

    return TRUE;  // return TRUE unless you set the focus to a control
                  // Exception: OCX property pages should return FALSE
}

CWnd* CTabDlg::GetParentWindow()
{
    CWnd* pParent = GetParent();
    if (pParent != nullptr)
    {
        return pParent->GetParent();
    }
    return nullptr;
}

void CTabDlg::SetScrollbarInfo(int nPage, int nMax)
{
    m_last_page = nPage;
    m_last_max = nMax;
    // Get scrollbar state
    SCROLLINFO scrollinfo;
    GetScrollInfo(SB_VERT, &scrollinfo, SIF_ALL);
    if (m_scroll_enable)
        m_last_pos = scrollinfo.nPos - scrollinfo.nMin;     // If scrolling is enabled, record the current scroll position
    else
        m_scroll_enable = true;                             // Otherwise, enable scrolling
    int reset_pos = m_last_pos;
    // Bounds check for new scroll state after parent window OnSize
    if (nMax < 0) nMax = 0;
    if (m_last_pos > nMax - nPage) m_last_pos = nMax - nPage;
    if (m_last_pos < 0) m_last_pos = 0;
    // Set scrollbar state
    scrollinfo.nMin = 0;                // Set start pos of scrollable content in the window
    scrollinfo.nMax = nMax;             // Set end pos of scrollable content in the window
    scrollinfo.nPage = nPage;           // Set height of the actual displayed content area
    scrollinfo.nPos = m_last_pos;       // Set top pos of the current actual displayed content area
    SetScrollInfo(SB_VERT, &scrollinfo, SIF_ALL);
    // Reset scroll
    if (reset_pos != 0)
        ScrollWindow(0, reset_pos);
    // Handle OnSize response on behalf of the framework (after SetScrollInfo determines and sets scrollbar visibility for the new state)
    CBaseDialog::ResizeDynamicLayout(); // This method ignores scrolling when updating control positions and causes misalignment; call when scroll is 0 to avoid this issue
    PostResizeLayout();
    // Perform scrolling
    if (m_last_pos != 0)
        ScrollWindow(0, -m_last_pos);
}

void CTabDlg::ScrollWindowSimple(int step, bool absolute)
{
    SCROLLINFO scrollinfo;
    GetScrollInfo(SB_VERT, &scrollinfo, SIF_ALL);
    if (step == INT_MAX)
        step = scrollinfo.nPage;
    if (step == INT_MIN)
        step = -static_cast<int>(scrollinfo.nPage);
    int offset_diff = scrollinfo.nMax - static_cast<int>(scrollinfo.nPage);
    if (offset_diff < 0)    //nMax should always be >= nPage; when nMax == nPage there is no scrollbar
        offset_diff = 0;
    if (!absolute)
        scrollinfo.nPos -= step;
    else
    {
        if (step < 0)               // For absolute position, step = -1 scrolls to the bottom
            step = offset_diff;
        scrollinfo.nPos = step;     // At this point, stpe is the target absolute position
        step = m_last_pos - step;   // Convert the parameter's absolute position to an offset and continue processing
    }
    if (scrollinfo.nPos < scrollinfo.nMin)                                          // Clamp nPos to at least minimum nMin
    {
        step -= scrollinfo.nMin - scrollinfo.nPos;
        scrollinfo.nPos = scrollinfo.nMin;
    }
    if (scrollinfo.nPos > offset_diff)     // Clamp nPos to at most maximum nMax - nPage
    {
        step += scrollinfo.nPos - offset_diff;
        scrollinfo.nPos = offset_diff;
    }
    SetScrollInfo(SB_VERT, &scrollinfo, SIF_ALL);
    m_last_pos = scrollinfo.nPos;
    ScrollWindow(0, step);
}

void CTabDlg::EnableDlgCtrl(UINT id, bool enable)
{
    CWnd* pCtrl = GetDlgItem(id);
    if (pCtrl != nullptr)
        pCtrl->EnableWindow(enable);
}

void CTabDlg::ShowDlgCtrl(UINT id, bool show)
{
    CWnd* pCtrl = GetDlgItem(id);
    if (pCtrl != nullptr)
        pCtrl->ShowWindow(show);
}

BEGIN_MESSAGE_MAP(CTabDlg, CBaseDialog)
    ON_WM_VSCROLL()
    ON_WM_MOUSEWHEEL()
    ON_WM_SIZE()
END_MESSAGE_MAP()


void CTabDlg::ResizeDynamicLayout()
{
    // m_pDynamicLayout->Adjust() updates control positions ignoring window scroll
    // Previously, resetting after parent window OnSize was unreliable (failed when entering/exiting maximize and snap), and no way was found to detect these two special OnSize cases
    // The framework calls ResizeDynamicLayout too early to reset scrolling first, so override this virtual method to intervene

    // If scrolling is enabled, skip calling the base class here so framework handling is disabled; invoke it manually after the parent window's OnSize
    if (!m_scroll_enable)
    {
        CBaseDialog::ResizeDynamicLayout();
        PostResizeLayout();
    }
}

void CTabDlg::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
    // TODO: Add message handler code here and/or call default
    //Reference: https://www.cnblogs.com/ranjiewen/p/6013922.html

    if (m_scroll_enable)
    {
        int step = theApp.DPI(16);
        switch (nSBCode)
        {
        case SB_LINEUP:                         //Scroll one line up
            ScrollWindowSimple(step);
            break;
        case SB_LINEDOWN:                       //Scroll one line down
            ScrollWindowSimple(-step);
            break;
        case SB_PAGEUP:                         //Scroll one page up.
            ScrollWindowSimple(INT_MAX);
            break;
        case SB_PAGEDOWN:                       //Scroll one page down
            ScrollWindowSimple(INT_MIN);
            break;
        case SB_THUMBPOSITION:                  //Scroll to the absolute position. The current position is provided in nPos
            break;
        case SB_THUMBTRACK:                     //Drag scroll box to specified position. The current position is provided in nPos
            ScrollWindowSimple(nPos, true);
            break;
        case SB_TOP:                            // Top
            ScrollWindowSimple(0, true);
            break;
        case SB_BOTTOM:                         // Bottom
            ScrollWindowSimple(-1, true);
            break;
        case SB_ENDSCROLL:                      //End scroll
            break;
        default:
            break;
        }
    }
    CBaseDialog::OnVScroll(nSBCode, nPos, pScrollBar);
}


BOOL CTabDlg::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
    // TODO: Add message handler code here and/or call default
    if (m_scroll_enable)
    {
        int step = theApp.DPI(64) * zDelta / 120;
        ScrollWindowSimple(step);
        SCROLLINFO scrollinfo;
        GetScrollInfo(SB_VERT, &scrollinfo, SIF_ALL);
        m_last_pos = scrollinfo.nPos;
    }

    return CBaseDialog::OnMouseWheel(nFlags, zDelta, pt);
}


void CTabDlg::OnOK()
{
    // TODO: Add specialized code here and/or call the base class

    CBaseDialog::OnOK();
}


bool CTabDlg::IsScrollBarVisible()
{
    SCROLLINFO scrollinfo;
    GetScrollInfo(SB_VERT, &scrollinfo, SIF_ALL);
    bool visible = scrollinfo.nPage < scrollinfo.nMax;
    return visible;
}

void CTabDlg::RefreshLanguage()
{
    bool is_visible = (::IsWindowVisible(m_hWnd) != FALSE);
    int saved_pos = m_last_pos;
    bool was_scroll = m_scroll_enable;
    if (is_visible)
        SetRedraw(FALSE);

    if (was_scroll && saved_pos != 0)
        ScrollWindow(0, saved_pos);
    m_scroll_enable = false;
    m_last_pos = 0;

    // Defer redraw inside base RefreshLanguage so we paint exactly once at the final scroll position
    bool prev_defer = m_defer_refresh_redraw;
    m_defer_refresh_redraw = true;
    CBaseDialog::RefreshLanguage();
    m_defer_refresh_redraw = prev_defer;

    if (was_scroll)
    {
        m_last_pos = saved_pos;
        SetScrollbarInfo(m_last_page, m_last_max);
    }

    if (is_visible && !prev_defer)
    {
        SetRedraw(TRUE);
        RedrawWindow(nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW | RDW_ALLCHILDREN | RDW_ERASE);
    }
}

void CTabDlg::OnSize(UINT nType, int cx, int cy)
{
    CBaseDialog::OnSize(nType, cx, cy);

    // TODO: Add message handler code here
    SetControlMouseWheelEnable(!IsScrollBarVisible());      //If scrollbars are shown, disable mouse wheel handling on the control so the wheel scrolls the window
}
