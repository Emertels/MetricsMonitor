// HelpDlg.cpp : implementation file
//

#include "stdafx.h"
#include "MetricsMonitor.h"
#include "MessageDlg.h"
#include "DrawCommon.h"


// CMessageDlg dialog

#define MESSAGE_DLG_ICON_SIZE (theApp.DPI(32))
#define MESSAGE_DLG_ICON_VERTIAL_MARGIN (theApp.DPI(12))

IMPLEMENT_DYNAMIC(CMessageDlg, CBaseDialog)

CMessageDlg::CMessageDlg(CWnd* pParent /*=NULL*/)
	: CBaseDialog(IDD_MESSAGE_DIALOG, pParent)
{

}

CMessageDlg::~CMessageDlg()
{
}

void CMessageDlg::SetWindowTitle(LPCTSTR str)
{
	m_title = str;
}

void CMessageDlg::SetInfoText(LPCTSTR str)
{
	m_info = str;
}

void CMessageDlg::SetMessageText(LPCTSTR str)
{
	CString normalized;
	if (str != nullptr)
	{
		for (const wchar_t* p = str; *p != L'\0'; ++p)
		{
			if (*p == L'\r')
			{
				normalized.AppendChar(L'\r');
				normalized.AppendChar(L'\n');
				if (*(p + 1) == L'\n')
					++p;
			}
			else if (*p == L'\n')
			{
				normalized.AppendChar(L'\r');
				normalized.AppendChar(L'\n');
			}
			else
			{
				normalized.AppendChar(*p);
			}
		}
	}
	m_message = normalized;
}

//void CMessageDlg::SetLinkInfo(LPCTSTR text, LPCTSTR url)
//{
//	m_link_text = text;
//	m_link_url = url;
//}

void CMessageDlg::SetMessageIcon(HICON hIcon)
{
    m_icon = hIcon;
}

void CMessageDlg::SetStandarnMessageIcon(StandardIcon standard_icon)
{
	HICON hIcon;
	PCWSTR icon{};
	switch (standard_icon)
	{
	case SI_INFORMATION:
		icon = IDI_INFORMATION;
		break;
	case SI_WARNING:
		icon = IDI_WARNING;
		break;
	case SI_ERROR:
		icon = IDI_ERROR;
		break;
	}
	HRESULT hr = LoadIconWithScaleDown(NULL, icon, theApp.DPI(32), theApp.DPI(32), &hIcon);
	if (SUCCEEDED(hr))
		SetMessageIcon(hIcon);
}

void CMessageDlg::DoDataExchange(CDataExchange* pDX)
{
	CBaseDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_HELP_EDIT, m_message_edit);
	DDX_Control(pDX, IDC_INFO_STATIC, m_info_static);
}


BEGIN_MESSAGE_MAP(CMessageDlg, CBaseDialog)
	ON_WM_GETMINMAXINFO()
	//ON_NOTIFY(NM_CLICK, IDC_SYSLINK1, &CMessageDlg::OnNMClickSyslink1)
    ON_WM_PAINT()
    ON_WM_SIZE()
END_MESSAGE_MAP()


// CMessageDlg message handlers


BOOL CMessageDlg::OnInitDialog()
{
	CBaseDialog::OnInitDialog();

	// TODO:  Add extra initialization here

	SetIcon(AfxGetApp()->LoadIcon(IDR_MAINFRAME), FALSE);		// Set small icon

	//Get initial window size (store in 96-DPI base units via CBaseDialog::SetMinSize)
	CRect rect;
	GetWindowRect(rect);
	int dpi = theApp.GetDpi() > 0 ? theApp.GetDpi() : 96;
	SetMinSize(rect.Width() * 96 / dpi, rect.Height() * 96 / dpi);

	SetWindowText(m_title);
	m_info_static.SetWindowText(m_info);
	m_message_edit.SetWindowText(m_message);
	m_message_edit.SetSel(0, 0);

	if (m_default_size.cx > 0 && m_default_size.cy > 0)
	{
		int w = theApp.DPI(m_default_size.cx);
		int h = theApp.DPI(m_default_size.cy);
		MONITORINFO mi{ sizeof(mi) };
		HMONITOR hMon = ::MonitorFromWindow(m_hWnd, MONITOR_DEFAULTTONEAREST);
		int x = rect.left, y = rect.top;
		if (hMon && ::GetMonitorInfoW(hMon, &mi))
		{
			x = mi.rcWork.left + ((mi.rcWork.right - mi.rcWork.left) - w) / 2;
			y = mi.rcWork.top + ((mi.rcWork.bottom - mi.rcWork.top) - h) / 2;
		}
		SetWindowPos(nullptr, x, y, w, h, SWP_NOZORDER | SWP_NOACTIVATE);
	}

	//CWnd* pLinkCtrl = GetDlgItem(IDC_SYSLINK1);
	//if (pLinkCtrl != nullptr)
	//{
	//	pLinkCtrl->ShowWindow(m_show_link_ctrl);
	//	pLinkCtrl->SetWindowText(_T("<a>") + m_link_text + _T("</a>"));
	//}

    //Set icon position
    if (m_icon != NULL)
    {
		CRect rc_info = GetControlRect(&m_info_static);
		//Set horizontal position of Static control to leave room for the icon
		rc_info.left = rc_info.left + MESSAGE_DLG_ICON_SIZE + theApp.DPI(8);
		//Set vertical position of Static control
		rc_info.MoveToY(rc_info.top + MESSAGE_DLG_ICON_VERTIAL_MARGIN);
		m_info_static.MoveWindow(rc_info);

		CRect rc_edit = GetControlRect(&m_message_edit);
		rc_edit.top += (MESSAGE_DLG_ICON_VERTIAL_MARGIN * 2);
		m_icon_pos.x = rc_edit.left;
		m_icon_pos.y = (rc_edit.top - MESSAGE_DLG_ICON_SIZE) / 2;
		m_message_edit.MoveWindow(rc_edit);
    }

	//Hide Static control when there is no icon and the message title is empty
	if (m_icon == NULL && m_info.IsEmpty())
	{
		CRect rc_info = GetControlRect(&m_info_static);
		CRect rc_edit = GetControlRect(&m_message_edit);
		rc_edit.top = rc_info.top;
		m_message_edit.MoveWindow(rc_edit);
		m_info_static.ShowWindow(SW_HIDE);
	}

	return TRUE;  // return TRUE unless you set the focus to a control
				  // Exception: OCX property pages should return FALSE
}


void CMessageDlg::OnGetMinMaxInfo(MINMAXINFO* lpMMI)
{
	CBaseDialog::OnGetMinMaxInfo(lpMMI);
}


//void CMessageDlg::OnNMClickSyslink1(NMHDR *pNMHDR, LRESULT *pResult)
//{
//	// TODO: Add your control notification handler code here
//	if(!m_link_url.IsEmpty())
//		ShellExecute(NULL, _T("open"), m_link_url, NULL, NULL, SW_SHOW); //Open hyperlink
//
//	*pResult = 0;
//}


void CMessageDlg::OnPaint()
{
    CPaintDC dc(this); // device context for painting
    if (m_icon != NULL)
    {
        CDrawCommon draw;
        draw.Create(&dc, this);
        draw.DrawIcon(m_icon, m_icon_pos, CSize(MESSAGE_DLG_ICON_SIZE, MESSAGE_DLG_ICON_SIZE));
    }
}


void CMessageDlg::OnSize(UINT nType, int cx, int cy)
{
    CBaseDialog::OnSize(nType, cx, cy);

	if (m_info_static.GetSafeHwnd() != NULL && m_icon != NULL)
	{
		CRect rc_info = GetControlRect(&m_info_static);
		rc_info.right = cx;
		if (rc_info.right > rc_info.left)
			m_info_static.MoveWindow(rc_info);
	}
	if (m_message_edit.GetSafeHwnd() != NULL)
	{
		CRect rc_edit = GetControlRect(&m_message_edit);
		//Set vertical position of Edit control
		CRect rc_ok = GetControlRect(IDOK);
		if (!rc_ok.IsRectEmpty())
		{
			rc_edit.bottom = rc_ok.top - theApp.DPI(6);
			if (rc_edit.bottom > rc_edit.top && rc_edit.right > rc_edit.left)
				m_message_edit.MoveWindow(rc_edit);
		}
	}
}
