// IconSelectDlg.cpp : implementation file
//

#include "stdafx.h"
#include "MetricsMonitor.h"
#include "MetricsMonitorDlg.h"
#include "IconSelectDlg.h"
#include "DarkModeHelper.h"
#include "afxdialogex.h"


// CIconSelectDlg dialog

IMPLEMENT_DYNAMIC(CIconSelectDlg, CBaseDialog)

CIconSelectDlg::CIconSelectDlg(int icon_selected, CWnd* pParent /*=NULL*/)
    : CBaseDialog(IDD_ICON_SELECT_DIALOG, pParent), m_icon_selected{ icon_selected }
{

}

CIconSelectDlg::~CIconSelectDlg()
{
}

int CIconSelectDlg::GetIconSelected() const
{
    if (m_icon_selected < 0 || m_icon_selected >= MAX_NOTIFY_ICON)
        return 0;
    return m_icon_selected;
}

void CIconSelectDlg::SetAutoAdaptNotifyIcon(bool val)
{
    m_atuo_adapt_notify_icon = val;
}

bool CIconSelectDlg::AutoAdaptNotifyIcon() const
{
    return m_atuo_adapt_notify_icon;
}

void CIconSelectDlg::DoDataExchange(CDataExchange* pDX)
{
    CBaseDialog::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_ICON_PREVIEW, m_preview_pic);
    DDX_Control(pDX, IDC_COMBO1, m_icon_select_combo);
    DDX_Control(pDX, IDC_AUTO_ADAPT_CHECK, m_auto_adapt_chk);
}

void CIconSelectDlg::DrawPreviewIcon(CDC* pDC)
{
    if (pDC == nullptr)
        return;
    //pDC->FillSolidRect(CRect(CPoint(ICON_X, ICON_Y), CSize(theApp.DPI(16), theApp.DPI(16))), RGB(0, 0, 0));
    //pDC->DrawIcon(ICON_X, ICON_Y, m_icons[m_icon_selected]);
    ::DrawIconEx(pDC->m_hDC, ICON_X, ICON_Y, theApp.m_notify_icons[GetIconSelected()], theApp.DPI(16), theApp.DPI(16), 0, NULL, DI_NORMAL);
}


BEGIN_MESSAGE_MAP(CIconSelectDlg, CBaseDialog)
    //ON_WM_TIMER()
    ON_CBN_SELCHANGE(IDC_COMBO1, &CIconSelectDlg::OnCbnSelchangeCombo1)
    ON_MESSAGE(WM_CONTROL_REPAINT, &CIconSelectDlg::OnControlRepaint)
    ON_BN_CLICKED(IDC_AUTO_ADAPT_CHECK, &CIconSelectDlg::OnBnClickedAutoAdaptCheck)
    ON_WM_SIZE()
    ON_WM_GETMINMAXINFO()
END_MESSAGE_MAP()


// CIconSelectDlg message handlers


BOOL CIconSelectDlg::OnInitDialog()
{
    CBaseDialog::OnInitDialog();

    // TODO:  Add extra initialization here
    SetIcon(theApp.GetMenuIcon(IDI_NOTIFY), FALSE);		// Set small icon

    //Set preview image size
    m_preview_pic.SetWindowPos(nullptr, 0, 0, PREVIEW_WIDTH, PREVIEW_HEIGHT, SWP_NOZORDER | SWP_NOMOVE);
    if (m_icon_selected == 4 || m_icon_selected == 5)
        m_preview_pic.SetPicture((HBITMAP)LoadImage(AfxGetInstanceHandle(),
            MAKEINTRESOURCE(IDB_NOTIFY_ICON_PREVIEW_LIGHT), IMAGE_BITMAP, 0, 0, LR_DEFAULTCOLOR | LR_CREATEDIBSECTION));
    else
        m_preview_pic.SetPicture((HBITMAP)LoadImage(AfxGetInstanceHandle(),
            MAKEINTRESOURCE(IDB_NOTIFY_ICON_PREVIEW), IMAGE_BITMAP, 0, 0, LR_DEFAULTCOLOR | LR_CREATEDIBSECTION));

    //Initialize dropdown list
    m_icon_select_combo.AddString(CCommon::LoadText(IDS_DEFAULT_ICON));
    m_icon_select_combo.AddString(CCommon::LoadText(IDS_ICON, _T(" 1")));
    m_icon_select_combo.AddString(CCommon::LoadText(IDS_ICON, _T(" 2")));
    m_icon_select_combo.AddString(CCommon::LoadText(IDS_ICON, _T(" 3")));
    m_icon_select_combo.AddString(CCommon::LoadText(IDS_ICON, _T(" 4")));
    m_icon_select_combo.AddString(CCommon::LoadText(IDS_ICON, _T(" 5")));
    m_icon_select_combo.SetCurSel(m_icon_selected);

    m_auto_adapt_chk.SetCheck(m_atuo_adapt_notify_icon);
    m_auto_adapt_chk.EnableWindow(theApp.m_win_version.GetMajorVersion() >= 10);

    if (IsModeless())
    {
        if (CWnd* pOk = GetDlgItem(IDOK))
        {
            pOk->ShowWindow(SW_HIDE);
            pOk->EnableWindow(FALSE);
        }
        if (CWnd* pCancel = GetDlgItem(IDCANCEL))
            pCancel->SetWindowTextW(theApp.m_str_table.LoadText(L"TXT_CLOSE").c_str());
    }

    EnsureMinimumSizeForLanguage();
    LayoutControls();

    return TRUE;  // return TRUE unless you set the focus to a control
                  // Exception: OCX property pages should return FALSE
}

void CIconSelectDlg::EnsureMinimumSizeForLanguage()
{
    if (!::IsWindow(m_hWnd))
        return;
    int pad = theApp.DPI(14);
    int gap = theApp.DPI(10);
    int lblW = 0;
    if (CWnd* pLbl = GetDlgItem(IDC_SELECT_ICON_STATIC))
        lblW = DarkMode::MeasureControlTextWidth(pLbl->GetSafeHwnd());
    int cmbW = theApp.DPI(150);
    if (::IsWindow(m_icon_select_combo.GetSafeHwnd()))
    {
        CDC* pDC = m_icon_select_combo.GetDC();
        if (pDC)
        {
            CFont* pF = m_icon_select_combo.GetFont();
            CFont* oldF = pF ? pDC->SelectObject(pF) : nullptr;
            int cnt = m_icon_select_combo.GetCount();
            for (int i = 0; i < cnt; ++i)
            {
                CString txt;
                m_icon_select_combo.GetLBText(i, txt);
                CRect r{};
                pDC->DrawTextW(txt, &r, DT_CALCRECT | DT_SINGLELINE);
                int need = r.Width() + theApp.DPI(36);
                if (need > cmbW) cmbW = need;
            }
            if (oldF) pDC->SelectObject(oldF);
            m_icon_select_combo.ReleaseDC(pDC);
        }
    }
    int chkW = ::IsWindow(m_auto_adapt_chk.GetSafeHwnd())
        ? DarkMode::MeasureControlTextWidth(m_auto_adapt_chk.GetSafeHwnd()) + theApp.DPI(28)
        : theApp.DPI(220);
    int cancelW = theApp.DPI(76);
    if (CWnd* pCancel = GetDlgItem(IDCANCEL))
        cancelW = (std::max)(theApp.DPI(76), DarkMode::MeasureControlTextWidth(pCancel->GetSafeHwnd()) + theApp.DPI(28));
    int okW = 0;
    if (CWnd* pOk = GetDlgItem(IDOK))
    {
        if (!IsModeless())
            okW = (std::max)(theApp.DPI(76), DarkMode::MeasureControlTextWidth(pOk->GetSafeHwnd()) + theApp.DPI(28)) + theApp.DPI(8);
    }

    int needClientW = (std::max)({
        theApp.DPI(340),
        pad + lblW + gap + cmbW + pad,
        pad + chkW + pad,
        pad + PREVIEW_WIDTH + pad,
        pad + okW + cancelW + pad
    });
    int needClientH = pad + theApp.DPI(24) + theApp.DPI(10) + theApp.DPI(18) + theApp.DPI(6) + PREVIEW_HEIGHT + theApp.DPI(14) + theApp.DPI(22) + theApp.DPI(14) + theApp.DPI(26) + pad;

    CRect rcW{}, rcC{};
    GetWindowRect(&rcW);
    GetClientRect(&rcC);
    int ncW = rcW.Width() - rcC.Width();
    int ncH = rcW.Height() - rcC.Height();
    if (ncW < theApp.DPI(8)) ncW = theApp.DPI(16);
    if (ncH < theApp.DPI(28)) ncH = theApp.DPI(39);

    int targetW = (std::max)(rcW.Width(), needClientW + ncW);
    int targetH = (std::max)(rcW.Height(), needClientH + ncH);
    HMONITOR hMon = ::MonitorFromWindow(m_hWnd, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{ sizeof(mi) };
    if (hMon && ::GetMonitorInfoW(hMon, &mi))
    {
        int maxW = static_cast<int>((mi.rcWork.right - mi.rcWork.left) * 0.85);
        int maxH = static_cast<int>((mi.rcWork.bottom - mi.rcWork.top) * 0.85);
        if (targetW > maxW) targetW = maxW;
        if (targetH > maxH) targetH = maxH;
    }
    SetWindowPos(nullptr, 0, 0, targetW, targetH, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
}

void CIconSelectDlg::LayoutControls()
{
    if (!::IsWindow(m_hWnd))
        return;
    CRect rcC{};
    GetClientRect(&rcC);
    int pad = theApp.DPI(14);
    int gap = theApp.DPI(10);
    int y = pad;

    CWnd* pLbl = GetDlgItem(IDC_SELECT_ICON_STATIC);
    int lblW = pLbl ? DarkMode::MeasureControlTextWidth(pLbl->GetSafeHwnd()) : theApp.DPI(100);
    int rowH = theApp.DPI(24);
    if (pLbl)
        pLbl->SetWindowPos(nullptr, pad, y + theApp.DPI(3), lblW + theApp.DPI(2), theApp.DPI(18), SWP_NOZORDER | SWP_NOACTIVATE);
    if (::IsWindow(m_icon_select_combo.GetSafeHwnd()))
    {
        int cmbX = pad + lblW + gap;
        int cmbW = (std::max)(theApp.DPI(120), rcC.Width() - cmbX - pad);
        m_icon_select_combo.SetWindowPos(nullptr, cmbX, y, cmbW, rowH * 6, SWP_NOZORDER | SWP_NOACTIVATE);
    }
    y += rowH + theApp.DPI(10);

    // Preview group header (leave MFC groupbox to span full width cleanly)
    if (CWnd* pGrp = GetDlgItem(IDC_STATIC))
    {
        wchar_t cls[32]{};
        ::GetClassNameW(pGrp->GetSafeHwnd(), cls, _countof(cls));
        if (_wcsicmp(cls, L"Button") == 0)
            pGrp->SetWindowPos(nullptr, pad, y, rcC.Width() - pad * 2, theApp.DPI(18), SWP_NOZORDER | SWP_NOACTIVATE);
    }
    y += theApp.DPI(22);

    if (::IsWindow(m_preview_pic.GetSafeHwnd()))
        m_preview_pic.SetWindowPos(nullptr, pad, y, PREVIEW_WIDTH, PREVIEW_HEIGHT, SWP_NOZORDER | SWP_NOACTIVATE);
    y += PREVIEW_HEIGHT + theApp.DPI(14);

    if (::IsWindow(m_auto_adapt_chk.GetSafeHwnd()))
    {
        int chkW = (std::max)(theApp.DPI(120), rcC.Width() - pad * 2);
        m_auto_adapt_chk.SetWindowPos(nullptr, pad, y, chkW, theApp.DPI(22), SWP_NOZORDER | SWP_NOACTIVATE);
    }

    int footerH = theApp.DPI(26);
    int footerY = rcC.bottom - pad - footerH;
    CWnd* pCancel = GetDlgItem(IDCANCEL);
    CWnd* pOk = GetDlgItem(IDOK);
    if (pCancel)
    {
        int cancelW = (std::max)(theApp.DPI(76), DarkMode::MeasureControlTextWidth(pCancel->GetSafeHwnd()) + theApp.DPI(28));
        int cancelX = rcC.right - pad - cancelW;
        pCancel->SetWindowPos(nullptr, cancelX, footerY, cancelW, footerH, SWP_NOZORDER | SWP_NOACTIVATE);
        if (pOk && !IsModeless())
        {
            int okW = (std::max)(theApp.DPI(76), DarkMode::MeasureControlTextWidth(pOk->GetSafeHwnd()) + theApp.DPI(28));
            pOk->SetWindowPos(nullptr, cancelX - theApp.DPI(8) - okW, footerY, okW, footerH, SWP_NOZORDER | SWP_NOACTIVATE);
        }
    }
}

void CIconSelectDlg::RefreshLanguage()
{
    CBaseDialog::RefreshLanguage();
    if (IsModeless())
    {
        if (CWnd* pCancel = GetDlgItem(IDCANCEL))
            pCancel->SetWindowTextW(theApp.m_str_table.LoadText(L"TXT_CLOSE").c_str());
    }
    if (::IsWindow(m_icon_select_combo.GetSafeHwnd()))
    {
        int sel = m_icon_select_combo.GetCurSel();
        m_icon_select_combo.ResetContent();
        m_icon_select_combo.AddString(CCommon::LoadText(IDS_DEFAULT_ICON));
        m_icon_select_combo.AddString(CCommon::LoadText(IDS_ICON, _T(" 1")));
        m_icon_select_combo.AddString(CCommon::LoadText(IDS_ICON, _T(" 2")));
        m_icon_select_combo.AddString(CCommon::LoadText(IDS_ICON, _T(" 3")));
        m_icon_select_combo.AddString(CCommon::LoadText(IDS_ICON, _T(" 4")));
        m_icon_select_combo.AddString(CCommon::LoadText(IDS_ICON, _T(" 5")));
        m_icon_select_combo.SetCurSel((sel >= 0 && sel < MAX_NOTIFY_ICON) ? sel : 0);
    }
    EnsureMinimumSizeForLanguage();
    LayoutControls();
    Invalidate(TRUE);
}

void CIconSelectDlg::OnSize(UINT nType, int cx, int cy)
{
    CBaseDialog::OnSize(nType, cx, cy);
    if (nType != SIZE_MINIMIZED)
        LayoutControls();
}

void CIconSelectDlg::OnGetMinMaxInfo(MINMAXINFO* lpMMI)
{
    CBaseDialog::OnGetMinMaxInfo(lpMMI);
    if (lpMMI)
    {
        lpMMI->ptMinTrackSize.x = theApp.DPI(360);
        lpMMI->ptMinTrackSize.y = theApp.DPI(210);
    }
}


void CIconSelectDlg::OnCbnSelchangeCombo1()
{
    // TODO: Add control notification handler code here
    m_icon_selected = m_icon_select_combo.GetCurSel();
    if (m_icon_selected == 4 || m_icon_selected == 5)
        m_preview_pic.SetPicture((HBITMAP)LoadImage(AfxGetInstanceHandle(),
            MAKEINTRESOURCE(IDB_NOTIFY_ICON_PREVIEW_LIGHT), IMAGE_BITMAP, 0, 0, LR_DEFAULTCOLOR | LR_CREATEDIBSECTION));
    else
        m_preview_pic.SetPicture((HBITMAP)LoadImage(AfxGetInstanceHandle(),
            MAKEINTRESOURCE(IDB_NOTIFY_ICON_PREVIEW), IMAGE_BITMAP, 0, 0, LR_DEFAULTCOLOR | LR_CREATEDIBSECTION));
    if (CDC* pDC = m_preview_pic.GetDC())
    {
        DrawPreviewIcon(pDC);
        m_preview_pic.ReleaseDC(pDC);
    }
    if (IsModeless())
    {
        if (CMetricsMonitorDlg* pMain = CMetricsMonitorDlg::Instance())
            pMain->ApplyNotifyIconSelection(GetIconSelected(), AutoAdaptNotifyIcon());
    }
}


afx_msg LRESULT CIconSelectDlg::OnControlRepaint(WPARAM wParam, LPARAM lParam)
{
    CWnd* pControl = (CWnd*)wParam;
    CDC* pDC = (CDC*)lParam;
    if (pControl == &m_preview_pic)
    {
        //Also repaint the icon when receiving a repaint message for m_preview_pic
        DrawPreviewIcon(pDC);
    }
    return 0;
}


void CIconSelectDlg::OnBnClickedAutoAdaptCheck()
{
    // TODO: Add control notification handler code here
    m_atuo_adapt_notify_icon = (m_auto_adapt_chk.GetCheck() != 0);
    if (IsModeless())
    {
        if (CMetricsMonitorDlg* pMain = CMetricsMonitorDlg::Instance())
            pMain->ApplyNotifyIconSelection(GetIconSelected(), AutoAdaptNotifyIcon());
    }
}

void CIconSelectDlg::OnOK()
{
    if (IsModeless())
    {
        if (CMetricsMonitorDlg* pMain = CMetricsMonitorDlg::Instance())
            pMain->ApplyNotifyIconSelection(GetIconSelected(), AutoAdaptNotifyIcon());
    }
    CBaseDialog::OnOK();
}

CString CIconSelectDlg::GetDialogName() const
{
    return _T("IconSelectDlg");
}

bool CIconSelectDlg::InitializeControls()
{
    RepositionTextBasedControls({
        { CtrlTextInfo::L1, IDC_SELECT_ICON_STATIC },
        { CtrlTextInfo::C0, IDC_COMBO1 }
    });
    return true;
}
