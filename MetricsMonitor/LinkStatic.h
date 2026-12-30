/*Inherits from CStatic for use as a hyperlink:
Call SetURL to set hyperlink;
Call SetLinkIsURL to configure whether clicking the control opens a hyperlink or handles a command
If SetLinkIsURL(false) is called, clicking the control sends a WM_LINK_CLICKED message to the parent window,
and pass the control pointer via WPARAM.
Otherwise, clicking the control opens the hyperlink
*/
#pragma once

#define WM_LINK_CLICKED (WM_USER + 1002)

// CLinkStatic

class CLinkStatic : public CStatic
{
	DECLARE_DYNAMIC(CLinkStatic)

public:
	CLinkStatic();
	virtual ~CLinkStatic();
    void SetBackgroundColor(COLORREF background_color);
    void SetTextColor(COLORREF text_color);

public:
	void SetURL(CString strURL);		//Set hyperlink
	CString GetURL() const;			//Get hyperlink string
	void SetLinkIsURL(bool enable) { m_link_is_url = enable; }
protected:
	bool m_link_is_url{ true };		//If true, clicking opens the hyperlink; otherwise sends a click message to the parent window
	bool m_bHot{ false };			//true when the mouse hovers over the hyperlink
	CString m_strURL;				//Hyperlink string
    COLORREF m_back_color{ RGB(32, 32, 32) };
    COLORREF m_text_color{ RGB(96, 205, 255) };
    bool m_custom_text_color{ false };
    CFont m_hover_font;
    bool IsLinkValid() const;

protected:
	DECLARE_MESSAGE_MAP()
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseHover(UINT nFlags, CPoint point);
	afx_msg void OnMouseLeave();
	afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
public:
	afx_msg void OnPaint();
	virtual void PreSubclassWindow();
};


