// CLinkStatic.cpp: implementation file

#include "stdafx.h"
#include "MetricsMonitor.h"
#include "LinkStatic.h"
#include "DarkModeHelper.h"


// CLinkStatic

IMPLEMENT_DYNAMIC(CLinkStatic, CStatic)

CLinkStatic::CLinkStatic()
{

}

CLinkStatic::~CLinkStatic()
{
}


void CLinkStatic::SetBackgroundColor(COLORREF background_color)
{
    m_back_color = background_color;
}

void CLinkStatic::SetTextColor(COLORREF text_color)
{
    m_text_color = text_color;
    m_custom_text_color = true;
}

void CLinkStatic::SetURL(CString strURL)
{
	m_strURL = strURL;
}

CString CLinkStatic::GetURL() const
{
	return m_strURL;
}


BEGIN_MESSAGE_MAP(CLinkStatic, CStatic)
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEHOVER()
	ON_WM_MOUSELEAVE()
	ON_WM_SETCURSOR()
	ON_WM_PAINT()
END_MESSAGE_MAP()



// CLinkStatic message handlers

bool CLinkStatic::IsLinkValid() const
{
    return (!m_link_is_url || !m_strURL.IsEmpty());
}

void CLinkStatic::OnMouseMove(UINT nFlags, CPoint point)
{
	if (!m_bHot)
	{
		m_bHot = true;
		Invalidate(FALSE);
		TRACKMOUSEEVENT tme{};
		tme.cbSize = sizeof(tme);
		tme.hwndTrack = m_hWnd;
		tme.dwFlags = TME_LEAVE;
		_TrackMouseEvent(&tme);
	}
}


void CLinkStatic::OnLButtonUp(UINT nFlags, CPoint point)
{
	m_bHot = false;
	Invalidate(FALSE);
	if (m_link_is_url)
	{
		if (!m_strURL.IsEmpty())
			DarkMode::OpenUrlAsync(m_strURL.GetString());	// Launch URL off the UI thread so elevated ShellExecute never freezes the app
	}
	else
	{
		CWnd* pParent{ GetParent() };
		if (pParent != nullptr)
			pParent->PostMessage(WM_LINK_CLICKED, (WPARAM)this);	// Async dispatch avoids re-entrant modal/focus deadlock
	}
}


void CLinkStatic::OnMouseHover(UINT nFlags, CPoint point)
{
	// TODO: Add message handler code here and/or call default
	if (!m_bHot)
	{
		m_bHot = true;
		Invalidate();
	}
	else
	{
		CStatic::OnMouseHover(nFlags, point);
	}
}


void CLinkStatic::OnMouseLeave()
{
	// TODO: Add message handler code here and/or call default
	m_bHot = false;
	Invalidate();
}


BOOL CLinkStatic::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message)
{
	// TODO: Add message handler code here and/or call default
	if (IsLinkValid() && m_bHot)
	{
		::SetCursor(::LoadCursor(NULL, MAKEINTRESOURCE(32649)));
		return TRUE;
	}

	return CStatic::OnSetCursor(pWnd, nHitTest, message);
}



void CLinkStatic::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: Add message handler code here
					   // Do not call CStatic::OnPaint() for painting messages
	//Preparation
    if (m_hover_font.GetSafeHandle() == NULL)
    {
        if (CFont* pBase = GetFont())
        {
            LOGFONT lf{};
            pBase->GetLogFont(&lf);
            lf.lfUnderline = true;
            m_hover_font.CreateFontIndirect(&lf);
        }
    }

    if (m_custom_text_color)
    {
        dc.SelectObject(GetFont());
        dc.SetTextColor(m_text_color);
    }
    else if (IsLinkValid())
    {
        if (m_bHot)
            dc.SelectObject(&m_hover_font);
        else
            dc.SelectObject(GetFont());
        dc.SetTextColor(DarkMode::LINK_COLOR);
    }
    else
    {
        dc.SelectObject(GetFont());
        dc.SetTextColor(DarkMode::TEXT_COLOR);
    }
	dc.SetBkMode(TRANSPARENT);
	CRect rect;
	this->GetClientRect(&rect);
	//Draw background
	dc.FillSolidRect(rect, m_back_color);
	///Draw text
    CString text;
    GetWindowText(text);
	if (text.GetLength()>0)
	{
		dc.DrawText(text, rect, DT_VCENTER | DT_SINGLELINE);
	}
}


void CLinkStatic::PreSubclassWindow()
{
	// TODO: Add specialized code here and/or call the base class
	DWORD dwStyle = GetStyle();
	::SetWindowLong(GetSafeHwnd(), GWL_STYLE, dwStyle | SS_NOTIFY);

	CStatic::PreSubclassWindow();
}
