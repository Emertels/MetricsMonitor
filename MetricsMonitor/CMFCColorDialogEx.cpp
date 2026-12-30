// CMFCColorDialogEx.cpp: implementation file
//

#include "stdafx.h"
#include "CMFCColorDialogEx.h"
#include "DarkColorDlg.h"
#include "Common.h"
#include "MetricsMonitor.h"

// CMFCColorDialogEx

//IMPLEMENT_DYNAMIC(CMFCColorDialogEx, CMFCColorDialog)

CMFCColorDialogEx* CMFCColorDialogEx::s_active_modeless = nullptr;

CMFCColorDialogEx::CMFCColorDialogEx(COLORREF clrInit, DWORD dwFlags, CWnd* pParentWnd, HPALETTE hPal)
	:CMFCColorDialog(clrInit, dwFlags, pParentWnd, hPal)
{

}

CMFCColorDialogEx::~CMFCColorDialogEx()
{
	if (s_active_modeless == this)
		s_active_modeless = nullptr;
}

void CMFCColorDialogEx::CloseActiveModeless()
{
	DarkColorDlg::CloseIfOpen();
	if (s_active_modeless != nullptr)
	{
		CMFCColorDialogEx* pOld = s_active_modeless;
		s_active_modeless = nullptr;
		if (::IsWindow(pOld->GetSafeHwnd()))
			pOld->DestroyWindow();
	}
}

CMFCColorDialogEx* CMFCColorDialogEx::OpenModeless(
	COLORREF clrInit,
	HWND hOwner,
	std::function<void(COLORREF)> onOk,
	std::function<void()> onClose,
	COLORREF companionColor,
	std::function<void(COLORREF)> onPreview,
	const std::wstring& targetKey)
{
	// Route all color picker invocations to our cohesive native Win32 dark modeless color studio
	DarkColorDlg::OpenModeless(clrInit, hOwner, std::move(onOk), std::move(onClose), companionColor, std::move(onPreview), targetKey);
	return nullptr;
}


BEGIN_MESSAGE_MAP(CMFCColorDialogEx, CMFCColorDialog)
END_MESSAGE_MAP()



// CMFCColorDialogEx message handlers

BOOL CMFCColorDialogEx::OnInitDialog()
{
	CMFCColorDialog::OnInitDialog();

	// TODO:  Add extra initialization here

	//Initialize font
	CRect rect;
	GetWindowRect(rect);
	FontInfo font_info;
	font_info.name = theApp.m_str_table.GetLanguageInfo().default_font_name.c_str();
	font_info.size = 9;
	UINT dpi_x{}, dpi_y{};
	int dpi = theApp.GetDpi();
	if (theApp.DPIFromRect(rect, &dpi_x, &dpi_y))
		dpi = dpi_x;
	font_info.Create(m_dlg_font, dpi);

	CCommon::SetDialogFont(this, &m_dlg_font);

	CWnd* pPropSheet = m_pColourSheetOne->GetParent();
	if (pPropSheet != nullptr)
		CCommon::SetDialogFont(pPropSheet, &m_dlg_font);

	return TRUE;  // return TRUE unless you set the focus to a control
				  // Exception: OCX property pages should return FALSE
}

void CMFCColorDialogEx::OnOK()
{
	if (m_modeless)
	{
		if (!UpdateData(TRUE))
			return;
		COLORREF picked = GetColor();
		HWND hOwner = m_owner_hwnd;
		auto onOk = std::move(m_on_ok);
		DestroyWindow();
		if (onOk && (!hOwner || ::IsWindow(hOwner)))
			onOk(picked);
		return;
	}
	CMFCColorDialog::OnOK();
}

void CMFCColorDialogEx::OnCancel()
{
	if (m_modeless)
	{
		DestroyWindow();
		return;
	}
	CMFCColorDialog::OnCancel();
}

void CMFCColorDialogEx::PostNcDestroy()
{
	CMFCColorDialog::PostNcDestroy();
	if (m_modeless)
	{
		if (s_active_modeless == this)
			s_active_modeless = nullptr;
		HWND hOwner = m_owner_hwnd;
		auto onClose = std::move(m_on_close);
		delete this;
		if (onClose && (!hOwner || ::IsWindow(hOwner)))
			onClose();
	}
}

