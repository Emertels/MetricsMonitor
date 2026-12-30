#pragma once

#include "stdafx.h"
#include "MetricsMonitor.h"
#include "MetricsMonitorDlg.h"
#include "DarkModeHelper.h"
#include "LocalizedExtras.h"
#include <gdiplus.h>
#include <vector>
#include <set>

// Standalone native Win32 dark modeless checklist for Desktop Widget metric visibility.
// Completely independent from Taskbar Metrics (CSetItemOrderDlg).
namespace WidgetDisplayItemsDlg
{
    constexpr UINT IDC_WDI_LIST    = 0x7801;
    constexpr UINT IDC_WDI_RESET   = 0x7802;
    constexpr UINT IDC_WDI_CLOSE   = 0x7803;
    constexpr UINT IDC_WDI_TIP     = 0x7804;
    constexpr UINT_PTR TIMER_WDI_FLASH = 0x7811;

    struct State
    {
        HWND hWnd{ nullptr };
        HWND hList{ nullptr };
        HWND hTipLabel{ nullptr };
        HWND hBtnReset{ nullptr };
        HWND hBtnClose{ nullptr };
        HFONT hFont{ nullptr };
        std::vector<DisplayItem> items;
        int itemHeight{ 26 };
        int flashRow{ -1 };
        int flashTicks{ 0 };
        bool flashOn{ false };
    };

    inline State& GetState()
    {
        static State s;
        return s;
    }

    inline std::vector<DisplayItem> CollectSkinItems()
    {
        std::vector<DisplayItem> out;
        if (CMetricsMonitorDlg* pMain = CMetricsMonitorDlg::Instance())
        {
            std::set<CommonDisplayItem> skinItems;
            pMain->GetCurSkin().GetSkinDisplayItems(skinItems);
            static const DisplayItem kOrder[] = {
                TDI_UP, TDI_DOWN, TDI_TOTAL_SPEED, TDI_TODAY_TRAFFIC,
                TDI_CPU, TDI_GPU_USAGE, TDI_MEMORY, TDI_HDD_USAGE,
                TDI_CPU_TEMP, TDI_GPU_TEMP, TDI_MAIN_BOARD_TEMP, TDI_HDD_TEMP, TDI_CPU_FREQ
            };
            for (DisplayItem di : kOrder)
            {
                if (skinItems.find(CommonDisplayItem(di)) != skinItems.end())
                    out.push_back(di);
            }
        }
        return out;
    }

    inline void ApplyWidgetRedrawAndSave()
    {
        if (CMetricsMonitorDlg* pMain = CMetricsMonitorDlg::Instance())
        {
            pMain->Invalidate(FALSE);
            pMain->UpdateWindow();
        }
        theApp.SaveConfig();
    }

    inline void PopulateList(State& st)
    {
        if (!st.hList || !::IsWindow(st.hList))
            return;
        int prevSel = static_cast<int>(::SendMessageW(st.hList, LB_GETCURSEL, 0, 0));
        ::SendMessageW(st.hList, LB_RESETCONTENT, 0, 0);
        st.items = CollectSkinItems();
        for (DisplayItem di : st.items)
        {
            CString name = CommonDisplayItem(di).GetItemName();
            ::SendMessageW(st.hList, LB_ADDSTRING, 0, reinterpret_cast<LPARAM>(name.GetString()));
        }
        if (prevSel >= 0 && prevSel < static_cast<int>(st.items.size()))
            ::SendMessageW(st.hList, LB_SETCURSEL, prevSel, 0);
        ::InvalidateRect(st.hList, nullptr, TRUE);
    }

    inline void UpdateTexts(State& st)
    {
        if (!st.hWnd || !::IsWindow(st.hWnd))
            return;
        ::SetWindowTextW(st.hWnd, LocalizedExtras::GetDisplayedMetricsTitle(true).GetString());
        if (st.hBtnReset)
        {
            std::wstring rst = theApp.m_str_table.LoadText(L"TXT_RESTORE_DEFAULT");
            if (rst.empty()) rst = L"Restaurar padrão";
            // Strip mnemonic ampersand if any
            std::wstring clean;
            for (wchar_t ch : rst) if (ch != L'&') clean.push_back(ch);
            ::SetWindowTextW(st.hBtnReset, clean.c_str());
        }
        if (st.hBtnClose)
        {
            std::wstring cls = theApp.m_str_table.LoadText(L"TXT_CLOSE");
            if (cls.empty()) cls = L"Fechar";
            std::wstring clean;
            for (wchar_t ch : cls) if (ch != L'&') clean.push_back(ch);
            ::SetWindowTextW(st.hBtnClose, clean.c_str());
        }
        if (st.hTipLabel)
            ::SetWindowTextW(st.hTipLabel, LocalizedExtras::GetMetricDisplayedTip());
        PopulateList(st);
    }

    inline void LayoutControls(State& st)
    {
        if (!st.hWnd || !::IsWindow(st.hWnd))
            return;
        RECT rc{};
        ::GetClientRect(st.hWnd, &rc);
        int dpi = static_cast<int>(::GetDpiForWindow(st.hWnd));
        if (dpi <= 0) dpi = 96;
        auto S = [dpi](int v) { return ::MulDiv(v, dpi, 96); };

        int pad = S(12);
        int btnH = S(26);
        int btnGap = S(10);
        int footerY = rc.bottom - pad - btnH;
        int maxListH = (std::max)(S(60), footerY - pad - S(38));
        int rowCount = (std::max)(5, static_cast<int>(st.items.size()));
        int tightListH = rowCount * st.itemHeight + S(4);
        int listH = (std::min)(maxListH, tightListH);
        int contentW = (std::max)(S(140), static_cast<int>(rc.right) - pad * 2);

        if (st.hList)
            ::SetWindowPos(st.hList, nullptr, pad, pad, contentW, listH, SWP_NOZORDER | SWP_NOACTIVATE);
        if (st.hTipLabel)
        {
            int tipTop = pad + listH + S(4);
            int tipH = (std::max)(S(20), footerY - S(4) - tipTop);
            ::SetWindowPos(st.hTipLabel, nullptr, pad, tipTop, contentW, tipH, SWP_NOZORDER | SWP_NOACTIVATE);
            ::InvalidateRect(st.hTipLabel, nullptr, FALSE);
        }

        int rstW = (std::max)(S(96), st.hBtnReset ? DarkMode::MeasureControlTextWidth(st.hBtnReset) + S(24) : S(96));
        int clsW = (std::max)(S(76), st.hBtnClose ? DarkMode::MeasureControlTextWidth(st.hBtnClose) + S(28) : S(76));
        if (rstW + clsW + btnGap > rc.right - pad * 2)
            rstW = (std::max)(S(80), static_cast<int>(rc.right) - pad * 2 - clsW - btnGap);
        if (st.hBtnReset)
            ::SetWindowPos(st.hBtnReset, nullptr, pad, footerY, rstW, btnH, SWP_NOZORDER | SWP_NOACTIVATE);
        if (st.hBtnClose)
            ::SetWindowPos(st.hBtnClose, nullptr, rc.right - pad - clsW, footerY, clsW, btnH, SWP_NOZORDER | SWP_NOACTIVATE);
    }

    inline void ToggleRow(State& st, int idx)
    {
        if (idx < 0 || idx >= static_cast<int>(st.items.size()))
            return;
        DisplayItem di = st.items[idx];
        if (theApp.m_cfg_data.m_widget_hidden_items.Contains(di))
            theApp.m_cfg_data.m_widget_hidden_items.Remove(di);
        else
            theApp.m_cfg_data.m_widget_hidden_items.Add(di);
        RECT rcItem{};
        if (::SendMessageW(st.hList, LB_GETITEMRECT, idx, reinterpret_cast<LPARAM>(&rcItem)) != LB_ERR)
            ::InvalidateRect(st.hList, &rcItem, FALSE);
        ApplyWidgetRedrawAndSave();
        CMetricsMonitorDlg::RefreshMetricActiveDots(true);
        CMetricsMonitorDlg::HighlightWidgetMetricRow(CommonDisplayItem(di), st.hWnd);
    }

    inline LRESULT CALLBACK ListSubclassProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam, UINT_PTR uId, DWORD_PTR)
    {
        State& st = GetState();
        switch (msg)
        {
        case WM_ERASEBKGND:
        {
            HDC hdc = reinterpret_cast<HDC>(wParam);
            RECT rc{};
            ::GetClientRect(hWnd, &rc);
            ::FillRect(hdc, &rc, DarkMode::GetCtrlBrush());
            return 1;
        }
        case WM_NCPAINT:
        {
            LRESULT r = ::DefSubclassProc(hWnd, msg, wParam, lParam);
            if (HDC hdc = ::GetWindowDC(hWnd))
            {
                RECT rc{};
                ::GetWindowRect(hWnd, &rc);
                ::OffsetRect(&rc, -rc.left, -rc.top);
                HBRUSH br = ::CreateSolidBrush(DarkMode::BORDER_COLOR);
                ::FrameRect(hdc, &rc, br);
                ::DeleteObject(br);
                ::InflateRect(&rc, -1, -1);
                HBRUSH inBr = ::CreateSolidBrush(DarkMode::CTRL_BG_COLOR);
                ::FrameRect(hdc, &rc, inBr);
                ::DeleteObject(inBr);
                ::ReleaseDC(hWnd, hdc);
            }
            return r;
        }
        case WM_LBUTTONDOWN:
        case WM_LBUTTONDBLCLK:
        {
            POINT pt{ GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
            LRESULT hit = ::SendMessageW(hWnd, LB_ITEMFROMPOINT, 0, MAKELPARAM(pt.x, pt.y));
            if (HIWORD(hit) == 0)
            {
                int idx = LOWORD(hit);
                if (idx >= 0 && idx < static_cast<int>(st.items.size()))
                {
                    int dpi = static_cast<int>(::GetDpiForWindow(hWnd));
                    if (dpi <= 0) dpi = 96;
                    // Single click toggles ONLY inside the checkbox area (clicking name flashes sibling windows).
                    // Double click anywhere on the row (checkbox or text) toggles the item immediately.
                    int checkRight = ::MulDiv(24, dpi, 96);
                    ::SetFocus(hWnd);
                    ::SendMessageW(hWnd, LB_SETCURSEL, idx, 0);
                    if (msg == WM_LBUTTONDBLCLK || pt.x <= checkRight)
                        ToggleRow(st, idx);
                    else
                        CMetricsMonitorDlg::HighlightWidgetMetricRow(CommonDisplayItem(st.items[idx]), st.hWnd);
                    return 0;
                }
            }
            break;
        }
        case WM_KEYDOWN:
            if (wParam == VK_SPACE || wParam == VK_RETURN)
            {
                int idx = static_cast<int>(::SendMessageW(hWnd, LB_GETCURSEL, 0, 0));
                if (idx >= 0)
                {
                    ToggleRow(st, idx);
                    return 0;
                }
            }
            else if (wParam == VK_ESCAPE)
            {
                ::PostMessageW(::GetParent(hWnd), WM_CLOSE, 0, 0);
                return 0;
            }
            break;
        case WM_NCDESTROY:
            ::RemoveWindowSubclass(hWnd, ListSubclassProc, uId);
            break;
        }
        return ::DefSubclassProc(hWnd, msg, wParam, lParam);
    }

    inline void PaintItem(State& st, LPDRAWITEMSTRUCT lpDIS)
    {
        if (!lpDIS || lpDIS->itemID == static_cast<UINT>(-1))
            return;
        int idx = static_cast<int>(lpDIS->itemID);
        if (idx < 0 || idx >= static_cast<int>(st.items.size()))
            return;
        HDC hdc = lpDIS->hDC;
        RECT rc = lpDIS->rcItem;
        int w = rc.right - rc.left;
        int h = rc.bottom - rc.top;
        if (w <= 0 || h <= 0) return;

        int dpi = static_cast<int>(::GetDpiForWindow(lpDIS->hwndItem));
        if (dpi <= 0) dpi = 96;
        auto S = [dpi](int v) { return ::MulDiv(v, dpi, 96); };

        HDC memDC = ::CreateCompatibleDC(hdc);
        HBITMAP memBmp = ::CreateCompatibleBitmap(hdc, w, h);
        HGDIOBJ oldBmp = ::SelectObject(memDC, memBmp);

        bool selected = ((lpDIS->itemState & ODS_SELECTED) != 0);
        bool flashing = (st.flashOn && idx == st.flashRow);
        COLORREF bg = flashing ? RGB(34, 92, 130) : (selected ? RGB(58, 70, 84) : DarkMode::CTRL_BG_COLOR);
        HBRUSH bgBr = ::CreateSolidBrush(bg);
        RECT rcLocal{ 0, 0, w, h };
        ::FillRect(memDC, &rcLocal, bgBr);
        ::DeleteObject(bgBr);

        bool checked = !theApp.m_cfg_data.m_widget_hidden_items.Contains(st.items[idx]);
        int boxSz = S(14);
        int boxX = S(6);
        int boxY = (h - boxSz) / 2;

        {
            Gdiplus::Graphics g(memDC);
            g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
            Gdiplus::GraphicsPath path;
            Gdiplus::REAL fx = static_cast<Gdiplus::REAL>(boxX);
            Gdiplus::REAL fy = static_cast<Gdiplus::REAL>(boxY);
            Gdiplus::REAL sz = static_cast<Gdiplus::REAL>(boxSz - 1);
            Gdiplus::REAL r = static_cast<Gdiplus::REAL>(S(2));
            path.AddArc(fx, fy, r * 2, r * 2, 180, 90);
            path.AddArc(fx + sz - r * 2, fy, r * 2, r * 2, 270, 90);
            path.AddArc(fx + sz - r * 2, fy + sz - r * 2, r * 2, r * 2, 0, 90);
            path.AddArc(fx, fy + sz - r * 2, r * 2, r * 2, 90, 90);
            path.CloseFigure();

            if (checked)
            {
                Gdiplus::SolidBrush fillBr(Gdiplus::Color(255, 96, 205, 255));
                g.FillPath(&fillBr, &path);
                Gdiplus::Pen checkPen(Gdiplus::Color(255, 18, 18, 18), (std::max)(1.5f, static_cast<float>(S(2)) * 0.85f));
                checkPen.SetLineCap(Gdiplus::LineCapRound, Gdiplus::LineCapRound, Gdiplus::DashCapRound);
                checkPen.SetLineJoin(Gdiplus::LineJoinRound);
                Gdiplus::PointF pts[3] = {
                    { fx + sz * 0.23f, fy + sz * 0.53f },
                    { fx + sz * 0.43f, fy + sz * 0.72f },
                    { fx + sz * 0.78f, fy + sz * 0.30f }
                };
                g.DrawLines(&checkPen, pts, 3);
            }
            else
            {
                Gdiplus::SolidBrush fillBr(Gdiplus::Color(255, 34, 34, 34));
                g.FillPath(&fillBr, &path);
                Gdiplus::Pen borderPen(Gdiplus::Color(255, 148, 148, 148), 1.2f);
                g.DrawPath(&borderPen, &path);
            }
        }

        CString text = CommonDisplayItem(st.items[idx]).GetItemName();
        bool showDot = (checked && CMetricsMonitorDlg::IsWidgetMetricInUse(CommonDisplayItem(st.items[idx])));
        int dotReserve = showDot ? (S(6) + S(10)) : 0;
        RECT rcText{ boxX + boxSz + S(7), 0, w - S(4) - dotReserve, h };
        HGDIOBJ oldF = st.hFont ? ::SelectObject(memDC, st.hFont) : nullptr;
        ::SetBkMode(memDC, TRANSPARENT);
        ::SetTextColor(memDC, DarkMode::TEXT_COLOR);
        ::DrawTextW(memDC, text, -1, &rcText, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
        if (oldF) ::SelectObject(memDC, oldF);
        if (showDot)
            DarkMode::DrawActiveDot(memDC, rcText.left, 0, h, text, st.hFont, w - S(2), lpDIS->hwndItem);

        if (flashing)
        {
            HBRUSH fBr = ::CreateSolidBrush(RGB(96, 205, 255));
            ::FrameRect(memDC, &rcLocal, fBr);
            ::DeleteObject(fBr);
        }
        else if ((lpDIS->itemState & ODS_FOCUS) != 0)
        {
            HBRUSH fBr = ::CreateSolidBrush(DarkMode::ACCENT_COLOR);
            ::FrameRect(memDC, &rcLocal, fBr);
            ::DeleteObject(fBr);
        }

        ::BitBlt(hdc, rc.left, rc.top, w, h, memDC, 0, 0, SRCCOPY);
        ::SelectObject(memDC, oldBmp);
        ::DeleteObject(memBmp);
        ::DeleteDC(memDC);
    }

    inline LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
    {
        State& st = GetState();
        switch (msg)
        {
        case WM_ERASEBKGND:
        {
            HDC hdc = reinterpret_cast<HDC>(wParam);
            RECT rc{};
            ::GetClientRect(hWnd, &rc);
            ::FillRect(hdc, &rc, DarkMode::GetBgBrush());
            return 1;
        }
        case WM_CTLCOLORLISTBOX:
        case WM_CTLCOLORBTN:
        case WM_CTLCOLORSTATIC:
        {
            HDC hdc = reinterpret_cast<HDC>(wParam);
            ::SetTextColor(hdc, DarkMode::TEXT_COLOR);
            ::SetBkColor(hdc, DarkMode::BG_COLOR);
            return reinterpret_cast<LRESULT>(DarkMode::GetBgBrush());
        }
        case WM_MEASUREITEM:
        {
            auto* lpmi = reinterpret_cast<LPMEASUREITEMSTRUCT>(lParam);
            if (lpmi && lpmi->CtlID == IDC_WDI_LIST)
            {
                lpmi->itemHeight = static_cast<UINT>(st.itemHeight);
                return TRUE;
            }
            break;
        }
        case WM_DRAWITEM:
        {
            auto* lpDIS = reinterpret_cast<LPDRAWITEMSTRUCT>(lParam);
            if (lpDIS && lpDIS->CtlID == IDC_WDI_LIST)
            {
                PaintItem(st, lpDIS);
                return TRUE;
            }
            break;
        }
        case WM_COMMAND:
        {
            UINT id = LOWORD(wParam);
            if (id == IDC_WDI_RESET)
            {
                theApp.m_cfg_data.m_widget_hidden_items.FromInt(0);
                ::InvalidateRect(st.hList, nullptr, FALSE);
                ApplyWidgetRedrawAndSave();
                CMetricsMonitorDlg::RefreshMetricActiveDots(true);
                return 0;
            }
            if (id == IDC_WDI_CLOSE || id == IDCANCEL)
            {
                ::DestroyWindow(hWnd);
                return 0;
            }
            break;
        }
        case WM_SIZE:
            if (wParam != SIZE_MINIMIZED)
                LayoutControls(st);
            return 0;
        case WM_GETMINMAXINFO:
        {
            int dpi = static_cast<int>(::GetDpiForWindow(hWnd));
            if (dpi <= 0) dpi = 96;
            auto* mmi = reinterpret_cast<MINMAXINFO*>(lParam);
            mmi->ptMinTrackSize.x = ::MulDiv(340, dpi, 96);
            mmi->ptMinTrackSize.y = ::MulDiv(280, dpi, 96);
            return 0;
        }
        case WM_KEYDOWN:
            if (wParam == VK_ESCAPE)
            {
                ::DestroyWindow(hWnd);
                return 0;
            }
            break;
        case WM_TIMER:
            if (wParam == TIMER_WDI_FLASH)
            {
                st.flashTicks--;
                int prev = st.flashRow;
                if (st.flashTicks <= 0)
                {
                    ::KillTimer(hWnd, TIMER_WDI_FLASH);
                    st.flashOn = false;
                    st.flashRow = -1;
                }
                else
                {
                    st.flashOn = ((st.flashTicks % 2) == 0);
                }
                if (prev >= 0 && st.hList && ::IsWindow(st.hList))
                {
                    RECT rcItem{};
                    if (::SendMessageW(st.hList, LB_GETITEMRECT, prev, reinterpret_cast<LPARAM>(&rcItem)) != LB_ERR)
                        ::InvalidateRect(st.hList, &rcItem, FALSE);
                }
                return 0;
            }
            break;
        case WM_CLOSE:
            ::DestroyWindow(hWnd);
            return 0;
        case WM_DESTROY:
            ::KillTimer(hWnd, TIMER_WDI_FLASH);
            st.flashRow = -1;
            st.flashOn = false;
            st.flashTicks = 0;
            if (st.hFont)
            {
                ::DeleteObject(st.hFont);
                st.hFont = nullptr;
            }
            st.hWnd = nullptr;
            st.hList = nullptr;
            st.hTipLabel = nullptr;
            st.hBtnReset = nullptr;
            st.hBtnClose = nullptr;
            st.items.clear();
            return 0;
        }
        return ::DefWindowProcW(hWnd, msg, wParam, lParam);
    }

    inline void OpenOrFocus()
    {
        State& st = GetState();
        if (st.hWnd && ::IsWindow(st.hWnd))
        {
            ::ShowWindow(st.hWnd, SW_RESTORE);
            ::SetForegroundWindow(st.hWnd);
            return;
        }

        static const wchar_t* kCls = L"MetricsMonitorWidgetDisplayItemsDlg";
        static bool s_reg = false;
        if (!s_reg)
        {
            WNDCLASSEXW wc{};
            wc.cbSize = sizeof(wc);
            wc.lpfnWndProc = WndProc;
            wc.hInstance = ::GetModuleHandleW(nullptr);
            wc.hCursor = ::LoadCursorW(nullptr, IDC_ARROW);
            wc.hbrBackground = DarkMode::GetBgBrush();
            wc.lpszClassName = kCls;
            ::RegisterClassExW(&wc);
            s_reg = true;
        }

        int dpi = theApp.DPI(96);
        if (dpi <= 0) dpi = 96;
        auto S = [dpi](int v) { return ::MulDiv(v, dpi, 96); };
        st.itemHeight = S(22);

        int itemCount = (std::max)(5, static_cast<int>(CollectSkinItems().size()));
        int headerH = S(24);
        int needListH = headerH + itemCount * st.itemHeight + S(8);
        int footerH = S(26);
        DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_THICKFRAME | WS_CLIPCHILDREN;
        int clientH = S(12) + needListH + S(10) + footerH + S(12);
        RECT rcWin{ 0, 0, S(372), clientH };
        ::AdjustWindowRectEx(&rcWin, style, FALSE, 0);
        int winW = S(388);
        int winH = rcWin.bottom - rcWin.top;

        // Center on active monitor work area
        MONITORINFO mi{ sizeof(mi) };
        POINT ptCursor{};
        ::GetCursorPos(&ptCursor);
        HMONITOR hMon = ::MonitorFromPoint(ptCursor, MONITOR_DEFAULTTONEAREST);
        int posX = 200, posY = 200;
        if (hMon && ::GetMonitorInfoW(hMon, &mi))
        {
            winW = (std::min)(winW, static_cast<int>((mi.rcWork.right - mi.rcWork.left) * 0.85));
            posX = mi.rcWork.left + (mi.rcWork.right - mi.rcWork.left - winW) / 2;
            posY = mi.rcWork.top + (mi.rcWork.bottom - mi.rcWork.top - winH) / 2;
        }

        st.hWnd = ::CreateWindowExW(0, kCls, LocalizedExtras::GetDisplayedMetricsTitle(true).GetString(),
            style, posX, posY, winW, winH, nullptr, nullptr, ::GetModuleHandleW(nullptr), nullptr);
        if (!st.hWnd)
            return;

        DarkMode::AllowDarkModeForWnd(st.hWnd);
        DarkMode::ApplyDarkTitleBar(st.hWnd);
        ::SetWindowTheme(st.hWnd, L"DarkMode_Explorer", nullptr);
        if (HICON hIcon = theApp.GetMenuIcon(IDI_ITEM))
            ::SendMessageW(st.hWnd, WM_SETICON, ICON_SMALL, reinterpret_cast<LPARAM>(hIcon));

        st.hFont = ::CreateFontW(-::MulDiv(9, dpi, 72), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
            DEFAULT_PITCH | FF_SWISS, L"Segoe UI");

        st.hList = ::CreateWindowExW(0, L"LISTBOX", L"",
            WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_BORDER | WS_VSCROLL | LBS_OWNERDRAWFIXED | LBS_HASSTRINGS | LBS_NOINTEGRALHEIGHT | LBS_NOTIFY,
            0, 0, 100, 100, st.hWnd, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(IDC_WDI_LIST)),
            ::GetModuleHandleW(nullptr), nullptr);
        st.hBtnReset = ::CreateWindowExW(0, L"BUTTON", L"",
            WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
            0, 0, 96, 26, st.hWnd, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(IDC_WDI_RESET)),
            ::GetModuleHandleW(nullptr), nullptr);
        st.hBtnClose = ::CreateWindowExW(0, L"BUTTON", L"",
            WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
            0, 0, 76, 26, st.hWnd, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(IDC_WDI_CLOSE)),
            ::GetModuleHandleW(nullptr), nullptr);
        st.hTipLabel = ::CreateWindowExW(0, L"STATIC", LocalizedExtras::GetMetricDisplayedTip(),
            WS_CHILD | WS_VISIBLE | SS_CENTER,
            0, 0, 100, 28, st.hWnd, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(IDC_WDI_TIP)),
            ::GetModuleHandleW(nullptr), nullptr);

        if (st.hFont)
        {
            ::SendMessageW(st.hList, WM_SETFONT, reinterpret_cast<WPARAM>(st.hFont), FALSE);
            ::SendMessageW(st.hTipLabel, WM_SETFONT, reinterpret_cast<WPARAM>(st.hFont), FALSE);
            ::SendMessageW(st.hBtnReset, WM_SETFONT, reinterpret_cast<WPARAM>(st.hFont), FALSE);
            ::SendMessageW(st.hBtnClose, WM_SETFONT, reinterpret_cast<WPARAM>(st.hFont), FALSE);
        }
        DarkMode::ApplyBlueTipLabel(st.hTipLabel);
        DarkMode::ApplyToControl(st.hBtnReset);
        DarkMode::ApplyToControl(st.hBtnClose);
        ::SetWindowTheme(st.hList, L"DarkMode_Explorer", nullptr);
        ::SetWindowSubclass(st.hList, ListSubclassProc, 1, 0);

        UpdateTexts(st);
        CMetricsMonitorDlg::ApplyPairedMetricDialogSize(st.hWnd, true, itemCount);
        LayoutControls(st);
        ::ShowWindow(st.hWnd, SW_SHOW);
        ::UpdateWindow(st.hWnd);
    }

    inline void InvalidateListIfOpen()
    {
        State& st = GetState();
        if (st.hWnd && ::IsWindow(st.hWnd) && st.hList && ::IsWindow(st.hList))
        {
            ::InvalidateRect(st.hList, nullptr, FALSE);
            ::UpdateWindow(st.hList);
        }
    }

    inline void RefreshIfOpen()
    {
        State& st = GetState();
        if (st.hWnd && ::IsWindow(st.hWnd))
        {
            UpdateTexts(st);
            LayoutControls(st);
        }
    }

    inline void FlashItem(DisplayItem di)
    {
        State& st = GetState();
        if (!st.hWnd || !::IsWindow(st.hWnd) || !st.hList || !::IsWindow(st.hList))
            return;
        int target = -1;
        for (int i = 0; i < static_cast<int>(st.items.size()); ++i)
        {
            if (st.items[i] == di) { target = i; break; }
        }
        if (target < 0) return;
        int prev = st.flashRow;
        st.flashRow = target;
        st.flashTicks = 6;
        st.flashOn = true;
        RECT rcItem{};
        if (prev >= 0 && prev != target && ::SendMessageW(st.hList, LB_GETITEMRECT, prev, reinterpret_cast<LPARAM>(&rcItem)) != LB_ERR)
            ::InvalidateRect(st.hList, &rcItem, FALSE);
        if (::SendMessageW(st.hList, LB_GETITEMRECT, target, reinterpret_cast<LPARAM>(&rcItem)) != LB_ERR)
            ::InvalidateRect(st.hList, &rcItem, FALSE);
        ::UpdateWindow(st.hList);
        ::KillTimer(st.hWnd, TIMER_WDI_FLASH);
        ::SetTimer(st.hWnd, TIMER_WDI_FLASH, 110, nullptr);
    }

    inline void CloseIfOpen()
    {
        State& st = GetState();
        if (st.hWnd && ::IsWindow(st.hWnd))
            ::DestroyWindow(st.hWnd);
    }
}
