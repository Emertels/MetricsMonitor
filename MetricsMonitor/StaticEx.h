/*
Subclass of CStatic used as a colored text control:
Call SetTextColor to set text color;
Call SetWindowTextEx when needed to set the control text
*/
#pragma once
#include "afxwin.h"
class CStaticEx :
	public CStatic
{
public:
	CStaticEx();
	~CStaticEx();

	//Alignment
	enum Alignment
	{
		LEFT,       //Left-aligned
		RIGHT,      //Right-aligned
		CENTER,     //Center
	};

	//When a Static control is used to draw colored text
public:
	void SetWindowTextEx(LPCTSTR lpszString, Alignment align = Alignment::LEFT);	//Set colored text for a control (must be used together with SetTextColor)
	void SetTextColor(COLORREF textColor);		//Set control text color
	void SetBackColor(COLORREF back_color);		//Set control background color
	CString GetString() const;			//Get control text

protected:
	bool m_color_text{ false };
	COLORREF m_text_color;	//Control text color
	COLORREF m_back_color;
	CString m_text;			//Text on the control
	Alignment m_align{};		//Text alignment
	bool m_draw_background_color{ false };	//Whether to fill the control background color

protected:
	virtual LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);
public:
	DECLARE_MESSAGE_MAP()
	afx_msg void OnPaint();
	virtual void PreSubclassWindow();
};

