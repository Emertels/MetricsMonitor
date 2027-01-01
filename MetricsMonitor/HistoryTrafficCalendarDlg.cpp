// HistoryTrafficCalendarDlg.cpp: implementation file
//

#include "stdafx.h"
#include "WIC.h"
#include "DarkModeHelper.h"
#include "LocalizedExtras.h"
#include "MetricsMonitor.h"
#include "HistoryTrafficCalendarDlg.h"
#include "afxdialogex.h"
#include "DrawCommonHelper.h"


// CHistoryTrafficCalendarDlg dialog

IMPLEMENT_DYNAMIC(CHistoryTrafficCalendarDlg, CTabDlg)

CHistoryTrafficCalendarDlg::CHistoryTrafficCalendarDlg(deque<HistoryTraffic>& history_traffics, CWnd* pParent /*=nullptr*/)
    : CTabDlg(IDD_HISTORY_TRAFFIC_CALENDAR_DIALOG, pParent), m_history_traffics(history_traffics)
{

}

CHistoryTrafficCalendarDlg::~CHistoryTrafficCalendarDlg()
{
}

void CHistoryTrafficCalendarDlg::SetDayTraffic()
{
    for (int i{}; i < CALENDAR_HEIGHT; i++)
    {
        for (int j{}; j < CALENDAR_WIDTH; j++)
        {
            HistoryTraffic history_traffic;
            history_traffic.year = m_year;
            history_traffic.month = m_month;
            history_traffic.day = m_calendar[i][j].day;
            //Use binary search to look up traffic for each date in the calendar
            if (history_traffic.day > 0)
            {
                if (std::binary_search(m_history_traffics.begin(), m_history_traffics.end(), history_traffic, HistoryTraffic::DateGreater))
                {
                    auto iter = std::lower_bound(m_history_traffics.begin(), m_history_traffics.end(), history_traffic, HistoryTraffic::DateGreater);
                    if (iter != m_history_traffics.end())
                    {
                        m_calendar[i][j].up_traffic = iter->up_kBytes;
                        m_calendar[i][j].down_traffic = iter->down_kBytes;
                        m_calendar[i][j].mixed = iter->mixed;

                    }
                }
            }
        }
    }
}

void CHistoryTrafficCalendarDlg::MonthSelectChanged()
{
    CCalendarHelper::GetCalendar(m_year, m_month, m_calendar, theApp.m_cfg_data.m_sunday_first);
    SetDayTraffic();
    CalculateMonthTotalTraffic();
    InvalidateRect(m_draw_rect);
}

void CHistoryTrafficCalendarDlg::CalculateMonthTotalTraffic()
{
    m_month_total_upload = 0;
    m_month_total_download = 0;
    for (int i{}; i < CALENDAR_HEIGHT; i++)
    {
        for (int j{}; j < CALENDAR_WIDTH; j++)
        {
            m_month_total_upload += m_calendar[i][j].up_traffic;
            m_month_total_download += m_calendar[i][j].down_traffic;
        }
    }
}

void CHistoryTrafficCalendarDlg::SetComboSel()
{
    int cnt{};
    int year_selected;
    for (int i{ m_year_max }; i >= m_year_min; i--)
    {
        if (i == m_year)
            year_selected = cnt;
        cnt++;
    }
    m_year_combo.SetCurSel(year_selected);
    m_month_combo.SetCurSel(m_month - 1);
}

void CHistoryTrafficCalendarDlg::DoDataExchange(CDataExchange* pDX)
{
    CTabDlg::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_YEAR_COMBO, m_year_combo);
    DDX_Control(pDX, IDC_MONTH_COMBO, m_month_combo);
}


bool CHistoryTrafficCalendarDlg::IsWeekend(int index)
{
    if (theApp.m_cfg_data.m_sunday_first)
        return (index == 0 || index == 6);
    else
        return (index == 5 || index == 6);
}

CString CHistoryTrafficCalendarDlg::GetWeekdayString(int index)
{
    if (!theApp.m_cfg_data.m_sunday_first)
    {
        index++;
        if (index > 6)
            index = 0;
    }
    switch (index)
    {
    case 0:
        return CCommon::LoadText(IDS_SUNDAY);
    case 1:
        return CCommon::LoadText(IDS_MONDAY);
    case 2:
        return CCommon::LoadText(IDS_TUESDAY);
    case 3:
        return CCommon::LoadText(IDS_WEDNESDAY);
    case 4:
        return CCommon::LoadText(IDS_THURSDAY);
    case 5:
        return CCommon::LoadText(IDS_FRIDAY);
    case 6:
        return CCommon::LoadText(IDS_SATURDAY);
    }
    return CString();
}

BEGIN_MESSAGE_MAP(CHistoryTrafficCalendarDlg, CTabDlg)
    ON_WM_PAINT()
    ON_WM_SIZE()
    ON_CBN_SELCHANGE(IDC_YEAR_COMBO, &CHistoryTrafficCalendarDlg::OnCbnSelchangeYearCombo)
    ON_CBN_SELCHANGE(IDC_MONTH_COMBO, &CHistoryTrafficCalendarDlg::OnCbnSelchangeMonthCombo)
    ON_WM_MOUSEMOVE()
    ON_BN_CLICKED(IDC_PREVIOUS_BUTTON, &CHistoryTrafficCalendarDlg::OnBnClickedPreviousButton)
    ON_BN_CLICKED(IDC_NEXT_BUTTON, &CHistoryTrafficCalendarDlg::OnBnClickedNextButton)
    ON_WM_MOUSEWHEEL()
    ON_BN_CLICKED(IDC_MENU_BUTTON, &CHistoryTrafficCalendarDlg::OnBnClickedMenuButton)
    ON_WM_INITMENU()
    ON_COMMAND(ID_FIRST_DAY_OF_WEEK_SUNDAY, &CHistoryTrafficCalendarDlg::OnFirstDayOfWeekSunday)
    ON_COMMAND(ID_FIRST_DAY_OF_WEEK_MONDAY, &CHistoryTrafficCalendarDlg::OnFirstDayOfWeekMonday)
    ON_COMMAND(ID_CALENDAR_JUMP_TO_TODAY, &CHistoryTrafficCalendarDlg::OnCalendarJumpToToday)
END_MESSAGE_MAP()


// CHistoryTrafficCalendarDlg message handlers


BOOL CHistoryTrafficCalendarDlg::OnInitDialog()
{
    CTabDlg::OnInitDialog();

    // TODO:  Add extra initialization here
    m_year = m_history_traffics[0].year;
    m_month = m_history_traffics[0].month;
    CCalendarHelper::GetCalendar(m_year, m_month, m_calendar, theApp.m_cfg_data.m_sunday_first);
    SetDayTraffic();
    CalculateMonthTotalTraffic();

    //Initialize Combo Box
    m_year_max = m_history_traffics[0].year;
    m_year_min = m_history_traffics.back().year;
    for (int i{ m_year_max }; i >= m_year_min; i--)
    {
        m_year_combo.AddString(CCommon::IntToString(i));
    }
    m_year_combo.SetCurSel(0);
    for (int i{ 1 }; i <= 12; i++)
    {
        m_month_combo.AddString(CCommon::IntToString(i));
    }
    m_month_combo.SetCurSel(m_month - 1);

    //Initialize tooltip
    m_tool_tips.Create(this, TTS_ALWAYSTIP | TTS_NOPREFIX);
    DarkMode::ApplyToTooltip(m_tool_tips.GetSafeHwnd());
    m_tool_tips.SetMaxTipWidth(theApp.DPI(320));        //Set a maximum width for the tooltip to allow line wrapping
    m_tool_tips.AddTool(this, _T(""));

    CCommon::LoadMenuResource(m_menu, IDR_HISTORY_TRAFFIC_MENU);

    return TRUE;  // return TRUE unless you set the focus to a control
                  // Exception: OCX property pages should return FALSE
}


void CHistoryTrafficCalendarDlg::OnSize(UINT nType, int cx, int cy)
{
    CTabDlg::OnSize(nType, cx, cy);
    if (nType != SIZE_MINIMIZED)
        Invalidate(FALSE);
}

void CHistoryTrafficCalendarDlg::OnPaint()
{
    CPaintDC dc(this);
    CRect clientRect{};
    GetClientRect(&clientRect);
    const int width = theApp.DPI(40);       // Width of each cell in the calendar
    const int height = theApp.DPI(30);      // Height of each row in the calendar
    const int calW = CALENDAR_WIDTH * width;
    const int calH = (CALENDAR_HEIGHT + 1) * height + theApp.DPI(2);
    m_draw_rect.left = m_start_x;
    m_draw_rect.top = m_start_y;
    m_draw_rect.right = (std::max)(static_cast<int>(m_draw_rect.left) + calW + theApp.DPI(8), static_cast<int>(clientRect.right) - m_start_x);
    m_draw_rect.bottom = (std::max)(static_cast<int>(m_draw_rect.top) + calH + theApp.DPI(62), static_cast<int>(clientRect.bottom) - theApp.DPI(8));

    CDrawDoubleBuffer draw_double_buffer(&dc, m_draw_rect);
    HDC hdc = draw_double_buffer.GetMemDC()->GetSafeHdc();

    CDrawCommon draw;
    draw.Create(draw_double_buffer.GetMemDC(), this);
    draw.FillRect(CRect(0, 0, m_draw_rect.Width(), m_draw_rect.Height()), DarkMode::BG_COLOR);

    int activeDays = 0;
    int totalMonthDays = 0;
    int bucketCounts[5]{};
    unsigned __int64 peakTraffic = 0;
    int peakDay = 0;
    unsigned __int64 lowTraffic = 0;
    int lowDay = 0;
    const bool hasHistory = !m_history_traffics.empty();

    CRect rect{ 0, 0, width, height };
    // Draw day-of-week row
    for (int i{}; i < CALENDAR_WIDTH; i++)
    {
        rect.MoveToX(i * width);
        if (IsWeekend(i))
            draw.SetBackColor(RGB(142, 53, 53));
        else if (i % 2 == 0)
            draw.SetBackColor(RGB(20, 74, 117));
        else
            draw.SetBackColor(RGB(25, 88, 139));
        draw.DrawWindowText(rect, GetWeekdayString(i), RGB(240, 240, 240), IDrawCommon::Alignment::CENTER, true);
    }

    // Draw calendar cells & gather monthly stats
    for (int i{}; i < CALENDAR_HEIGHT; i++)
    {
        for (int j{}; j < CALENDAR_WIDTH; j++)
        {
            rect.MoveToXY(j * width, height + theApp.DPI(2) + i * height);
            m_calendar[i][j].rect = rect;
            if (IsWeekend(j))
                draw.SetBackColor(((i + j) % 2 == 0) ? RGB(60, 39, 41) : RGB(68, 45, 48));
            else
                draw.SetBackColor(((i + j) % 2 == 0) ? RGB(38, 50, 62) : RGB(43, 56, 70));
            draw.FillRectWithBackColor(rect);

            const int dNum = m_calendar[i][j].day;
            if (dNum > 0)
            {
                ++totalMonthDays;
                CRect day_rect{ rect };
                day_rect.bottom -= (rect.Height() / 2);
                draw.DrawWindowText(day_rect, CCommon::IntToString(dNum),
                    IsWeekend(j) ? RGB(246, 210, 210) : RGB(232, 237, 242), IDrawCommon::Alignment::CENTER, true);

                if (hasHistory && m_year == m_history_traffics[0].year && m_month == m_history_traffics[0].month && dNum == m_history_traffics[0].day)
                    draw.DrawRectOutLine(rect, IsWeekend(j) ? RGB(218, 91, 91) : RGB(1, 133, 238), theApp.DPI(2));

                unsigned __int64 dayTot = static_cast<unsigned __int64>(m_calendar[i][j].traffic());
                if (dayTot > 0)
                {
                    ++activeDays;
                    int bIdx = 0;
                    COLORREF color = TRAFFIC_COLOR_BLUE;
                    if (dayTot < 1024ULL * 1024ULL) { bIdx = 0; color = TRAFFIC_COLOR_BLUE; }
                    else if (dayTot < 10ULL * 1024ULL * 1024ULL) { bIdx = 1; color = TRAFFIC_COLOR_GREEN; }
                    else if (dayTot < 100ULL * 1024ULL * 1024ULL) { bIdx = 2; color = TRAFFIC_COLOR_YELLOE; }
                    else if (dayTot < 1024ULL * 1024ULL * 1024ULL) { bIdx = 3; color = TRAFFIC_COLOR_RED; }
                    else { bIdx = 4; color = TRAFFIC_COLOR_DARK_RED; }
                    ++bucketCounts[bIdx];

                    if (dayTot > peakTraffic) { peakTraffic = dayTot; peakDay = dNum; }
                    if (lowDay == 0 || dayTot < lowTraffic) { lowTraffic = dayTot; lowDay = dNum; }

                    CRect traffic_rect;
                    traffic_rect.left = rect.left + theApp.DPI(14);
                    traffic_rect.right = traffic_rect.left + theApp.DPI(12);
                    traffic_rect.top = rect.top + theApp.DPI(16);
                    traffic_rect.bottom = traffic_rect.top + theApp.DPI(12);
                    draw.FillRect(traffic_rect, color);
                }
            }
        }
    }

    // Compute previous month total for delta comparison
    int prevY = m_year, prevM = m_month - 1;
    if (prevM <= 0) { prevM = 12; --prevY; }
    unsigned __int64 prevMonthTotal = 0;
    for (const auto& t : m_history_traffics)
    {
        if (t.year == prevY && t.month == prevM)
            prevMonthTotal += (t.up_kBytes + t.down_kBytes);
    }

    const COLORREF text_color{ DarkMode::TEXT_COLOR };
    const COLORREF muted_color = RGB(168, 176, 186);
    const COLORREF accent_color = RGB(96, 205, 255);
    const COLORREF card_bg = RGB(28, 30, 34);
    const COLORREF card_brd = RGB(64, 68, 74);
    const unsigned __int64 monthTotal = static_cast<unsigned __int64>(m_month_total_upload + m_month_total_download);
    auto stTx = LocalizedExtras::GetHistoryCalendarStatsTexts();

    auto colorForTraffic = [](unsigned __int64 kb) -> COLORREF {
        if (kb < 1024ULL * 1024ULL) return TRAFFIC_COLOR_BLUE;
        if (kb < 10ULL * 1024ULL * 1024ULL) return TRAFFIC_COLOR_GREEN;
        if (kb < 100ULL * 1024ULL * 1024ULL) return TRAFFIC_COLOR_YELLOE;
        if (kb < 1024ULL * 1024ULL * 1024ULL) return TRAFFIC_COLOR_RED;
        return TRAFFIC_COLOR_DARK_RED;
    };

    auto drawCardFrame = [&](const RECT& rcCard) {
        HBRUSH bgBr = ::CreateSolidBrush(card_bg);
        ::FillRect(hdc, &rcCard, bgBr);
        ::DeleteObject(bgBr);
        HBRUSH brdBr = ::CreateSolidBrush(card_brd);
        ::FrameRect(hdc, &rcCard, brdBr);
        ::DeleteObject(brdBr);
    };

    auto drawSummaryCard = [&](const RECT& rcCard) {
        drawCardFrame(rcCard);
        int padX = theApp.DPI(12);
        int padY = theApp.DPI(10);
        int innerL = rcCard.left + padX;
        int innerR = rcCard.right - padX;
        int innerW = (std::max)(theApp.DPI(60), innerR - innerL);
        int cy = rcCard.top + padY;

        ::SetBkMode(hdc, TRANSPARENT);
        CFont* pF = GetFont();
        HGDIOBJ oldF = (pF && pF->GetSafeHandle()) ? ::SelectObject(hdc, pF->GetSafeHandle()) : nullptr;

        // Header
        ::SetTextColor(hdc, accent_color);
        RECT rcHdr{ innerL, cy, innerR, cy + theApp.DPI(18) };
        ::DrawTextW(hdc, stTx.title_summary, -1, &rcHdr, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
        cy += theApp.DPI(22);

        // Proportional Upload vs Download bar
        double upPct = (monthTotal > 0) ? (static_cast<double>(m_month_total_upload) * 100.0 / static_cast<double>(monthTotal)) : 0.0;
        double dnPct = (monthTotal > 0) ? (100.0 - upPct) : 0.0;
        int barH = theApp.DPI(10);
        RECT rcBar{ innerL, cy, innerR, cy + barH };
        HBRUSH trkBr = ::CreateSolidBrush(RGB(44, 48, 54));
        ::FillRect(hdc, &rcBar, trkBr);
        ::DeleteObject(trkBr);
        if (monthTotal > 0)
        {
            int upW = static_cast<int>(std::lround(static_cast<double>(innerW) * upPct / 100.0));
            upW = (std::max)(0, (std::min)(innerW, upW));
            if (upW > 0)
            {
                RECT rcUp{ innerL, cy, innerL + upW, cy + barH };
                HBRUSH uBr = ::CreateSolidBrush(RGB(59, 143, 204));
                ::FillRect(hdc, &rcUp, uBr);
                ::DeleteObject(uBr);
            }
            if (upW < innerW)
            {
                RECT rcDn{ innerL + upW, cy, innerR, cy + barH };
                HBRUSH dBr = ::CreateSolidBrush(RGB(76, 204, 132));
                ::FillRect(hdc, &rcDn, dBr);
                ::DeleteObject(dBr);
            }
        }
        cy += barH + theApp.DPI(5);

        CString sUp, sDn;
        sUp.Format(L"%s: %.1f%%", CCommon::LoadText(IDS_UPLOAD).GetString(), upPct);
        sDn.Format(L"%s: %.1f%%", CCommon::LoadText(IDS_DOWNLOAD).GetString(), dnPct);
        RECT rcUL{ innerL, cy, innerL + innerW / 2, cy + theApp.DPI(16) };
        RECT rcDR{ innerL + innerW / 2, cy, innerR, cy + theApp.DPI(16) };
        ::SetTextColor(hdc, RGB(110, 195, 255));
        ::DrawTextW(hdc, sUp, -1, &rcUL, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
        ::SetTextColor(hdc, RGB(99, 227, 154));
        ::DrawTextW(hdc, sDn, -1, &rcDR, DT_RIGHT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
        cy += theApp.DPI(20);

        // Subtle divider
        RECT rcSep{ innerL, cy, innerR, cy + 1 };
        HBRUSH sepBr = ::CreateSolidBrush(RGB(52, 56, 62));
        ::FillRect(hdc, &rcSep, sepBr);
        ::DeleteObject(sepBr);
        cy += theApp.DPI(8);

        auto drawStatRow = [&](const wchar_t* lbl, const CString& val, COLORREF valCol, bool hasSwatch = false, COLORREF swCol = 0) {
            int rowH = theApp.DPI(20);
            if (cy + rowH > rcCard.bottom - theApp.DPI(4)) return;
            int lblW = innerW * 48 / 100;
            RECT rcL{ innerL, cy, innerL + lblW, cy + rowH };
            ::SetTextColor(hdc, muted_color);
            ::DrawTextW(hdc, lbl, -1, &rcL, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);

            int valR = innerR;
            if (hasSwatch)
            {
                int sw = theApp.DPI(9);
                int sy = cy + (rowH - sw) / 2;
                RECT rcSw{ valR - sw, sy, valR, sy + sw };
                HBRUSH sb = ::CreateSolidBrush(swCol);
                ::FillRect(hdc, &rcSw, sb);
                ::DeleteObject(sb);
                valR -= (sw + theApp.DPI(5));
            }
            RECT rcV{ innerL + lblW, cy, valR, cy + rowH };
            ::SetTextColor(hdc, valCol);
            ::DrawTextW(hdc, val, -1, &rcV, DT_RIGHT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
            cy += rowH + theApp.DPI(2);
        };

        CString sActive, sAvg, sPeak, sLow, sPrev;
        sActive.Format(L"%d / %d", activeDays, totalMonthDays);
        drawStatRow(stTx.lbl_active_days, sActive, text_color);

        sAvg = (activeDays > 0) ? CCommon::KBytesToString(monthTotal / static_cast<unsigned __int64>(activeDays)) : CString(L"—");
        drawStatRow(stTx.lbl_daily_avg, sAvg, text_color);

        if (peakDay > 0)
        {
            sPeak.Format(L"%.2d/%.2d \u2014 %s", peakDay, m_month, CCommon::KBytesToString(peakTraffic).GetString());
            drawStatRow(stTx.lbl_peak_day, sPeak, text_color, true, colorForTraffic(peakTraffic));
        }
        else
            drawStatRow(stTx.lbl_peak_day, CString(L"—"), muted_color);

        if (lowDay > 0)
        {
            sLow.Format(L"%.2d/%.2d \u2014 %s", lowDay, m_month, CCommon::KBytesToString(lowTraffic).GetString());
            drawStatRow(stTx.lbl_low_day, sLow, text_color, true, colorForTraffic(lowTraffic));
        }
        else
            drawStatRow(stTx.lbl_low_day, CString(L"—"), muted_color);

        COLORREF prevCol = muted_color;
        if (prevMonthTotal > 0 && monthTotal > 0)
        {
            double delta = (static_cast<double>(monthTotal) - static_cast<double>(prevMonthTotal)) * 100.0 / static_cast<double>(prevMonthTotal);
            if (delta >= 0.05) { sPrev.Format(L"\u25B2 +%.1f%%", delta); prevCol = RGB(245, 168, 76); }
            else if (delta <= -0.05) { sPrev.Format(L"\u25BC %.1f%%", delta); prevCol = RGB(99, 227, 154); }
            else { sPrev = L"0.0%"; prevCol = text_color; }
        }
        else
            sPrev = L"—";
        drawStatRow(stTx.lbl_prev_month, sPrev, prevCol);

        if (oldF) ::SelectObject(hdc, oldF);
    };

    auto drawLegendCard = [&](const RECT& rcCard, bool showCounts) {
        drawCardFrame(rcCard);
        int padX = theApp.DPI(12);
        int padY = theApp.DPI(10);
        int innerL = rcCard.left + padX;
        int innerR = rcCard.right - padX;
        int cy = rcCard.top + padY;

        ::SetBkMode(hdc, TRANSPARENT);
        CFont* pF = GetFont();
        HGDIOBJ oldF = (pF && pF->GetSafeHandle()) ? ::SelectObject(hdc, pF->GetSafeHandle()) : nullptr;

        ::SetTextColor(hdc, accent_color);
        RECT rcHdr{ innerL, cy, innerR, cy + theApp.DPI(18) };
        ::DrawTextW(hdc, CCommon::LoadText(IDS_LEGEND, _T(":")), -1, &rcHdr, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
        cy += theApp.DPI(26);

        const COLORREF colors[5] = { TRAFFIC_COLOR_BLUE, TRAFFIC_COLOR_GREEN, TRAFFIC_COLOR_YELLOE, TRAFFIC_COLOR_RED, TRAFFIC_COLOR_DARK_RED };
        const wchar_t* labels[5] = { L"0~1GB", L"1GB~10GB", L"10GB~100GB", L"100GB~1TB", L"1TB~" };
        const int boxSide = theApp.DPI(12);
        const int rowH = theApp.DPI(22);
        const int rowGap = theApp.DPI(6);

        for (int i = 0; i < 5; ++i)
        {
            if (cy + rowH > rcCard.bottom - theApp.DPI(4)) break;
            RECT rcBox{ innerL, cy + (rowH - boxSide) / 2, innerL + boxSide, cy + (rowH - boxSide) / 2 + boxSide };
            HBRUSH br = ::CreateSolidBrush(colors[i]);
            ::FillRect(hdc, &rcBox, br);
            ::DeleteObject(br);

            int cntArea = showCounts ? theApp.DPI(54) : 0;
            RECT rcLbl{ rcBox.right + theApp.DPI(7), cy, innerR - cntArea, cy + rowH };
            ::SetTextColor(hdc, text_color);
            ::DrawTextW(hdc, labels[i], -1, &rcLbl, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);

            if (showCounts)
            {
                CString cntStr;
                cntStr.Format(L"%d %s", bucketCounts[i], stTx.word_days);
                RECT rcCnt{ innerR - cntArea, cy, innerR, cy + rowH };
                ::SetTextColor(hdc, (bucketCounts[i] > 0) ? text_color : muted_color);
                ::DrawTextW(hdc, cntStr, -1, &rcCnt, DT_RIGHT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
            }
            cy += rowH + rowGap;
        }
        if (oldF) ::SelectObject(hdc, oldF);
    };

    // Place right-hand dashboard cleanly beside the calendar (side-by-side when wide, graceful compact fallback)
    const int panelGap = theApp.DPI(14);
    const int panelX = calW + panelGap;
    const int panelW = m_draw_rect.Width() - panelX;
    if (panelW >= theApp.DPI(340))
    {
        const int legW = (std::max)(theApp.DPI(152), (std::min)(theApp.DPI(188), panelW * 41 / 100));
        const int sumW = panelW - legW - panelGap;
        RECT rcSum{ panelX, 0, panelX + sumW, calH };
        RECT rcLeg{ panelX + sumW + panelGap, 0, panelX + panelW, calH };
        drawSummaryCard(rcSum);
        drawLegendCard(rcLeg, true);
    }
    else if (panelW >= theApp.DPI(130))
    {
        RECT rcLeg{ panelX, 0, panelX + panelW, calH };
        drawLegendCard(rcLeg, panelW >= theApp.DPI(150));
    }

    // Bottom total summary line
    CString info;
    info.Format(_T("%s %s (%s: %s, %s: %s)"), CCommon::LoadText(IDS_CURRENT_MONTH_TOTAL_TRAFFIC),
        CCommon::KBytesToString(monthTotal),
        CCommon::LoadText(IDS_UPLOAD), CCommon::KBytesToString(m_month_total_upload),
        CCommon::LoadText(IDS_DOWNLOAD), CCommon::KBytesToString(m_month_total_download)
    );
    CRect info_rect{ 0, calH + theApp.DPI(8), m_draw_rect.Width(), calH + theApp.DPI(30) };
    draw.SetBackColor(DarkMode::BG_COLOR);
    draw.DrawWindowText(info_rect, info, text_color, IDrawCommon::Alignment::LEFT, true, true);

    // Subtle dark tip bar matching Lista's blue tips card
    int tipTop = calH + theApp.DPI(34);
    if (tipTop + theApp.DPI(26) <= m_draw_rect.Height())
    {
        RECT rcTipCard{ 0, tipTop, m_draw_rect.Width(), tipTop + theApp.DPI(28) };
        drawCardFrame(rcTipCard);
        ::SetBkMode(hdc, TRANSPARENT);
        CFont* pF = GetFont();
        HGDIOBJ oldF = (pF && pF->GetSafeHandle()) ? ::SelectObject(hdc, pF->GetSafeHandle()) : nullptr;
        ::SetTextColor(hdc, accent_color);
        RECT rcTipTxt{ rcTipCard.left + theApp.DPI(10), rcTipCard.top, rcTipCard.right - theApp.DPI(10), rcTipCard.bottom };
        ::DrawTextW(hdc, stTx.tip_line, -1, &rcTipTxt, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
        if (oldF) ::SelectObject(hdc, oldF);
    }
}


void CHistoryTrafficCalendarDlg::OnCbnSelchangeYearCombo()
{
    // TODO: Add control notification handler code here
    int index = m_year_combo.GetCurSel();
    CString str;
    m_year_combo.GetLBText(index, str);
    m_year = _ttoi(str);
    MonthSelectChanged();
}


void CHistoryTrafficCalendarDlg::OnCbnSelchangeMonthCombo()
{
    // TODO: Add control notification handler code here
    m_month = m_month_combo.GetCurSel() + 1;
    MonthSelectChanged();
}


void CHistoryTrafficCalendarDlg::OnMouseMove(UINT nFlags, CPoint point)
{
    // TODO: Add message handler code here and/or call default
    int tip_day{};      //Date to display tooltip for
    DayTraffic tip_traffic{};
    static int last_tip_day{};
    //Find which date rectangle contains the mouse pointer
    for (int i{}; i < CALENDAR_HEIGHT; i++)
    {
        for (int j{}; j < CALENDAR_WIDTH; j++)
        {
            CRect rect{ m_calendar[i][j].rect };
            rect.OffsetRect(m_start_x, m_start_y);
            if (rect.PtInRect(point))
            {
                tip_day = m_calendar[i][j].day;
                tip_traffic = m_calendar[i][j];
            }
        }
    }
    bool show_tip = (tip_day > 0);
    if (show_tip && last_tip_day != tip_day)
    {
        CString tip_info;
        tip_info.Format(_T("%d/%d/%d\r\n"), m_year, m_month, tip_day);
        tip_info += CCommon::LoadText(IDS_TRAFFIC_USED1);
        tip_info += CCommon::KBytesToString(tip_traffic.traffic());
        if (!tip_traffic.mixed && tip_traffic.traffic() > 0)
        {
            tip_info += _T("\r\n");
            tip_info += CCommon::LoadText(IDS_UPLOAD, _T(": "));
            tip_info += CCommon::KBytesToString(tip_traffic.up_traffic);
            tip_info += _T("\r\n");
            tip_info += CCommon::LoadText(IDS_DOWNLOAD, _T(": "));
            tip_info += CCommon::KBytesToString(tip_traffic.down_traffic);
        }

        m_tool_tips.AddTool(this, tip_info);
        m_tool_tips.Pop();
        last_tip_day = tip_day;
    }
    if (!show_tip)
    {
        m_tool_tips.AddTool(this, _T(""));
        m_tool_tips.Pop();
        last_tip_day = 0;
    }

    CTabDlg::OnMouseMove(nFlags, point);
}


BOOL CHistoryTrafficCalendarDlg::PreTranslateMessage(MSG* pMsg)
{
    // TODO: Add specialized code here and/or call the base class
    if (m_tool_tips.GetSafeHwnd() != 0)
    {
        m_tool_tips.RelayEvent(pMsg);
    }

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

    return CTabDlg::PreTranslateMessage(pMsg);
}


void CHistoryTrafficCalendarDlg::OnBnClickedPreviousButton()
{
    // TODO: Add control notification handler code here
    if (m_year == m_year_min && m_month == 1)
        return;
    m_month--;
    if (m_month <= 0)
    {
        m_month = 12;
        m_year--;
    }
    SetComboSel();
    MonthSelectChanged();
}


void CHistoryTrafficCalendarDlg::OnBnClickedNextButton()
{
    // TODO: Add control notification handler code here
    if (m_year == m_year_max && m_month == 12)
        return;
    m_month++;
    if (m_month > 12)
    {
        m_month = 1;
        m_year++;
    }
    SetComboSel();
    MonthSelectChanged();
}


BOOL CHistoryTrafficCalendarDlg::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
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

    return CTabDlg::OnMouseWheel(nFlags, zDelta, pt);
}


void CHistoryTrafficCalendarDlg::OnBnClickedMenuButton()
{
    // TODO: Add control notification handler code here
    CWnd* pBtn = GetDlgItem(IDC_MENU_BUTTON);
    if (pBtn != nullptr)
    {
        CRect rect;
        pBtn->GetWindowRect(rect);
        CPoint point;
        point.x = rect.left;
        point.y = rect.bottom;
        CMenu* pMenu = m_menu.GetSubMenu(1);
        if (pMenu != NULL)
            pMenu->TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, point.x, point.y, this);
    }
}


void CHistoryTrafficCalendarDlg::OnInitMenu(CMenu* pMenu)
{
    CTabDlg::OnInitMenu(pMenu);

    // TODO: Add message handler code here
    if (theApp.m_cfg_data.m_sunday_first)
        pMenu->CheckMenuRadioItem(ID_FIRST_DAY_OF_WEEK_SUNDAY, ID_FIRST_DAY_OF_WEEK_MONDAY, ID_FIRST_DAY_OF_WEEK_SUNDAY, MF_BYCOMMAND | MF_CHECKED);
    else
        pMenu->CheckMenuRadioItem(ID_FIRST_DAY_OF_WEEK_SUNDAY, ID_FIRST_DAY_OF_WEEK_MONDAY, ID_FIRST_DAY_OF_WEEK_MONDAY, MF_BYCOMMAND | MF_CHECKED);
    CMenuIcon::ApplyBlueRadioMarks(pMenu->GetSafeHmenu(), ID_FIRST_DAY_OF_WEEK_SUNDAY, ID_FIRST_DAY_OF_WEEK_MONDAY, false);

}


void CHistoryTrafficCalendarDlg::OnFirstDayOfWeekSunday()
{
    // TODO: Add command handler code here
    theApp.m_cfg_data.m_sunday_first = true;
    MonthSelectChanged();
}


void CHistoryTrafficCalendarDlg::OnFirstDayOfWeekMonday()
{
    // TODO: Add command handler code here
    theApp.m_cfg_data.m_sunday_first = false;
    MonthSelectChanged();
}


void CHistoryTrafficCalendarDlg::OnCalendarJumpToToday()
{
    // TODO: Add command handler code here
    m_year = m_history_traffics[0].year;
    m_month = m_history_traffics[0].month;
    SetComboSel();
    MonthSelectChanged();

}

void CHistoryTrafficCalendarDlg::RefreshData()
{
    if (!::IsWindow(m_hWnd) || m_history_traffics.empty())
        return;
    CCalendarHelper::GetCalendar(m_year, m_month, m_calendar, theApp.m_cfg_data.m_sunday_first);
    SetDayTraffic();
    CalculateMonthTotalTraffic();
    Invalidate(FALSE);
}

void CHistoryTrafficCalendarDlg::RefreshLanguage()
{
    CTabDlg::RefreshLanguage();
    Invalidate(TRUE);
}
