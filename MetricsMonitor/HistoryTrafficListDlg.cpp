// HistoryTrafficList.cpp: implementation file
//

#include "stdafx.h"
#include "WIC.h"
#include "MetricsMonitor.h"
#include "HistoryTrafficListDlg.h"
#include "afxdialogex.h"
#include "CalendarHelper.h"
#include "DarkModeHelper.h"
#include "LocalizedExtras.h"
#include "MetricsMonitorDlg.h"
#include "HistoryTrafficDlg.h"
#include <algorithm>
#include <cmath>

namespace
{
    constexpr UINT IDC_HIST_SORT_LBL = 0x771A;
    constexpr UINT IDC_HIST_SORT_CMB = 0x771B;
    constexpr UINT IDC_HIST_SORT_DIR = 0x771C;
    constexpr UINT IDC_HIST_TIPS_CRD = 0x771D;

    LRESULT CALLBACK HistoryTipsCardProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam, UINT_PTR uIdSubclass, DWORD_PTR)
    {
        if (uMsg == WM_NCDESTROY)
        {
            ::RemoveWindowSubclass(hWnd, HistoryTipsCardProc, uIdSubclass);
            return ::DefSubclassProc(hWnd, uMsg, wParam, lParam);
        }
        if (uMsg == WM_ERASEBKGND)
            return 1;
        if (uMsg == WM_PAINT)
        {
            PAINTSTRUCT ps{};
            HDC hdc = ::BeginPaint(hWnd, &ps);
            RECT rc{};
            ::GetClientRect(hWnd, &rc);
            int w = rc.right - rc.left;
            int h = rc.bottom - rc.top;
            if (hdc && w > 0 && h > 0)
            {
                HDC memDC = ::CreateCompatibleDC(hdc);
                HBITMAP memBmp = ::CreateCompatibleBitmap(hdc, w, h);
                HGDIOBJ oldBmp = ::SelectObject(memDC, memBmp);

                HBRUSH bgBr = ::CreateSolidBrush(RGB(28, 30, 34));
                ::FillRect(memDC, &rc, bgBr);
                ::DeleteObject(bgBr);
                HBRUSH brdBr = ::CreateSolidBrush(RGB(64, 68, 74));
                ::FrameRect(memDC, &rc, brdBr);
                ::DeleteObject(brdBr);

                int dpi = static_cast<int>(::GetDpiForWindow(hWnd));
                if (dpi <= 0) dpi = 96;
                auto S = [dpi](int v) { return ::MulDiv(v, dpi, 96); };
                int padX = S(10);
                int padY = S(7);
                int lineGap = S(4);

                HFONT hFont = reinterpret_cast<HFONT>(::SendMessageW(hWnd, WM_GETFONT, 0, 0));
                HGDIOBJ oldF = hFont ? ::SelectObject(memDC, hFont) : nullptr;
                ::SetBkMode(memDC, TRANSPARENT);
                ::SetTextColor(memDC, RGB(96, 205, 255)); // Matches UnifiedMetricsDlg blue tips accent

                auto uiTx = LocalizedExtras::GetHistorySortUiTexts();
                const wchar_t* tips[3] = { uiTx.card_tip1, uiTx.card_tip2, uiTx.card_tip3 };
                int y = padY;
                for (int i = 0; i < 3; ++i)
                {
                    RECT rcTxt{ padX, y, w - padX, h - padY };
                    int drawnH = ::DrawTextW(memDC, tips[i], -1, &rcTxt, DT_LEFT | DT_TOP | DT_WORDBREAK | DT_NOPREFIX);
                    y += drawnH + lineGap;
                }
                if (oldF) ::SelectObject(memDC, oldF);

                ::BitBlt(hdc, 0, 0, w, h, memDC, 0, 0, SRCCOPY);
                ::SelectObject(memDC, oldBmp);
                ::DeleteObject(memBmp);
                ::DeleteDC(memDC);
            }
            ::EndPaint(hWnd, &ps);
            return 0;
        }
        return ::DefSubclassProc(hWnd, uMsg, wParam, lParam);
    }

    constexpr UINT ID_HIST_ROW_DETAILS = 0x7780;
    constexpr UINT ID_HIST_ROW_COPY    = 0x7781;
    constexpr UINT ID_HIST_ROW_DELETE  = 0x7782;
    constexpr UINT ID_HIST_SORT_DATE   = 0x7784;
    constexpr UINT ID_HIST_SORT_UP     = 0x7785;
    constexpr UINT ID_HIST_SORT_DOWN   = 0x7786;
    constexpr UINT ID_HIST_SORT_TOTAL  = 0x7787;
    constexpr UINT ID_HIST_SORT_DESC   = 0x7788;
    constexpr UINT ID_HIST_SORT_ASC    = 0x7789;
    constexpr UINT ID_HIST_SCALE_LIN   = 0x778A;
    constexpr UINT ID_HIST_SCALE_LOG   = 0x778B;

    int MeasureMaxComboTextW(const CComboBox& cmb)
    {
        if (!::IsWindow(cmb.GetSafeHwnd()))
            return 0;
        int maxW = 0;
        if (HDC hdc = ::GetDC(cmb.GetSafeHwnd()))
        {
            HFONT hF = reinterpret_cast<HFONT>(::SendMessageW(cmb.GetSafeHwnd(), WM_GETFONT, 0, 0));
            HGDIOBJ oldF = hF ? ::SelectObject(hdc, hF) : nullptr;
            int cnt = cmb.GetCount();
            for (int i = 0; i < cnt; ++i)
            {
                CString s;
                cmb.GetLBText(i, s);
                RECT rcM{};
                ::DrawTextW(hdc, s, s.GetLength(), &rcM, DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX);
                maxW = (std::max)(maxW, static_cast<int>(rcM.right - rcM.left));
            }
            if (oldF) ::SelectObject(hdc, oldF);
            ::ReleaseDC(cmb.GetSafeHwnd(), hdc);
        }
        return maxW;
    }

    CString FormatDayLabel(int year, int month, int day)
    {
        CString date_str;
        date_str.Format(_T("%.4d/%.2d/%.2d ("), year, month, day);
        int week_day = CCalendarHelper::CaculateWeekDay(year, month, day);
        switch (week_day)
        {
        case 0: date_str += CCommon::LoadText(IDS_SUNDAY); break;
        case 1: date_str += CCommon::LoadText(IDS_MONDAY); break;
        case 2: date_str += CCommon::LoadText(IDS_TUESDAY); break;
        case 3: date_str += CCommon::LoadText(IDS_WEDNESDAY); break;
        case 4: date_str += CCommon::LoadText(IDS_THURSDAY); break;
        case 5: date_str += CCommon::LoadText(IDS_FRIDAY); break;
        case 6: date_str += CCommon::LoadText(IDS_SATURDAY); break;
        default: break;
        }
        date_str += _T(')');
        return date_str;
    }
}

// CHistoryTrafficListDlg dialog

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
    m_history_list.GetClientRect(rect);
    if (rect.Width() <= 0)
        return false;
    const int MAX_COLUME{ 5 };
    int width_date = rect.Width() * 3 / 11;
    int width0 = rect.Width() * 2 / 11;
    if (width_date > theApp.DPI(150))
        width_date = theApp.DPI(150);
    if (width0 > theApp.DPI(120))
        width0 = theApp.DPI(120);
    // Fill exact client width so the Chart header/bars reach cleanly to the scrollbar edge
    int width1 = (std::max)(theApp.DPI(60), static_cast<int>(rect.Width()) - (MAX_COLUME - 2) * width0 - width_date);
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

    double range = (max_traffic > 0) ? (static_cast<double>(total_kbytes) * 1000.0 / static_cast<double>(max_traffic)) : 0.0;
    COLORREF color;
    if (total_kbytes < 1024 * 1024)
        color = TRAFFIC_COLOR_BLUE;
    else if (total_kbytes < 10 * 1024 * 1024)
        color = TRAFFIC_COLOR_GREEN;
    else if (total_kbytes < 100 * 1024 * 1024)
        color = TRAFFIC_COLOR_YELLOE;
    else if (total_kbytes < 1024 * 1024 * 1024)
        color = TRAFFIC_COLOR_RED;
    else
        color = TRAFFIC_COLOR_DARK_RED;
    m_history_list.SetDrawItemRangeData(index, range, color);
}

void CHistoryTrafficListDlg::UpdateHeaderSortArrows()
{
    if (!::IsWindow(m_history_list.GetSafeHwnd()))
        return;
    CHeaderCtrl* pHdr = m_history_list.GetHeaderCtrl();
    if (!pHdr || !::IsWindow(pHdr->GetSafeHwnd()))
        return;
    int count = (std::min)(5, pHdr->GetItemCount());
    for (int col = 0; col < count; ++col)
    {
        HDITEMW hdi{};
        hdi.mask = HDI_FORMAT;
        if (!pHdr->GetItem(col, &hdi))
            continue;
        CString label = m_col_base_names[col];
        if (col == m_sort_col && col >= 0 && col <= 3)
            label += (m_sort_asc ? L"  \u25B2" : L"  \u25BC");
        hdi.mask = HDI_FORMAT | HDI_TEXT;
        hdi.fmt &= ~(HDF_SORTUP | HDF_SORTDOWN);
        hdi.pszText = const_cast<LPWSTR>(label.GetString());
        pHdr->SetItem(col, &hdi);
    }
}

void CHistoryTrafficListDlg::UpdateSortDirButton()
{
    if (!::IsWindow(m_sort_dir_btn.GetSafeHwnd()))
        return;
    auto uiTx = LocalizedExtras::GetHistorySortUiTexts();
    const wchar_t* lbl = (m_sort_col == 0)
        ? (m_sort_asc ? uiTx.dir_oldest : uiTx.dir_newest)
        : (m_sort_asc ? uiTx.dir_smallest : uiTx.dir_largest);
    m_sort_dir_btn.SetWindowTextW(lbl);
}

int CHistoryTrafficListDlg::MeasureTipsCardHeight(int cardW) const
{
    if (cardW <= 40 || !::IsWindow(m_hWnd))
        return theApp.DPI(76);
    int dpi = static_cast<int>(::GetDpiForWindow(m_hWnd));
    if (dpi <= 0) dpi = 96;
    auto S = [dpi](int v) { return ::MulDiv(v, dpi, 96); };
    int padX = S(10);
    int padY = S(7);
    int lineGap = S(4);
    int innerW = (std::max)(S(80), cardW - 2 * padX);
    int totalH = 2 * padY;
    auto uiTx = LocalizedExtras::GetHistorySortUiTexts();
    const wchar_t* tips[3] = { uiTx.card_tip1, uiTx.card_tip2, uiTx.card_tip3 };
    if (HDC hdc = ::GetDC(m_hWnd))
    {
        CFont* pF = GetFont();
        HGDIOBJ oldF = (pF && pF->GetSafeHandle()) ? ::SelectObject(hdc, pF->GetSafeHandle()) : nullptr;
        for (int i = 0; i < 3; ++i)
        {
            RECT rcM{ 0, 0, innerW, 0 };
            ::DrawTextW(hdc, tips[i], -1, &rcM, DT_CALCRECT | DT_LEFT | DT_TOP | DT_WORDBREAK | DT_NOPREFIX);
            totalH += (rcM.bottom - rcM.top);
            if (i < 2) totalH += lineGap;
        }
        if (oldF) ::SelectObject(hdc, oldF);
        ::ReleaseDC(m_hWnd, hdc);
    }
    else
    {
        totalH += S(62);
    }
    return totalH;
}

void CHistoryTrafficListDlg::ShowListData()
{
    if (!::IsWindow(m_history_list.GetSafeHwnd()))
        return;

    m_history_list.SetRedraw(FALSE);
    m_history_list.DeleteAllItems();
    m_displayed_rows.clear();

    unsigned __int64 max_traffic = 0;
    unsigned __int64 grand_total = 0;

    if (theApp.m_cfg_data.m_view_type == HistoryTrafficViewType::HV_DAY)
    {
        m_displayed_rows.reserve(m_history_traffics.size());
        for (size_t i = 0; i < m_history_traffics.size(); ++i)
        {
            const auto& t = m_history_traffics[i];
            ListRowData data;
            data.str = FormatDayLabel(t.year, t.month, t.day);
            data.up_kBytes = t.up_kBytes;
            data.down_kBytes = t.down_kBytes;
            data.mixed = t.mixed;
            data.sort_year = t.year;
            data.sort_month = t.month;
            data.sort_day = t.day;
            data.sort_seq = static_cast<int>(i);
            data.dates.emplace_back(t.year, t.month, t.day);
            unsigned __int64 tot = data.up_kBytes + data.down_kBytes;
            if (tot > max_traffic) max_traffic = tot;
            grand_total += tot;
            m_displayed_rows.push_back(std::move(data));
        }
    }
    else
    {
        for (size_t i = 0; i < m_history_traffics.size(); ++i)
        {
            const auto& traffic = m_history_traffics[i];
            CString date_str;
            if (theApp.m_cfg_data.m_view_type == HistoryTrafficViewType::HV_WEEK)
            {
                date_str.Format(_T("%.4d/"), traffic.year);
                date_str += CCommon::LoadTextFormat(IDS_WEEK_NUM, { traffic.week() });
            }
            else if (theApp.m_cfg_data.m_view_type == HistoryTrafficViewType::HV_MONTH)
            {
                date_str.Format(_T("%.4d/%.2d"), traffic.year, traffic.month);
            }
            else if (theApp.m_cfg_data.m_view_type == HistoryTrafficViewType::HV_QUARTER)
            {
                date_str.Format(_T("%.4d/"), traffic.year);
                if (traffic.month <= 3) date_str += _T("Q1");
                else if (traffic.month <= 6) date_str += _T("Q2");
                else if (traffic.month <= 9) date_str += _T("Q3");
                else date_str += _T("Q4");
            }
            else
            {
                date_str.Format(_T("%.4d"), traffic.year);
            }

            if (m_displayed_rows.empty() || m_displayed_rows.back().str != date_str)
            {
                ListRowData data;
                data.str = date_str;
                data.up_kBytes = traffic.up_kBytes;
                data.down_kBytes = traffic.down_kBytes;
                data.mixed = traffic.mixed;
                data.sort_year = traffic.year;
                data.sort_month = traffic.month;
                data.sort_day = traffic.day;
                data.sort_seq = static_cast<int>(m_displayed_rows.size());
                data.dates.emplace_back(traffic.year, traffic.month, traffic.day);
                m_displayed_rows.push_back(std::move(data));
            }
            else
            {
                auto& back = m_displayed_rows.back();
                back.up_kBytes += traffic.up_kBytes;
                back.down_kBytes += traffic.down_kBytes;
                back.mixed = back.mixed || traffic.mixed;
                back.dates.emplace_back(traffic.year, traffic.month, traffic.day);
            }
        }
        for (const auto& d : m_displayed_rows)
        {
            unsigned __int64 tot = d.up_kBytes + d.down_kBytes;
            if (tot > max_traffic) max_traffic = tot;
            grand_total += tot;
        }
    }

    m_last_max_traffic = max_traffic;
    m_last_grand_total = grand_total;

    const int sortCol = m_sort_col;
    const bool sortAsc = m_sort_asc;
    std::stable_sort(m_displayed_rows.begin(), m_displayed_rows.end(),
        [sortCol, sortAsc](const ListRowData& a, const ListRowData& b) -> bool {
            auto cmpDate = [](const ListRowData& x, const ListRowData& y) -> int {
                if (x.sort_year != y.sort_year) return (x.sort_year < y.sort_year) ? -1 : 1;
                if (x.sort_month != y.sort_month) return (x.sort_month < y.sort_month) ? -1 : 1;
                if (x.sort_day != y.sort_day) return (x.sort_day < y.sort_day) ? -1 : 1;
                if (x.sort_seq != y.sort_seq) return (x.sort_seq > y.sort_seq) ? -1 : 1;
                return 0;
            };
            int cmp = 0;
            switch (sortCol)
            {
            case 1: // Upload
            {
                unsigned __int64 av = a.mixed ? 0 : a.up_kBytes;
                unsigned __int64 bv = b.mixed ? 0 : b.up_kBytes;
                if (av != bv) cmp = (av < bv) ? -1 : 1;
                else cmp = cmpDate(a, b);
                break;
            }
            case 2: // Download
            {
                unsigned __int64 av = a.mixed ? 0 : a.down_kBytes;
                unsigned __int64 bv = b.mixed ? 0 : b.down_kBytes;
                if (av != bv) cmp = (av < bv) ? -1 : 1;
                else cmp = cmpDate(a, b);
                break;
            }
            case 3: // Total Traffic
            {
                unsigned __int64 av = a.up_kBytes + a.down_kBytes;
                unsigned __int64 bv = b.up_kBytes + b.down_kBytes;
                if (av != bv) cmp = (av < bv) ? -1 : 1;
                else cmp = cmpDate(a, b);
                break;
            }
            default: // Date
                cmp = cmpDate(a, b);
                break;
            }
            return sortAsc ? (cmp < 0) : (cmp > 0);
        });

    for (const auto& data : m_displayed_rows)
        AddListRow(data, max_traffic);

    UpdateHeaderSortArrows();
    UpdateSortDirButton();
    if (::IsWindow(m_sort_by_combo.GetSafeHwnd()) && m_sort_by_combo.GetCurSel() != m_sort_col)
        m_sort_by_combo.SetCurSel(m_sort_col);

    m_history_list.SetRedraw(TRUE);
    m_history_list.Invalidate(FALSE);
}

void CHistoryTrafficListDlg::ApplySort(int col, bool asc, bool save_config)
{
    if (col < 0 || col > 3)
        return;
    m_sort_col = col;
    m_sort_asc = asc;
    theApp.m_cfg_data.m_history_sort_col = m_sort_col;
    theApp.m_cfg_data.m_history_sort_asc = m_sort_asc;
    if (save_config)
        theApp.SaveConfig();
    ShowListData();
}

void CHistoryTrafficListDlg::SetOldestFirst(bool oldestFirst)
{
    m_oldest_first = oldestFirst;
    m_sort_col = 0;
    m_sort_asc = oldestFirst;
    theApp.m_cfg_data.m_history_oldest_first = oldestFirst;
    theApp.m_cfg_data.m_history_sort_col = 0;
    theApp.m_cfg_data.m_history_sort_asc = oldestFirst;
    theApp.SaveConfig();
    if (::IsWindow(m_history_list.GetSafeHwnd()))
        ShowListData();
}

void CHistoryTrafficListDlg::ShowSelectedRowDetails()
{
    int idx = m_history_list.GetNextItem(-1, LVNI_SELECTED);
    if (idx < 0 || idx >= static_cast<int>(m_displayed_rows.size()))
        return;
    const auto& row = m_displayed_rows[static_cast<size_t>(idx)];
    auto tx = LocalizedExtras::GetHistorySortMenuTexts();
    unsigned __int64 tot = row.up_kBytes + row.down_kBytes;
    double peakPct = (m_last_max_traffic > 0) ? (static_cast<double>(tot) * 100.0 / static_cast<double>(m_last_max_traffic)) : 0.0;
    double grandPct = (m_last_grand_total > 0) ? (static_cast<double>(tot) * 100.0 / static_cast<double>(m_last_grand_total)) : 0.0;

    CString msg;
    CString upStr = row.mixed ? CString(_T("-")) : CCommon::KBytesToString(row.up_kBytes);
    CString dnStr = row.mixed ? CString(_T("-")) : CCommon::KBytesToString(row.down_kBytes);
    CString totStr = CCommon::KBytesToString(tot);
    msg.Format(L"%s: %s\n\n%s: %s\n%s: %s\n%s: %s\n\n%s: %.1f%%\n%s: %.1f%%",
        CCommon::LoadText(IDS_DATE).GetString(), row.str.GetString(),
        CCommon::LoadText(IDS_UPLOAD).GetString(), upStr.GetString(),
        CCommon::LoadText(IDS_DOWNLOAD).GetString(), dnStr.GetString(),
        CCommon::LoadText(IDS_TRAFFIC_USED).GetString(), totStr.GetString(),
        tx.lbl_peak_share, peakPct,
        tx.lbl_total_share, grandPct);
    if (!row.mixed && tot > 0)
    {
        double upPct = static_cast<double>(row.up_kBytes) * 100.0 / static_cast<double>(tot);
        double dnPct = 100.0 - upPct;
        CString splitLine;
        splitLine.Format(L"\n%s: %.1f%% / %.1f%%", tx.lbl_up_down_share, upPct, dnPct);
        msg += splitLine;
    }

    SYSTEMTIME st{};
    ::GetLocalTime(&st);
    for (const auto& d : row.dates)
    {
        if (std::get<0>(d) == st.wYear && std::get<1>(d) == st.wMonth && std::get<2>(d) == st.wDay)
        {
            msg += L"\n\n";
            msg += tx.lbl_today_zero_note;
            break;
        }
    }
    CCommon::MessageBoxDark(GetParent()->GetSafeHwnd(), msg, tx.details_title, MB_OK | MB_ICONINFORMATION);
}

void CHistoryTrafficListDlg::CopySelectedRows()
{
    std::wstring clip;
    POSITION pos = m_history_list.GetFirstSelectedItemPosition();
    while (pos != nullptr)
    {
        int idx = m_history_list.GetNextSelectedItem(pos);
        if (idx < 0 || idx >= static_cast<int>(m_displayed_rows.size()))
            continue;
        const auto& r = m_displayed_rows[static_cast<size_t>(idx)];
        CString upStr = r.mixed ? CString(_T("-")) : CCommon::KBytesToString(r.up_kBytes);
        CString dnStr = r.mixed ? CString(_T("-")) : CCommon::KBytesToString(r.down_kBytes);
        CString totStr = CCommon::KBytesToString(r.up_kBytes + r.down_kBytes);
        if (!clip.empty()) clip += L"\r\n";
        clip += r.str.GetString();
        clip += L"\t";
        clip += upStr.GetString();
        clip += L"\t";
        clip += dnStr.GetString();
        clip += L"\t";
        clip += totStr.GetString();
    }
    if (clip.empty())
        return;
    if (::OpenClipboard(m_hWnd))
    {
        ::EmptyClipboard();
        size_t bytes = (clip.size() + 1) * sizeof(wchar_t);
        HGLOBAL hMem = ::GlobalAlloc(GMEM_MOVEABLE, bytes);
        if (hMem)
        {
            void* p = ::GlobalLock(hMem);
            if (p)
            {
                memcpy(p, clip.c_str(), bytes);
                ::GlobalUnlock(hMem);
                ::SetClipboardData(CF_UNICODETEXT, hMem);
            }
            else
            {
                ::GlobalFree(hMem);
            }
        }
        ::CloseClipboard();
    }
}

void CHistoryTrafficListDlg::DeleteSelectedRows()
{
    std::vector<int> selIndices;
    POSITION pos = m_history_list.GetFirstSelectedItemPosition();
    while (pos != nullptr)
    {
        int idx = m_history_list.GetNextSelectedItem(pos);
        if (idx >= 0 && idx < static_cast<int>(m_displayed_rows.size()))
            selIndices.push_back(idx);
    }
    if (selIndices.empty())
        return;

    auto tx = LocalizedExtras::GetHistorySortMenuTexts();
    CString prompt;
    if (selIndices.size() == 1)
        prompt.Format(tx.confirm_del_one, m_displayed_rows[static_cast<size_t>(selIndices[0])].str.GetString());
    else
        prompt.Format(tx.confirm_del_multi, static_cast<int>(selIndices.size()));

    if (CCommon::MessageBoxDark(GetParent()->GetSafeHwnd(), prompt, APP_NAME, MB_YESNO | MB_ICONWARNING) != IDYES)
        return;

    std::vector<std::tuple<int, int, int>> datesToRemove;
    for (int idx : selIndices)
    {
        const auto& r = m_displayed_rows[static_cast<size_t>(idx)];
        datesToRemove.insert(datesToRemove.end(), r.dates.begin(), r.dates.end());
    }

    if (CMetricsMonitorDlg* pMain = CMetricsMonitorDlg::Instance())
    {
        pMain->DeleteHistoryTrafficDates(datesToRemove);
        ShowListData();
        if (CHistoryTrafficDlg* pParentDlg = dynamic_cast<CHistoryTrafficDlg*>(GetParent()->GetParent()))
            pParentDlg->m_tab2_dlg.RefreshData();
        else if (CHistoryTrafficDlg* pParentDlg2 = dynamic_cast<CHistoryTrafficDlg*>(GetParent()))
            pParentDlg2->m_tab2_dlg.RefreshData();
    }
}

void CHistoryTrafficListDlg::ShowRowContextMenu(CPoint screenPt)
{
    auto tx = LocalizedExtras::GetHistorySortMenuTexts();
    int selCount = m_history_list.GetSelectedCount();

    CMenu menu;
    menu.CreatePopupMenu();
    menu.AppendMenuW(MF_STRING | (selCount == 1 ? MF_ENABLED : MF_GRAYED), ID_HIST_ROW_DETAILS, tx.menu_details);
    menu.AppendMenuW(MF_STRING | (selCount >= 1 ? MF_ENABLED : MF_GRAYED), ID_HIST_ROW_COPY, tx.menu_copy);
    menu.AppendMenuW(MF_SEPARATOR, 0, L"");

    CMenu sortSub;
    sortSub.CreatePopupMenu();
    sortSub.AppendMenuW(MF_STRING, ID_HIST_SORT_DATE, CCommon::LoadText(IDS_DATE));
    sortSub.AppendMenuW(MF_STRING, ID_HIST_SORT_UP, CCommon::LoadText(IDS_UPLOAD));
    sortSub.AppendMenuW(MF_STRING, ID_HIST_SORT_DOWN, CCommon::LoadText(IDS_DOWNLOAD));
    sortSub.AppendMenuW(MF_STRING, ID_HIST_SORT_TOTAL, CCommon::LoadText(IDS_TRAFFIC_USED));
    sortSub.AppendMenuW(MF_SEPARATOR, 0, L"");
    sortSub.AppendMenuW(MF_STRING, ID_HIST_SORT_DESC, tx.menu_desc);
    sortSub.AppendMenuW(MF_STRING, ID_HIST_SORT_ASC, tx.menu_asc);
    sortSub.CheckMenuRadioItem(ID_HIST_SORT_DATE, ID_HIST_SORT_TOTAL, ID_HIST_SORT_DATE + m_sort_col, MF_BYCOMMAND);
    sortSub.CheckMenuRadioItem(ID_HIST_SORT_DESC, ID_HIST_SORT_ASC, m_sort_asc ? ID_HIST_SORT_ASC : ID_HIST_SORT_DESC, MF_BYCOMMAND);
    CMenuIcon::ApplyBlueRadioMarks(sortSub.GetSafeHmenu(), ID_HIST_SORT_DATE, ID_HIST_SORT_TOTAL, false);
    CMenuIcon::ApplyBlueRadioMarks(sortSub.GetSafeHmenu(), ID_HIST_SORT_DESC, ID_HIST_SORT_ASC, false);
    menu.AppendMenuW(MF_POPUP, reinterpret_cast<UINT_PTR>(sortSub.GetSafeHmenu()), tx.menu_sort);

    CMenu scaleSub;
    scaleSub.CreatePopupMenu();
    scaleSub.AppendMenuW(MF_STRING, ID_HIST_SCALE_LIN, CCommon::LoadText(IDS_LINEAR_SCALE));
    scaleSub.AppendMenuW(MF_STRING, ID_HIST_SCALE_LOG, CCommon::LoadText(IDS_LOG_SCALE));
    scaleSub.CheckMenuRadioItem(ID_HIST_SCALE_LIN, ID_HIST_SCALE_LOG,
        theApp.m_cfg_data.m_use_log_scale ? ID_HIST_SCALE_LOG : ID_HIST_SCALE_LIN, MF_BYCOMMAND);
    CMenuIcon::ApplyBlueRadioMarks(scaleSub.GetSafeHmenu(), ID_HIST_SCALE_LIN, ID_HIST_SCALE_LOG, false);
    std::wstring scaleLbl = theApp.m_str_table.LoadText(L"TXT_FIGURE_VIEW_SCALE");
    while (!scaleLbl.empty() && (scaleLbl.back() == L':' || scaleLbl.back() == L'\xFF1A' || scaleLbl.back() == L' '))
        scaleLbl.pop_back();
    menu.AppendMenuW(MF_POPUP, reinterpret_cast<UINT_PTR>(scaleSub.GetSafeHmenu()), scaleLbl.c_str());

    menu.AppendMenuW(MF_SEPARATOR, 0, L"");
    menu.AppendMenuW(MF_STRING | (selCount >= 1 ? MF_ENABLED : MF_GRAYED), ID_HIST_ROW_DELETE, tx.menu_delete);

    UINT cmd = static_cast<UINT>(menu.TrackPopupMenu(TPM_RETURNCMD | TPM_RIGHTBUTTON, screenPt.x, screenPt.y, this));
    switch (cmd)
    {
    case ID_HIST_ROW_DETAILS: ShowSelectedRowDetails(); break;
    case ID_HIST_ROW_COPY:    CopySelectedRows(); break;
    case ID_HIST_ROW_DELETE:  DeleteSelectedRows(); break;
    case ID_HIST_SORT_DATE:   ApplySort(0, (m_sort_col == 0) ? !m_sort_asc : m_oldest_first); break;
    case ID_HIST_SORT_UP:     ApplySort(1, (m_sort_col == 1) ? !m_sort_asc : false); break;
    case ID_HIST_SORT_DOWN:   ApplySort(2, (m_sort_col == 2) ? !m_sort_asc : false); break;
    case ID_HIST_SORT_TOTAL:  ApplySort(3, (m_sort_col == 3) ? !m_sort_asc : false); break;
    case ID_HIST_SORT_DESC:   ApplySort(m_sort_col, false); break;
    case ID_HIST_SORT_ASC:    ApplySort(m_sort_col, true); break;
    case ID_HIST_SCALE_LIN:
        theApp.m_cfg_data.m_use_log_scale = false;
        m_view_scale_combo.SetCurSel(0);
        m_history_list.SetDrawItemRangInLogScale(false);
        theApp.SaveConfig();
        break;
    case ID_HIST_SCALE_LOG:
        theApp.m_cfg_data.m_use_log_scale = true;
        m_view_scale_combo.SetCurSel(1);
        m_history_list.SetDrawItemRangInLogScale(true);
        theApp.SaveConfig();
        break;
    default: break;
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
    ON_CBN_SELCHANGE(IDC_HIST_SORT_CMB, &CHistoryTrafficListDlg::OnCbnSelchangeSortByCombo)
    ON_BN_CLICKED(IDC_HIST_SORT_DIR, &CHistoryTrafficListDlg::OnBnClickedSortDirBtn)
    ON_NOTIFY(LVN_COLUMNCLICK, IDC_HISTORY_INFO_LIST, &CHistoryTrafficListDlg::OnLvnColumnclickHistoryList)
    ON_NOTIFY(NM_DBLCLK, IDC_HISTORY_INFO_LIST, &CHistoryTrafficListDlg::OnNMDblclkHistoryList)
END_MESSAGE_MAP()

BOOL CHistoryTrafficListDlg::OnInitDialog()
{
	CTabDlg::OnInitDialog();

	// Initialize list control
	m_history_list.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_LABELTIP | LVS_EX_DOUBLEBUFFER);
    std::vector<int> widths;
    CalculateColumeWidth(widths);
    m_col_base_names[0] = CCommon::LoadText(IDS_DATE);
    m_col_base_names[1] = CCommon::LoadText(IDS_UPLOAD);
    m_col_base_names[2] = CCommon::LoadText(IDS_DOWNLOAD);
    m_col_base_names[3] = CCommon::LoadText(IDS_TRAFFIC_USED);
    m_col_base_names[4] = CCommon::LoadText(IDS_FIGURE);
    m_history_list.InsertColumn(0, m_col_base_names[0], LVCFMT_LEFT, widths[0]);
	m_history_list.InsertColumn(1, m_col_base_names[1], LVCFMT_RIGHT, widths[1]);
	m_history_list.InsertColumn(2, m_col_base_names[2], LVCFMT_RIGHT, widths[2]);
	m_history_list.InsertColumn(3, m_col_base_names[3], LVCFMT_RIGHT, widths[3]);
	m_history_list.InsertColumn(4, m_col_base_names[4], LVCFMT_LEFT, widths[4]);

    m_history_list.EnableDrawItemRange();
    m_history_list.SetDrawItemRangeRow(4);
    m_history_list.SetDrawItemRangMargin(theApp.DPI(4));
    m_history_list.SetDrawItemRangInLogScale(theApp.m_cfg_data.m_use_log_scale);

    // Initialize existing toolbar combos
    m_view_type_combo.AddString(CCommon::LoadText(IDS_DAY_VIEW));
    m_view_type_combo.AddString(CCommon::LoadText(IDS_WEEK_VIEW));
    m_view_type_combo.AddString(CCommon::LoadText(IDS_MONTH_VIEW));
    m_view_type_combo.AddString(CCommon::LoadText(IDS_QUARTER_VIEW));
    m_view_type_combo.AddString(CCommon::LoadText(IDS_YEAR_VIEW));
    m_view_type_combo.SetCurSel(static_cast<int>(theApp.m_cfg_data.m_view_type));

    m_view_scale_combo.AddString(CCommon::LoadText(IDS_LINEAR_SCALE));
    m_view_scale_combo.AddString(CCommon::LoadText(IDS_LOG_SCALE));
    m_view_scale_combo.SetCurSel(theApp.m_cfg_data.m_use_log_scale ? 1 : 0);

    // Create organized "Sort by:" label + combo + clear direction button paired with View type & Chart scale
    auto tx = LocalizedExtras::GetHistorySortMenuTexts();
    auto uiTx = LocalizedExtras::GetHistorySortUiTexts();
    m_sort_by_label.Create(tx.lbl_sort, WS_CHILD | WS_VISIBLE | SS_LEFT | SS_CENTERIMAGE,
        CRect(0, 0, 80, 20), this, IDC_HIST_SORT_LBL);
    m_sort_by_combo.Create(WS_CHILD | WS_VISIBLE | WS_TABSTOP | CBS_DROPDOWNLIST | WS_VSCROLL,
        CRect(0, 0, 120, 160), this, IDC_HIST_SORT_CMB);
    m_sort_dir_btn.Create(uiTx.dir_newest, WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
        CRect(0, 0, 88, 22), this, IDC_HIST_SORT_DIR);
    m_tips_card.Create(L"", WS_CHILD | WS_VISIBLE, CRect(0, 0, 100, 60), this, IDC_HIST_TIPS_CRD);
    if (CFont* pF = GetFont())
    {
        m_sort_by_label.SetFont(pF);
        m_sort_by_combo.SetFont(pF);
        m_sort_dir_btn.SetFont(pF);
        m_tips_card.SetFont(pF);
    }
    m_sort_by_combo.AddString(CCommon::LoadText(IDS_DATE));
    m_sort_by_combo.AddString(CCommon::LoadText(IDS_UPLOAD));
    m_sort_by_combo.AddString(CCommon::LoadText(IDS_DOWNLOAD));
    m_sort_by_combo.AddString(CCommon::LoadText(IDS_TRAFFIC_USED));
    DarkMode::ApplyToControl(m_sort_by_combo.GetSafeHwnd());
    DarkMode::ApplyToControl(m_sort_dir_btn.GetSafeHwnd());
    ::SetWindowSubclass(m_tips_card.GetSafeHwnd(), HistoryTipsCardProc, 0x77E1, 0);

    m_toolTip.Create(this);
    DarkMode::ApplyToTooltip(m_toolTip.GetSafeHwnd());
    m_toolTip.SetMaxTipWidth(theApp.DPI(420));
    m_toolTip.AddTool(&m_sort_by_label, tx.tip_sort);
    m_toolTip.AddTool(&m_sort_by_combo, tx.tip_sort);
    m_toolTip.AddTool(&m_sort_dir_btn, uiTx.tip_dir);

    m_oldest_first = theApp.m_cfg_data.m_history_oldest_first;
    m_sort_col = (theApp.m_cfg_data.m_history_sort_col >= 0 && theApp.m_cfg_data.m_history_sort_col <= 3)
        ? theApp.m_cfg_data.m_history_sort_col : 0;
    m_sort_asc = (m_sort_col == 0) ? m_oldest_first : theApp.m_cfg_data.m_history_sort_asc;
    m_sort_by_combo.SetCurSel(m_sort_col);

    ShowListData();
    LayoutToolbar();

    CCommon::LoadMenuResource(m_menu, IDR_HISTORY_TRAFFIC_MENU);
	return TRUE;
}

BOOL CHistoryTrafficListDlg::PreTranslateMessage(MSG* pMsg)
{
    if (m_toolTip.GetSafeHwnd())
        m_toolTip.RelayEvent(pMsg);
    if (pMsg->hwnd == m_history_list.GetSafeHwnd() && pMsg->message == WM_KEYDOWN)
    {
        if (pMsg->wParam == VK_DELETE)
        {
            DeleteSelectedRows();
            return TRUE;
        }
        if (pMsg->wParam == VK_RETURN)
        {
            ShowSelectedRowDetails();
            return TRUE;
        }
        if (pMsg->wParam == 'C' && (::GetKeyState(VK_CONTROL) & 0x8000))
        {
            CopySelectedRows();
            return TRUE;
        }
    }
    return CTabDlg::PreTranslateMessage(pMsg);
}

BOOL CHistoryTrafficListDlg::OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult)
{
	LPNMHDR lpnmhdr = reinterpret_cast<LPNMHDR>(lParam);
	if (lpnmhdr && lpnmhdr->code == NM_RCLICK)
	{
		CPoint point;
		GetCursorPos(&point);
		CPoint screenPt = point;
		m_history_list.ScreenToClient(&point);
		CWnd* pWnd = m_history_list.ChildWindowFromPoint(point);
		CHeaderCtrl* pHeader = m_history_list.GetHeaderCtrl();
		if (pHeader && pWnd && pWnd->GetSafeHwnd() == pHeader->GetSafeHwnd())
		{
			CRect item_rect;
			pHeader->GetItemRect(4, item_rect);
			if (item_rect.PtInRect(point))
			{
				CMenu* pMenu = m_menu.GetSubMenu(0);
				if (pMenu)
					pMenu->TrackPopupMenu(TPM_RIGHTBUTTON, screenPt.x, screenPt.y, this);
			}
			return TRUE;
		}
		if (lpnmhdr->hwndFrom == m_history_list.GetSafeHwnd())
		{
			LVHITTESTINFO hti{};
			hti.pt = point;
			int hit = m_history_list.HitTest(&hti);
			if (hit >= 0 && (m_history_list.GetItemState(hit, LVIS_SELECTED) & LVIS_SELECTED) == 0)
			{
				for (int i = 0; i < m_history_list.GetItemCount(); ++i)
					m_history_list.SetItemState(i, 0, LVIS_SELECTED | LVIS_FOCUSED);
				m_history_list.SetItemState(hit, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
			}
			ShowRowContextMenu(screenPt);
			return TRUE;
		}
	}
	return CTabDlg::OnNotify(wParam, lParam, pResult);
}

void CHistoryTrafficListDlg::OnInitMenu(CMenu* pMenu)
{
	CTabDlg::OnInitMenu(pMenu);
	if (theApp.m_cfg_data.m_use_log_scale)
		pMenu->CheckMenuRadioItem(ID_USE_LINEAR_SCALE, ID_USE_LOG_SCALE, ID_USE_LOG_SCALE, MF_BYCOMMAND | MF_CHECKED);
	else
		pMenu->CheckMenuRadioItem(ID_USE_LINEAR_SCALE, ID_USE_LOG_SCALE, ID_USE_LINEAR_SCALE, MF_BYCOMMAND | MF_CHECKED);
	CMenuIcon::ApplyBlueRadioMarks(pMenu->GetSafeHmenu(), ID_USE_LINEAR_SCALE, ID_USE_LOG_SCALE, false);
}

void CHistoryTrafficListDlg::OnUseLinearScale()
{
	theApp.m_cfg_data.m_use_log_scale = false;
	if (::IsWindow(m_view_scale_combo.GetSafeHwnd()))
		m_view_scale_combo.SetCurSel(0);
	m_history_list.SetDrawItemRangInLogScale(false);
	theApp.SaveConfig();
}

void CHistoryTrafficListDlg::OnUseLogScale()
{
	theApp.m_cfg_data.m_use_log_scale = true;
	if (::IsWindow(m_view_scale_combo.GetSafeHwnd()))
		m_view_scale_combo.SetCurSel(1);
	m_history_list.SetDrawItemRangInLogScale(true);
	theApp.SaveConfig();
}

int CHistoryTrafficListDlg::GetDesiredToolbarWidth() const
{
    if (!::IsWindow(m_hWnd) || !::IsWindow(m_view_type_combo.GetSafeHwnd()) || !::IsWindow(m_view_scale_combo.GetSafeHwnd()))
        return 0;
    HWND hTypeLbl = ::GetWindow(m_view_type_combo.GetSafeHwnd(), GW_HWNDPREV);
    HWND hScaleLbl = ::GetWindow(m_view_scale_combo.GetSafeHwnd(), GW_HWNDPREV);
    if (!hTypeLbl || !hScaleLbl)
        return 0;
    auto S = [](int v) { return theApp.DPI(v); };
    auto uiTx = LocalizedExtras::GetHistorySortUiTexts();
    int wTypeLbl = DarkMode::MeasureControlTextWidth(hTypeLbl) + S(6);
    int needTypeCmb = (std::max)(S(84), MeasureMaxComboTextW(m_view_type_combo) + S(32));
    int wSortLbl = m_sort_by_label.GetSafeHwnd() ? (DarkMode::MeasureControlTextWidth(m_sort_by_label.GetSafeHwnd()) + S(6)) : 0;
    int needSortCmb = m_sort_by_combo.GetSafeHwnd() ? (std::max)(S(102), MeasureMaxComboTextW(m_sort_by_combo) + S(32)) : 0;
    int needDirBtn = 0;
    if (m_sort_dir_btn.GetSafeHwnd() && ::IsWindow(m_sort_dir_btn.GetSafeHwnd()))
    {
        if (HDC hdc = ::GetDC(m_sort_dir_btn.GetSafeHwnd()))
        {
            HFONT hF = reinterpret_cast<HFONT>(m_sort_dir_btn.SendMessage(WM_GETFONT, 0, 0));
            HGDIOBJ oldF = hF ? ::SelectObject(hdc, hF) : nullptr;
            const wchar_t* samples[4] = { uiTx.dir_newest, uiTx.dir_oldest, uiTx.dir_largest, uiTx.dir_smallest };
            for (const wchar_t* sp : samples)
            {
                RECT rcM{};
                ::DrawTextW(hdc, sp, -1, &rcM, DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX);
                needDirBtn = (std::max)(needDirBtn, static_cast<int>(rcM.right - rcM.left) + S(18));
            }
            if (oldF) ::SelectObject(hdc, oldF);
            ::ReleaseDC(m_sort_dir_btn.GetSafeHwnd(), hdc);
        }
        needDirBtn = (std::max)(S(78), needDirBtn);
    }
    int wScaleLbl = DarkMode::MeasureControlTextWidth(hScaleLbl) + S(6);
    int needScaleCmb = (std::max)(S(136), MeasureMaxComboTextW(m_view_scale_combo) + S(38));
    int total = S(24) + wTypeLbl + S(5) + needTypeCmb + S(12) + wScaleLbl + S(5) + needScaleCmb;
    if (wSortLbl > 0 && needSortCmb > 0)
        total += S(12) + wSortLbl + S(5) + needSortCmb + S(5) + needDirBtn;
    return total;
}

void CHistoryTrafficListDlg::OnLvnColumnclickHistoryList(NMHDR* pNMHDR, LRESULT* pResult)
{
    auto* pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
    int col = pNMLV ? pNMLV->iSubItem : -1;
    // Columns 0..3 are sortable (Date, Upload, Download, Total Traffic); column 4 (Chart) is intentionally ignored
    if (col >= 0 && col <= 3)
    {
        bool nextAsc = (col == m_sort_col) ? !m_sort_asc : ((col == 0) ? m_oldest_first : false);
        ApplySort(col, nextAsc);
    }
    if (pResult) *pResult = 0;
}

void CHistoryTrafficListDlg::OnNMDblclkHistoryList(NMHDR* /*pNMHDR*/, LRESULT* pResult)
{
    ShowSelectedRowDetails();
    if (pResult) *pResult = 0;
}

void CHistoryTrafficListDlg::OnCbnSelchangeSortByCombo()
{
    int sel = m_sort_by_combo.GetCurSel();
    if (sel >= 0 && sel <= 3)
    {
        bool nextAsc = (sel == 0) ? m_oldest_first : false;
        ApplySort(sel, nextAsc);
    }
}

void CHistoryTrafficListDlg::OnBnClickedSortDirBtn()
{
    ApplySort(m_sort_col, !m_sort_asc);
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
    CRect rcClient{}, rcT{}, rcTC{}, rcS{}, rcSC{}, rcList{};
    GetClientRect(&rcClient);
    ::GetWindowRect(hTypeLbl, &rcT); ScreenToClient(&rcT);
    m_view_type_combo.GetWindowRect(&rcTC); ScreenToClient(&rcTC);
    ::GetWindowRect(hScaleLbl, &rcS); ScreenToClient(&rcS);
    m_view_scale_combo.GetWindowRect(&rcSC); ScreenToClient(&rcSC);
    m_history_list.GetWindowRect(&rcList); ScreenToClient(&rcList);

    bool hasSort = (m_sort_by_label.GetSafeHwnd() != nullptr && m_sort_by_combo.GetSafeHwnd() != nullptr);
    bool hasDir = (hasSort && m_sort_dir_btn.GetSafeHwnd() != nullptr);
    int gap = S(5);
    int groupGap = S(10);
    int listL = S(8);
    int listW = (std::max)(S(220), static_cast<int>(rcClient.right) - 2 * listL);
    int listR = listL + listW;

    int wTypeLbl = DarkMode::MeasureControlTextWidth(hTypeLbl) + S(6);
    int wSortLbl = hasSort ? (DarkMode::MeasureControlTextWidth(m_sort_by_label.GetSafeHwnd()) + S(6)) : 0;
    int wScaleLbl = DarkMode::MeasureControlTextWidth(hScaleLbl) + S(6);

    int needTypeCmb = (std::max)(S(80), MeasureMaxComboTextW(m_view_type_combo) + S(30));
    int needSortCmb = hasSort ? (std::max)(S(96), MeasureMaxComboTextW(m_sort_by_combo) + S(30)) : 0;
    int needScaleCmb = (std::max)(S(128), MeasureMaxComboTextW(m_view_scale_combo) + S(36));
    int dirBtnW = 0;
    if (hasDir)
    {
        auto uiTx = LocalizedExtras::GetHistorySortUiTexts();
        if (HDC hdc = ::GetDC(m_sort_dir_btn.GetSafeHwnd()))
        {
            HFONT hF = reinterpret_cast<HFONT>(m_sort_dir_btn.SendMessage(WM_GETFONT, 0, 0));
            HGDIOBJ oldF = hF ? ::SelectObject(hdc, hF) : nullptr;
            const wchar_t* samples[4] = { uiTx.dir_newest, uiTx.dir_oldest, uiTx.dir_largest, uiTx.dir_smallest };
            for (const wchar_t* sp : samples)
            {
                RECT rcM{};
                ::DrawTextW(hdc, sp, -1, &rcM, DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX);
                dirBtnW = (std::max)(dirBtnW, static_cast<int>(rcM.right - rcM.left) + S(16));
            }
            if (oldF) ::SelectObject(hdc, oldF);
            ::ReleaseDC(m_sort_dir_btn.GetSafeHwnd(), hdc);
        }
        dirBtnW = (std::max)(S(74), dirBtnW);
    }

    int fixedOverhead = wTypeLbl + gap + wScaleLbl + gap + groupGap
        + (hasSort ? (wSortLbl + gap + groupGap + (hasDir ? (gap + dirBtnW) : 0)) : 0);
    int availCombos = (std::max)(S(170), listW - fixedOverhead);
    int sumNeed = needTypeCmb + needSortCmb + needScaleCmb;
    int typeW = needTypeCmb;
    int sortW = needSortCmb;
    int scaleW = needScaleCmb;
    if (sumNeed > availCombos)
    {
        double factor = static_cast<double>(availCombos) / static_cast<double>(sumNeed);
        typeW = (std::max)(S(58), static_cast<int>(std::floor(needTypeCmb * factor)));
        sortW = hasSort ? (std::max)(S(64), static_cast<int>(std::floor(needSortCmb * factor))) : 0;
        scaleW = (std::max)(S(80), availCombos - typeW - sortW);
    }

    int x = listL;
    ::SetWindowPos(hTypeLbl, nullptr, x, rcT.top, wTypeLbl, rcT.Height(), SWP_NOZORDER | SWP_NOACTIVATE);
    x += wTypeLbl + gap;
    m_view_type_combo.SetWindowPos(nullptr, x, rcTC.top, typeW, rcTC.Height(), SWP_NOZORDER | SWP_NOACTIVATE);
    x += typeW + groupGap;

    if (hasSort)
    {
        m_sort_by_label.SetWindowPos(nullptr, x, rcT.top, wSortLbl, rcT.Height(), SWP_NOZORDER | SWP_NOACTIVATE);
        x += wSortLbl + gap;
        m_sort_by_combo.SetWindowPos(nullptr, x, rcTC.top, sortW, rcTC.Height(), SWP_NOZORDER | SWP_NOACTIVATE);
        x += sortW;
        if (hasDir)
        {
            x += gap;
            m_sort_dir_btn.SetWindowPos(nullptr, x, rcTC.top, dirBtnW, rcTC.Height(), SWP_NOZORDER | SWP_NOACTIVATE);
            x += dirBtnW;
        }
        x += groupGap;
    }

    ::SetWindowPos(hScaleLbl, nullptr, x, rcS.top, wScaleLbl, rcS.Height(), SWP_NOZORDER | SWP_NOACTIVATE);
    x += wScaleLbl + gap;
    int remain = listR - x;
    if (remain >= S(70))
        scaleW = (std::min)(scaleW, remain);
    m_view_scale_combo.SetWindowPos(nullptr, x, rcSC.top, scaleW, rcSC.Height(), SWP_NOZORDER | SWP_NOACTIVATE);

    // Position ListView cleanly above the 3 blue tips card at the bottom
    int tipsH = MeasureTipsCardHeight(listW);
    int listTop = rcList.top;
    int bottomPad = S(8);
    int listBot = (std::max)(listTop + S(100), static_cast<int>(rcClient.bottom) - bottomPad - tipsH - S(8));
    m_history_list.SetWindowPos(nullptr, listL, listTop, listW, listBot - listTop, SWP_NOZORDER | SWP_NOACTIVATE);
    if (m_tips_card.GetSafeHwnd())
    {
        m_tips_card.SetWindowPos(nullptr, listL, listBot + S(8), listW, tipsH, SWP_NOZORDER | SWP_NOACTIVATE);
        m_tips_card.Invalidate(FALSE);
    }

    ::InvalidateRect(hTypeLbl, nullptr, TRUE);
    if (hasSort) ::InvalidateRect(m_sort_by_label.GetSafeHwnd(), nullptr, TRUE);
    ::InvalidateRect(hScaleLbl, nullptr, TRUE);
}

void CHistoryTrafficListDlg::OnSize(UINT nType, int cx, int cy)
{
    CTabDlg::OnSize(nType, cx, cy);
    if (nType != SIZE_MINIMIZED)
    {
        LayoutToolbar();
        std::vector<int> widths;
        if (CalculateColumeWidth(widths))
        {
            for (size_t i = 0; i < widths.size(); i++)
                m_history_list.SetColumnWidth(static_cast<int>(i), widths[i]);
        }
    }
}

void CHistoryTrafficListDlg::OnCbnSelchangeViewTypeCombo()
{
    theApp.m_cfg_data.m_view_type = static_cast<HistoryTrafficViewType>(m_view_type_combo.GetCurSel());
    theApp.SaveConfig();
    ShowListData();
}

void CHistoryTrafficListDlg::OnCbnSelchangeViewScaleCombo()
{
    theApp.m_cfg_data.m_use_log_scale = (m_view_scale_combo.GetCurSel() != 0);
    theApp.SaveConfig();
    m_history_list.SetDrawItemRangInLogScale(theApp.m_cfg_data.m_use_log_scale);
}
