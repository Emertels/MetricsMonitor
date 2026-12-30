// DisplayTextSettingDlg.cpp: implementation file
//

#include "stdafx.h"
#include "TrafficMonitor.h"
#include "DisplayTextSettingDlg.h"
#include "TrafficMonitorDlg.h"
#include "SkinManager.h"
#include "DarkModeHelper.h"


// CDisplayTextSettingDlg dialog

IMPLEMENT_DYNAMIC(CDisplayTextSettingDlg, CBaseDialog)

CDisplayTextSettingDlg::CDisplayTextSettingDlg(const DispStrings& display_texts, bool main_window_text, CWnd* pParent /*=nullptr*/)
	: CBaseDialog(IDD_DISPLAY_TEXT_SETTINGS_DIALOG, pParent), m_display_texts(display_texts), m_main_window_text(main_window_text)
{

}

CDisplayTextSettingDlg::~CDisplayTextSettingDlg()
{
}

void CDisplayTextSettingDlg::DoDataExchange(CDataExchange* pDX)
{
    CBaseDialog::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_LIST1, m_list_ctrl);
}


CString CDisplayTextSettingDlg::GetDialogName() const
{
    return m_main_window_text ? _T("DisplayTextSettingDlg_Main") : _T("DisplayTextSettingDlg_Taskbar");
}

BEGIN_MESSAGE_MAP(CDisplayTextSettingDlg, CBaseDialog)
    ON_BN_CLICKED(IDC_RESTORE_DEFAULT_BUTTON, &CDisplayTextSettingDlg::OnBnClickedRestoreDefaultButton)
    ON_COMMAND(ID_RESTORE_DEFAULT, &CDisplayTextSettingDlg::OnRestoreDefault)
    ON_NOTIFY(NM_RCLICK, IDC_LIST1, &CDisplayTextSettingDlg::OnNMRClickList1)
    ON_WM_INITMENU()
    ON_WM_SIZE()
    ON_NOTIFY(NM_CLICK, IDC_LIST1, &CDisplayTextSettingDlg::OnNMClickList1)
END_MESSAGE_MAP()


// CDisplayTextSettingDlg message handlers


BOOL CDisplayTextSettingDlg::OnInitDialog()
{
    CBaseDialog::OnInitDialog();

    // TODO:  Add extra initialization here

    SetIcon(DarkMode::CreateMonochromeMenuIcon(7, theApp.DPI(16)), FALSE);		// Set small icon

    //Initialize list control
    CRect rect;
    m_list_ctrl.GetClientRect(rect);
    m_list_ctrl.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_LABELTIP);
    int width0, width1;
    width0 = rect.Width() / 2;
    width1 = rect.Width() - width0 - theApp.DPI(20) - 1;
    m_list_ctrl.InsertColumn(0, CCommon::LoadText(IDS_ITEM), LVCFMT_LEFT, width0);		//Insert column 0
    m_list_ctrl.InsertColumn(1, CCommon::LoadText(IDS_VALUE), LVCFMT_LEFT, width1);		//Insert column 1

    //If this is the main window, clear rows not present in the current skin
    if (m_main_window_text)
    {
        std::set<CommonDisplayItem> all_skin_items;
        CTrafficMonitorDlg::Instance()->GetCurSkin().GetSkinDisplayItems(all_skin_items);

        DispStrings temp = m_display_texts;
        m_display_texts = DispStrings();
        for (const auto& display_item : all_skin_items)
        {
            m_display_texts.Get(display_item) = temp.GetConst(display_item);
        }
    }

    //Insert row into the list (matching canonical/taskbar order for 3-window parity)
    PopulateList(nullptr);

    m_list_ctrl.SetEditColMethod(CListCtrlEx::EC_SPECIFIED);        //Set list editable
    m_list_ctrl.SetEditableCol({ 1 });                              //Set editable columns
    m_list_ctrl.SetEditDoneCallback([this]() { ApplyLive(); });

    // Live auto-apply when modeless: hide OK button and rename Cancel to Close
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

    CCommon::LoadMenuResource(m_menu, IDR_DISPLAY_ITEM_CONTEXT_MENU); //Load context menu
    AutoFitHeightAndColumns();

    return TRUE;  // return TRUE unless you set the focus to a control
                  // Exception: OCX property pages should return FALSE
}

void CDisplayTextSettingDlg::PopulateList(const std::vector<int>* override_order)
{
    bool hasSelected = false;
    CommonDisplayItem selectedItem{};
    if (m_item_selected >= 0 && m_item_selected < static_cast<int>(m_ordered_items.size()))
    {
        hasSelected = true;
        selectedItem = m_ordered_items[m_item_selected];
    }

    m_list_ctrl.SetRedraw(FALSE);
    m_list_ctrl.DeleteAllItems();
    m_ordered_items.clear();

    CTaskbarItemOrderHelper orderHelper(false);
    orderHelper.Init();
    orderHelper.SetOrder(override_order ? *override_order : theApp.m_taskbar_data.item_order.GetItemOrderConst());
    std::vector<CommonDisplayItem> ordered = orderHelper.GetAllDisplayItemsWithOrder();

    auto& allMap = m_display_texts.GetAllItems();
    for (const auto& item : ordered)
    {
        auto it = allMap.find(item);
        if (it == allMap.end())
            continue;
        CString item_name = item.GetItemName();
        if (!item_name.IsEmpty())
        {
            int index = m_list_ctrl.GetItemCount();
            m_ordered_items.push_back(item);
            m_list_ctrl.InsertItem(index, item_name);
            m_list_ctrl.SetItemText(index, 1, it->second.c_str());
            m_list_ctrl.SetItemData(index, static_cast<DWORD_PTR>(index));
        }
    }
    // Safety fallback for any remaining items not present in orderHelper
    for (auto it = allMap.begin(); it != allMap.end(); ++it)
    {
        if (std::find(m_ordered_items.begin(), m_ordered_items.end(), it->first) != m_ordered_items.end())
            continue;
        CString item_name = it->first.GetItemName();
        if (!item_name.IsEmpty())
        {
            int index = m_list_ctrl.GetItemCount();
            m_ordered_items.push_back(it->first);
            m_list_ctrl.InsertItem(index, item_name);
            m_list_ctrl.SetItemText(index, 1, it->second.c_str());
            m_list_ctrl.SetItemData(index, static_cast<DWORD_PTR>(index));
        }
    }

    m_item_selected = -1;
    if (hasSelected)
    {
        for (int i = 0; i < static_cast<int>(m_ordered_items.size()); ++i)
        {
            if (m_ordered_items[i] == selectedItem)
            {
                m_list_ctrl.SetItemState(i, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
                m_item_selected = i;
                break;
            }
        }
    }

    m_list_ctrl.SetRedraw(TRUE);
    m_list_ctrl.Invalidate(FALSE);
}

void CDisplayTextSettingDlg::SaveListTextsToMap()
{
    int item_count = m_list_ctrl.GetItemCount();
    for (int i{}; i < item_count; i++)
    {
        CommonDisplayItem display_item = GetDisplayItem(i);
        m_display_texts.Get(display_item) = m_list_ctrl.GetItemText(i, 1).GetString();
    }
}

void CDisplayTextSettingDlg::ReloadOrder(const std::vector<int>& item_order)
{
    if (m_main_window_text || !::IsWindow(m_list_ctrl.GetSafeHwnd()))
        return;
    m_list_ctrl.EndEdit();
    SaveListTextsToMap();
    PopulateList(&item_order);
}

CommonDisplayItem CDisplayTextSettingDlg::GetDisplayItem(int row)
{
    if (row >= 0 && row < static_cast<int>(m_ordered_items.size()))
        return m_ordered_items[row];
    return CommonDisplayItem();
}

void CDisplayTextSettingDlg::UpdateListColumns()
{
    if (!::IsWindow(m_list_ctrl.GetSafeHwnd()))
        return;
    CRect rect{};
    m_list_ctrl.GetClientRect(&rect);
    if (rect.Width() <= 40)
        return;
    int width0 = rect.Width() / 2;
    int width1 = rect.Width() - width0 - 1;
    m_list_ctrl.SetColumnWidth(0, width0);
    m_list_ctrl.SetColumnWidth(1, width1);
}

void CDisplayTextSettingDlg::LayoutControls()
{
    if (!::IsWindow(m_hWnd) || !::IsWindow(m_list_ctrl.GetSafeHwnd()))
        return;
    CRect rcClient{};
    GetClientRect(&rcClient);
    int padL = theApp.DPI(12), padR = theApp.DPI(12), padT = theApp.DPI(12), padB = theApp.DPI(12);
    CWnd* pCancel = GetDlgItem(IDCANCEL);
    CWnd* pOk = GetDlgItem(IDOK);
    CWnd* pRest = GetDlgItem(IDC_RESTORE_DEFAULT_BUTTON);
    int footerH = pCancel ? GetControlRect(pCancel).Height() : theApp.DPI(26);
    int footerY = rcClient.bottom - padB - footerH;
    int listW = (std::max)(theApp.DPI(160), rcClient.Width() - padL - padR);
    int listH = (std::max)(theApp.DPI(100), footerY - theApp.DPI(10) - padT);
    m_list_ctrl.SetWindowPos(nullptr, padL, padT, listW, listH, SWP_NOZORDER | SWP_NOACTIVATE);
    if (pRest)
    {
        int restW = (std::max)(theApp.DPI(96), DarkMode::MeasureControlTextWidth(pRest->GetSafeHwnd()) + theApp.DPI(24));
        pRest->SetWindowPos(nullptr, padL, footerY, restW, footerH, SWP_NOZORDER | SWP_NOACTIVATE);
    }
    if (pCancel)
    {
        int cancelW = (std::max)(theApp.DPI(76), DarkMode::MeasureControlTextWidth(pCancel->GetSafeHwnd()) + theApp.DPI(28));
        int cancelX = rcClient.right - padR - cancelW;
        pCancel->SetWindowPos(nullptr, cancelX, footerY, cancelW, footerH, SWP_NOZORDER | SWP_NOACTIVATE);
        if (pOk && !IsModeless())
        {
            CRect rcO = GetControlRect(pOk);
            int okX = cancelX - theApp.DPI(8) - rcO.Width();
            pOk->SetWindowPos(nullptr, okX, footerY, rcO.Width(), footerH, SWP_NOZORDER | SWP_NOACTIVATE);
        }
    }
    UpdateListColumns();
}

void CDisplayTextSettingDlg::AutoFitHeightAndColumns()
{
    // Exact mathematical parity with "Displayed metrics" window + centered on active monitor
    DarkMode::ApplyPairedMetricsWindowSizeAndCenter(m_hWnd, 13, theApp.DPI(22));
    LayoutControls();
}

void CDisplayTextSettingDlg::OnSize(UINT nType, int cx, int cy)
{
    CBaseDialog::OnSize(nType, cx, cy);
    if (nType != SIZE_MINIMIZED)
        LayoutControls();
}

void CDisplayTextSettingDlg::ApplyLive()
{
    if (!IsModeless() || !m_apply_cb)
        return;
    int item_count = m_list_ctrl.GetItemCount();
    for (int i{}; i < item_count; i++)
    {
        CommonDisplayItem display_item = GetDisplayItem(i);
        m_display_texts.Get(display_item) = m_list_ctrl.GetItemText(i, 1).GetString();
    }
    m_apply_cb(m_display_texts);
}

void CDisplayTextSettingDlg::OnOK()
{
    // TODO: Add specialized code here and/or call the base class
    m_list_ctrl.EndEdit();
    int item_count = m_list_ctrl.GetItemCount();
    for (int i{}; i < item_count; i++)
    {
        CommonDisplayItem display_item = GetDisplayItem(i);
        m_display_texts.Get(display_item) = m_list_ctrl.GetItemText(i, 1).GetString();
    }
    if (IsModeless() && m_apply_cb)
        m_apply_cb(m_display_texts);

    CBaseDialog::OnOK();
}

void CDisplayTextSettingDlg::OnCancel()
{
    m_list_ctrl.EndEdit();
    CBaseDialog::OnCancel();
}



void CDisplayTextSettingDlg::OnBnClickedRestoreDefaultButton()
{
    // TODO: Add control notification handler code here
    m_list_ctrl.EndEdit();
    int item_count = m_list_ctrl.GetItemCount();
    CTrafficMonitorDlg* pMainWnd = CTrafficMonitorDlg::Instance();
    if (m_main_window_text && pMainWnd != nullptr)
    {
        //When restoring default display text for the main window, retrieve it from the skin
        SkinSettingData skin_setting_data;
        CSkinManager::SkinSettingDataFronSkin(skin_setting_data, pMainWnd->GetCurSkin());
        for (int i{}; i < item_count; i++)
        {
            CommonDisplayItem display_item = GetDisplayItem(i);
            std::wstring default_text = skin_setting_data.disp_str.GetConst(display_item);
            m_list_ctrl.SetItemText(i, 1, default_text.c_str());
        }
    }
    else
    {
        for (int i{}; i < item_count; i++)
        {
            CommonDisplayItem display_item = GetDisplayItem(i);
            std::wstring default_text = display_item.DefaultString(m_main_window_text);
            m_list_ctrl.SetItemText(i, 1, default_text.c_str());
        }
    }
    ApplyLive();
}

void CDisplayTextSettingDlg::OnRestoreDefault()
{
    if (m_item_selected >= 0)
    {
        m_list_ctrl.EndEdit();
        CTrafficMonitorDlg* pMainWnd = CTrafficMonitorDlg::Instance();
        if (m_main_window_text && pMainWnd != nullptr)
        {
            //When restoring default display text for the main window, retrieve it from the skin
            SkinSettingData skin_setting_data;
            CSkinManager::SkinSettingDataFronSkin(skin_setting_data, pMainWnd->GetCurSkin());
            CommonDisplayItem display_item = GetDisplayItem(m_item_selected);
            std::wstring default_text = skin_setting_data.disp_str.GetConst(display_item);
            m_list_ctrl.SetItemText(m_item_selected, 1, default_text.c_str());
        }
        else
        {
            CommonDisplayItem display_item = GetDisplayItem(m_item_selected);
            std::wstring default_text = display_item.DefaultString(m_main_window_text);
            m_list_ctrl.SetItemText(m_item_selected, 1, default_text.c_str());
        }
        ApplyLive();
    }
}

void CDisplayTextSettingDlg::OnNMRClickList1(NMHDR* pNMHDR, LRESULT* pResult)
{
    LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
    m_item_selected = pNMItemActivate->iItem;
    //Show context menu
    CMenu* pContextMenu = m_menu.GetSubMenu(0);	//Get first popup menu
    CPoint point1;	//Define a position used to determine cursor location
    GetCursorPos(&point1);	//Get current cursor position so the menu can follow the cursor
    pContextMenu->TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, point1.x, point1.y, this); //Display popup menu at the specified position

    *pResult = 0;
}

void CDisplayTextSettingDlg::OnInitMenu(CMenu* pMenu)
{
    CBaseDialog::OnInitMenu(pMenu);

    bool selected_enable{ m_item_selected >= 0 };
    pMenu->EnableMenuItem(ID_RESTORE_DEFAULT, MF_BYCOMMAND | (selected_enable ? MF_ENABLED : MF_GRAYED));
}

void CDisplayTextSettingDlg::OnNMClickList1(NMHDR* pNMHDR, LRESULT* pResult)
{
    LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
    m_item_selected = pNMItemActivate->iItem;
    if (!m_main_window_text && m_item_selected >= 0 && m_item_selected < static_cast<int>(m_ordered_items.size()))
        CTrafficMonitorDlg::HighlightTaskbarMetricColor(m_ordered_items[m_item_selected]);
    *pResult = 0;
}
