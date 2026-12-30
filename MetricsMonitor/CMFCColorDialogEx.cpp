// CMFCColorDialogEx.cpp: implementation file
//

#include "stdafx.h"
#include "CMFCColorDialogEx.h"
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
	std::function<void()> onClose)
{
	CloseActiveModeless();

	CWnd* pOwner = (hOwner && ::IsWindow(hOwner)) ? CWnd::FromHandle(hOwner) : nullptr;
	auto* pDlg = new CMFCColorDialogEx(clrInit, 0, pOwner);
	pDlg->m_modeless = true;
	pDlg->m_owner_hwnd = (hOwner && ::IsWindow(hOwner)) ? hOwner : nullptr;
	pDlg->m_on_ok = std::move(onOk);
	pDlg->m_on_close = std::move(onClose);

	if (!pDlg->Create(CMFCColorDialog::IDD, pOwner) || !::IsWindow(pDlg->GetSafeHwnd()))
	{
		delete pDlg;
		return nullptr;
	}
	s_active_modeless = pDlg;

	// Ensure owner window stays enabled and draggable in real time
	if (pDlg->m_owner_hwnd && ::IsWindow(pDlg->m_owner_hwnd))
	{
		::EnableWindow(pDlg->m_owner_hwnd, TRUE);
		CRect rcOwner{}, rcSelf{};
		::GetWindowRect(pDlg->m_owner_hwnd, &rcOwner);
		pDlg->GetWindowRect(&rcSelf);
		HMONITOR hMon = ::MonitorFromWindow(pDlg->m_owner_hwnd, MONITOR_DEFAULTTONEAREST);
		MONITORINFO mi{ sizeof(mi) };
		RECT rcWork{ 0, 0, 1920, 1040 };
		if (hMon && ::GetMonitorInfoW(hMon, &mi))
			rcWork = mi.rcWork;
		int w = rcSelf.Width();
		int h = rcSelf.Height();
		int x = rcOwner.right + 10;
		if (x + w > rcWork.right - 8)
			x = rcOwner.left - w - 10;
		if (x < rcWork.left + 8)
			x = rcWork.left + ((rcWork.right - rcWork.left) - w) / 2;
		int y = rcOwner.top + (rcOwner.Height() - h) / 2;
		if (y + h > rcWork.bottom - 8)
			y = rcWork.bottom - 8 - h;
		if (y < rcWork.top + 8)
			y = rcWork.top + 8;
		pDlg->SetWindowPos(nullptr, x, y, 0, 0, SWP_NOZORDER | SWP_NOSIZE | SWP_NOACTIVATE);
	}

	pDlg->ShowWindow(SW_SHOW);
	pDlg->UpdateWindow();
	return pDlg;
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

