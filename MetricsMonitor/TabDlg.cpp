#include "stdafx.h"
#include "TabDlg.h"
#include "MetricsMonitor.h"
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
        // Pressing Enter on a focused checkbox, radio, or non-OK/Cancel push button activates that control;
        // never send IDOK to close the parent Options dialog (use Esc or Alt+F4 to close).
        if (HWND hFocus = ::GetFocus())
        {
            wchar_t cls[32]{};
            ::GetClassNameW(hFocus, cls, 32);
            if (_wcsicmp(cls, L"Button") == 0)
            {
                DWORD btype = static_cast<DWORD>(::GetWindowLongPtrW(hFocus, GWL_STYLE)) & BS_TYPEMASK;
                int ctrlId = ::GetDlgCtrlID(hFocus);
                if (btype == BS_CHECKBOX || btype == BS_AUTOCHECKBOX || btype == BS_3STATE || btype == BS_AUTO3STATE
                    || btype == BS_RADIOBUTTON || btype == BS_AUTORADIOBUTTON
                    || ((btype == BS_PUSHBUTTON || btype == BS_DEFPUSHBUTTON) && ctrlId != IDOK && ctrlId != IDCANCEL))
                {
                    ::SendMessageW(hFocus, BM_CLICK, 0, 0);
                    return TRUE;
                }
            }
        }
        return TRUE;
    }

    return CBaseDialog::PreTranslateMessage(pMsg);
}


BOOL CTabDlg::OnInitDialog()
{
    CBaseDialog::OnInitDialog();

    // Permanently disable native 17px Win32 scrollbars; ThinScroll renders our slim blue overlay instead
    ModifyStyle(WS_VSCROLL | WS_HSCROLL, WS_CLIPSIBLINGS);
    ShowScrollBar(SB_BOTH, FALSE);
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
    if (nMax < 0) nMax = 0;
    if (nPage < 0) nPage = 0;
    int reset_pos = m_last_pos;
    m_last_page = nPage;
    m_scroll_enable = (nMax > 0);

    // Never call SetScrollInfo(SB_VERT, ..., TRUE) — that re-shows Windows' square native scrollbar intermittently!
    // Reset scroll strictly to 0 before DynamicLayout so every child bottom measurement is exact and drift-free.
    if (reset_pos != 0)
        ScrollWindow(0, reset_pos);
    m_last_pos = 0;
    CBaseDialog::ResizeDynamicLayout();
    PostResizeLayout();

    if (nMax > 0 && ::IsWindow(m_hWnd))
    {
        // Measure true bottom of visible direct children at scroll=0 so scrolling always reaches exact top & bottom
        int dpi = static_cast<int>(::GetDpiForWindow(m_hWnd));
        if (dpi <= 0) dpi = 96;
        int measuredBottom = 0;
        for (HWND h = ::GetWindow(m_hWnd, GW_CHILD); h != nullptr; h = ::GetWindow(h, GW_HWNDNEXT))
        {
            if (!::IsWindowVisible(h))
                continue;
            wchar_t cls[32]{};
            ::GetClassNameW(h, cls, _countof(cls));
            if (_wcsicmp(cls, L"tooltips_class32") == 0)
                continue;
            RECT rc{};
            ::GetWindowRect(h, &rc);
            ::MapWindowPoints(nullptr, m_hWnd, reinterpret_cast<LPPOINT>(&rc), 2);
            if (rc.bottom > measuredBottom)
                measuredBottom = rc.bottom;
        }
        m_last_max = (measuredBottom > 0) ? (std::max)(nMax, measuredBottom + ::MulDiv(16, dpi, 96)) : nMax;
    }
    else
    {
        m_last_max = nMax;
    }

    int maxPos = (std::max)(0, m_last_max - m_last_page);
    m_last_pos = (std::max)(0, (std::min)(maxPos, reset_pos));
    if (m_last_pos != 0)
        ScrollWindow(0, -m_last_pos);
    SyncThinScrollBar();
}

void CTabDlg::SyncThinScrollBar(bool force_visible)
{
    if (!::IsWindow(m_hWnd))
        return;
    HWND hParent = ::GetParent(m_hWnd);
    if (!hParent || !::IsWindow(hParent))
        return;
    // Use local WS_VISIBLE (not ::IsWindowVisible, which returns FALSE during parent OnInitDialog before SW_SHOW)
    const bool isVis = force_visible || ((GetStyle() & WS_VISIBLE) != 0);
    bool need = m_scroll_enable && (m_last_max > m_last_page) && (m_last_page > 0) && isVis;
    if (!need)
    {
        if (m_thin_vscroll && ::IsWindow(m_thin_vscroll) && m_thin_last_vis)
        {
            m_thin_last_vis = false;
            ::ShowWindow(m_thin_vscroll, SW_HIDE);
        }
        return;
    }
    if (!m_thin_vscroll || !::IsWindow(m_thin_vscroll))
    {
        m_thin_last_vis = false;
        ::SetRectEmpty(&m_thin_last_rect);
        m_thin_vscroll = DarkMode::ThinScroll::CreateOverlay(hParent, false, [this](int newPos) {
            ScrollWindowSimple(newPos, true);
        });
    }
    if (!m_thin_vscroll)
        return;
    int dpi = static_cast<int>(::GetDpiForWindow(m_hWnd));
    if (dpi <= 0) dpi = 96;
    int barW = ::MulDiv(10, dpi, 96);
    RECT rcTab{};
    ::GetWindowRect(m_hWnd, &rcTab);
    ::MapWindowPoints(nullptr, hParent, reinterpret_cast<LPPOINT>(&rcTab), 2);
    RECT rcBar{ rcTab.right - barW, rcTab.top, rcTab.right, (std::max)(rcTab.top + 1, rcTab.bottom) };
    // Keep ThinScroll strictly above the tab page sibling so dragging never covers the blue bar until scroll
    const bool needZOrder = (::GetWindow(m_thin_vscroll, GW_HWNDPREV) != nullptr);
    const bool rectChanged = !::EqualRect(&rcBar, &m_thin_last_rect);
    if (rectChanged || !m_thin_last_vis || needZOrder)
    {
        m_thin_last_rect = rcBar;
        m_thin_last_vis = true;
        ::SetWindowPos(m_thin_vscroll, HWND_TOP, rcBar.left, rcBar.top, rcBar.right - rcBar.left, rcBar.bottom - rcBar.top, SWP_NOACTIVATE | SWP_SHOWWINDOW);
    }
    DarkMode::ThinScroll::UpdateState(m_thin_vscroll, 0, m_last_max, m_last_page, m_last_pos, 0);
    if (rectChanged || needZOrder)
        ::UpdateWindow(m_thin_vscroll);
}

void CTabDlg::ScrollWindowSimple(int step, bool absolute)
{
    if (step == INT_MAX)
        step = m_last_page;
    if (step == INT_MIN)
        step = -m_last_page;
    int maxPos = (std::max)(0, m_last_max - m_last_page);
    int newPos = m_last_pos;
    if (!absolute)
        newPos = m_last_pos - step;
    else
        newPos = (step < 0) ? maxPos : step;

    if (newPos < 0) newPos = 0;
    if (newPos > maxPos) newPos = maxPos;

    int delta = m_last_pos - newPos;
    if (delta != 0)
    {
        m_last_pos = newPos;
        ScrollWindow(0, delta);
        ::UpdateWindow(m_hWnd);
    }
    SyncThinScrollBar();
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
    ON_WM_SHOWWINDOW()
    ON_WM_DESTROY()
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
    if (m_scroll_enable && m_last_max > m_last_page)
    {
        m_wheel_accum += static_cast<int>(zDelta) * theApp.DPI(64);
        int step = m_wheel_accum / WHEEL_DELTA;
        if (step != 0)
        {
            m_wheel_accum -= step * WHEEL_DELTA;
            ScrollWindowSimple(step);
        }
        return TRUE;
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
    return m_scroll_enable && (m_last_page > 0) && (m_last_max > m_last_page);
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

    if (nType != SIZE_MINIMIZED && cy > 0 && m_scroll_enable)
    {
        m_last_page = cy;
        int maxPos = (std::max)(0, m_last_max - m_last_page);
        if (m_last_pos > maxPos)
        {
            int delta = m_last_pos - maxPos;
            m_last_pos = maxPos;
            ScrollWindow(0, delta);
        }
    }
    SetControlMouseWheelEnable(!IsScrollBarVisible());      //If scrollbars are shown, disable mouse wheel handling on the control so the wheel scrolls the window
    SyncThinScrollBar();
}

void CTabDlg::OnShowWindow(BOOL bShow, UINT nStatus)
{
    CBaseDialog::OnShowWindow(bShow, nStatus);
    if (!bShow && m_thin_vscroll && ::IsWindow(m_thin_vscroll))
    {
        m_thin_last_vis = false;
        ::ShowWindow(m_thin_vscroll, SW_HIDE);
    }
    else if (bShow)
        SyncThinScrollBar(true);
}

void CTabDlg::OnDestroy()
{
    if (m_thin_vscroll && ::IsWindow(m_thin_vscroll))
    {
        ::DestroyWindow(m_thin_vscroll);
        m_thin_vscroll = nullptr;
        m_thin_last_vis = false;
        ::SetRectEmpty(&m_thin_last_rect);
    }
    CBaseDialog::OnDestroy();
}
