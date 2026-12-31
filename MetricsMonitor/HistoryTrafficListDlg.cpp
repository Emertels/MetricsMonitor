// HistoryTrafficList.cpp: implementation file
//

#include "stdafx.h"
#include "WIC.h"
#include "MetricsMonitor.h"
#include "HistoryTrafficListDlg.h"
#include "afxdialogex.h"
#include "CalendarHelper.h"
#include "DarkModeHelper.h"


// CHistoryTrafficListDlgDlg dialog

IMPLEMENT_DYNAMIC(CHistoryTrafficListDlg, CTabDlg)

CHistoryTrafficListDlg::CHistoryTrafficListDlg(deque<HistoryTraffic>& history_traffics, CWnd* pParent /*=nullptr*/)
	: CTabDlg(IDD_HISTORY_TRAFFIC_LIST_DIALOG, pParent), m_history_traffics(history_traffics)
{

}

CHistoryTrafficListDlg::~CHistoryTrafficListDlg()
{
}


bool CHistoryTrafficListDlg::CalculateColumeWidth(std::vector<int>& widths)
{
    if (!IsWindow(m_history_list.GetSafeHwnd()))
        return false;
    CRect rect;
    m_history_list.GetWindowRect(rect);
    if (rect.Width() <= 0)
        return false;
    const int MAX_COLUME{ 5 };
	int width_date;		//Width of the "Date" column
    int width0;			//Widths of "Upload", "Download", and "Total Traffic" columns
    int width1;			//Width of the "Chart" column
	width_date = rect.Width() * 3 / 11;
    width0 = rect.Width() * 2 / 11;
    if (width_date > theApp.DPI(150))
		width_date = theApp.DPI(150);
	if (width0 > theApp.DPI(120))
		width0 = theApp.DPI(120);
    width1 = rect.Width() - (MAX_COLUME - 2) * width0 - width_date - theApp.DPI(20) - 1;
    widths.resize(MAX_COLUME);
	widths[0] = width_date;
    widths[1] = widths[2] = widths[3] = width0;
    widths[4] = width1;
    return true;
}

void CHistoryTrafficListDlg::AddListRow(const ListRowData& data, unsigned __int64 max_traffic)
{
    unsigned __int64 total_kbytes = data.up_kBytes + data.down_kBytes;
    int index = m_history_list.GetItemCount();
    m_history_list.InsertItem(index, data.str);
    if (data.mixed)
    {
        m_history_list.SetItemText(index, 1, _T("-"));
        m_history_list.SetItemText(index, 2, _T("-"));
    }
    else
    {
        m_history_list.SetItemText(index, 1, CCommon::KBytesToString(data.up_kBytes));
        m_history_list.SetItemText(index, 2, CCommon::KBytesToString(data.down_kBytes));
    }
    m_history_list.SetItemText(index, 3, CCommon::KBytesToString(total_kbytes));

    double range = static_cast<double>(total_kbytes) * 1000 / max_traffic;
    COLORREF color;
    if (total_kbytes < 1024 * 1024)		//Draw blue when traffic is below 1GB
        color = TRAFFIC_COLOR_BLUE;
    else if (total_kbytes < 10 * 1024 * 1024)	//Draw green when traffic is below 10GB
        color = TRAFFIC_COLOR_GREEN;
    else if (total_kbytes < 100 * 1024 * 1024)	//Draw yellow when traffic is below 100GB
        color = TRAFFIC_COLOR_YELLOE;
    else if (total_kbytes < 1024 * 1024 * 1024)	//Draw red when traffic is below 1TB
        color = TRAFFIC_COLOR_RED;
    else		//Display dark red when traffic exceeds 1TB
        color = TRAFFIC_COLOR_DARK_RED;
    m_history_list.SetDrawItemRangeData(index, range, color);
}

void CHistoryTrafficListDlg::ShowListData()
{
    m_history_list.DeleteAllItems();

    //Show day view
    if(theApp.m_cfg_data.m_view_type == HistoryTrafficViewType::HV_DAY)
    {
        //Get max traffic value in the history traffic list
        unsigned __int64 max_traffic{};
        for (const auto& traffic : m_history_traffics)
        {
            if (traffic.kBytes() > max_traffic)
                max_traffic = traffic.kBytes();
        }

        for (size_t i{}; i < m_history_traffics.size(); i++)
        {
            CString date_str;
            //CString k_bytes_str;
            date_str.Format(_T("%.4d/%.2d/%.2d ("), m_history_traffics[i].year, m_history_traffics[i].month, m_history_traffics[i].day);

            int week_day = CCalendarHelper::CaculateWeekDay(m_history_traffics[i].year, m_history_traffics[i].month, m_history_traffics[i].day);
            switch (week_day)
            {
            case 0:
                date_str += CCommon::LoadText(IDS_SUNDAY);
                break;
            case 1:
                date_str += CCommon::LoadText(IDS_MONDAY);
                break;
            case 2:
                date_str += CCommon::LoadText(IDS_TUESDAY);
                break;
            case 3:
                date_str += CCommon::LoadText(IDS_WEDNESDAY);
                break;
            case 4:
                date_str += CCommon::LoadText(IDS_THURSDAY);
                break;
            case 5:
                date_str += CCommon::LoadText(IDS_FRIDAY);
                break;
            case 6:
                date_str += CCommon::LoadText(IDS_SATURDAY);
                break;
            default:
                break;
            }
            date_str += _T(')');

            ListRowData data;
            data.str = date_str;
            data.up_kBytes = m_history_traffics[i].up_kBytes;
            data.down_kBytes = m_history_traffics[i].down_kBytes;
            data.mixed = m_history_traffics[i].mixed;
            AddListRow(data, max_traffic);
        }
    }

    //Show month/quarter/year view
    else
    {
        std::vector<ListRowData> list_data;
        unsigned __int64 max_traffic{};
        for (const auto& traffic : m_history_traffics)
        {
            CString date_str;
            if (theApp.m_cfg_data.m_view_type == HistoryTrafficViewType::HV_WEEK)
            {
                date_str.Format(_T("%.4d/"), traffic.year);
                date_str += CCommon::LoadTextFormat(IDS_WEEK_NUM, { traffic.week() });
            }
            else if (theApp.m_cfg_data.m_view_type == HistoryTrafficViewType::HV_MONTH)      //Month view
            {
                date_str.Format(_T("%.4d/%.2d"), traffic.year, traffic.month);
            }
            else if (theApp.m_cfg_data.m_view_type == HistoryTrafficViewType::HV_QUARTER)   //Quarter view
            {
                date_str.Format(_T("%.4d/"), traffic.year);
                if (traffic.month <= 3)
                    date_str += _T("Q1");
                else if (traffic.month <= 6)
                    date_str += _T("Q2");
                else if (traffic.month <= 9)
                    date_str += _T("Q3");
                else
                    date_str += _T("Q4");
            }
            else    //Year view
            {
                date_str.Format(_T("%.4d"), traffic.year);
            }
            if (list_data.empty() || list_data.back().str != date_str)
            {
                if(!list_data.empty())
                {
                    unsigned __int64 cur_traffic{ list_data.back().up_kBytes + list_data.back().down_kBytes };
                    if (cur_traffic > max_traffic)
                        max_traffic = cur_traffic;
                }
                ListRowData data;
                data.str = date_str;
                data.up_kBytes = traffic.up_kBytes;
                data.down_kBytes = traffic.down_kBytes;
                list_data.push_back(data);
            }
            else
            {
                list_data.back().up_kBytes += traffic.up_kBytes;
                list_data.back().down_kBytes += traffic.down_kBytes;
            }
        }

        for (const auto& data : list_data)
        {
            AddListRow(data, max_traffic);
        }
    }
}

void CHistoryTrafficListDlg::DoDataExchange(CDataExchange* pDX)
{
    CTabDlg::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_HISTORY_INFO_LIST, m_history_list);
    DDX_Control(pDX, IDC_VIEW_TYPE_COMBO, m_view_type_combo);
    DDX_Control(pDX, IDC_VIEW_SCALE_COMBO, m_view_scale_combo);
}


BEGIN_MESSAGE_MAP(CHistoryTrafficListDlg, CTabDlg)
	ON_WM_INITMENU()
	ON_COMMAND(ID_USE_LINEAR_SCALE, &CHistoryTrafficListDlg::OnUseLinearScale)
	ON_COMMAND(ID_USE_LOG_SCALE, &CHistoryTrafficListDlg::OnUseLogScale)
    ON_WM_SIZE()
    ON_CBN_SELCHANGE(IDC_VIEW_TYPE_COMBO, &CHistoryTrafficListDlg::OnCbnSelchangeViewTypeCombo)
    ON_CBN_SELCHANGE(IDC_VIEW_SCALE_COMBO, &CHistoryTrafficListDlg::OnCbnSelchangeViewScaleCombo)
END_MESSAGE_MAP()


// CHistoryTrafficListDlgDlg message handlers


BOOL CHistoryTrafficListDlg::OnInitDialog()
{
	CTabDlg::OnInitDialog();

	// TODO:  Add extra initialization here

	//Initialize list control
	m_history_list.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_LABELTIP | LVS_EX_DOUBLEBUFFER);
    std::vector<int> widths;
    CalculateColumeWidth(widths);
    m_history_list.InsertColumn(0, CCommon::LoadText(IDS_DATE), LVCFMT_LEFT, widths[0]);
	m_history_list.InsertColumn(1, CCommon::LoadText(IDS_UPLOAD), LVCFMT_RIGHT, widths[1]);
	m_history_list.InsertColumn(2, CCommon::LoadText(IDS_DOWNLOAD), LVCFMT_RIGHT, widths[2]);
	m_history_list.InsertColumn(3, CCommon::LoadText(IDS_TRAFFIC_USED), LVCFMT_RIGHT, widths[3]);
	m_history_list.InsertColumn(4, CCommon::LoadText(IDS_FIGURE), LVCFMT_LEFT, widths[4]);

    m_history_list.EnableDrawItemRange();
    m_history_list.SetDrawItemRangeRow(4);
    m_history_list.SetDrawItemRangMargin(theApp.DPI(4));
    m_history_list.SetDrawItemRangInLogScale(theApp.m_cfg_data.m_use_log_scale);

    //Initialize controls
    m_view_type_combo.AddString(CCommon::LoadText(IDS_DAY_VIEW));
    m_view_type_combo.AddString(CCommon::LoadText(IDS_WEEK_VIEW));
    m_view_type_combo.AddString(CCommon::LoadText(IDS_MONTH_VIEW));
    m_view_type_combo.AddString(CCommon::LoadText(IDS_QUARTER_VIEW));
    m_view_type_combo.AddString(CCommon::LoadText(IDS_YEAR_VIEW));
    m_view_type_combo.SetCurSel(static_cast<int>(theApp.m_cfg_data.m_view_type));

    m_view_scale_combo.AddString(CCommon::LoadText(IDS_LINEAR_SCALE));
    m_view_scale_combo.AddString(CCommon::LoadText(IDS_LOG_SCALE));
    m_view_scale_combo.SetCurSel(theApp.m_cfg_data.m_use_log_scale ? 1 : 0);

    //Show list data
    ShowListData();

    LayoutToolbar();

    CCommon::LoadMenuResource(m_menu, IDR_HISTORY_TRAFFIC_MENU);

	return TRUE;  // return TRUE unless you set the focus to a control
				  // Exception: OCX property pages should return FALSE
}


BOOL CHistoryTrafficListDlg::OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult)
{
	// TODO: Add specialized code here and/or call the base class

	LPNMHDR lpnmhdr = (LPNMHDR)lParam;
	if (lpnmhdr->code == NM_RCLICK)
	{
		CPoint point;
		GetCursorPos(&point);//Get cursor position
		m_history_list.ScreenToClient(&point);//Get list control coordinates in the window
		CWnd* pWnd = m_history_list.ChildWindowFromPoint(point);
		CHeaderCtrl* pHeader = m_history_list.GetHeaderCtrl();//Get the header control of the list view control
		CRect item_rect;
		pHeader->GetItemRect(4, item_rect);		//Get the rectangle of column 2 in the list header control; show context menu only when clicking column 4
		if (pWnd && (pWnd->GetSafeHwnd() == pHeader->GetSafeHwnd()) && item_rect.PtInRect(point))
		{
			HDHITTESTINFO info{};
			info.pt = point;
			pHeader->SendMessage(HDM_HITTEST, 0, (LPARAM)&info);
			CMenu * pMenu = m_menu.GetSubMenu(0);
			GetCursorPos(&point);
			pMenu->TrackPopupMenu(TPM_RIGHTBUTTON, point.x, point.y, this);
		}
	}
	return CTabDlg::OnNotify(wParam, lParam, pResult);
}


void CHistoryTrafficListDlg::OnInitMenu(CMenu* pMenu)
{
	CTabDlg::OnInitMenu(pMenu);

	// TODO: Add message handler code here
	if (theApp.m_cfg_data.m_use_log_scale)
		pMenu->CheckMenuRadioItem(ID_USE_LINEAR_SCALE, ID_USE_LOG_SCALE, ID_USE_LOG_SCALE, MF_BYCOMMAND | MF_CHECKED);
	else
		pMenu->CheckMenuRadioItem(ID_USE_LINEAR_SCALE, ID_USE_LOG_SCALE, ID_USE_LINEAR_SCALE, MF_BYCOMMAND | MF_CHECKED);
	CMenuIcon::ApplyBlueRadioMarks(pMenu->GetSafeHmenu(), ID_USE_LINEAR_SCALE, ID_USE_LOG_SCALE, false);
}


void CHistoryTrafficListDlg::OnUseLinearScale()
{
	// TODO: Add command handler code here
	theApp.m_cfg_data.m_use_log_scale = false;
	m_history_list.SetDrawItemRangInLogScale(theApp.m_cfg_data.m_use_log_scale);
}


void CHistoryTrafficListDlg::OnUseLogScale()
{
	// TODO: Add command handler code here
	theApp.m_cfg_data.m_use_log_scale = true;
	m_history_list.SetDrawItemRangInLogScale(theApp.m_cfg_data.m_use_log_scale);
}


void CHistoryTrafficListDlg::LayoutToolbar()
{
    if (!::IsWindow(m_hWnd) || !::IsWindow(m_view_type_combo.GetSafeHwnd()) || !::IsWindow(m_view_scale_combo.GetSafeHwnd())
        || !::IsWindow(m_history_list.GetSafeHwnd()))
        return;
    HWND hTypeLbl = ::GetWindow(m_view_type_combo.GetSafeHwnd(), GW_HWNDPREV);
    HWND hScaleLbl = ::GetWindow(m_view_scale_combo.GetSafeHwnd(), GW_HWNDPREV);
    if (!hTypeLbl || !hScaleLbl)
        return;

    auto S = [&](int v) { return theApp.DPI(v); };
    CRect rcT{}, rcTC{}, rcS{}, rcSC{}, rcList{};
    ::GetWindowRect(hTypeLbl, &rcT); ScreenToClient(&rcT);
    m_view_type_combo.GetWindowRect(&rcTC); ScreenToClient(&rcTC);
    ::GetWindowRect(hScaleLbl, &rcS); ScreenToClient(&rcS);
    m_view_scale_combo.GetWindowRect(&rcSC); ScreenToClient(&rcSC);
    m_history_list.GetWindowRect(&rcList); ScreenToClient(&rcList);

    int wTypeLbl = DarkMode::MeasureControlTextWidth(hTypeLbl) + S(8);
    int wScaleLbl = DarkMode::MeasureControlTextWidth(hScaleLbl) + S(8);
    int gap = S(6);
    int groupGap = S(14);
    int availCombos = rcList.right - rcList.left - wTypeLbl - wScaleLbl - 2 * gap - groupGap;
    int typeComboW = (std::max)(S(80), (std::min)(S(120), availCombos * 40 / 100));
    int scaleComboW = (std::max)(S(90), availCombos - typeComboW);
    if (scaleComboW > S(170)) scaleComboW = S(170);

    int x = rcList.left;
    ::SetWindowPos(hTypeLbl, nullptr, x, rcT.top, wTypeLbl, rcT.Height(), SWP_NOZORDER | SWP_NOACTIVATE);
    x += wTypeLbl + gap;
    m_view_type_combo.SetWindowPos(nullptr, x, rcTC.top, typeComboW, rcTC.Height(), SWP_NOZORDER | SWP_NOACTIVATE);
    x += typeComboW + groupGap;
    ::SetWindowPos(hScaleLbl, nullptr, x, rcS.top, wScaleLbl, rcS.Height(), SWP_NOZORDER | SWP_NOACTIVATE);
    x += wScaleLbl + gap;
    int remain = rcList.right - x;
    if (remain >= S(80))
        scaleComboW = (std::min)(scaleComboW, remain);
    m_view_scale_combo.SetWindowPos(nullptr, x, rcSC.top, scaleComboW, rcSC.Height(), SWP_NOZORDER | SWP_NOACTIVATE);
    ::InvalidateRect(hTypeLbl, nullptr, TRUE);
    ::InvalidateRect(hScaleLbl, nullptr, TRUE);
}

void CHistoryTrafficListDlg::OnSize(UINT nType, int cx, int cy)
{
    CTabDlg::OnSize(nType, cx, cy);

    // TODO: Add message handler code here
    if (nType != SIZE_MINIMIZED)
    {
        LayoutToolbar();
        std::vector<int> widths;
        if(CalculateColumeWidth(widths))
        {
            for (size_t i{}; i < widths.size(); i++)
            {
                m_history_list.SetColumnWidth(i, widths[i]);
            }
        }
    }
}


void CHistoryTrafficListDlg::OnCbnSelchangeViewTypeCombo()
{
    // TODO: Add control notification handler code here
    theApp.m_cfg_data.m_view_type = static_cast<HistoryTrafficViewType>(m_view_type_combo.GetCurSel());
    ShowListData();
}


void CHistoryTrafficListDlg::OnCbnSelchangeViewScaleCombo()
{
    // TODO: Add control notification handler code here
    theApp.m_cfg_data.m_use_log_scale = (m_view_scale_combo.GetCurSel() != 0);
    m_history_list.SetDrawItemRangInLogScale(theApp.m_cfg_data.m_use_log_scale);
}
