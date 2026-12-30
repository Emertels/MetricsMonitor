#include "stdafx.h"
#include "PictureStatic.h"


CPictureStatic::CPictureStatic()
{
}


CPictureStatic::~CPictureStatic()
{
	m_memDC.DeleteDC();
	m_bitmap.DeleteObject();
}

void CPictureStatic::SetPicture(UINT pic_id)
{
	m_memDC.DeleteDC();
	m_bitmap.DeleteObject();
	if (!m_bitmap.LoadBitmap(pic_id))		//Load bitmap
		return;
	//Get actual image size
	GetObject(m_bitmap, sizeof(BITMAP), &m_bm);
	CDC* pDC = GetDC();
	m_memDC.CreateCompatibleDC(pDC);
	if (pDC != nullptr)
		ReleaseDC(pDC);
	m_memDC.SelectObject(&m_bitmap);
	//Get control size
	GetClientRect(m_rect);
	//Manual repaint
	Invalidate();
}

void CPictureStatic::SetPicture(HBITMAP hBitmap)
{
	m_memDC.DeleteDC();
	m_bitmap.DeleteObject();
	if (!m_bitmap.Attach(hBitmap))
		return;
	//Get actual image size
	GetObject(m_bitmap, sizeof(BITMAP), &m_bm);
	CDC* pDC = GetDC();
	m_memDC.CreateCompatibleDC(pDC);
	if (pDC != nullptr)
		ReleaseDC(pDC);
	m_memDC.SelectObject(&m_bitmap);
	//Get control size
	GetClientRect(m_rect);
	//Manual repaint
	Invalidate();
}

BEGIN_MESSAGE_MAP(CPictureStatic, CStatic)
	ON_WM_PAINT()
END_MESSAGE_MAP()


void CPictureStatic::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: Add message handler code here
					   // Do not call CStatic::OnPaint() for painting messages
	if (m_bitmap.m_hObject != NULL)
	{
		// The following two lines prevent image distortion
		dc.SetStretchBltMode(HALFTONE);
		dc.SetBrushOrg(0, 0);
		//Draw the image from the memory DC
		dc.StretchBlt(0, 0, m_rect.Width(), m_rect.Height(), &m_memDC, 0, 0, m_bm.bmWidth, m_bm.bmHeight, SRCCOPY);

		//Send a repaint message to the parent window
		CWnd* pParent{ GetParent() };
		if (pParent != nullptr)
			pParent->SendMessage(WM_CONTROL_REPAINT, (WPARAM)this, LPARAM(&dc));
	}
}
