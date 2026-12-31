// BaseDialog.cpp : implementation file
//

#include "stdafx.h"
#include "BaseDialog.h"
#include "afxdialogex.h"
#include "IniHelper.h"
#include "MetricsMonitor.h"
#include "MetricsMonitorDlg.h"
#include "DarkModeHelper.h"

// CBaseDialog dialog
std::map<CString, HWND> CBaseDialog::m_unique_hwnd;

IMPLEMENT_DYNAMIC(CBaseDialog, CDialog)

CBaseDialog::CBaseDialog(UINT nIDTemplate, CWnd* pParent /*=NULL*/)
    : CDialog(nIDTemplate, pParent)
{
    m_nDialogID = nIDTemplate;
    m_dpi = theApp.GetDpi();
}

CBaseDialog::~CBaseDialog()
{
}

void CBaseDialog::SetBackgroundColor(COLORREF color, BOOL bRepaint)
{
    if (m_brBkgr.GetSafeHandle() != NULL)
    {
        m_brBkgr.DeleteObject();
    }

    if (color != (COLORREF)-1)
    {
        m_brBkgr.CreateSolidBrush(color);
    }

    if (bRepaint && GetSafeHwnd() != NULL)
    {
        Invalidate();
        UpdateWindow();
    }
}

void CBaseDialog::SetMinSize(int cx, int cy)
{
    m_min_size.cx = cx;
    m_min_size.cy = cy;
}

HWND CBaseDialog::GetUniqueHandel(LPCTSTR dlg_name)
{
    return m_unique_hwnd[dlg_name];
}

const std::map<CString, HWND>& CBaseDialog::AllUniqueHandels()
{
    return m_unique_hwnd;
}

bool CBaseDialog::IsAllDialogClosed()
{
    for (const auto& hwnd : m_unique_hwnd)
    {
        if (hwnd.second != nullptr)
            return false;
    }
    return true;
}

void CBaseDialog::LoadConfig()
{
    if (!GetDialogName().IsEmpty() && m_remember_dlg_size)
    {
        CIniHelper ini{ theApp.m_config_path };
        //Load window size settings
        m_window_size.cx = ini.GetInt(_T("window_size"), GetDialogName() + _T("_width"), -1);
        m_window_size.cy = ini.GetInt(_T("window_size"), GetDialogName() + _T("_height"), -1);
    }
}

void CBaseDialog::SaveConfig() const
{
    if (!GetDialogName().IsEmpty() && m_remember_dlg_size && m_window_size.cx > 0 && m_window_size.cy > 0)
    {
        CIniHelper ini{ theApp.m_config_path };
        //Save window size settings
        ini.WriteInt(_T("window_size"), GetDialogName() + _T("_width"), m_window_size.cx);
        ini.WriteInt(_T("window_size"), GetDialogName() + _T("_height"), m_window_size.cy);
        ini.Save();
    }
}

void CBaseDialog::IterateControls(CWnd* pParent, std::function<void(CWnd*)> func)
{
    if (pParent == nullptr)
        return;

    // Get first child control
    CWnd* pChild = pParent->GetWindow(GW_CHILD);

    // Iterate over all child controls
    while (pChild != nullptr)
    {
        func(pChild);

        // Recursively traverse child controls of child controls (handle nested controls)
        IterateControls(pChild, func);

        // Get next sibling control
        pChild = pChild->GetWindow(GW_HWNDNEXT);
    }
}

void CBaseDialog::ReLoadLayoutResource()
{
    ASSERT(m_nDialogID);
    CMFCDynamicLayout* pDynamicLayout = GetDynamicLayout();
    if (pDynamicLayout)
    {
        HRSRC layoutRes = ::FindResourceW(NULL, MAKEINTRESOURCEW(m_nDialogID), RT_DIALOG_LAYOUT);
        if (layoutRes)
        {
            HGLOBAL hResData = ::LoadResource(NULL, layoutRes);
            if (hResData)
            {
                LPVOID layoutResData = ::LockResource(hResData);
                DWORD layoutResSize = ::SizeofResource(NULL, layoutRes);
                // std::wstring data(static_cast<wchar_t*>(layoutResData), layoutResSize / sizeof(wchar_t));
                pDynamicLayout->LoadResource(this, layoutResData, layoutResSize);
            }
        }
    }
}

int CBaseDialog::DPI(int pixel) const
{
    return m_dpi * pixel / 96;
}

CRect CBaseDialog::GetTextExtent(const CString& text)
{
    ASSERT(m_pDC != nullptr);   // m_pDC is allocated and freed by OnInitDialog
    if (m_pDC == nullptr)
        return CRect();
    if (text.IsEmpty())
        return CRect();
    CRect text_size;
    m_pDC->DrawTextW(text, &text_size, DT_CALCRECT);    // Use CDC::DrawTextW to measure text width (CDC::GetTextExtent returns theoretical width, which is inaccurate)
    return text_size;
}

void CBaseDialog::RepositionTextBasedControls(const vector<CtrlTextInfo>& items, CtrlTextInfo::Width center_min_width)
{
    ASSERT(m_pDC != nullptr);   // This method is only available during InitializeControls
    if (m_pDC == nullptr)
        return;
    int center_width = theApp.DPI(center_min_width);
    std::map<int, std::pair<int, int>> col_info;
    struct itemInfo
    {
        int col_index;
        CWnd* p;
        CRect rect;
    };
    vector<itemInfo> items_info;
    int center_left{ 0 }, center_right{ INT_MAX };

    for (const auto& item : items)
    {
        ASSERT(item.col_index != CtrlTextInfo::UN_USE);
        ASSERT(item.id != 0);
        // Get required dx for all columns, right edge center_left of left-docked elements, and left edge center_right of right-docked elements
        CWnd* pItem = GetDlgItem(item.id);
        if (pItem == nullptr)
            continue;
        CRect rect{};
        pItem->GetWindowRect(&rect);
        ScreenToClient(&rect);
        CString text;
        pItem->GetWindowTextW(text);
        int dx = GetTextExtent(text).Width() + theApp.DPI(item.ext_width) - rect.Width();
        if (dx < 0) dx = 0;                                     // Text only increases control width
        if (col_info[item.col_index].first < dx)                // Take the largest width growth among elements in this column
            col_info[item.col_index].first = dx;
        if (item.col_index < 0 && center_left < rect.right)
            center_left = rect.right;
        if (item.col_index > 0 && center_right > rect.left)
            center_right = rect.left;
        if (item.col_index == 0)    // There may be multiple controls with col_index 0
        {
            if (center_left < rect.left)
                center_left = rect.left;
            if (center_right > rect.right)
                center_right = rect.right;
        }
        items_info.emplace_back(itemInfo{ item.col_index, pItem, std::move(rect) });
    }

    if (center_right == INT_MAX)    // If all controls are left-docked, use the right edge of the window as the right edge of remaining space
    {
        CRect dlg_rect{};
        GetClientRect(&dlg_rect);
        center_right = dlg_rect.Width();
    }
    // This assertion fires if the original resource layout did not leave enough width for the middle control/empty space
    ASSERT(center_right - center_left >= center_width);
    int dx_sum_left{}, dx_sum_right{};
    // Because multiple controls can share the same col_index with no guaranteed order, the final position of each control must be computable statelessly
    for (auto& a : col_info)
    {
        if (a.first < 0)
        {
            a.second.second = dx_sum_left;    // Store the total dx of controls before this column, i.e., the rightward shift distance of controls in this column
            dx_sum_left += a.second.first;
        }
        else if (a.first > 0)
        {
            a.second.second = dx_sum_right;
            dx_sum_right += a.second.first;
        }
    }
    float scale{ 1.0f };
    if (center_right - center_left - dx_sum_left - dx_sum_right < center_width)
    {
        // ASSERT(false);
        // Currently loaded text squeezes the middle control/empty space on this row too narrowly
        // Window control layout should be redesigned for the current translation length; for now, simply distribute missing space across each dx
        scale = static_cast<float>(center_right - center_left - center_width) / (dx_sum_left + dx_sum_right);
        dx_sum_left = static_cast<int>(dx_sum_left * scale + 0.5f);
        dx_sum_right = static_cast<int>(dx_sum_right * scale + 0.5f);
    }
    for (const auto& item : items_info)
    {
        const auto& rect = item.rect;
        int dx = static_cast<int>(col_info[item.col_index].first * scale + 0.5f);
        int sum_dx = static_cast<int>(col_info[item.col_index].second * scale + 0.5f);
        if (item.col_index < 0)
            item.p->SetWindowPos(nullptr, rect.left + sum_dx, rect.top, rect.Width() + dx, rect.Height(), SWP_NOZORDER);
        else if (item.col_index > 0)
            item.p->SetWindowPos(nullptr, rect.left + sum_dx - dx_sum_right, rect.top, rect.Width() + dx, rect.Height(), SWP_NOZORDER);
        else if (item.col_index == 0)
            item.p->SetWindowPos(nullptr, rect.left + dx_sum_left, rect.top, rect.Width() - dx_sum_left - dx_sum_right, rect.Height(), SWP_NOZORDER);
    }
}

void CBaseDialog::EnableDlgCtrl(UINT id, bool enable)
{
    CWnd* pWnd = GetDlgItem(id);
    if (pWnd != nullptr)
        pWnd->EnableWindow(enable);
}

void CBaseDialog::SetButtonIcon(UINT id, HICON hIcon)
{
    CWnd* dlgItem = GetDlgItem(id);
    CButton* btn = static_cast<CButton*>(dlgItem);
    if (btn != nullptr)
        btn->SetIcon(hIcon);
}

CRect CBaseDialog::GetControlRect(CWnd* pCtrl)
{
    if (pCtrl != nullptr)
    {
        CRect rect;
        pCtrl->GetWindowRect(rect);
        ScreenToClient(rect);
        return rect;
    }
    return CRect();
}

CRect CBaseDialog::GetControlRect(UINT id)
{
    CWnd* pCtrl = GetDlgItem(id);
    return GetControlRect(pCtrl);
}

void CBaseDialog::IterateControls(std::function<void(CWnd*)> func)
{
    func(this);
    IterateControls(this, func);
}

void CBaseDialog::DoDataExchange(CDataExchange* pDX)
{
    CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CBaseDialog, CDialog)
    ON_WM_DESTROY()
    ON_WM_GETMINMAXINFO()
    ON_WM_SIZE()
    ON_WM_ERASEBKGND()
    ON_WM_CTLCOLOR()
END_MESSAGE_MAP()


// CBaseDialog message handlers


BOOL CBaseDialog::OnInitDialog()
{
    m_unique_hwnd[GetDialogName()] = m_hWnd;
    CDialog::OnInitDialog();

    // TODO:  Add extra initialization here

    //Initialize font
    CRect rect;
    GetWindowRect(rect);
    FontInfo font_info;
    font_info.name = theApp.m_str_table.GetLanguageInfo().default_font_name.c_str();
    font_info.size = 9;
    UINT dpi_x{}, dpi_y{};
    if (theApp.DPIFromRect(rect, &dpi_x, &dpi_y))
        m_dpi = dpi_x;

    font_info.Create(m_dlg_font, m_dpi);

    //Get initial window size
    if (m_min_size.cx <= 0 || m_min_size.cy <= 0)
    {
        CRect rect;
        GetWindowRect(rect);
        m_min_size.cx = rect.Width() * 96 / theApp.GetDpi();
        m_min_size.cy = rect.Height() * 96 / theApp.GetDpi();
    }

    //Load settings
    LoadConfig();

    SetWindowPos(&wndNoTopMost, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE);       //Disable always-on-top

    //Handle text translation in dialogs
    {
        CString cap;
        GetWindowText(cap);
        if (cap.Left(4) == _T("TXT_"))
            m_caption_key = cap;
    }
    IterateControls([&](CWnd* pWnd) {
        //Set control font
        if (m_dlg_font.GetSafeHandle() != NULL)
            pWnd->SetFont(&m_dlg_font);
        //Get control text
        CString str;
        pWnd->GetWindowText(str);
        UINT id = pWnd->GetDlgCtrlID();
        if (str.Left(4) == _T("TXT_"))
        {
            if (pWnd->GetSafeHwnd() != m_hWnd)
                m_ctrl_text_keys[pWnd->GetSafeHwnd()] = str;
            //Set control text
            const std::wstring& str_translated = theApp.m_str_table.LoadText(str.GetString());
            if (!str_translated.empty())
                pWnd->SetWindowTextW(str_translated.c_str());
        }
        //Handle standard buttons
        else
        {
            if (id == IDOK)
            {
                m_ctrl_text_keys[pWnd->GetSafeHwnd()] = TXT_OK;
                pWnd->SetWindowTextW(theApp.m_str_table.LoadText(TXT_OK).c_str());
            }
            else if (id == IDCANCEL)
            {
                m_ctrl_text_keys[pWnd->GetSafeHwnd()] = TXT_CANCEL;
                pWnd->SetWindowTextW(theApp.m_str_table.LoadText(TXT_CANCEL).c_str());
            }
            else if (id == IDCLOSE)
            {
                m_ctrl_text_keys[pWnd->GetSafeHwnd()] = TXT_CLOSE;
                pWnd->SetWindowTextW(theApp.m_str_table.LoadText(TXT_CLOSE).c_str());
            }
        }
    });

    // Before restoring the window size (while window state matches the resource), derived classes initialize control text and adjust layout
    // Initialization related to actual window size (such as table column widths) should be performed in the derived class's OnInitDialog
    SetBackgroundColor(DarkMode::BG_COLOR, FALSE);
    DarkMode::ApplyToDialog(m_hWnd);

    // Snapshot original client & direct-child rects before InitializeControls mutates them
    if (!m_orig_layout_saved)
    {
        GetClientRect(&m_orig_client_rect);
        for (CWnd* pChild = GetWindow(GW_CHILD); pChild != nullptr; pChild = pChild->GetWindow(GW_HWNDNEXT))
        {
            m_orig_ctrl_rects[pChild->GetSafeHwnd()] = GetControlRect(pChild);
        }
        m_orig_layout_saved = true;
    }

    m_pDC = GetDC();
    m_pDC->SelectObject(&m_dlg_font);
    bool rtn = InitializeControls();
    ReleaseDC(m_pDC);
    m_pDC = nullptr;
    // If control layout changed, return true to apply control adjustments to the layout manager (reload dynamic layout settings)
    if (rtn)
        ReLoadLayoutResource();


    //Initialize window size
    if (m_window_size.cx > 0 && m_window_size.cy > 0)
    {
        SetWindowPos(nullptr, 0, 0, m_window_size.cx, m_window_size.cy, SWP_NOZORDER | SWP_NOMOVE);
    }

    // Automatically expand top-level dialogs to fit localized text without clipping
    AutoFitToLocalizedText();

    return TRUE;  // return TRUE unless you set the focus to a control
                  // Exception: OCX property pages should return FALSE
}

void CBaseDialog::AutoFitToLocalizedText()
{
    if (!::IsWindow(m_hWnd) || (GetStyle() & WS_CHILD))
        return;
    // Skip Options dialog (tab container manages its own sizing/scrollbars) and fixed About banner
    if (m_nDialogID == IDD_OPTIONS_DIALOG || m_nDialogID == IDD_ABOUTBOX)
        return;

    CRect rcClient{};
    GetClientRect(&rcClient);
    CRect rcWnd{};
    GetWindowRect(&rcWnd);
    if (rcClient.Width() <= 0 || rcWnd.Width() <= 0)
        return;

    CDC* pDC = GetDC();
    if (!pDC)
        return;
    CFont* pOldFont = pDC->SelectObject(&m_dlg_font);

    int padR = DPI(14);
    int maxExtra = 0;

    // Also make sure window caption fits
    CString caption;
    GetWindowTextW(caption);
    if (!caption.IsEmpty())
    {
        CRect rcCap{};
        pDC->DrawTextW(caption, &rcCap, DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX);
        int capExtra = rcCap.Width() + DPI(190) - rcWnd.Width();
        if (capExtra > maxExtra)
            maxExtra = capExtra;
    }

    // Measure single-line controls that commonly clip in longer translations
    std::vector<CWnd*> widenCtrls;
    for (CWnd* pChild = GetWindow(GW_CHILD); pChild != nullptr; pChild = pChild->GetWindow(GW_HWNDNEXT))
    {
        if (!::IsWindow(pChild->GetSafeHwnd()) || !pChild->IsWindowVisible())
            continue;
        wchar_t cls[64]{};
        ::GetClassNameW(pChild->GetSafeHwnd(), cls, 63);
        DWORD style = static_cast<DWORD>(::GetWindowLongPtrW(pChild->GetSafeHwnd(), GWL_STYLE));
        CString text;
        pChild->GetWindowTextW(text);
        if (text.IsEmpty() || text.Find(L'\n') >= 0 || text.Find(L'\r') >= 0)
            continue;

        CRect rc = GetControlRect(pChild);
        int extraCtrlPad = 0;
        bool measure = false;
        if (_wcsicmp(cls, L"Button") == 0)
        {
            DWORD btype = style & BS_TYPEMASK;
            if (btype == BS_CHECKBOX || btype == BS_AUTOCHECKBOX || btype == BS_3STATE || btype == BS_AUTO3STATE
                || btype == BS_RADIOBUTTON || btype == BS_AUTORADIOBUTTON)
            {
                extraCtrlPad = DPI(28);
                measure = true;
            }
            else if (btype == BS_PUSHBUTTON || btype == BS_DEFPUSHBUTTON)
            {
                extraCtrlPad = DPI(22);
                measure = true;
            }
            else if (btype == BS_GROUPBOX)
            {
                extraCtrlPad = DPI(26);
                measure = true;
            }
        }
        else if (_wcsicmp(cls, L"Static") == 0)
        {
            if (rc.Height() <= DPI(24) && text.GetLength() <= 80)
            {
                extraCtrlPad = DPI(8);
                measure = true;
            }
        }

        if (!measure)
            continue;

        CRect rcText{};
        pDC->DrawTextW(text, &rcText, DT_CALCRECT | DT_SINGLELINE);
        int neededW = rcText.Width() + extraCtrlPad;
        if (neededW > rc.Width())
        {
            widenCtrls.push_back(pChild);
            int rightNeed = rc.left + neededW + padR;
            int ex = rightNeed - rcClient.Width();
            if (ex > maxExtra)
                maxExtra = ex;
        }
    }

    pDC->SelectObject(pOldFont);
    ReleaseDC(pDC);

    if (maxExtra <= 0)
        return;

    // Clamp to 90% of current monitor work area
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    HMONITOR hMon = ::MonitorFromWindow(m_hWnd, MONITOR_DEFAULTTONEAREST);
    if (::GetMonitorInfoW(hMon, &mi))
    {
        int maxWndW = (mi.rcWork.right - mi.rcWork.left) * 9 / 10;
        if (rcWnd.Width() + maxExtra > maxWndW)
            maxExtra = maxWndW - rcWnd.Width();
    }
    if (maxExtra <= 0)
        return;

    int newWndW = rcWnd.Width() + maxExtra;
    int newClientW = rcClient.Width() + maxExtra;
    int newX = rcWnd.left - maxExtra / 2;
    if (mi.cbSize == sizeof(mi) && mi.rcWork.right > mi.rcWork.left)
    {
        if (newX + newWndW > mi.rcWork.right) newX = mi.rcWork.right - newWndW;
        if (newX < mi.rcWork.left) newX = mi.rcWork.left;
    }

    SetWindowPos(nullptr, newX, rcWnd.top, newWndW, rcWnd.Height(), SWP_NOZORDER | SWP_NOACTIVATE);

    // If this dialog does NOT use dynamic layout (like fixed-size dialogs), shift right-edge buttons and widen clipped controls
    if (m_pDynamicLayout == nullptr)
    {
        int rightThreshold = rcClient.Width() * 55 / 100;
        for (CWnd* pChild = GetWindow(GW_CHILD); pChild != nullptr; pChild = pChild->GetWindow(GW_HWNDNEXT))
        {
            if (!::IsWindow(pChild->GetSafeHwnd()))
                continue;
            wchar_t cls[64]{};
            ::GetClassNameW(pChild->GetSafeHwnd(), cls, 63);
            DWORD style = static_cast<DWORD>(::GetWindowLongPtrW(pChild->GetSafeHwnd(), GWL_STYLE));
            CRect rc = GetControlRect(pChild);
            DWORD btype = style & BS_TYPEMASK;
            bool isFullWidth = (rc.Width() >= rcClient.Width() - DPI(38));
            if (_wcsicmp(cls, L"Button") == 0 && btype == BS_GROUPBOX && isFullWidth)
            {
                pChild->SetWindowPos(nullptr, 0, 0, rc.Width() + maxExtra, rc.Height(), SWP_NOZORDER | SWP_NOMOVE | SWP_NOACTIVATE);
            }
            else if (_wcsicmp(cls, L"Button") == 0 && (btype == BS_PUSHBUTTON || btype == BS_DEFPUSHBUTTON) && rc.left >= rightThreshold)
            {
                pChild->SetWindowPos(nullptr, rc.left + maxExtra, rc.top, 0, 0, SWP_NOZORDER | SWP_NOSIZE | SWP_NOACTIVATE);
            }
            else if (_wcsicmp(cls, L"ComboBox") == 0 && rc.right >= rcClient.Width() - DPI(28))
            {
                pChild->SetWindowPos(nullptr, 0, 0, rc.Width() + maxExtra, rc.Height(), SWP_NOZORDER | SWP_NOMOVE | SWP_NOACTIVATE);
            }
        }
    }

    // Ensure every clipped control actually expands to show its full localized string
    for (CWnd* pChild : widenCtrls)
    {
        if (!::IsWindow(pChild->GetSafeHwnd()))
            continue;
        CRect rc = GetControlRect(pChild);
        int targetW = newClientW - padR - rc.left;
        if (targetW > rc.Width())
            pChild->SetWindowPos(nullptr, 0, 0, targetW, rc.Height(), SWP_NOZORDER | SWP_NOMOVE | SWP_NOACTIVATE);
    }

    if (m_min_size.cx > 0 && newWndW > m_min_size.cx)
        m_min_size.cx = newWndW;
}


void CBaseDialog::RefreshLanguage()
{
    if (!::IsWindow(m_hWnd))
        return;

    bool real_visible = (::IsWindowVisible(m_hWnd) != FALSE);
    bool do_redraw = real_visible && !m_defer_refresh_redraw;
    if (do_redraw)
        SetRedraw(FALSE);

    // Recreate UI font for the newly active language
    FontInfo font_info;
    font_info.name = theApp.m_str_table.GetLanguageInfo().default_font_name.c_str();
    font_info.size = 9;
    CFont new_font;
    font_info.Create(new_font, m_dpi);
    if (new_font.GetSafeHandle() != NULL)
    {
        if (m_dlg_font.GetSafeHandle() != NULL)
            m_dlg_font.DeleteObject();
        m_dlg_font.Attach(new_font.Detach());
    }

    if (!m_caption_key.IsEmpty())
    {
        const std::wstring& cap_t = theApp.m_str_table.LoadText(m_caption_key.GetString());
        if (!cap_t.empty())
            SetWindowTextW(cap_t.c_str());
    }

    IterateControls([&](CWnd* pWnd) {
        if (m_dlg_font.GetSafeHandle() != NULL)
            pWnd->SetFont(&m_dlg_font, FALSE);
    });

    for (const auto& kv : m_ctrl_text_keys)
    {
        if (::IsWindow(kv.first))
        {
            const std::wstring& txt = theApp.m_str_table.LoadText(kv.second.GetString());
            if (!txt.empty())
                ::SetWindowTextW(kv.first, txt.c_str());
        }
    }

    if (m_orig_layout_saved && m_orig_client_rect.Width() > 0 && m_orig_client_rect.Height() > 0)
    {
        CRect cur_win_rect;
        GetWindowRect(&cur_win_rect);

        CRect base_win_rect = m_orig_client_rect;
        DWORD style = static_cast<DWORD>(::GetWindowLongPtrW(m_hWnd, GWL_STYLE));
        DWORD ex_style = static_cast<DWORD>(::GetWindowLongPtrW(m_hWnd, GWL_EXSTYLE));
        ::AdjustWindowRectEx(&base_win_rect, style, FALSE, ex_style);

        const UINT swp_flags = SWP_NOZORDER | SWP_NOMOVE | SWP_NOACTIVATE | (real_visible ? 0 : SWP_NOREDRAW);
        SetWindowPos(nullptr, 0, 0, base_win_rect.Width(), base_win_rect.Height(), swp_flags);
        for (const auto& kv : m_orig_ctrl_rects)
        {
            if (::IsWindow(kv.first))
            {
                const CRect& rc = kv.second;
                ::SetWindowPos(kv.first, nullptr, rc.left, rc.top, rc.Width(), rc.Height(), SWP_NOZORDER | SWP_NOACTIVATE | (real_visible ? 0 : SWP_NOREDRAW));
            }
        }

        m_pDC = GetDC();
        CFont* pOldFont = (m_pDC && m_dlg_font.GetSafeHandle()) ? m_pDC->SelectObject(&m_dlg_font) : nullptr;
        bool rtn = InitializeControls();
        if (m_pDC)
        {
            if (pOldFont)
                m_pDC->SelectObject(pOldFont);
            ReleaseDC(m_pDC);
            m_pDC = nullptr;
        }
        if (rtn)
            ReLoadLayoutResource();

        SetWindowPos(nullptr, 0, 0, cur_win_rect.Width(), cur_win_rect.Height(), swp_flags);
    }

    if (do_redraw)
    {
        SetRedraw(TRUE);
        RedrawWindow(nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW | RDW_ALLCHILDREN | RDW_ERASE | RDW_FRAME);
    }
}

void CBaseDialog::OnDestroy()
{
    CDialog::OnDestroy();

    // TODO: Add message handler code here
    m_unique_hwnd[GetDialogName()] = NULL;
    SaveConfig();

    //Restore main window topmost state when all dialogs are closed
    CMetricsMonitorDlg* pDlg = dynamic_cast<CMetricsMonitorDlg*>(theApp.m_pMainWnd);
    if (pDlg != nullptr && IsAllDialogClosed())
        pDlg->SetAlwaysOnTop();
}

void CBaseDialog::PostNcDestroy()
{
    CDialog::PostNcDestroy();
    if (m_is_modeless)
        delete this;
}

void CBaseDialog::OnOK()
{
    if (m_is_modeless)
    {
        DestroyWindow();
        return;
    }
    CDialog::OnOK();
}

void CBaseDialog::OnCancel()
{
    if (m_is_modeless)
    {
        DestroyWindow();
        return;
    }
    CDialog::OnCancel();
}


void CBaseDialog::OnGetMinMaxInfo(MINMAXINFO* lpMMI)
{
    // TODO: Add message handler code here and/or call default
    //Enforce minimum window size
    lpMMI->ptMinTrackSize.x = theApp.DPI(m_min_size.cx);		//Set minimum width
    lpMMI->ptMinTrackSize.y = theApp.DPI(m_min_size.cy);		//Set minimum height

    CDialog::OnGetMinMaxInfo(lpMMI);
}


void CBaseDialog::OnSize(UINT nType, int cx, int cy)
{
    CDialog::OnSize(nType, cx, cy);

    // TODO: Add message handler code here
    if (nType != SIZE_MAXIMIZED && nType != SIZE_MINIMIZED)
    {
        CRect rect;
        GetWindowRect(&rect);
        if (rect.Width() > 0 && rect.Height() > 0)
        {
            m_window_size.cx = rect.Width();
            m_window_size.cy = rect.Height();
        }
    }

}


INT_PTR CBaseDialog::DoModal()
{
    HWND unique_hwnd{ m_unique_hwnd[GetDialogName()] };
    if (unique_hwnd != NULL && !GetDialogName().IsEmpty())      ///If the dialog already exists, show the existing dialog
    {
        ::ShowWindow(unique_hwnd, SW_RESTORE);
        ::SetForegroundWindow(unique_hwnd);
        return 0;
    }
    return CDialog::DoModal();
}


BOOL CBaseDialog::OnEraseBkgnd(CDC* pDC)
{
    // Modify window background (CDialogEx)
    if (m_brBkgr.GetSafeHandle() != NULL)
    {
        ASSERT_VALID(pDC);
        CRect rectClient;
        GetClientRect(rectClient);
        pDC->FillRect(rectClient, &m_brBkgr);
        return TRUE;
    }
    return CDialog::OnEraseBkgnd(pDC);
}


HBRUSH CBaseDialog::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
    if (HBRUSH darkBrush = DarkMode::HandleCtlColor(pDC, pWnd, nCtlColor))
        return darkBrush;

    return CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
}

BOOL CBaseDialog::PreTranslateMessage(MSG* pMsg)
{
    if (pMsg->message == WM_KEYDOWN && pMsg->wParam == VK_RETURN
        && (pMsg->hwnd == m_hWnd || ::IsChild(m_hWnd, pMsg->hwnd)))
    {
        // Pressing Enter on any focused checkbox or radio toggles it instead of dismissing the dialog
        if (HWND hFocus = ::GetFocus())
        {
            wchar_t cls[32]{};
            ::GetClassNameW(hFocus, cls, 32);
            if (_wcsicmp(cls, L"Button") == 0)
            {
                DWORD btype = static_cast<DWORD>(::GetWindowLongPtrW(hFocus, GWL_STYLE)) & BS_TYPEMASK;
                if (btype == BS_CHECKBOX || btype == BS_AUTOCHECKBOX || btype == BS_3STATE || btype == BS_AUTO3STATE
                    || btype == BS_RADIOBUTTON || btype == BS_AUTORADIOBUTTON)
                {
                    ::SendMessageW(hFocus, BM_CLICK, 0, 0);
                    return TRUE;
                }
            }
        }
    }
    return CDialog::PreTranslateMessage(pMsg);
}
