// DisplayTextSettingDlg.cpp: implementation file
//

#include "stdafx.h"
#include "MetricsMonitor.h"
#include "DisplayTextSettingDlg.h"
#include "MetricsMonitorDlg.h"
#include "SkinManager.h"
#include "DarkModeHelper.h"
#include "LocalizedExtras.h"

namespace
{
    constexpr UINT IDC_TXT_ABBREV_CHECK = 0x7743;
}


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
    ON_BN_CLICKED(IDC_TXT_ABBREV_CHECK, &CDisplayTextSettingDlg::OnBnClickedAbbreviateCheck)
    ON_COMMAND(ID_RESTORE_DEFAULT, &CDisplayTextSettingDlg::OnRestoreDefault)
    ON_NOTIFY(NM_RCLICK, IDC_LIST1, &CDisplayTextSettingDlg::OnNMRClickList1)
    ON_WM_INITMENU()
    ON_WM_SIZE()
    ON_WM_TIMER()
    ON_WM_DESTROY()
    ON_NOTIFY(NM_CLICK, IDC_LIST1, &CDisplayTextSettingDlg::OnNMClickList1)
    ON_NOTIFY(NM_CUSTOMDRAW, IDC_LIST1, &CDisplayTextSettingDlg::OnListCustomDraw)
END_MESSAGE_MAP()


// CDisplayTextSettingDlg message handlers


BOOL CDisplayTextSettingDlg::OnInitDialog()
{
    CBaseDialog::OnInitDialog();

    // TODO:  Add extra initialization here

    SetIcon(DarkMode::CreateMonochromeMenuIcon(7, theApp.DPI(16)), FALSE);		// Set small icon
    SetWindowTextW(LocalizedExtras::GetMetricTextsTitle(m_main_window_text));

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
        CMetricsMonitorDlg::Instance()->GetCurSkin().GetSkinDisplayItems(all_skin_items);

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

    // Create localized "Abbreviate" checkbox beside Restore Default (both Taskbar and Desktop Widget)
    m_chk_abbreviate.Create(LocalizedExtras::GetAbbreviateShortLabel(),
        WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_AUTOCHECKBOX,
        CRect(0, 0, 90, 20), this, IDC_TXT_ABBREV_CHECK);
    if (CFont* pF = GetFont())
        m_chk_abbreviate.SetFont(pF);
    bool initAbbrev = m_main_window_text
        ? theApp.m_general_data.abbreviate_metric_names
        : theApp.m_general_data.abbreviate_taskbar_metric_names;
    m_chk_abbreviate.SetCheck(initAbbrev ? BST_CHECKED : BST_UNCHECKED);
    DarkMode::ApplyToControl(m_chk_abbreviate.GetSafeHwnd());

    // Create centered accent-blue quick-tip label directly below the list box
    if (!m_tip_label.GetSafeHwnd())
    {
        m_tip_label.Create(LocalizedExtras::GetMetricTextsTip(),
            WS_CHILD | WS_VISIBLE | SS_CENTER,
            CRect(0, 0, 100, 28), this, 0x77E2);
        if (CFont* pFont = GetFont())
            m_tip_label.SetFont(pFont);
        DarkMode::ApplyBlueTipLabel(m_tip_label.GetSafeHwnd());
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

    std::vector<CommonDisplayItem> ordered;
    if (m_main_window_text)
    {
        static const DisplayItem kWidgetOrder[] = {
            TDI_UP, TDI_DOWN, TDI_TOTAL_SPEED, TDI_TODAY_TRAFFIC,
            TDI_CPU, TDI_GPU_USAGE, TDI_MEMORY, TDI_HDD_USAGE,
            TDI_CPU_TEMP, TDI_GPU_TEMP, TDI_MAIN_BOARD_TEMP, TDI_HDD_TEMP, TDI_CPU_FREQ
        };
        for (DisplayItem di : kWidgetOrder)
            ordered.emplace_back(di);
    }
    else
    {
        CTaskbarItemOrderHelper orderHelper(false);
        orderHelper.Init();
        orderHelper.SetOrder(override_order ? *override_order : theApp.m_taskbar_data.item_order.GetItemOrderConst());
        ordered = orderHelper.GetAllDisplayItemsWithOrder();
    }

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
    int width1 = rect.Width() - width0;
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
    int footerH = theApp.DPI(26);
    int footerY = rcClient.bottom - padB - footerH;
    int listW = (std::max)(theApp.DPI(160), rcClient.Width() - padL - padR);
    int maxListH = (std::max)(theApp.DPI(80), footerY - theApp.DPI(38) - padT);
    int rowCount = m_main_window_text ? (std::max)(5, m_list_ctrl.GetItemCount()) : (std::max)(13, m_list_ctrl.GetItemCount());
    int tightListH = DarkMode::MeasureListViewTightHeight(m_list_ctrl.GetSafeHwnd(), rowCount);
    int listH = (std::min)(maxListH, tightListH);
    m_list_ctrl.SetWindowPos(nullptr, padL, padT, listW, listH, SWP_NOZORDER | SWP_NOACTIVATE);
    if (m_tip_label.GetSafeHwnd())
    {
        int tipTop = padT + listH + theApp.DPI(4);
        int tipH = (std::max)(theApp.DPI(20), footerY - theApp.DPI(4) - tipTop);
        m_tip_label.SetWindowPos(nullptr, padL, tipTop, listW, tipH, SWP_NOZORDER | SWP_NOACTIVATE);
        m_tip_label.Invalidate(FALSE);
    }
    if (pRest)
    {
        int restW = (std::max)(theApp.DPI(96), DarkMode::MeasureControlTextWidth(pRest->GetSafeHwnd()) + theApp.DPI(24));
        pRest->SetWindowPos(nullptr, padL, footerY, restW, footerH, SWP_NOZORDER | SWP_NOACTIVATE);
        if (m_chk_abbreviate.GetSafeHwnd())
        {
            int chkW = (std::max)(theApp.DPI(64), DarkMode::MeasureControlTextWidth(m_chk_abbreviate.GetSafeHwnd()) + theApp.DPI(26));
            int chkH = theApp.DPI(20);
            int chkY = footerY + (footerH - chkH) / 2;
            m_chk_abbreviate.SetWindowPos(nullptr, padL + restW + theApp.DPI(14), chkY, chkW, chkH, SWP_NOZORDER | SWP_NOACTIVATE);
        }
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
    // Size Desktop Widget compactly to its skin item count, Taskbar paired to 13 (matching all 3 sibling dialogs)
    int rows = m_main_window_text ? (std::max)(5, m_list_ctrl.GetItemCount()) : 13;
    int dpi = static_cast<int>(::GetDpiForWindow(m_hWnd));
    if (dpi <= 0) dpi = 96;
    SetMinSize(260, 180);
    SIZE sz = CMetricsMonitorDlg::ApplyPairedMetricDialogSize(m_hWnd, m_main_window_text, rows);
    if (sz.cx > 0 && sz.cy > 0)
        SetMinSize(::MulDiv(sz.cx, 96, dpi), ::MulDiv(sz.cy, 96, dpi));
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
    CMetricsMonitorDlg* pMainWnd = CMetricsMonitorDlg::Instance();
    if (m_main_window_text && pMainWnd != nullptr)
    {
        theApp.m_general_data.abbreviate_metric_names = true;
        if (m_chk_abbreviate.GetSafeHwnd())
            m_chk_abbreviate.SetCheck(BST_CHECKED);
        //Restore default skin labels then apply compact abbreviated names as the new default
        SkinSettingData skin_setting_data;
        CSkinManager::SkinSettingDataFronSkin(skin_setting_data, pMainWnd->GetCurSkin());
        for (int i{}; i < item_count; i++)
        {
            CommonDisplayItem display_item = GetDisplayItem(i);
            std::wstring default_text = skin_setting_data.disp_str.GetConst(display_item);
            m_list_ctrl.SetItemText(i, 1, default_text.c_str());
        }
        pMainWnd->ApplyMetricLabelMode(false);
        for (int i{}; i < item_count; i++)
        {
            CommonDisplayItem display_item = GetDisplayItem(i);
            if (!display_item.IsPlugin())
            {
                DisplayItem di = display_item.ItemType();
                if (di == TDI_MEMORY || di == TDI_HDD_TEMP || di == TDI_HDD_USAGE || di == TDI_MAIN_BOARD_TEMP)
                    m_list_ctrl.SetItemText(i, 1, LocalizedExtras::GetShortMetricLabel(di).c_str());
            }
        }
    }
    else
    {
        theApp.m_general_data.abbreviate_taskbar_metric_names = true;
        if (m_chk_abbreviate.GetSafeHwnd())
            m_chk_abbreviate.SetCheck(BST_CHECKED);
        for (int i{}; i < item_count; i++)
        {
            CommonDisplayItem display_item = GetDisplayItem(i);
            std::wstring default_text = display_item.DefaultString(m_main_window_text);
            if (!display_item.IsPlugin())
            {
                DisplayItem di = display_item.ItemType();
                if (di == TDI_TODAY_TRAFFIC || di == TDI_MEMORY || di == TDI_HDD_USAGE || di == TDI_HDD_TEMP || di == TDI_MAIN_BOARD_TEMP || di == TDI_CPU_FREQ)
                    default_text = LocalizedExtras::GetShortMetricLabel(di);
            }
            m_list_ctrl.SetItemText(i, 1, default_text.c_str());
        }
    }
    ApplyLive();
}

void CDisplayTextSettingDlg::OnBnClickedAbbreviateCheck()
{
    if (!m_chk_abbreviate.GetSafeHwnd())
        return;
    m_list_ctrl.EndEdit();
    const bool abbrev = (m_chk_abbreviate.GetCheck() == BST_CHECKED);

    if (m_main_window_text)
    {
        theApp.m_general_data.abbreviate_metric_names = abbrev;
        if (CMetricsMonitorDlg* pMain = CMetricsMonitorDlg::Instance())
            pMain->ApplyMetricLabelMode(false);
        int item_count = m_list_ctrl.GetItemCount();
        for (int i = 0; i < item_count; ++i)
        {
            CommonDisplayItem ci = GetDisplayItem(i);
            std::wstring nextLabel = theApp.m_main_wnd_data.disp_str.GetConst(ci);
            m_display_texts.Get(ci) = nextLabel;
            m_list_ctrl.SetItemText(i, 1, nextLabel.c_str());
        }
        ApplyLive();
        theApp.SaveConfig();
        return;
    }

    theApp.m_general_data.abbreviate_taskbar_metric_names = abbrev;

    int item_count = m_list_ctrl.GetItemCount();
    for (int i = 0; i < item_count; ++i)
    {
        CommonDisplayItem ci = GetDisplayItem(i);
        if (ci.IsPlugin())
            continue;
        DisplayItem di = ci.ItemType();
        if (di == TDI_TODAY_TRAFFIC || di == TDI_MEMORY || di == TDI_HDD_USAGE
            || di == TDI_HDD_TEMP || di == TDI_MAIN_BOARD_TEMP || di == TDI_CPU_FREQ)
        {
            std::wstring nextLabel = abbrev
                ? LocalizedExtras::GetShortMetricLabel(di)
                : ci.DefaultString(false);
            m_list_ctrl.SetItemText(i, 1, nextLabel.c_str());
        }
    }
    ApplyLive();
    theApp.SaveConfig();
}

void CDisplayTextSettingDlg::OnRestoreDefault()
{
    if (m_item_selected >= 0)
    {
        m_list_ctrl.EndEdit();
        CMetricsMonitorDlg* pMainWnd = CMetricsMonitorDlg::Instance();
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
    if (m_item_selected >= 0 && m_item_selected < static_cast<int>(m_ordered_items.size()))
    {
        if (m_main_window_text)
            CMetricsMonitorDlg::HighlightWidgetMetricRow(m_ordered_items[m_item_selected], m_hWnd);
        else
            CMetricsMonitorDlg::HighlightTaskbarMetricRow(m_ordered_items[m_item_selected], m_hWnd);
    }
    *pResult = 0;
}

namespace
{
    constexpr UINT_PTR TIMER_TXT_FLASH_ROW = 0x7741;
}

void CDisplayTextSettingDlg::FlashItem(CommonDisplayItem item)
{
    if (!::IsWindow(m_hWnd) || !::IsWindow(m_list_ctrl.GetSafeHwnd()))
        return;
    int targetRow = -1;
    for (int i = 0; i < static_cast<int>(m_ordered_items.size()); ++i)
    {
        if (m_ordered_items[i] == item)
        {
            targetRow = i;
            break;
        }
    }
    if (targetRow < 0)
        return;
    int prev = m_flash_row;
    m_list_ctrl.EnsureVisible(targetRow, FALSE);
    m_flash_row = targetRow;
    m_flash_ticks = 6; // 3 crisp blue highlight pulses (~660 ms)
    m_flash_on = true;
    if (prev >= 0 && prev != targetRow)
        m_list_ctrl.RedrawItems(prev, prev);
    m_list_ctrl.RedrawItems(targetRow, targetRow);
    m_list_ctrl.UpdateWindow();
    KillTimer(TIMER_TXT_FLASH_ROW);
    SetTimer(TIMER_TXT_FLASH_ROW, 110, nullptr);
}

void CDisplayTextSettingDlg::OnTimer(UINT_PTR nIDEvent)
{
    if (nIDEvent == TIMER_TXT_FLASH_ROW)
    {
        m_flash_ticks--;
        if (m_flash_ticks <= 0)
        {
            KillTimer(TIMER_TXT_FLASH_ROW);
            int prev = m_flash_row;
            m_flash_on = false;
            m_flash_row = -1;
            if (prev >= 0 && ::IsWindow(m_list_ctrl.GetSafeHwnd()))
                m_list_ctrl.RedrawItems(prev, prev);
        }
        else
        {
            m_flash_on = ((m_flash_ticks % 2) == 0);
            if (m_flash_row >= 0 && ::IsWindow(m_list_ctrl.GetSafeHwnd()))
                m_list_ctrl.RedrawItems(m_flash_row, m_flash_row);
        }
        return;
    }
    CBaseDialog::OnTimer(nIDEvent);
}

void CDisplayTextSettingDlg::OnDestroy()
{
    KillTimer(TIMER_TXT_FLASH_ROW);
    CBaseDialog::OnDestroy();
}

void CDisplayTextSettingDlg::OnListCustomDraw(NMHDR* pNMHDR, LRESULT* pResult)
{
    auto* lplvcd = reinterpret_cast<LPNMLVCUSTOMDRAW>(pNMHDR);
    *pResult = CDRF_DODEFAULT;
    if (lplvcd->nmcd.dwDrawStage == CDDS_PREPAINT)
    {
        *pResult = CDRF_NOTIFYITEMDRAW;
    }
    else if (lplvcd->nmcd.dwDrawStage == CDDS_ITEMPREPAINT)
    {
        if (m_flash_on && static_cast<int>(lplvcd->nmcd.dwItemSpec) == m_flash_row)
        {
            lplvcd->clrTextBk = RGB(34, 92, 130);
            lplvcd->clrText = RGB(255, 255, 255);
            *pResult = CDRF_NEWFONT | CDRF_NOTIFYPOSTPAINT;
        }
        else
        {
            *pResult = CDRF_NOTIFYPOSTPAINT;
        }
    }
    else if (lplvcd->nmcd.dwDrawStage == CDDS_ITEMPOSTPAINT)
    {
        int row = static_cast<int>(lplvcd->nmcd.dwItemSpec);
        if (row >= 0 && row < static_cast<int>(m_ordered_items.size()))
        {
            bool isFlashing = (m_flash_on && row == m_flash_row);
            bool isActive = m_main_window_text
                ? CMetricsMonitorDlg::IsWidgetMetricInUse(m_ordered_items[row])
                : CMetricsMonitorDlg::IsTaskbarMetricInUse(m_ordered_items[row]);
            if (isActive)
            {
                CRect rcCol0{}, rcCol1{}, rcLabel{};
                m_list_ctrl.GetSubItemRect(row, 0, LVIR_BOUNDS, rcCol0);
                if (m_list_ctrl.GetSubItemRect(row, 1, LVIR_BOUNDS, rcCol1))
                    rcCol0.right = rcCol1.left;
                m_list_ctrl.GetSubItemRect(row, 0, LVIR_LABEL, rcLabel);

                bool isSel = ((m_list_ctrl.GetItemState(row, LVIS_SELECTED) & LVIS_SELECTED) != 0);
                COLORREF rowBg = isFlashing ? RGB(34, 92, 130) : (isSel ? RGB(58, 70, 84) : DarkMode::CTRL_BG_COLOR);

                int dpi = static_cast<int>(::GetDpiForWindow(m_list_ctrl.GetSafeHwnd()));
                if (dpi <= 0) dpi = 96;
                auto S = [dpi](int px) { return ::MulDiv(px, dpi, 96); };

                HRGN rgn = ::CreateRectRgnIndirect(&rcCol0);
                ::SelectClipRgn(lplvcd->nmcd.hdc, rgn);

                HBRUSH brBg = ::CreateSolidBrush(rowBg);
                ::FillRect(lplvcd->nmcd.hdc, &rcCol0, brBg);
                ::DeleteObject(brBg);

                CString itemText = m_list_ctrl.GetItemText(row, 0);
                int textLeft = (std::max)(static_cast<int>(rcCol0.left) + S(6), static_cast<int>(rcLabel.left));
                int dotReserve = S(6) + S(10);
                RECT rcText{ textLeft, rcCol0.top, rcCol0.right - S(4) - dotReserve, rcCol0.bottom };
                HFONT hFont = reinterpret_cast<HFONT>(::SendMessageW(m_list_ctrl.GetSafeHwnd(), WM_GETFONT, 0, 0));
                HGDIOBJ oldFont = hFont ? ::SelectObject(lplvcd->nmcd.hdc, hFont) : nullptr;
                ::SetBkMode(lplvcd->nmcd.hdc, TRANSPARENT);
                ::SetTextColor(lplvcd->nmcd.hdc, DarkMode::TEXT_COLOR);
                ::DrawTextW(lplvcd->nmcd.hdc, itemText, -1, &rcText, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
                if (oldFont) ::SelectObject(lplvcd->nmcd.hdc, oldFont);

                DarkMode::DrawActiveDot(lplvcd->nmcd.hdc, textLeft, rcCol0.top, rcCol0.bottom, itemText, hFont, rcCol0.right - S(2), m_list_ctrl.GetSafeHwnd());

                ::SelectClipRgn(lplvcd->nmcd.hdc, nullptr);
                ::DeleteObject(rgn);
            }
            if (isFlashing)
            {
                CRect rcItem{};
                m_list_ctrl.GetItemRect(m_flash_row, &rcItem, LVIR_BOUNDS);
                HBRUSH br = ::CreateSolidBrush(RGB(96, 205, 255));
                ::FrameRect(lplvcd->nmcd.hdc, &rcItem, br);
                ::DeleteObject(br);
            }
        }
    }
}
