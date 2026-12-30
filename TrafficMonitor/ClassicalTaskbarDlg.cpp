#include "stdafx.h"
#include "ClassicalTaskbarDlg.h"

void CClassicalTaskbarDlg::AdjustTaskbarWndPos(bool force_adjust)
{
    ::GetWindowRect(m_hMin, m_rcMin); //Get region of minimized window
    ::GetWindowRect(m_hBar, m_rcBar); //Get region of secondary container

    if (m_taskbar_on_top_or_bottom)     //When the taskbar is at the top or bottom of the desktop
    {
        //Set window size
        m_rect.right = m_rect.left + m_window_width;
        m_rect.bottom = m_rect.top + m_window_height;

        if (force_adjust || m_rcMin.Width() != m_last_width)   //If the width changed, reposition the taskbar window
        {
            m_rcMinOri = m_rcMin;
            m_left_space = (std::max)(0L, m_rcMin.left - m_rcBar.left);
            const int availW = (std::max)(0, m_rcBar.Width() - m_left_space - m_right_reserve);
            const int targetMinW = (std::max)(0, availW - m_rect.Width());
            m_last_width = targetMinW;

            //When the taskbar window is displayed on the right side
            if (!theApp.m_taskbar_data.tbar_wnd_on_left)
            {
                // Anchor directly to ReBarWindow32's right edge so a stale/shrunk MSTaskSwWClass
                // can never double-shrink or flash in the middle of the taskbar on startup/toggle.
                if (m_rcMin.Width() != targetMinW)
                    ::MoveWindow(m_hMin, m_left_space, 0, targetMinW, m_rcMin.Height(), TRUE);
                m_rect.MoveToX(m_left_space + targetMinW + 2);
            }
            //When the taskbar window is displayed on the left side
            else
            {
                if (m_rcMin.left != m_rcBar.left + m_left_space + m_rect.Width() || m_rcMin.Width() != targetMinW)
                    ::MoveWindow(m_hMin, m_left_space + m_rect.Width(), 0, targetMinW, m_rcMin.Height(), TRUE);
                m_rect.MoveToX(m_left_space);
            }

            //Set vertical position of taskbar window
            m_rect.MoveToY((m_rcBar.Height() - m_rect.Height()) / 2);
            if (theApp.m_taskbar_data.horizontal_arrange && theApp.m_win_version.IsWindows7())
                m_rect.MoveToY(m_rect.top + DPI(1));
            MoveWindow(m_rect);
        }
    }
    else        //When the taskbar is on the left or right side of the screen
    {
        //Set window size
        if (force_adjust || m_rcMin.Height() != m_last_height)     //If the height changed, reposition the taskbar window
        {
            m_rcMinOri = m_rcMin;
            m_top_space = m_rcMin.top - m_rcBar.top;
            //Save the previous width
            m_last_height = m_rcMin.Height() - m_rect.Height();

            if (!theApp.m_taskbar_data.tbar_wnd_on_left)
            {
                ::MoveWindow(m_hMin, 0, m_top_space, m_rcMin.Width(), m_rcMin.Height() - m_rect.Height(), TRUE);    //Set minimized window position
                m_rect.MoveToY(m_top_space + m_rcMin.Height() - m_rect.Height() + 2);
            }
            else
            {
                ::MoveWindow(m_hMin, 0, m_top_space + m_rect.Height(), m_rcMin.Width(), m_rcMin.Height() - m_rect.Height(), TRUE);  //Set minimized window position
                m_rect.MoveToY(m_top_space);
            }
            m_rect.MoveToX((m_rcMin.Width() - m_window_width) / 2);
            int left_space = DPI(2);
            if (m_rect.left < left_space)
                m_rect.MoveToX(left_space);
            MoveWindow(m_rect);
        }
    }
}

void CClassicalTaskbarDlg::InitTaskbarWnd()
{
    m_hBar = ::FindWindowEx(m_hTaskbar, 0, L"ReBarWindow32", NULL); //Find the handle of the secondary container
    if (m_hBar == NULL)
        m_hBar = ::FindWindowEx(m_hTaskbar, nullptr, L"WorkerW", NULL);
    m_hMin = ::FindWindowEx(m_hBar, 0, L"MSTaskSwWClass", NULL);    //Find the handle of the minimize window
    if (m_hMin == NULL)
        m_hMin = ::FindWindowEx(m_hBar, 0, L"MSTaskListWClass", NULL);    //Find the handle of the minimize window

    ::GetWindowRect(m_hMin, m_rcMin);   //Get region of minimized window
    ::GetWindowRect(m_hBar, m_rcBar);   //Get region of secondary container

    m_left_space = (std::max)(0L, m_rcMin.left - m_rcBar.left);
    m_top_space = (std::max)(0L, m_rcMin.top - m_rcBar.top);
    // Treat only small right-edge gaps (< 64 px) as a legitimate right-side DeskBand;
    // ignore large stale gaps left behind by a previous instance so MSTaskSwWClass snaps flush right.
    int rightGap = m_rcBar.right - m_rcMin.right;
    m_right_reserve = (rightGap > 0 && rightGap < DPI(64)) ? rightGap : 0;
}

void CClassicalTaskbarDlg::ResetTaskbarPos()
{
    // Restore the minimized window's width using the CURRENT ReBarWindow32 bounds
    // (safe even when tray icons resized ReBarWindow32 after InitTaskbarWnd).
    if (!m_hBar || !m_hMin)
        return;
    CRect rcBarNow{};
    ::GetWindowRect(m_hBar, &rcBarNow);
    if (m_taskbar_on_top_or_bottom && !rcBarNow.IsRectEmpty())
    {
        int restoreW = (std::max)(0, rcBarNow.Width() - m_left_space - m_right_reserve);
        ::MoveWindow(m_hMin, m_left_space, 0, restoreW, rcBarNow.Height(), TRUE);
    }
    else if (!m_rcMinOri.IsRectEmpty())
    {
        ::MoveWindow(m_hMin, 0, m_top_space, m_rcMinOri.Width(), m_rcMinOri.Height(), TRUE);
    }
}

HWND CClassicalTaskbarDlg::GetParentHwnd()
{
    return m_hBar;
}

void CClassicalTaskbarDlg::CheckTaskbarOnTopOrBottom()
{
    CRect rect;
    CRect rcMin;
    CRect rcBar;
    if (m_hTaskbar != 0)
    {
        //::GetWindowRect(m_hMin, rcMin); //Get minimized window rect
        //::GetWindowRect(m_hBar, rcBar); //Get secondary container rect
        //if (m_left_space == 0)
        //    m_left_space = rcMin.left - rcBar.left;
        //if (m_top_space == 0)
        //    m_top_space = rcMin.top - rcBar.top;

        ::GetWindowRect(m_hTaskbar, rect);          //Get taskbar rectangle
        m_taskbar_on_top_or_bottom = (rect.Width() >= rect.Height());     //If the taskbar width is greater than its height, the taskbar is at the top or bottom of the screen
    }
    else
    {
        m_taskbar_on_top_or_bottom = true;
    }
}

