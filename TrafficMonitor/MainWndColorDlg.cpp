// MainWndColorDlg.cpp : implementation file
//

#include "stdafx.h"
#include "TrafficMonitor.h"
#include "MainWndColorDlg.h"
#include "afxdialogex.h"
#include "CMFCColorDialogEx.h"
#include "TrafficMonitorDlg.h"
#include "DarkModeHelper.h"


// CMainWndColorDlg dialog

IMPLEMENT_DYNAMIC(CMainWndColorDlg, CBaseDialog)

CMainWndColorDlg::CMainWndColorDlg(const std::map<CommonDisplayItem, COLORREF>& colors, CWnd* pParent /*=NULL*/)
	: CBaseDialog(IDD_MAIN_COLOR_DIALOG, pParent), m_colors(colors)
{
}

CMainWndColorDlg::~CMainWndColorDlg()
{
}

CString CMainWndColorDlg::GetDialogName() const
{
    return _T("MainWndColorDlg");
}

void CMainWndColorDlg::DoDataExchange(CDataExchange* pDX)
{
    CBaseDialog::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_LIST1, m_list_ctrl);
}


BEGIN_MESSAGE_MAP(CMainWndColorDlg, CBaseDialog)
    ON_BN_CLICKED(IDC_RESTORE_DEFAULT_BUTTON, &CMainWndColorDlg::OnBnClickedRestoreDefaultButton)
    ON_NOTIFY(NM_CLICK, IDC_LIST1, &CMainWndColorDlg::OnNMClickList1)
END_MESSAGE_MAP()


// CMainWndColorDlg message handlers


BOOL CMainWndColorDlg::OnInitDialog()
{
	CBaseDialog::OnInitDialog();

	// TODO:  Add extra initialization here

    SetIcon(theApp.GetMenuIcon(IDI_MAIN_WINDOW), FALSE);		// Set small icon

    //Initialize list control
    CRect rect;
    m_list_ctrl.GetClientRect(rect);
    m_list_ctrl.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_LABELTIP);
    int width0, width1;
    width0 = rect.Width() * 2 / 3;
    width1 = rect.Width() - width0 - theApp.DPI(20) - 1;
    m_list_ctrl.InsertColumn(0, CCommon::LoadText(IDS_ITEM), LVCFMT_LEFT, width0);		//Insert column 0
    m_list_ctrl.InsertColumn(1, CCommon::LoadText(IDS_COLOR), LVCFMT_LEFT, width1);		//Insert column 1
    m_list_ctrl.SetDrawItemRangMargin(theApp.DPI(2));

    std::set<CommonDisplayItem> all_skin_items;
    CTrafficMonitorDlg::Instance()->GetCurSkin().GetSkinDisplayItems(all_skin_items);

    //Insert row into the list (defaulting missing items to pure white)
    m_ordered_items.clear();
    for (const auto& item : all_skin_items)
    {
        CString item_name = item.GetItemName();
        if (!item_name.IsEmpty())
        {
            int index = m_list_ctrl.GetItemCount();
            m_ordered_items.push_back(item);
            COLORREF clr = (m_colors.count(item) > 0) ? m_colors[item] : RGB(255, 255, 255);
            m_colors[item] = clr;
            m_list_ctrl.InsertItem(index, item_name);
            m_list_ctrl.SetItemColor(index, 1, clr);
            m_list_ctrl.SetItemData(index, static_cast<DWORD_PTR>(index));
        }
    }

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

    // Create "Restore Default" button bottom-left (resets all main window item colors to white)
    if (!m_restore_btn.GetSafeHwnd())
    {
        std::wstring rstTxt = theApp.m_str_table.LoadText(L"TXT_RESTORE_DEFAULT_BUTTON");
        if (rstTxt.empty()) rstTxt = theApp.m_str_table.LoadText(L"IDS_RESTORE_DEFAULT");
        if (rstTxt.empty()) rstTxt = L"Restaurar padrão";
        m_restore_btn.Create(rstTxt.c_str(), WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
            CRect(0, 0, 100, 26), this, IDC_RESTORE_DEFAULT_BUTTON);
        if (CFont* pFont = GetFont())
            m_restore_btn.SetFont(pFont);
        DarkMode::ApplyToControl(m_restore_btn.GetSafeHwnd());
        CRect rcList{}, rcCancel{};
        m_list_ctrl.GetWindowRect(&rcList); ScreenToClient(&rcList);
        if (CWnd* pCancel = GetDlgItem(IDCANCEL))
        {
            pCancel->GetWindowRect(&rcCancel); ScreenToClient(&rcCancel);
            int restW = (std::max)(theApp.DPI(96), DarkMode::MeasureControlTextWidth(m_restore_btn.GetSafeHwnd()) + theApp.DPI(24));
            m_restore_btn.SetWindowPos(nullptr, rcList.left, rcCancel.top, restW, rcCancel.Height(), SWP_NOZORDER | SWP_NOACTIVATE);
        }
    }

	return TRUE;  // return TRUE unless you set the focus to a control
				  // Exception: OCX property pages should return FALSE
}

void CMainWndColorDlg::ReloadColors(const std::map<CommonDisplayItem, COLORREF>& colors)
{
    m_colors = colors;
    for (int i = 0; i < static_cast<int>(m_ordered_items.size()); ++i)
    {
        COLORREF clr = (m_colors.count(m_ordered_items[i]) > 0) ? m_colors[m_ordered_items[i]] : RGB(255, 255, 255);
        m_list_ctrl.SetItemColor(i, 1, clr);
    }
    if (::IsWindow(m_list_ctrl.GetSafeHwnd()))
    {
        m_list_ctrl.Invalidate(FALSE);
        m_list_ctrl.UpdateWindow();
    }
}

void CMainWndColorDlg::OnBnClickedRestoreDefaultButton()
{
    constexpr COLORREF kWhite = RGB(255, 255, 255);
    for (auto& kv : m_colors)
        kv.second = kWhite;
    for (int i = 0; i < static_cast<int>(m_ordered_items.size()); ++i)
    {
        m_colors[m_ordered_items[i]] = kWhite;
        m_list_ctrl.SetItemColor(i, 1, kWhite);
    }
    m_list_ctrl.Invalidate(FALSE);
    m_list_ctrl.UpdateWindow();
    if (IsModeless() && m_apply_cb)
        m_apply_cb(m_colors);
}



void CMainWndColorDlg::PickColorAt(int index, int col)
{
    if (m_picking_color)
        return;
    if (index < 0 || index >= static_cast<int>(m_ordered_items.size()) || col != 1)
        return;
    CommonDisplayItem item = m_ordered_items[index];

    m_picking_color = true;
    COLORREF color = m_list_ctrl.GetItemColor(index, 1);
    CMFCColorDialogEx colorDlg(color, 0, this);
    if (colorDlg.DoModal() == IDOK)
    {
        color = colorDlg.GetColor();
        m_list_ctrl.SetItemColor(index, 1, color);
        m_list_ctrl.RedrawItems(index, index);
        m_list_ctrl.UpdateWindow();
        m_colors[item] = color;
        if (IsModeless() && m_apply_cb)
            m_apply_cb(m_colors);
    }
    m_picking_color = false;
}

void CMainWndColorDlg::OnNMClickList1(NMHDR *pNMHDR, LRESULT *pResult)
{
    LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
    int index = pNMItemActivate->iItem;
    int col = pNMItemActivate->iSubItem;
    if (index < 0)
    {
        LVHITTESTINFO hit{};
        hit.pt = pNMItemActivate->ptAction;
        m_list_ctrl.SubItemHitTest(&hit);
        index = hit.iItem;
        col = hit.iSubItem;
    }
    PickColorAt(index, col);
    *pResult = 0;
}

void CMainWndColorDlg::OnNMDblclkList1(NMHDR *pNMHDR, LRESULT *pResult)
{
    OnNMClickList1(pNMHDR, pResult);
}
