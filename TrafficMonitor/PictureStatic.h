/*A static control used to display images
Call SetPicture() when needed to set the static image.
The control sends WM_CONTROL_REPAINT to its parent window when repainting,
and pass the current control's CWnd pointer via wParam and the CDC pointer via lParam
*/
#pragma once
#define WM_CONTROL_REPAINT (WM_USER + 1003)		//Control repaint message

class CPictureStatic : public CStatic
{
public:
	CPictureStatic();
	~CPictureStatic();

	void SetPicture(UINT pic_id);
	void SetPicture(HBITMAP hBitmap);

protected:
	CDC m_memDC;
	CBitmap m_bitmap;
	CRect m_rect;
	BITMAP m_bm;

public:
	DECLARE_MESSAGE_MAP()
	afx_msg void OnPaint();
};

