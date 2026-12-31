// SelectConnectionsDlg.cpp: implementation file
//

#include "stdafx.h"
#include "MetricsMonitor.h"
#include "SelectConnectionsDlg.h"
#include "afxdialogex.h"
#include "AdapterCommon.h"
#include "DarkModeHelper.h"

// CSelectConnectionsDlg dialog

IMPLEMENT_DYNAMIC(CSelectConnectionsDlg, CBaseDialog)

CSelectConnectionsDlg::CSelectConnectionsDlg(const StringSet& connections_hide, CWnd* pParent /*=nullptr*/)
	: m_connections_hide(connections_hide), CBaseDialog(IDD_SELECT_CONNECTIONS_DIALOG, pParent)
{
    std::vector<NetWorkConection> connections;
    CAdapterCommon::GetAdapterInfo(connections);
    for (const auto& item : connections)
        m_all_connection_names.push_back(CCommon::StrToUnicode(item.description.c_str()));
}

CSelectConnectionsDlg::~CSelectConnectionsDlg()
{
}

void CSelectConnectionsDlg::DoDataExchange(CDataExchange* pDX)
{
    CBaseDialog::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_LIST1, m_list_ctrl);
}


CString CSelectConnectionsDlg::GetDialogName() const
{
    //throw std::logic_error("The method or operation is not implemented.");
    return _T("SelectConnectionsDlg");
}

BEGIN_MESSAGE_MAP(CSelectConnectionsDlg, CBaseDialog)
    ON_CLBN_CHKCHANGE(IDC_LIST1, &CSelectConnectionsDlg::OnCheckChanged)
END_MESSAGE_MAP()


// CSelectConnectionsDlg message handlers


BOOL CSelectConnectionsDlg::OnInitDialog()
{
    CBaseDialog::OnInitDialog();

    // TODO:  Add extra initialization here
    SetIcon(theApp.GetMenuIcon(IDI_CONNECTION), FALSE);
    m_list_ctrl.SetItemHeight(0, theApp.DPI(20));

    //Add item to the list (normalize both sides so trailing spaces/control chars never mismatch config)
    StringSet normHide;
    for (const auto& s : const_cast<StringSet&>(m_connections_hide).data())
    {
        std::wstring trimmed = s;
        CCommon::StringNormalize(trimmed);
        if (!trimmed.empty())
            normHide.SetStrContained(trimmed, true);
    }
    for (const auto& connection_name : m_all_connection_names)
    {
        std::wstring normName = connection_name;
        CCommon::StringNormalize(normName);
        int idx = m_list_ctrl.AddString(connection_name.c_str());
        if (idx >= 0)
            m_list_ctrl.SetCheck(idx, normHide.Contains(normName) ? FALSE : TRUE);
    }

    // Modularly widen dialog to fit the full localized title bar caption and widest adapter name
    int dpi = static_cast<int>(::GetDpiForWindow(m_hWnd));
    if (dpi <= 0) dpi = 96;
    auto S = [dpi](int px) { return ::MulDiv(px, dpi, 96); };

    int needClientW = 0;
    // Measure localized title text + app icon + Min/Max/Close system buttons
    int titleW = DarkMode::MeasureControlTextWidth(m_hWnd);
    int minTitleW = titleW + S(175);
    if (minTitleW > needClientW)
        needClientW = minTitleW;

    // Measure widest adapter name in list
    if (HDC hdc = ::GetDC(m_list_ctrl.GetSafeHwnd()))
    {
        HFONT hFont = reinterpret_cast<HFONT>(::SendMessageW(m_list_ctrl.GetSafeHwnd(), WM_GETFONT, 0, 0));
        HGDIOBJ oldF = hFont ? ::SelectObject(hdc, hFont) : nullptr;
        for (const auto& name : m_all_connection_names)
        {
            RECT rcM{};
            ::DrawTextW(hdc, name.c_str(), -1, &rcM, DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX);
            int rowW = (rcM.right - rcM.left) + S(64);
            if (rowW > needClientW)
                needClientW = rowW;
        }
        if (oldF) ::SelectObject(hdc, oldF);
        ::ReleaseDC(m_list_ctrl.GetSafeHwnd(), hdc);
    }

    CRect rcCli{}, rcWin{};
    GetClientRect(&rcCli);
    GetWindowRect(&rcWin);
    if (needClientW > rcCli.Width())
    {
        int extra = needClientW - rcCli.Width();
        if (extra > S(280)) extra = S(280);
        SetWindowPos(nullptr, 0, 0, rcWin.Width() + extra, rcWin.Height(), SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
    }
    SetMinSize(260, 140);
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
    m_list_ctrl.Invalidate(TRUE);

    return TRUE;  // return TRUE unless you set the focus to a control
                  // Exception: OCX property pages should return FALSE
}


void CSelectConnectionsDlg::OnCheckChanged()
{
    if (!IsModeless() || !m_apply_cb)
        return;
    bool is_empty{ true };
    for (int i = 0; i < static_cast<int>(m_all_connection_names.size()); i++)
    {
        if (m_list_ctrl.GetCheck(i) != 0)
        {
            is_empty = false;
            break;
        }
    }
    if (is_empty)
    {
        int cur = m_list_ctrl.GetCurSel();
        if (cur >= 0 && cur < m_list_ctrl.GetCount())
            m_list_ctrl.SetCheck(cur, TRUE);
        CCommon::MessageBoxDark(m_hWnd, CCommon::LoadText(IDS_SELECT_AT_LEASE_ONE_WARNING), APP_NAME, MB_ICONWARNING | MB_OK);
        return;
    }
    m_connections_hide = StringSet();
    for (int i = 0; i < static_cast<int>(m_all_connection_names.size()); i++)
    {
        std::wstring name = m_all_connection_names[i];
        CCommon::StringNormalize(name);
        if (!name.empty())
            m_connections_hide.SetStrContained(name, m_list_ctrl.GetCheck(i) == 0);
    }
    m_apply_cb(m_connections_hide);
}

void CSelectConnectionsDlg::OnOK()
{
    // TODO: Add specialized code here and/or call the base class
    //Store checked state of each item
    bool is_empty{ true };
    for (int i = 0; i < static_cast<int>(m_all_connection_names.size()); i++)
    {
        bool is_checked = (m_list_ctrl.GetCheck(i) != 0);
        if (is_checked)
            is_empty = false;
        m_connections_hide.SetStrContained(m_all_connection_names[i], !is_checked);
    }

    if (is_empty)
    {
        CCommon::MessageBoxDark(m_hWnd, CCommon::LoadText(IDS_SELECT_AT_LEASE_ONE_WARNING), APP_NAME, MB_ICONWARNING | MB_OK);
        return;
    }

    CBaseDialog::OnOK();
}
