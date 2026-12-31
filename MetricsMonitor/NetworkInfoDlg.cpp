// CNetworkInfoDlg.cpp : implementation file
//

#include "stdafx.h"
#include "MetricsMonitor.h"
#include "NetworkInfoDlg.h"
#include "afxdialogex.h"


// CNetworkInfoDlg dialog

IMPLEMENT_DYNAMIC(CNetworkInfoDlg, CBaseDialog)

CNetworkInfoDlg::CNetworkInfoDlg(vector<NetWorkConection>& adapters, MIB_IFROW* pIfRow, int connection_selected, CWnd* pParent /*=NULL*/)
    : CBaseDialog(IDD_NETWORK_INFO_DIALOG, pParent), m_connections(adapters), m_pIfRow(pIfRow), m_connection_selected(connection_selected)
{
    m_current_connection = connection_selected;
}

CNetworkInfoDlg::~CNetworkInfoDlg()
{
}


void CNetworkInfoDlg::ShowInfo()
{
    CString temp;
    MIB_IFROW& network_info = GetConnectIfTable(m_connection_selected);
    //Interface name
    m_info_list.SetItemText(0, 1, network_info.wszName);
    //Interface description
    m_info_list.SetItemText(1, 1, CCommon::StrToUnicode((const char*)network_info.bDescr).c_str());
    //Connection type
    switch (network_info.dwType)
    {
    case IF_TYPE_OTHER: temp = CCommon::LoadText(IDS_IF_TYPE_OTHER); break;
    case IF_TYPE_ETHERNET_CSMACD: temp = CCommon::LoadText(IDS_IF_TYPE_ETHERNET_CSMACD); break;
    case IF_TYPE_ISO88025_TOKENRING: temp = CCommon::LoadText(IDS_IF_TYPE_ISO88025_TOKENRING); break;
    case IF_TYPE_FDDI: temp = CCommon::LoadText(IDS_IF_TYPE_FDDI); break;
    case IF_TYPE_PPP: temp = CCommon::LoadText(IDS_IF_TYPE_PPP); break;
    case IF_TYPE_SOFTWARE_LOOPBACK: temp = CCommon::LoadText(IDS_IF_TYPE_SOFTWARE_LOOPBACK); break;
    case IF_TYPE_ATM: temp = CCommon::LoadText(IDS_IF_TYPE_ATM); break;
    case IF_TYPE_IEEE80211: temp = CCommon::LoadText(IDS_IF_TYPE_IEEE80211); break;
    case IF_TYPE_TUNNEL: temp = CCommon::LoadText(IDS_IF_TYPE_TUNNEL); break;
    case IF_TYPE_IEEE1394: temp = CCommon::LoadText(IDS_IF_TYPE_IEEE1394); break;
    case IF_TYPE_IEEE80216_WMAN: temp = CCommon::LoadText(IDS_IF_TYPE_IEEE80216_WMAN); break;
    case IF_TYPE_WWANPP: temp = CCommon::LoadText(IDS_IF_TYPE_WWANPP); break;
    case IF_TYPE_WWANPP2: temp = CCommon::LoadText(IDS_IF_TYPE_WWANPP2); break;
    default: temp = CCommon::LoadText(IDS_UNKNOW_CONNECTION); break;
    }
    m_info_list.SetItemText(2, 1, temp);
    //Speed
    temp.Format(_T("%dMbps"), network_info.dwSpeed / 1000000);
    m_info_list.SetItemText(3, 1, temp);
    //Adapter physical address
    temp = _T("");
    char buff[3];
    for (size_t i{}; i < network_info.dwPhysAddrLen; i++)
    {
        sprintf_s(buff, "%.2x", network_info.bPhysAddr[i]);
        temp += buff;
        if (i != network_info.dwPhysAddrLen - 1)
            temp += _T('-');
    }
    m_info_list.SetItemText(4, 1, temp);
    //IP address
    m_info_list.SetItemText(5, 1, GetConnection(m_connection_selected).ip_address.c_str());
    //Subnet mask
    m_info_list.SetItemText(6, 1, GetConnection(m_connection_selected).subnet_mask.c_str());
    //Default gateway
    m_info_list.SetItemText(7, 1, GetConnection(m_connection_selected).default_gateway.c_str());
    //Connection status
    switch (network_info.dwOperStatus)
    {
    case IF_OPER_STATUS_NON_OPERATIONAL: temp = CCommon::LoadText(IDS_IF_OPER_STATUS_NON_OPERATIONAL); break;
    case IF_OPER_STATUS_UNREACHABLE: temp = CCommon::LoadText(IDS_IF_OPER_STATUS_UNREACHABLE); break;
    case IF_OPER_STATUS_DISCONNECTED: temp = CCommon::LoadText(IDS_IF_OPER_STATUS_DISCONNECTED); break;
    case IF_OPER_STATUS_CONNECTING: temp = CCommon::LoadText(IDS_IF_OPER_STATUS_CONNECTING); break;
    case IF_OPER_STATUS_CONNECTED: temp = CCommon::LoadText(IDS_IF_OPER_STATUS_CONNECTED); break;
    case IF_OPER_STATUS_OPERATIONAL: temp = CCommon::LoadText(IDS_IF_OPER_STATUS_OPERATIONAL); break;
        //case IfOperStatusUp:
        //    temp = CCommon::LoadText(IDS_IF_OPER_STATUS_UP);
        //    break;
        //case IfOperStatusDown:
        //case IfOperStatusNotPresent:
        //case IfOperStatusLowerLayerDown:
        //    temp = CCommon::LoadText(IDS_IF_OPER_STATUS_DOWN);
        //    break;
        //case IfOperStatusTesting:
        //case IfOperStatusUnknown:
        //    temp = CCommon::LoadText(IDS_UNKNOW_STATUS);
        //    break;
        //case IfOperStatusDormant:
        //    temp = CCommon::LoadText(IDS_IF_OPER_STATUS_DORMANT);
            //break;
    default: temp = CCommon::LoadText(IDS_UNKNOW_STATUS); break;
    }
    m_info_list.SetItemText(8, 1, temp);
    //Bytes received
    temp.Format(_T("%s (%s)"), CCommon::IntToString(network_info.dwInOctets, true, true), CCommon::DataSizeToString(network_info.dwInOctets));
    m_info_list.SetItemText(9, 1, temp);
    //Bytes sent
    temp.Format(_T("%s (%s)"), CCommon::IntToString(network_info.dwOutOctets, true, true), CCommon::DataSizeToString(network_info.dwOutOctets));
    m_info_list.SetItemText(10, 1, temp);
    //Bytes received since application startup
    unsigned __int64 in_bytes_since_start;
    in_bytes_since_start = network_info.dwInOctets - GetConnection(m_connection_selected).in_bytes;
    temp.Format(_T("%s (%s)"), CCommon::IntToString(in_bytes_since_start, true, true), CCommon::DataSizeToString(in_bytes_since_start));
    m_info_list.SetItemText(11, 1, temp);
    //Bytes sent since application startup
    unsigned __int64 out_bytes_since_start;
    out_bytes_since_start = network_info.dwOutOctets - GetConnection(m_connection_selected).out_bytes;
    temp.Format(_T("%s (%s)"), CCommon::IntToString(out_bytes_since_start, true, true), CCommon::DataSizeToString(out_bytes_since_start));
    m_info_list.SetItemText(12, 1, temp);

    //Show current selection indicator
    CString str;
    str.Format(_T("%d/%d"), m_connection_selected + 1, m_connections.size());
    SetDlgItemText(IDC_INDEX_STATIC, str);
    CFont* font = GetFont();
    CWnd* index_static = GetDlgItem(IDC_INDEX_STATIC);
    if (m_current_connection == m_connection_selected && !theApp.m_cfg_data.m_select_all)
        index_static->SetFont(&m_font_bold);
    else
        index_static->SetFont(font);
}

void CNetworkInfoDlg::GetProgramElapsedTime()
{
    //Application uptime
    SYSTEMTIME current_time, time;
    GetLocalTime(&current_time);
    time = CCommon::CompareSystemTime(current_time, m_start_time);
    CString temp;
    temp.Format(CCommon::LoadText(IDS_HOUR_MINUTE_SECOND), time.wHour, time.wMinute, time.wSecond);
    m_info_list.SetItemText(13, 1, temp);
}

MIB_IFROW& CNetworkInfoDlg::GetConnectIfTable(int connection_index)
{
    static MIB_IFROW nouse{};
    if (connection_index >= 0 && connection_index < static_cast<int>(m_connections.size()))
    {
        int index = m_connections[connection_index].index;
        if (m_pIfRow != nullptr)
            return m_pIfRow[index];
    }
    return nouse;
}

NetWorkConection CNetworkInfoDlg::GetConnection(int connection_index)
{
    if (connection_index >= 0 && connection_index < static_cast<int>(m_connections.size()))
        return m_connections[connection_index];
    else
        return NetWorkConection();
}

UINT CNetworkInfoDlg::GetInternetIPThreadFunc(LPVOID lpParam)
{
    CCommon::SetThreadLanguage(theApp.m_general_data.language.language_id);		//Set thread language
    CNetworkInfoDlg* p_instance = (CNetworkInfoDlg*)lpParam;
    wstring ip_address, ip_location;

    //IPV4
    CCommon::GetInternetIp2(ip_address, ip_location, false);			//Get public IP address,
    if (!IsWindow(p_instance->GetSafeHwnd()))		//If the current dialog has been destroyed, exit the thread
        return 0;
    if (!ip_address.empty())
    {
        CString info;
        if (ip_location.empty())
            info = ip_address.c_str();
        else
            info.Format(_T("%s (%s)"), ip_address.c_str(), ip_location.c_str());
        p_instance->m_info_list.SetItemText(14, 1, info);
    }
    else
    {
        p_instance->m_info_list.SetItemText(14, 1, CCommon::LoadText(IDS_GET_FAILED));
    }

    //IPV6
    wstring ipv6_address, ipv6_location;
    CCommon::GetInternetIp2(ip_address, ip_location, true);			//Get public IP address,
    if (!IsWindow(p_instance->GetSafeHwnd()))		//If the current dialog has been destroyed, exit the thread
        return 0;
    if (!ip_address.empty())
    {
        CString info;
        if (ip_location.empty())
            info = ip_address.c_str();
        else
            info.Format(_T("%s (%s)"), ip_address.c_str(), ip_location.c_str());
        p_instance->m_info_list.SetItemText(15, 1, info);
    }
    else
    {
        p_instance->m_info_list.SetItemText(15, 1, CCommon::LoadText(IDS_GET_FAILED));
    }

    p_instance->m_ip_acquired = true;
    return 0;
}

CString CNetworkInfoDlg::GetDialogName() const
{
    return _T("NetworkInfoDlg");
}

void CNetworkInfoDlg::DoDataExchange(CDataExchange* pDX)
{
    CBaseDialog::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_INFO_LIST1, m_info_list);
}


BEGIN_MESSAGE_MAP(CNetworkInfoDlg, CBaseDialog)
    ON_COMMAND(ID_COPY_TEXT, &CNetworkInfoDlg::OnCopyText)
    ON_NOTIFY(NM_RCLICK, IDC_INFO_LIST1, &CNetworkInfoDlg::OnNMRClickInfoList1)
    ON_WM_CLOSE()
    ON_WM_SIZE()
    ON_BN_CLICKED(IDC_PREVIOUS_BUTTON, &CNetworkInfoDlg::OnBnClickedPreviousButton)
    ON_BN_CLICKED(IDC_NEXT_BUTTON, &CNetworkInfoDlg::OnBnClickedNextButton)
    ON_WM_TIMER()
    ON_WM_MOUSEWHEEL()
    ON_NOTIFY(NM_DBLCLK, IDC_INFO_LIST1, &CNetworkInfoDlg::OnNMDblclkInfoList1)
END_MESSAGE_MAP()


// CNetworkInfoDlg message handlers


BOOL CNetworkInfoDlg::OnInitDialog()
{
    CBaseDialog::OnInitDialog();

    // TODO:  Add extra initialization here
    SetIcon(theApp.GetMenuIcon(IDI_INFO), FALSE);		// Set small icon

    //Reacquire IP address
    CAdapterCommon::RefreshIpAddress(m_connections);

    //Initialize list control
    CRect rect;
    m_info_list.GetClientRect(rect);
    m_info_list.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_LABELTIP);
    int width0, width1;
    width0 = rect.Width() / 4;
    width1 = rect.Width() - width0 - theApp.DPI(20) - 1;
    m_info_list.InsertColumn(0, CCommon::LoadText(IDS_ITEM), LVCFMT_LEFT, width0);		//Insert column 0
    m_info_list.InsertColumn(1, CCommon::LoadText(IDS_VALUE), LVCFMT_LEFT, width1);		//Insert column 1

    //Insert row into the list
    m_info_list.InsertItem(0, CCommon::LoadText(IDS_INTERFACE_NAME));
    m_info_list.InsertItem(1, CCommon::LoadText(IDS_INTERFACE_DESCRIPTION));
    m_info_list.InsertItem(2, CCommon::LoadText(IDS_CONNECTION_TYPE));
    m_info_list.InsertItem(3, CCommon::LoadText(IDS_SPEED));
    m_info_list.InsertItem(4, CCommon::LoadText(IDS_ADAPTER_PHYSICAL_ADDRESS));
    m_info_list.InsertItem(5, CCommon::LoadText(IDS_IP_ADDRESS));
    m_info_list.InsertItem(6, CCommon::LoadText(IDS_SUBNET_MASK));
    m_info_list.InsertItem(7, CCommon::LoadText(IDS_DEFAULT_GATEWAY));
    m_info_list.InsertItem(8, CCommon::LoadText(IDS_OPERATIONAL_STATUS));
    m_info_list.InsertItem(9, CCommon::LoadText(IDS_BYTES_RECEIVED));
    m_info_list.InsertItem(10, CCommon::LoadText(IDS_BYTES_SENT));
    m_info_list.InsertItem(11, CCommon::LoadText(IDS_BYTES_RECEIVED_SINCE_START));
    m_info_list.InsertItem(12, CCommon::LoadText(IDS_BYTES_SENT_SINCE_START));
    m_info_list.InsertItem(13, CCommon::LoadText(IDS_PROGRAM_ELAPSED_TIME));
    m_info_list.InsertItem(14, CCommon::LoadText(IDS_INTERNET_IP_ADDRESS, _T(" (ipv4)")));
    m_info_list.InsertItem(15, CCommon::LoadText(IDS_INTERNET_IP_ADDRESS, _T(" (ipv6)")));
    //if (theApp.m_cfg_data.m_show_internet_ip)
    //{
    //	m_info_list.SetItemText(14, 1, CCommon::LoadText(IDS_ACQUIRING, _T("...")));
    //	m_info_list.SetItemText(15, 1, CCommon::LoadText(IDS_ACQUIRING, _T("...")));
    //}
    //else
    //{
    m_info_list.SetItemText(14, 1, CCommon::LoadText(IDS_DOUBLE_CLICK_TO_ACQUIRE));
    m_info_list.SetItemText(15, 1, CCommon::LoadText(IDS_DOUBLE_CLICK_TO_ACQUIRE));
    //}

    //Show info in list
    LOGFONT lf{};
    GetFont()->GetLogFont(&lf);
    lf.lfWeight = FW_BOLD;
    m_font_bold.CreateFontIndirect(&lf);
    ShowInfo();
    GetProgramElapsedTime();
    AutoFitColumnsAndWindow(true);

    //CCommon::GetInternetIp();
    //if (theApp.m_cfg_data.m_show_internet_ip)
 //       m_pGetIPThread = AfxBeginThread(GetInternetIPThreadFunc, this); //Start thread to get external IP

    //SetWindowPos(&wndNoTopMost, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE); //Cancel topmost
    m_info_list.GetToolTips()->SetWindowPos(&wndTopMost, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE);

    CCommon::LoadMenuResource(m_menu, IDR_INFO_MENU); //Load context menu

    SetTimer(CONNECTION_DETAIL_TIMER, 1000, NULL);

    return TRUE;  // return TRUE unless you set the focus to a control
                  // Exception: OCX property pages should return FALSE
}


void CNetworkInfoDlg::OnCopyText()
{
    // TODO: Add command handler code here
    if (!CCommon::CopyStringToClipboard(wstring(m_selected_string)))
        CCommon::MessageBoxDark(m_hWnd, CCommon::LoadText(IDS_COPY_TO_CLIPBOARD_FAILED), APP_NAME, MB_ICONWARNING);
}


void CNetworkInfoDlg::OnNMRClickInfoList1(NMHDR* pNMHDR, LRESULT* pResult)
{
    LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
    // TODO: Add control notification handler code here

    //Get text at mouse click position
    int item, sub_item;
    item = pNMItemActivate->iItem;
    sub_item = pNMItemActivate->iSubItem;
    m_selected_string = m_info_list.GetItemText(item, sub_item);

    //Show context menu
    CMenu* pContextMenu = m_menu.GetSubMenu(0);	//Get first popup menu
    CPoint point1;	//Define a position used to determine cursor location
    GetCursorPos(&point1);	//Get current cursor position so the menu can follow the cursor
    pContextMenu->TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, point1.x, point1.y, this); //Display popup menu at the specified position

    *pResult = 0;
}


void CNetworkInfoDlg::FitListColumns()
{
    if (!::IsWindow(m_info_list.GetSafeHwnd()) || m_info_list.GetHeaderCtrl() == nullptr)
        return;
    CRect rcCli{};
    m_info_list.GetClientRect(&rcCli);
    int totalW = rcCli.Width();
    if (totalW <= 0)
        return;
    int dpi = static_cast<int>(::GetDpiForWindow(m_hWnd));
    if (dpi <= 0) dpi = 96;
    int minCol1 = ::MulDiv(120, dpi, 96);
    int col0 = (m_col0_width > 0) ? m_col0_width : (totalW / 3);
    if (totalW > minCol1 + ::MulDiv(80, dpi, 96))
        col0 = (std::min)(col0, totalW - minCol1);
    else
        col0 = totalW / 3;
    // Stretch column 1 flush to the client right edge so no orphan header divider line appears
    int col1 = (std::max)(::MulDiv(40, dpi, 96), totalW - col0);
    m_info_list.SetRedraw(FALSE);
    m_info_list.SetColumnWidth(0, col0);
    m_info_list.SetColumnWidth(1, col1);
    m_info_list.SetRedraw(TRUE);
    if (CHeaderCtrl* pHdr = m_info_list.GetHeaderCtrl())
        pHdr->Invalidate(FALSE);
}

void CNetworkInfoDlg::AutoFitColumnsAndWindow(bool resizeWindow)
{
    if (!::IsWindow(m_info_list.GetSafeHwnd()))
        return;
    int dpi = static_cast<int>(::GetDpiForWindow(m_hWnd));
    if (dpi <= 0) dpi = 96;
    auto S = [dpi](int v) { return ::MulDiv(v, dpi, 96); };

    auto measureTxt = [&](HDC hdc, const CString& s) -> int {
        if (s.IsEmpty()) return 0;
        RECT rcM{};
        ::DrawTextW(hdc, s.GetString(), s.GetLength(), &rcM, DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX);
        return rcM.right - rcM.left;
    };

    int maxW0 = S(140);
    int maxW1 = S(220);
    if (HDC hdc = ::GetDC(m_info_list.GetSafeHwnd()))
    {
        HFONT hFont = reinterpret_cast<HFONT>(::SendMessageW(m_info_list.GetSafeHwnd(), WM_GETFONT, 0, 0));
        HGDIOBJ oldF = hFont ? ::SelectObject(hdc, hFont) : nullptr;
        maxW0 = (std::max)(maxW0, measureTxt(hdc, CCommon::LoadText(IDS_ITEM)) + S(26));
        maxW1 = (std::max)(maxW1, measureTxt(hdc, CCommon::LoadText(IDS_VALUE)) + S(26));
        int rowCnt = m_info_list.GetItemCount();
        for (int r = 0; r < rowCnt; ++r)
        {
            maxW0 = (std::max)(maxW0, measureTxt(hdc, m_info_list.GetItemText(r, 0)) + S(24));
            maxW1 = (std::max)(maxW1, measureTxt(hdc, m_info_list.GetItemText(r, 1)) + S(28));
        }
        // Also inspect all other adapters so switching "<" / ">" never truncates longer names or GUIDs
        for (size_t i = 0; i < m_connections.size(); ++i)
        {
            MIB_IFROW& info = GetConnectIfTable(static_cast<int>(i));
            maxW1 = (std::max)(maxW1, measureTxt(hdc, CString(info.wszName)) + S(28));
            maxW1 = (std::max)(maxW1, measureTxt(hdc, CString(CCommon::StrToUnicode((const char*)info.bDescr).c_str())) + S(28));
            maxW1 = (std::max)(maxW1, measureTxt(hdc, CString(m_connections[i].ip_address.c_str())) + S(28));
        }
        maxW1 = (std::max)(maxW1, measureTxt(hdc, CCommon::LoadText(IDS_DOUBLE_CLICK_TO_ACQUIRE)) + S(28));
        if (oldF) ::SelectObject(hdc, oldF);
        ::ReleaseDC(m_info_list.GetSafeHwnd(), hdc);
    }
    m_col0_width = maxW0;

    if (resizeWindow)
    {
        CRect rcDlgWin{}, rcDlgCli{}, rcListWin{}, rcListCli{};
        GetWindowRect(&rcDlgWin);
        GetClientRect(&rcDlgCli);
        m_info_list.GetWindowRect(&rcListWin);
        m_info_list.GetClientRect(&rcListCli);

        int nonClientW = rcDlgWin.Width() - rcDlgCli.Width();
        int nonClientH = rcDlgWin.Height() - rcDlgCli.Height();
        int listPadW = rcDlgCli.Width() - rcListWin.Width();
        int listPadH = rcDlgCli.Height() - rcListWin.Height();
        int listBorderW = rcListWin.Width() - rcListCli.Width();
        int listBorderH = rcListWin.Height() - rcListCli.Height();

        int needListH = rcListCli.Height();
        if (m_info_list.GetItemCount() > 0)
        {
            CRect rcItem{};
            m_info_list.GetItemRect(0, &rcItem, LVIR_BOUNDS);
            int hdrH = S(24);
            if (CHeaderCtrl* pHdr = m_info_list.GetHeaderCtrl())
            {
                CRect rcH{};
                pHdr->GetWindowRect(&rcH);
                if (rcH.Height() > 0) hdrH = rcH.Height();
            }
            needListH = hdrH + rcItem.Height() * m_info_list.GetItemCount() + S(6);
        }

        int targetW = nonClientW + listPadW + listBorderW + maxW0 + maxW1;
        int targetH = nonClientH + listPadH + listBorderH + needListH;

        HMONITOR hMon = ::MonitorFromWindow(m_hWnd, MONITOR_DEFAULTTONEAREST);
        MONITORINFO mi{ sizeof(mi) };
        if (hMon && ::GetMonitorInfoW(hMon, &mi))
        {
            int workW = mi.rcWork.right - mi.rcWork.left;
            int workH = mi.rcWork.bottom - mi.rcWork.top;
            targetW = (std::min)(targetW, (workW * 92) / 100);
            targetH = (std::min)(targetH, (workH * 90) / 100);
            targetW = (std::max)(targetW, static_cast<int>(rcDlgWin.Width()));
            targetH = (std::max)(targetH, static_cast<int>(rcDlgWin.Height()));
            int posX = mi.rcWork.left + (workW - targetW) / 2;
            int posY = mi.rcWork.top + (workH - targetH) / 2;
            SetWindowPos(nullptr, posX, posY, targetW, targetH, SWP_NOZORDER | SWP_NOACTIVATE);
        }
        else
        {
            targetW = (std::max)(targetW, static_cast<int>(rcDlgWin.Width()));
            targetH = (std::max)(targetH, static_cast<int>(rcDlgWin.Height()));
            SetWindowPos(nullptr, 0, 0, targetW, targetH, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
        }
        SetMinSize(420, 260);
    }
    FitListColumns();
}

void CNetworkInfoDlg::OnSize(UINT nType, int cx, int cy)
{
    CBaseDialog::OnSize(nType, cx, cy);
    if (nType != SIZE_MINIMIZED)
        FitListColumns();
}

void CNetworkInfoDlg::OnClose()
{
    // TODO: Add message handler code here and/or call default
    //Forcibly terminate the IP lookup thread when the dialog closes
    //if(theApp.m_cfg_data.m_show_internet_ip)
 //       TerminateThread(m_pGetIPThread->m_hThread, 0);
    CBaseDialog::OnClose();
}


void CNetworkInfoDlg::OnBnClickedPreviousButton()
{
    // TODO: Add control notification handler code here
    if (m_connections.size() > 1 && m_connection_selected > 0)
    {
        m_connection_selected--;
        ShowInfo();
    }
}


void CNetworkInfoDlg::OnBnClickedNextButton()
{
    // TODO: Add control notification handler code here
    if (m_connections.size() > 1 && m_connection_selected < m_connections.size() - 1)
    {
        m_connection_selected++;
        ShowInfo();
    }
}


BOOL CNetworkInfoDlg::PreTranslateMessage(MSG* pMsg)
{
    // TODO: Add specialized code here and/or call the base class
    if (pMsg->message == WM_KEYDOWN)
    {
        if (pMsg->wParam == VK_LEFT)
        {
            OnBnClickedPreviousButton();
            return TRUE;
        }
        if (pMsg->wParam == VK_RIGHT)
        {
            OnBnClickedNextButton();
            return TRUE;
        }
    }

    return CBaseDialog::PreTranslateMessage(pMsg);
}



void CNetworkInfoDlg::OnTimer(UINT_PTR nIDEvent)
{
    // TODO: Add message handler code here and/or call default
    if (nIDEvent == CONNECTION_DETAIL_TIMER)
    {
        GetProgramElapsedTime();
    }

    CBaseDialog::OnTimer(nIDEvent);
}

BOOL CNetworkInfoDlg::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
    // TODO: Add message handler code here and/or call default
    //Scroll pages using the mouse wheel
    if (zDelta > 0)
    {
        OnBnClickedPreviousButton();
    }
    if (zDelta < 0)
    {
        OnBnClickedNextButton();
    }

    return CBaseDialog::OnMouseWheel(nFlags, zDelta, pt);
}


void CNetworkInfoDlg::OnNMDblclkInfoList1(NMHDR* pNMHDR, LRESULT* pResult)
{
    LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
    // TODO: Add control notification handler code here
    if (/*!theApp.m_cfg_data.m_show_internet_ip && */!m_ip_acquired && (pNMItemActivate->iItem == 14 || pNMItemActivate->iItem == 15))		//When the IP address row is double-clicked
    {
        m_info_list.SetItemText(14, 1, CCommon::LoadText(IDS_ACQUIRING, _T("...")));
        m_info_list.SetItemText(15, 1, CCommon::LoadText(IDS_ACQUIRING, _T("...")));
        m_pGetIPThread = AfxBeginThread(GetInternetIPThreadFunc, this);
    }
    *pResult = 0;
}
