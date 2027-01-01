#pragma once
#include <dwmapi.h>
#include <uxtheme.h>
#include <commctrl.h>
#include <gdiplus.h>
#include <windowsx.h>
#include <functional>
#include <map>
#include <thread>

#pragma comment(lib, "dwmapi.lib")
#pragma comment(lib, "uxtheme.lib")
#pragma comment(lib, "comctl32.lib")
#pragma comment(lib, "gdiplus.lib")

namespace DarkMode
{
    constexpr COLORREF BG_COLOR = RGB(32, 32, 32);          // #202020 main dialog & tab background
    constexpr COLORREF CTRL_BG_COLOR = RGB(45, 45, 45);     // #2D2D2D edit, list, combo background
    constexpr COLORREF HEADER_BG_COLOR = RGB(40, 40, 40);   // #282828 headers & footer strips
    constexpr COLORREF BORDER_COLOR = RGB(70, 70, 70);      // #464646 subtle borders & dividers
    constexpr COLORREF TEXT_COLOR = RGB(240, 240, 240);     // #F0F0F0 primary text
    constexpr COLORREF DISABLED_TEXT = RGB(145, 145, 145);  // #919191 disabled text
    constexpr COLORREF LINK_COLOR = RGB(96, 205, 255);      // #60CDFF accent link blue
    constexpr COLORREF TAB_SEL_COLOR = RGB(45, 45, 45);     // #2D2D2D active tab
    constexpr COLORREF TAB_UNSEL_COLOR = RGB(26, 26, 26);   // #1A1A1A inactive tab
    constexpr COLORREF ACCENT_COLOR = RGB(96, 205, 255);    // #60CDFF active tab indicator

    enum PreferredAppMode
    {
        Default = 0,
        AllowDark = 1,
        ForceDark = 2,
        ForceLight = 3,
        Max = 4
    };

    inline DWORD GetWindowsBuildNumber()
    {
        using RtlGetNtVersionNumbersFn = void (WINAPI*)(LPDWORD major, LPDWORD minor, LPDWORD build);
        static DWORD s_build = 0;
        static bool s_checked = false;
        if (!s_checked)
        {
            s_checked = true;
            if (HMODULE ntdll = ::GetModuleHandleW(L"ntdll.dll"))
            {
                auto fn = reinterpret_cast<RtlGetNtVersionNumbersFn>(
                    ::GetProcAddress(ntdll, "RtlGetNtVersionNumbers"));
                if (fn != nullptr)
                {
                    DWORD major = 0, minor = 0, build = 0;
                    fn(&major, &minor, &build);
                    s_build = (build & ~0xF0000000u);
                }
            }
        }
        return s_build;
    }

    inline HBRUSH GetBgBrush()
    {
        static HBRUSH s_brush = ::CreateSolidBrush(BG_COLOR);
        return s_brush;
    }

    inline HBRUSH GetCtrlBrush()
    {
        static HBRUSH s_brush = ::CreateSolidBrush(CTRL_BG_COLOR);
        return s_brush;
    }

    inline HBRUSH GetHeaderBrush()
    {
        static HBRUSH s_brush = ::CreateSolidBrush(HEADER_BG_COLOR);
        return s_brush;
    }

    inline void InitAppDarkMode()
    {
        if (GetWindowsBuildNumber() < 18362)
            return;

        HMODULE uxtheme = ::LoadLibraryExW(L"uxtheme.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (uxtheme == nullptr)
            return;

        using SetPreferredAppModeFn = PreferredAppMode (WINAPI*)(PreferredAppMode appMode);
        using RefreshImmersiveColorPolicyStateFn = void (WINAPI*)();
        using FlushMenuThemesFn = void (WINAPI*)();

        auto setPreferredAppMode = reinterpret_cast<SetPreferredAppModeFn>(
            ::GetProcAddress(uxtheme, MAKEINTRESOURCEA(135)));
        auto refreshPolicy = reinterpret_cast<RefreshImmersiveColorPolicyStateFn>(
            ::GetProcAddress(uxtheme, MAKEINTRESOURCEA(104)));
        auto flushMenuThemes = reinterpret_cast<FlushMenuThemesFn>(
            ::GetProcAddress(uxtheme, MAKEINTRESOURCEA(136)));

        if (setPreferredAppMode != nullptr)
            setPreferredAppMode(PreferredAppMode::ForceDark);
        if (refreshPolicy != nullptr)
            refreshPolicy();
        if (flushMenuThemes != nullptr)
            flushMenuThemes();
    }

    inline void AllowDarkModeForWnd(HWND hWnd)
    {
        if (hWnd == nullptr || GetWindowsBuildNumber() < 18362)
            return;
        if (HMODULE uxtheme = ::GetModuleHandleW(L"uxtheme.dll"))
        {
            using AllowDarkModeForWindowFn = bool (WINAPI*)(HWND, BOOL);
            auto allowDark = reinterpret_cast<AllowDarkModeForWindowFn>(
                ::GetProcAddress(uxtheme, MAKEINTRESOURCEA(133)));
            if (allowDark != nullptr)
                allowDark(hWnd, TRUE);
        }
    }

    inline void ApplyDarkTitleBar(HWND hWnd)
    {
        if (hWnd == nullptr)
            return;
        DWORD build = GetWindowsBuildNumber();
        if (build < 17763)
            return;
        BOOL useDark = TRUE;
        constexpr DWORD DWMWA_USE_IMMERSIVE_DARK_MODE_MODERN = 20;
        constexpr DWORD DWMWA_USE_IMMERSIVE_DARK_MODE_LEGACY = 19;
        if (FAILED(::DwmSetWindowAttribute(hWnd, DWMWA_USE_IMMERSIVE_DARK_MODE_MODERN, &useDark, sizeof(useDark))))
        {
            ::DwmSetWindowAttribute(hWnd, DWMWA_USE_IMMERSIVE_DARK_MODE_LEGACY, &useDark, sizeof(useDark));
        }
    }

    inline void PaintDarkTabControl(HWND hTab, HDC hdc)
    {
        RECT rcClient{};
        ::GetClientRect(hTab, &rcClient);
        if (rcClient.right <= rcClient.left || rcClient.bottom <= rcClient.top)
            return;

        // Offscreen double buffer to prevent flicker
        HDC memDC = ::CreateCompatibleDC(hdc);
        HBITMAP memBmp = ::CreateCompatibleBitmap(hdc, rcClient.right - rcClient.left, rcClient.bottom - rcClient.top);
        HBITMAP oldBmp = static_cast<HBITMAP>(::SelectObject(memDC, memBmp));

        ::FillRect(memDC, &rcClient, GetBgBrush());

        int count = TabCtrl_GetItemCount(hTab);
        int sel = TabCtrl_GetCurSel(hTab);
        int tabBottom = 0;

        for (int i = 0; i < count; i++)
        {
            RECT rcItem{};
            if (TabCtrl_GetItemRect(hTab, i, &rcItem) && rcItem.bottom > tabBottom)
                tabBottom = rcItem.bottom;
        }

        // Draw subtle border around the tab page body
        if (count > 0 && tabBottom > 0)
        {
            RECT rcPane{ rcClient.left, tabBottom - 1, rcClient.right, rcClient.bottom };
            HBRUSH borderBrush = ::CreateSolidBrush(BORDER_COLOR);
            ::FrameRect(memDC, &rcPane, borderBrush);
            ::DeleteObject(borderBrush);
        }

        HFONT hFont = reinterpret_cast<HFONT>(::SendMessageW(hTab, WM_GETFONT, 0, 0));
        HFONT oldFont = hFont ? static_cast<HFONT>(::SelectObject(memDC, hFont)) : nullptr;
        ::SetBkMode(memDC, TRANSPARENT);

        HBRUSH selBrush = ::CreateSolidBrush(TAB_SEL_COLOR);
        HBRUSH unselBrush = ::CreateSolidBrush(TAB_UNSEL_COLOR);
        HBRUSH borderBrush = ::CreateSolidBrush(BORDER_COLOR);
        HBRUSH accentBrush = ::CreateSolidBrush(ACCENT_COLOR);

        for (int i = 0; i < count; i++)
        {
            RECT rcItem{};
            if (!TabCtrl_GetItemRect(hTab, i, &rcItem))
                continue;

            bool isSelected = (i == sel);
            RECT rcDraw = rcItem;
            if (isSelected)
            {
                rcDraw.top = (rcDraw.top > 2) ? rcDraw.top - 2 : 0;
                rcDraw.bottom = tabBottom;
            }
            ::FillRect(memDC, &rcDraw, isSelected ? selBrush : unselBrush);
            ::FrameRect(memDC, &rcDraw, borderBrush);

            if (isSelected)
            {
                // Clean 2px accent indicator on top edge + open bottom border into pane
                RECT rcAccent{ rcDraw.left + 1, rcDraw.top, rcDraw.right - 1, rcDraw.top + 2 };
                ::FillRect(memDC, &rcAccent, accentBrush);
                RECT rcSeamless{ rcDraw.left + 1, rcDraw.bottom - 1, rcDraw.right - 1, rcDraw.bottom };
                ::FillRect(memDC, &rcSeamless, GetBgBrush());
            }

            wchar_t text[256]{};
            TCITEMW tci{};
            tci.mask = TCIF_TEXT;
            tci.pszText = text;
            tci.cchTextMax = _countof(text);
            if (TabCtrl_GetItem(hTab, i, &tci))
            {
                ::SetTextColor(memDC, isSelected ? ACCENT_COLOR : RGB(80, 170, 218));
                ::DrawTextW(memDC, text, -1, &rcDraw, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
            }
        }

        ::DeleteObject(accentBrush);
        ::DeleteObject(borderBrush);
        ::DeleteObject(unselBrush);
        ::DeleteObject(selBrush);
        if (oldFont)
            ::SelectObject(memDC, oldFont);

        ::BitBlt(hdc, 0, 0, rcClient.right - rcClient.left, rcClient.bottom - rcClient.top, memDC, 0, 0, SRCCOPY);
        ::SelectObject(memDC, oldBmp);
        ::DeleteObject(memBmp);
        ::DeleteDC(memDC);
    }

    inline LRESULT CALLBACK DarkTabSubclassProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam, UINT_PTR uIdSubclass, DWORD_PTR)
    {
        switch (uMsg)
        {
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT:
        {
            PAINTSTRUCT ps{};
            HDC hdc = ::BeginPaint(hWnd, &ps);
            PaintDarkTabControl(hWnd, hdc);
            ::EndPaint(hWnd, &ps);
            return 0;
        }
        case WM_NCDESTROY:
            ::RemoveWindowSubclass(hWnd, DarkTabSubclassProc, uIdSubclass);
            break;
        }
        return ::DefSubclassProc(hWnd, uMsg, wParam, lParam);
    }

    inline void ApplySmartTitleCase(wchar_t* text)
    {
        if (!text || !text[0]) return;
        static const wchar_t* const kLowerWords[] = {
            L"a", L"an", L"and", L"as", L"at", L"by", L"for", L"in", L"of", L"on", L"or", L"the", L"to", L"with",
            L"da", L"das", L"de", L"do", L"dos", L"e", L"em", L"na", L"nas", L"no", L"nos", L"ou", L"para", L"por",
            L"del", L"el", L"en", L"la", L"las", L"los", L"y",
            L"au", L"aux", L"des", L"du", L"et", L"le", L"les", L"pour",
            L"di", L"ed", L"il", L"per",
            L"der", L"die", L"und", L"von", L"zu",
            L"het", L"van"
        };
        auto isWordChar = [](wchar_t c) { return ::IsCharAlphaNumericW(c) != 0 || c == L'\'' || c == L'\u2019'; };
        bool firstWord = true;
        wchar_t* p = text;
        while (*p)
        {
            while (*p && !isWordChar(*p)) ++p;
            if (!*p) break;
            wchar_t* start = p;
            while (*p && isWordChar(*p)) ++p;
            size_t len = static_cast<size_t>(p - start);
            bool keepLower = false;
            if (!firstWord && len <= 4)
            {
                std::wstring w(start, len);
                ::CharLowerBuffW(&w[0], static_cast<DWORD>(w.size()));
                for (const wchar_t* kw : kLowerWords)
                {
                    if (w == kw) { keepLower = true; break; }
                }
            }
            if (!keepLower && ::IsCharLowerW(*start))
                ::CharUpperBuffW(start, 1);
            firstWord = false;
        }
    }

    inline void PaintDarkGroupBox(HWND hGrp, HDC hdc)
    {
        RECT rcClient{};
        ::GetClientRect(hGrp, &rcClient);
        int w = rcClient.right - rcClient.left;
        int h = rcClient.bottom - rcClient.top;
        if (w <= 0 || h <= 0)
            return;

        HFONT hFont = reinterpret_cast<HFONT>(::SendMessageW(hGrp, WM_GETFONT, 0, 0));
        HFONT oldFont = hFont ? static_cast<HFONT>(::SelectObject(hdc, hFont)) : nullptr;

        wchar_t text[256]{};
        ::GetWindowTextW(hGrp, text, _countof(text));
        ApplySmartTitleCase(text);

        RECT rcText{};
        ::DrawTextW(hdc, text, -1, &rcText, DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX);
        int textW = rcText.right - rcText.left;
        int textH = (rcText.bottom - rcText.top > 0) ? (rcText.bottom - rcText.top) : 16;

        // Check if this groupbox sits in a right-side column of its parent dialog
        bool isRightColumn = false;
        if (HWND hParent = ::GetParent(hGrp))
        {
            RECT rcParent{};
            ::GetClientRect(hParent, &rcParent);
            RECT rcScreen{};
            ::GetWindowRect(hGrp, &rcScreen);
            POINT ptTopLeft{ rcScreen.left, rcScreen.top };
            ::ScreenToClient(hParent, &ptTopLeft);
            int parentW = rcParent.right - rcParent.left;
            if (parentW > 0 && ptTopLeft.x > parentW / 3)
                isRightColumn = true;
        }

        int padLeft = isRightColumn ? 8 : 0;

        // Paint ONLY the top header strip and optional 1px left divider (never cover child controls)
        RECT rcTopStrip{ 0, 0, w, textH + 2 };
        ::FillRect(hdc, &rcTopStrip, GetBgBrush());

        HBRUSH lineBrush = ::CreateSolidBrush(BORDER_COLOR);

        if (text[0] != L'\0')
        {
            ::SetBkMode(hdc, TRANSPARENT);
            ::SetTextColor(hdc, ACCENT_COLOR);
            RECT rcLabel{ padLeft, 0, padLeft + textW + 4, textH + 2 };
            ::DrawTextW(hdc, text, -1, &rcLabel, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);

            int lineLeft = padLeft + textW + 8;
            if (lineLeft < w - 2)
            {
                int midY = textH / 2;
                RECT rcHLine{ lineLeft, midY, w - 2, midY + 1 };
                ::FillRect(hdc, &rcHLine, lineBrush);
            }
        }
        else
        {
            int midY = textH / 2;
            RECT rcHLine{ padLeft, midY, w - 2, midY + 1 };
            ::FillRect(hdc, &rcHLine, lineBrush);
        }

        // Subtle vertical divider between side-by-side columns
        if (isRightColumn)
        {
            RECT rcVLine{ 0, 2, 1, h - 2 };
            ::FillRect(hdc, &rcVLine, lineBrush);
        }

        ::DeleteObject(lineBrush);
        if (oldFont)
            ::SelectObject(hdc, oldFont);
    }

    inline LRESULT CALLBACK DarkGroupBoxSubclassProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam, UINT_PTR uIdSubclass, DWORD_PTR)
    {
        switch (uMsg)
        {
        case WM_ERASEBKGND:
            return 1;
        case WM_SETTEXT:
        case WM_SIZE:
            ::InvalidateRect(hWnd, nullptr, TRUE);
            break;
        case WM_PAINT:
        {
            PAINTSTRUCT ps{};
            HDC hdc = ::BeginPaint(hWnd, &ps);
            PaintDarkGroupBox(hWnd, hdc);
            ::EndPaint(hWnd, &ps);
            return 0;
        }
        case WM_NCDESTROY:
            ::RemoveWindowSubclass(hWnd, DarkGroupBoxSubclassProc, uIdSubclass);
            break;
        }
        return ::DefSubclassProc(hWnd, uMsg, wParam, lParam);
    }

    inline void PaintDarkToggleButton(HWND hWnd, HDC hdc, COLORREF bgColor)
    {
        RECT rc{};
        ::GetClientRect(hWnd, &rc);
        int w = rc.right - rc.left;
        int h = rc.bottom - rc.top;
        if (w <= 0 || h <= 0)
            return;

        // Double-buffer for zero flicker & zero ClearType accumulation/blurriness
        HDC memDC = ::CreateCompatibleDC(hdc);
        HBITMAP memBmp = ::CreateCompatibleBitmap(hdc, w, h);
        HBITMAP oldBmp = static_cast<HBITMAP>(::SelectObject(memDC, memBmp));

        HBRUSH bgBrush = ::CreateSolidBrush(bgColor);
        ::FillRect(memDC, &rc, bgBrush);
        ::DeleteObject(bgBrush);

        LONG_PTR style = ::GetWindowLongPtrW(hWnd, GWL_STYLE);
        LONG_PTR btnType = (style & BS_TYPEMASK);
        bool isRadio = (btnType == BS_RADIOBUTTON || btnType == BS_AUTORADIOBUTTON);
        bool isChecked = (::SendMessageW(hWnd, BM_GETCHECK, 0, 0) == BST_CHECKED);
        bool isEnabled = (::IsWindowEnabled(hWnd) != FALSE);
        LRESULT state = ::SendMessageW(hWnd, BM_GETSTATE, 0, 0);
        bool isPressed = (state & BST_PUSHED) != 0;
        bool isFocused = (::GetFocus() == hWnd);

        POINT ptCursor{};
        ::GetCursorPos(&ptCursor);
        RECT rcScr{};
        ::GetWindowRect(hWnd, &rcScr);
        bool isHot = isEnabled && (::PtInRect(&rcScr, ptCursor) != FALSE);

        // Scale glyph size by window DPI
        UINT dpi = 96;
        if (HMODULE user32 = ::GetModuleHandleW(L"user32.dll"))
        {
            using GetDpiForWindowFn = UINT(WINAPI*)(HWND);
            if (auto fn = reinterpret_cast<GetDpiForWindowFn>(::GetProcAddress(user32, "GetDpiForWindow")))
            {
                UINT d = fn(hWnd);
                if (d >= 96) dpi = d;
            }
        }
        auto S = [dpi](int px) -> int { return ::MulDiv(px, static_cast<int>(dpi), 96); };

        int maxFit = (h > 4) ? (h - 2) : h;
        int boxSz = (std::min)(S(14), maxFit);
        int boxX = S(1);
        int boxY = (h - boxSz) / 2;

        // Draw crisp anti-aliased vector checkbox or radio circle via GDI+
        {
            Gdiplus::Graphics g(memDC);
            g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);

            Gdiplus::Color colFill, colBorder;
            if (!isEnabled)
            {
                colFill = isChecked ? Gdiplus::Color(255, 72, 92, 102) : Gdiplus::Color(255, 42, 42, 42);
                colBorder = isChecked ? Gdiplus::Color(255, 72, 92, 102) : Gdiplus::Color(255, 86, 86, 86);
            }
            else if (isChecked)
            {
                colFill = isPressed ? Gdiplus::Color(255, 70, 175, 224)
                    : isHot ? Gdiplus::Color(255, 118, 214, 255)
                    : Gdiplus::Color(255, 96, 205, 255);
                colBorder = colFill;
            }
            else
            {
                colFill = isPressed ? Gdiplus::Color(255, 56, 56, 56)
                    : isHot ? Gdiplus::Color(255, 48, 48, 48)
                    : Gdiplus::Color(255, 34, 34, 34);
                colBorder = isHot ? Gdiplus::Color(255, 190, 190, 190) : Gdiplus::Color(255, 138, 138, 138);
            }

            if (isRadio)
            {
                float r = static_cast<float>(boxSz - 1);
                Gdiplus::SolidBrush fillBrush(colFill);
                Gdiplus::Pen borderPen(colBorder, isChecked ? 1.5f : 1.2f);
                if (isChecked)
                {
                    g.FillEllipse(&fillBrush, static_cast<float>(boxX), static_cast<float>(boxY), r, r);
                    // Crisp inner dot matching Fluent dark radio button
                    float dotSz = r * 0.44f;
                    float dotOff = (r - dotSz) * 0.5f;
                    Gdiplus::SolidBrush dotBrush(isEnabled ? Gdiplus::Color(255, 24, 24, 24) : Gdiplus::Color(255, 175, 175, 175));
                    g.FillEllipse(&dotBrush, boxX + dotOff, boxY + dotOff, dotSz, dotSz);
                }
                else
                {
                    g.FillEllipse(&fillBrush, static_cast<float>(boxX), static_cast<float>(boxY), r, r);
                    g.DrawEllipse(&borderPen, static_cast<float>(boxX) + 0.5f, static_cast<float>(boxY) + 0.5f, r - 1.0f, r - 1.0f);
                }
            }
            else
            {
                float sz = static_cast<float>(boxSz) - 1.5f;
                float rad = static_cast<float>(S(3));
                if (rad > sz * 0.25f) rad = sz * 0.25f;
                float fx = static_cast<float>(boxX) + 0.5f;
                float fy = static_cast<float>(boxY) + 0.5f;
                Gdiplus::GraphicsPath path;
                path.AddArc(fx, fy, rad * 2, rad * 2, 180, 90);
                path.AddArc(fx + sz - rad * 2, fy, rad * 2, rad * 2, 270, 90);
                path.AddArc(fx + sz - rad * 2, fy + sz - rad * 2, rad * 2, rad * 2, 0, 90);
                path.AddArc(fx, fy + sz - rad * 2, rad * 2, rad * 2, 90, 90);
                path.CloseFigure();

                Gdiplus::SolidBrush fillBrush(colFill);
                g.FillPath(&fillBrush, &path);
                if (!isChecked)
                {
                    Gdiplus::Pen borderPen(colBorder, 1.2f);
                    g.DrawPath(&borderPen, &path);
                }
                else
                {
                    Gdiplus::Color tickCol = isEnabled ? Gdiplus::Color(255, 18, 18, 18) : Gdiplus::Color(255, 180, 180, 180);
                    Gdiplus::Pen tickPen(tickCol, static_cast<float>((std::max)(1.6, S(2) * 0.9)));
                    tickPen.SetLineCap(Gdiplus::LineCapRound, Gdiplus::LineCapRound, Gdiplus::DashCapRound);
                    tickPen.SetLineJoin(Gdiplus::LineJoinRound);
                    Gdiplus::PointF pts[3] = {
                        { fx + sz * 0.24f, fy + sz * 0.53f },
                        { fx + sz * 0.43f, fy + sz * 0.72f },
                        { fx + sz * 0.78f, fy + sz * 0.30f }
                    };
                    g.DrawLines(&tickPen, pts, 3);
                }
            }
        }

        // Single-pass crisp ClearType text (zero classic 3D emboss shadow when disabled!)
        wchar_t text[512]{};
        ::GetWindowTextW(hWnd, text, _countof(text));
        if (text[0] != L'\0')
        {
            HFONT hFont = reinterpret_cast<HFONT>(::SendMessageW(hWnd, WM_GETFONT, 0, 0));
            HFONT oldFont = hFont ? static_cast<HFONT>(::SelectObject(memDC, hFont)) : nullptr;
            ::SetBkMode(memDC, OPAQUE);
            ::SetBkColor(memDC, bgColor);
            ::SetTextColor(memDC, isEnabled ? TEXT_COLOR : DISABLED_TEXT);

            UINT uiState = static_cast<UINT>(::SendMessageW(hWnd, WM_QUERYUISTATE, 0, 0));
            UINT dtFlags = DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
            if (uiState & UISF_HIDEACCEL)
                dtFlags |= DT_HIDEPREFIX;

            RECT rcText{ boxX + boxSz + S(6), 0, w, h };
            ::DrawTextW(memDC, text, -1, &rcText, dtFlags);

            if (isFocused && !(uiState & UISF_HIDEFOCUS))
            {
                RECT rcFocus = rcText;
                ::DrawTextW(memDC, text, -1, &rcFocus, DT_CALCRECT | DT_LEFT | DT_SINGLELINE | (uiState & UISF_HIDEACCEL ? DT_HIDEPREFIX : 0));
                rcFocus.top = boxY - 1;
                rcFocus.bottom = boxY + boxSz + 1;
                rcFocus.right = (std::min)(w - 1, static_cast<int>(rcFocus.right) + 2);
                rcFocus.left = (std::max)(0, static_cast<int>(rcFocus.left) - 2);
                HBRUSH focusBrush = ::CreateSolidBrush(BORDER_COLOR);
                ::FrameRect(memDC, &rcFocus, focusBrush);
                ::DeleteObject(focusBrush);
            }

            if (oldFont)
                ::SelectObject(memDC, oldFont);
        }

        ::BitBlt(hdc, 0, 0, w, h, memDC, 0, 0, SRCCOPY);
        ::SelectObject(memDC, oldBmp);
        ::DeleteObject(memBmp);
        ::DeleteDC(memDC);
    }

    inline LRESULT CALLBACK DarkToggleButtonSubclassProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam, UINT_PTR uIdSubclass, DWORD_PTR dwRefData)
    {
        COLORREF bgColor = static_cast<COLORREF>(dwRefData);
        switch (uMsg)
        {
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT:
        {
            PAINTSTRUCT ps{};
            HDC hdc = ::BeginPaint(hWnd, &ps);
            PaintDarkToggleButton(hWnd, hdc, bgColor);
            ::EndPaint(hWnd, &ps);
            return 0;
        }
        case WM_PRINTCLIENT:
            PaintDarkToggleButton(hWnd, reinterpret_cast<HDC>(wParam), bgColor);
            return 0;
        case WM_MOUSEMOVE:
        {
            if (::IsWindowVisible(hWnd))
            {
                TRACKMOUSEEVENT tme{ sizeof(tme), TME_LEAVE, hWnd, 0 };
                ::TrackMouseEvent(&tme);
                ::InvalidateRect(hWnd, nullptr, FALSE);
            }
            break;
        }
        case WM_MOUSELEAVE:
            if (::IsWindowVisible(hWnd))
                ::InvalidateRect(hWnd, nullptr, FALSE);
            break;
        case WM_LBUTTONDOWN:
        case WM_LBUTTONUP:
        case WM_LBUTTONDBLCLK:
        case BM_SETCHECK:
        case BM_SETSTATE:
        case WM_ENABLE:
        case WM_SETTEXT:
        case WM_SETFOCUS:
        case WM_KILLFOCUS:
        case WM_UPDATEUISTATE:
        {
            // Never call WM_SETREDRAW or UpdateWindow here — DefWindowProc(WM_SETREDRAW) mutates WS_VISIBLE
            // and forces hidden sibling tab controls to paint over the active tab!
            LRESULT res = ::DefSubclassProc(hWnd, uMsg, wParam, lParam);
            if (::IsWindowVisible(hWnd))
                ::InvalidateRect(hWnd, nullptr, FALSE);
            return res;
        }
        case WM_KEYDOWN:
        {
            if (wParam == VK_RETURN)
            {
                DWORD btype = static_cast<DWORD>(::GetWindowLongPtrW(hWnd, GWL_STYLE)) & BS_TYPEMASK;
                if (btype == BS_CHECKBOX || btype == BS_AUTOCHECKBOX || btype == BS_3STATE || btype == BS_AUTO3STATE
                    || btype == BS_RADIOBUTTON || btype == BS_AUTORADIOBUTTON)
                {
                    ::SendMessageW(hWnd, BM_CLICK, 0, 0);
                    return 0;
                }
            }
            break;
        }
        case WM_NCDESTROY:
            ::RemoveWindowSubclass(hWnd, DarkToggleButtonSubclassProc, uIdSubclass);
            break;
        }
        return ::DefSubclassProc(hWnd, uMsg, wParam, lParam);
    }

    inline void PaintDarkUpDown(HWND hWnd, HDC hdc)
    {
        RECT rc{};
        ::GetClientRect(hWnd, &rc);
        int w = rc.right - rc.left;
        int h = rc.bottom - rc.top;
        if (w <= 0 || h <= 0)
            return;

        HDC memDC = ::CreateCompatibleDC(hdc);
        HBITMAP memBmp = ::CreateCompatibleBitmap(hdc, w, h);
        HBITMAP oldBmp = static_cast<HBITMAP>(::SelectObject(memDC, memBmp));

        POINT pt{};
        ::GetCursorPos(&pt);
        RECT rcScr{};
        ::GetWindowRect(hWnd, &rcScr);
        bool isEnabled = (::IsWindowEnabled(hWnd) != FALSE);
        bool isHot = isEnabled && (::PtInRect(&rcScr, pt) != FALSE);
        int localY = pt.y - rcScr.top;
        int midY = h / 2;
        bool hotTop = isHot && localY < midY;
        bool hotBot = isHot && localY >= midY;

        HBRUSH baseBr = ::CreateSolidBrush(CTRL_BG_COLOR);
        HBRUSH hotBr = ::CreateSolidBrush(RGB(62, 62, 62));
        HBRUSH borderBr = ::CreateSolidBrush(BORDER_COLOR);

        RECT rcTop{ 0, 0, w, midY };
        RECT rcBot{ 0, midY, w, h };
        ::FillRect(memDC, &rcTop, hotTop ? hotBr : baseBr);
        ::FillRect(memDC, &rcBot, hotBot ? hotBr : baseBr);

        // Subtle left & middle dividers
        RECT rcLeftDiv{ 0, 0, 1, h };
        RECT rcMidDiv{ 0, midY, w, midY + 1 };
        ::FillRect(memDC, &rcLeftDiv, borderBr);
        ::FillRect(memDC, &rcMidDiv, borderBr);

        ::DeleteObject(borderBr);
        ::DeleteObject(hotBr);
        ::DeleteObject(baseBr);

        // Crisp anti-aliased chevron arrows
        {
            Gdiplus::Graphics g(memDC);
            g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
            Gdiplus::Color colArrow = isEnabled ? Gdiplus::Color(255, 225, 225, 225) : Gdiplus::Color(255, 110, 110, 110);
            Gdiplus::Pen pen(colArrow, 1.3f);
            pen.SetLineCap(Gdiplus::LineCapRound, Gdiplus::LineCapRound, Gdiplus::DashCapRound);
            pen.SetLineJoin(Gdiplus::LineJoinRound);

            float cx = static_cast<float>(w) * 0.5f;
            float ah = (std::max)(2.0f, static_cast<float>(h) * 0.11f);
            float aw = (std::max)(3.0f, static_cast<float>(w) * 0.22f);

            float upCy = static_cast<float>(midY) * 0.52f;
            Gdiplus::PointF upPts[3] = { { cx - aw, upCy + ah * 0.6f }, { cx, upCy - ah * 0.6f }, { cx + aw, upCy + ah * 0.6f } };
            g.DrawLines(&pen, upPts, 3);

            float dnCy = static_cast<float>(midY) + static_cast<float>(h - midY) * 0.48f;
            Gdiplus::PointF dnPts[3] = { { cx - aw, dnCy - ah * 0.6f }, { cx, dnCy + ah * 0.6f }, { cx + aw, dnCy - ah * 0.6f } };
            g.DrawLines(&pen, dnPts, 3);
        }

        ::BitBlt(hdc, 0, 0, w, h, memDC, 0, 0, SRCCOPY);
        ::SelectObject(memDC, oldBmp);
        ::DeleteObject(memBmp);
        ::DeleteDC(memDC);
    }

    inline LRESULT CALLBACK DarkUpDownSubclassProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam, UINT_PTR uIdSubclass, DWORD_PTR)
    {
        switch (uMsg)
        {
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT:
        {
            PAINTSTRUCT ps{};
            HDC hdc = ::BeginPaint(hWnd, &ps);
            PaintDarkUpDown(hWnd, hdc);
            ::EndPaint(hWnd, &ps);
            return 0;
        }
        case WM_MOUSEMOVE:
        {
            TRACKMOUSEEVENT tme{ sizeof(tme), TME_LEAVE, hWnd, 0 };
            ::TrackMouseEvent(&tme);
            ::InvalidateRect(hWnd, nullptr, FALSE);
            break;
        }
        case WM_MOUSELEAVE:
        case WM_ENABLE:
            ::InvalidateRect(hWnd, nullptr, FALSE);
            break;
        case WM_NCDESTROY:
            ::RemoveWindowSubclass(hWnd, DarkUpDownSubclassProc, uIdSubclass);
            break;
        }
        return ::DefSubclassProc(hWnd, uMsg, wParam, lParam);
    }

    inline LRESULT CALLBACK DarkEditBorderSubclassProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam, UINT_PTR uIdSubclass, DWORD_PTR)
    {
        if (uMsg == WM_NCPAINT)
        {
            LRESULT res = ::DefSubclassProc(hWnd, uMsg, wParam, lParam);
            if (HDC hdc = ::GetWindowDC(hWnd))
            {
                RECT rc{};
                ::GetWindowRect(hWnd, &rc);
                ::OffsetRect(&rc, -rc.left, -rc.top);
                HBRUSH br = ::CreateSolidBrush(BORDER_COLOR);
                ::FrameRect(hdc, &rc, br);
                ::InflateRect(&rc, -1, -1);
                HBRUSH innerBr = ::CreateSolidBrush(CTRL_BG_COLOR);
                ::FrameRect(hdc, &rc, innerBr);
                ::DeleteObject(innerBr);
                ::DeleteObject(br);
                ::ReleaseDC(hWnd, hdc);
            }
            return res;
        }
        if (uMsg == WM_NCDESTROY)
            ::RemoveWindowSubclass(hWnd, DarkEditBorderSubclassProc, uIdSubclass);
        return ::DefSubclassProc(hWnd, uMsg, wParam, lParam);
    }

    inline LRESULT CALLBACK DarkHeaderSubclassProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam, UINT_PTR uIdSubclass, DWORD_PTR /*dwRefData*/)
    {
        switch (uMsg)
        {
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT:
        {
            PAINTSTRUCT ps{};
            HDC hdc = ::BeginPaint(hWnd, &ps);
            RECT rcClient{};
            ::GetClientRect(hWnd, &rcClient);
            int w = rcClient.right - rcClient.left;
            int h = rcClient.bottom - rcClient.top;
            if (w > 0 && h > 0)
            {
                HDC memDC = ::CreateCompatibleDC(hdc);
                HBITMAP memBmp = ::CreateCompatibleBitmap(hdc, w, h);
                HGDIOBJ oldBmp = ::SelectObject(memDC, memBmp);

                ::FillRect(memDC, &rcClient, GetHeaderBrush());

                HFONT hFont = reinterpret_cast<HFONT>(::SendMessageW(hWnd, WM_GETFONT, 0, 0));
                if (!hFont) hFont = static_cast<HFONT>(::GetStockObject(DEFAULT_GUI_FONT));
                HGDIOBJ oldFont = ::SelectObject(memDC, hFont);
                ::SetBkMode(memDC, TRANSPARENT);
                ::SetTextColor(memDC, ACCENT_COLOR);

                POINT ptCursor{};
                ::GetCursorPos(&ptCursor);
                ::ScreenToClient(hWnd, &ptCursor);
                bool cursorInHeader = ::PtInRect(&rcClient, ptCursor) != FALSE;

                HBRUSH lineBr = ::CreateSolidBrush(BORDER_COLOR);
                HBRUSH hotBr = ::CreateSolidBrush(RGB(56, 56, 56));

                int count = Header_GetItemCount(hWnd);
                for (int i = 0; i < count; ++i)
                {
                    RECT rcItem{};
                    if (!Header_GetItemRect(hWnd, i, &rcItem))
                        continue;

                    bool isHot = (cursorInHeader && ::PtInRect(&rcItem, ptCursor));
                    if (isHot)
                    {
                        ::FillRect(memDC, &rcItem, hotBr);
                        ::SetTextColor(memDC, RGB(72, 165, 215));
                    }
                    else
                    {
                        ::SetTextColor(memDC, ACCENT_COLOR);
                    }

                    wchar_t text[256]{};
                    HDITEMW hdi{};
                    hdi.mask = HDI_TEXT | HDI_FORMAT;
                    hdi.pszText = text;
                    hdi.cchTextMax = 255;
                    Header_GetItem(hWnd, i, &hdi);

                    UINT align = DT_LEFT;
                    if ((hdi.fmt & HDF_JUSTIFYMASK) == HDF_CENTER) align = DT_CENTER;
                    else if ((hdi.fmt & HDF_JUSTIFYMASK) == HDF_RIGHT) align = DT_RIGHT;

                    RECT rcText = rcItem;
                    rcText.left += 6;
                    rcText.right -= 6;
                    if (rcText.right > rcText.left)
                        ::DrawTextW(memDC, text, -1, &rcText, align | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);

                    RECT rcSep{ rcItem.right - 1, rcItem.top + 2, rcItem.right, rcItem.bottom - 2 };
                    ::FillRect(memDC, &rcSep, lineBr);
                }

                RECT rcBot{ 0, h - 1, w, h };
                ::FillRect(memDC, &rcBot, lineBr);

                ::DeleteObject(hotBr);
                ::DeleteObject(lineBr);
                ::SelectObject(memDC, oldFont);
                ::BitBlt(hdc, 0, 0, w, h, memDC, 0, 0, SRCCOPY);
                ::SelectObject(memDC, oldBmp);
                ::DeleteObject(memBmp);
                ::DeleteDC(memDC);
            }
            ::EndPaint(hWnd, &ps);
            return 0;
        }
        case WM_MOUSEMOVE:
        case WM_MOUSELEAVE:
            if (::IsWindowVisible(hWnd))
                ::InvalidateRect(hWnd, nullptr, FALSE);
            break;
        case WM_NCDESTROY:
            ::RemoveWindowSubclass(hWnd, DarkHeaderSubclassProc, uIdSubclass);
            break;
        }
        return ::DefSubclassProc(hWnd, uMsg, wParam, lParam);
    }

    inline HICON CreateMonochromeMenuIcon(int kind, int size)
    {
        // kind: 0 = FAQ bubble, 1 = Update Log document, 2 = Info circle (About), 3 = Refresh arrows (Check Update), 13 = Config Folder
        if (size < 12) size = 16;
        static std::map<int, HICON> s_cache;
        int cacheKey = (kind << 16) | size;
        auto it = s_cache.find(cacheKey);
        if (it != s_cache.end() && it->second != nullptr)
            return it->second;

        // GDI+ is already initialized by CMetricsMonitorApp::InitInstance
        static bool s_gdip_ok = false;
        if (!s_gdip_ok)
        {
            Gdiplus::GdiplusStartupInput si{};
            ULONG_PTR tok = 0;
            if (Gdiplus::GdiplusStartup(&tok, &si, nullptr) == Gdiplus::Ok)
                s_gdip_ok = true;
        }

        BITMAPINFO bmi{};
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = size;
        bmi.bmiHeader.biHeight = -size;
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;

        void* bits = nullptr;
        HDC screenDC = ::GetDC(nullptr);
        HBITMAP hColor = ::CreateDIBSection(screenDC, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
        HBITMAP hMask = ::CreateBitmap(size, size, 1, 1, nullptr);
        ::ReleaseDC(nullptr, screenDC);
        if (!hColor || !hMask || !bits)
        {
            if (hColor) ::DeleteObject(hColor);
            if (hMask) ::DeleteObject(hMask);
            return nullptr;
        }
        memset(bits, 0, static_cast<size_t>(size) * static_cast<size_t>(size) * 4);

        {
            Gdiplus::Bitmap bmp(size, size, size * 4, PixelFormat32bppARGB, static_cast<BYTE*>(bits));
            Gdiplus::Graphics g(&bmp);
            g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
            g.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAliasGridFit);
            g.Clear(Gdiplus::Color(0, 0, 0, 0));

            Gdiplus::REAL s = static_cast<Gdiplus::REAL>(size);
            Gdiplus::REAL sw = (s >= 20.0f) ? 1.4f : 1.2f;
            Gdiplus::Color fg(255, 245, 245, 245);
            Gdiplus::Pen pen(fg, sw);
            pen.SetLineJoin(Gdiplus::LineJoinRound);
            pen.SetStartCap(Gdiplus::LineCapRound);
            pen.SetEndCap(Gdiplus::LineCapRound);
            Gdiplus::SolidBrush brush(fg);

            if (kind == 0)
            {
                // FAQ: rounded speech bubble + "?"
                Gdiplus::GraphicsPath path;
                Gdiplus::REAL x = s * 0.14f, y = s * 0.14f, w = s * 0.72f, h = s * 0.54f, r = s * 0.12f;
                path.AddArc(x, y, r * 2, r * 2, 180, 90);
                path.AddArc(x + w - r * 2, y, r * 2, r * 2, 270, 90);
                path.AddArc(x + w - r * 2, y + h - r * 2, r * 2, r * 2, 0, 90);
                path.AddLine(x + w * 0.45f, y + h, x + w * 0.24f, s * 0.84f);
                path.AddLine(x + w * 0.24f, s * 0.84f, x + w * 0.24f, y + h);
                path.AddArc(x, y + h - r * 2, r * 2, r * 2, 90, 90);
                path.CloseFigure();
                g.DrawPath(&pen, &path);

                Gdiplus::FontFamily ff(L"Segoe UI");
                Gdiplus::Font fnt(&ff, s * 0.40f, Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
                Gdiplus::StringFormat fmt;
                fmt.SetAlignment(Gdiplus::StringAlignmentCenter);
                fmt.SetLineAlignment(Gdiplus::StringAlignmentCenter);
                Gdiplus::RectF tr(x, y - s * 0.02f, w, h);
                g.DrawString(L"?", -1, &fnt, tr, &fmt, &brush);
            }
            else if (kind == 1)
            {
                // Update Log: document outline + 3 lines
                Gdiplus::REAL x = s * 0.20f, y = s * 0.12f, w = s * 0.60f, h = s * 0.76f;
                g.DrawRectangle(&pen, x, y, w, h);
                g.DrawLine(&pen, x + w * 0.20f, y + h * 0.28f, x + w * 0.80f, y + h * 0.28f);
                g.DrawLine(&pen, x + w * 0.20f, y + h * 0.50f, x + w * 0.80f, y + h * 0.50f);
                g.DrawLine(&pen, x + w * 0.20f, y + h * 0.72f, x + w * 0.62f, y + h * 0.72f);
            }
            else if (kind == 2)
            {
                // About: monochrome circle + "i"
                Gdiplus::REAL m = s * 0.12f;
                g.DrawEllipse(&pen, m, m, s - m * 2, s - m * 2);
                g.FillEllipse(&brush, s * 0.50f - s * 0.065f, s * 0.27f, s * 0.13f, s * 0.13f);
                Gdiplus::Pen stem(fg, sw * 1.25f);
                stem.SetStartCap(Gdiplus::LineCapRound);
                stem.SetEndCap(Gdiplus::LineCapRound);
                g.DrawLine(&stem, s * 0.50f, s * 0.48f, s * 0.50f, s * 0.72f);
            }
            else if (kind == 3)
            {
                // Check Update: circular refresh arc + arrowhead
                Gdiplus::REAL m = s * 0.16f;
                g.DrawArc(&pen, m, m, s - m * 2, s - m * 2, -45.0f, 290.0f);
                Gdiplus::REAL ax = s * 0.74f, ay = s * 0.26f;
                Gdiplus::REAL aw = s * 0.18f;
                Gdiplus::PointF tri[3] = {
                    { ax + aw * 0.35f, ay - aw * 0.55f },
                    { ax + aw * 0.45f, ay + aw * 0.75f },
                    { ax - aw * 0.85f, ay + aw * 0.35f }
                };
                g.FillPolygon(&brush, tri, 3);
            }
            else if (kind == 4)
            {
                // Window Opacity: contrast circle (outline + filled left half)
                Gdiplus::REAL m = s * 0.14f;
                Gdiplus::REAL d = s - m * 2;
                g.DrawEllipse(&pen, m, m, d, d);
                g.FillPie(&brush, m, m, d, d, 90.0f, 180.0f);
            }
            else if (kind == 6)
            {
                // Compact / Full metric text: crisp "Aa" typography glyph
                Gdiplus::FontFamily ff(L"Segoe UI");
                Gdiplus::Font fnt(&ff, s * 0.62f, Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
                Gdiplus::StringFormat fmt;
                fmt.SetAlignment(Gdiplus::StringAlignmentCenter);
                fmt.SetLineAlignment(Gdiplus::StringAlignmentCenter);
                Gdiplus::RectF tr(-s * 0.04f, 0.0f, s * 1.08f, s);
                g.DrawString(L"Aa", -1, &fnt, tr, &fmt, &brush);
            }
            else if (kind == 7)
            {
                // Metric Texts (Edit Labels): crisp Fluent-style diagonal pencil over text line
                Gdiplus::Pen ep(fg, (std::max)(1.2f, s * 0.085f));
                ep.SetLineJoin(Gdiplus::LineJoinRound);
                ep.SetStartCap(Gdiplus::LineCapRound);
                ep.SetEndCap(Gdiplus::LineCapRound);
                Gdiplus::PointF body[5] = {
                    { s * 0.15f, s * 0.76f },
                    { s * 0.19f, s * 0.56f },
                    { s * 0.635f, s * 0.115f },
                    { s * 0.795f, s * 0.275f },
                    { s * 0.35f, s * 0.72f }
                };
                g.DrawPolygon(&ep, body, 5);
                g.DrawLine(&ep, s * 0.55f, s * 0.20f, s * 0.71f, s * 0.36f);
                g.DrawLine(&ep, s * 0.14f, s * 0.86f, s * 0.86f, s * 0.86f);
            }
            else if (kind == 8)
            {
                // Backup: crisp Fluent-style floppy/archive icon
                Gdiplus::Pen bp(fg, (std::max)(1.2f, s * 0.08f));
                bp.SetLineJoin(Gdiplus::LineJoinRound);
                Gdiplus::PointF outer[5] = {
                    { s * 0.16f, s * 0.16f },
                    { s * 0.70f, s * 0.16f },
                    { s * 0.84f, s * 0.30f },
                    { s * 0.84f, s * 0.84f },
                    { s * 0.16f, s * 0.84f }
                };
                g.DrawPolygon(&bp, outer, 5);
                g.DrawRectangle(&bp, s * 0.30f, s * 0.16f, s * 0.34f, s * 0.22f);
                g.DrawRectangle(&bp, s * 0.28f, s * 0.54f, s * 0.44f, s * 0.30f);
            }
            else if (kind == 9)
            {
                // Restore factory defaults: circular counter-clockwise reset arrow
                Gdiplus::Pen rp(fg, (std::max)(1.3f, s * 0.09f));
                rp.SetStartCap(Gdiplus::LineCapRound);
                rp.SetEndCap(Gdiplus::LineCapRound);
                rp.SetLineJoin(Gdiplus::LineJoinRound);
                g.DrawArc(&rp, s * 0.16f, s * 0.16f, s * 0.68f, s * 0.68f, 225.0f, 285.0f);
                Gdiplus::PointF arrow[3] = {
                    { s * 0.14f, s * 0.24f },
                    { s * 0.24f, s * 0.41f },
                    { s * 0.41f, s * 0.31f }
                };
                g.DrawLines(&rp, arrow, 3);
            }
            else if (kind == 10)
            {
                // Close button action: rounded square frame with X
                Gdiplus::Pen cp(fg, (std::max)(1.2f, s * 0.085f));
                cp.SetStartCap(Gdiplus::LineCapRound);
                cp.SetEndCap(Gdiplus::LineCapRound);
                cp.SetLineJoin(Gdiplus::LineJoinRound);
                g.DrawRectangle(&cp, s * 0.15f, s * 0.15f, s * 0.70f, s * 0.70f);
                g.DrawLine(&cp, s * 0.34f, s * 0.34f, s * 0.66f, s * 0.66f);
                g.DrawLine(&cp, s * 0.66f, s * 0.34f, s * 0.34f, s * 0.66f);
            }
            else if (kind == 11)
            {
                // Hide taskbar metrics: crisp eye-off vector icon (replaces misleading X)
                Gdiplus::Pen ep(fg, (std::max)(1.2f, s * 0.085f));
                ep.SetStartCap(Gdiplus::LineCapRound);
                ep.SetEndCap(Gdiplus::LineCapRound);
                Gdiplus::GraphicsPath eye;
                eye.AddBezier(s * 0.08f, s * 0.50f, s * 0.28f, s * 0.18f, s * 0.72f, s * 0.18f, s * 0.92f, s * 0.50f);
                eye.AddBezier(s * 0.92f, s * 0.50f, s * 0.72f, s * 0.82f, s * 0.28f, s * 0.82f, s * 0.08f, s * 0.50f);
                g.DrawPath(&ep, &eye);
                Gdiplus::SolidBrush pupil(fg);
                g.FillEllipse(&pupil, s * 0.40f, s * 0.40f, s * 0.20f, s * 0.20f);
                g.DrawLine(&ep, s * 0.18f, s * 0.84f, s * 0.82f, s * 0.16f);
            }
            else if (kind == 12)
            {
                // Other Functions: crisp 2x2 rounded-square grid (distinct from Options gear)
                Gdiplus::Pen gp(fg, (std::max)(1.2f, s * 0.08f));
                gp.SetLineJoin(Gdiplus::LineJoinRound);
                Gdiplus::REAL q = s * 0.28f;
                Gdiplus::REAL gap = s * 0.14f;
                Gdiplus::REAL ox = (s - (q * 2 + gap)) * 0.5f;
                Gdiplus::REAL oy = ox;
                Gdiplus::REAL rad = s * 0.06f;
                auto addRR = [&](Gdiplus::REAL x, Gdiplus::REAL y, bool filled) {
                    Gdiplus::GraphicsPath p;
                    p.AddArc(x, y, rad * 2, rad * 2, 180, 90);
                    p.AddArc(x + q - rad * 2, y, rad * 2, rad * 2, 270, 90);
                    p.AddArc(x + q - rad * 2, y + q - rad * 2, rad * 2, rad * 2, 0, 90);
                    p.AddArc(x, y + q - rad * 2, rad * 2, rad * 2, 90, 90);
                    p.CloseFigure();
                    if (filled) g.FillPath(&brush, &p);
                    else g.DrawPath(&gp, &p);
                };
                addRR(ox, oy, false);
                addRR(ox + q + gap, oy, true);
                addRR(ox, oy + q + gap, false);
                addRR(ox + q + gap, oy + q + gap, false);
            }
            else if (kind == 13)
            {
                // Open Config Folder: crisp Fluent-style folder outline
                Gdiplus::Pen fp(fg, (std::max)(1.2f, s * 0.08f));
                fp.SetLineJoin(Gdiplus::LineJoinRound);
                fp.SetStartCap(Gdiplus::LineCapRound);
                fp.SetEndCap(Gdiplus::LineCapRound);
                Gdiplus::PointF pts[6] = {
                    { s * 0.12f, s * 0.24f },
                    { s * 0.40f, s * 0.24f },
                    { s * 0.48f, s * 0.34f },
                    { s * 0.88f, s * 0.34f },
                    { s * 0.88f, s * 0.80f },
                    { s * 0.12f, s * 0.80f }
                };
                g.DrawPolygon(&fp, pts, 6);
                g.DrawLine(&fp, s * 0.12f, s * 0.42f, s * 0.88f, s * 0.42f);
            }
            else
            {
                // Allow Out of Screen Boundaries: dashed screen frame + offset outer window
                Gdiplus::Pen dashPen(fg, sw);
                dashPen.SetDashStyle(Gdiplus::DashStyleDash);
                g.DrawRectangle(&dashPen, s * 0.12f, s * 0.26f, s * 0.58f, s * 0.58f);
                g.DrawRectangle(&pen, s * 0.42f, s * 0.12f, s * 0.46f, s * 0.46f);
            }
        }

        ICONINFO ii{};
        ii.fIcon = TRUE;
        ii.hbmMask = hMask;
        ii.hbmColor = hColor;
        HICON hIcon = ::CreateIconIndirect(&ii);
        ::DeleteObject(hColor);
        ::DeleteObject(hMask);
        if (hIcon)
            s_cache[cacheKey] = hIcon;
        return hIcon;
    }

    inline HICON BrightenMenuIcon(HICON src, int size)
    {
        if (!src || size <= 0)
            return src;

        BITMAPINFO bmi{};
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = size;
        bmi.bmiHeader.biHeight = -size;
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;

        void* bits = nullptr;
        HDC screenDC = ::GetDC(nullptr);
        HDC memDC = ::CreateCompatibleDC(screenDC);
        HBITMAP hColor = ::CreateDIBSection(screenDC, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
        HBITMAP hMask = ::CreateBitmap(size, size, 1, 1, nullptr);
        ::ReleaseDC(nullptr, screenDC);
        if (!memDC || !hColor || !hMask || !bits)
        {
            if (memDC) ::DeleteDC(memDC);
            if (hColor) ::DeleteObject(hColor);
            if (hMask) ::DeleteObject(hMask);
            return src;
        }

        memset(bits, 0, static_cast<size_t>(size) * static_cast<size_t>(size) * 4);
        HGDIOBJ oldBmp = ::SelectObject(memDC, hColor);
        ::DrawIconEx(memDC, 0, 0, src, size, size, 0, nullptr, DI_NORMAL);
        ::SelectObject(memDC, oldBmp);
        ::DeleteDC(memDC);

        BYTE* px = static_cast<BYTE*>(bits);
        int count = size * size;
        for (int i = 0; i < count; ++i)
        {
            BYTE& b = px[i * 4 + 0];
            BYTE& g = px[i * 4 + 1];
            BYTE& r = px[i * 4 + 2];
            BYTE a = px[i * 4 + 3];
            if (a > 0)
            {
                int drg = abs(int(r) - int(g));
                int dgb = abs(int(g) - int(b));
                int drb = abs(int(r) - int(b));
                if (drg < 28 && dgb < 28 && drb < 28)
                {
                    // Lift monochrome grey menu icon pixels to crisp bright white (#F2F2F2)
                    r = 242;
                    g = 242;
                    b = 242;
                }
            }
        }

        ICONINFO ii{};
        ii.fIcon = TRUE;
        ii.hbmMask = hMask;
        ii.hbmColor = hColor;
        HICON hNew = ::CreateIconIndirect(&ii);
        ::DeleteObject(hColor);
        ::DeleteObject(hMask);
        if (!hNew)
            return src;
        ::DestroyIcon(src);
        return hNew;
    }

    inline void PaintDarkAboutBanner(HDC hdc, const RECT& rcBanner, int dpi)
    {
        if (!hdc)
            return;
        int w = rcBanner.right - rcBanner.left;
        int h = rcBanner.bottom - rcBanner.top;
        if (w <= 0 || h <= 0)
            return;

        auto S = [dpi](float px) -> Gdiplus::REAL { return static_cast<Gdiplus::REAL>(px * dpi / 96.0f); };

        // Lazy GDI+ startup safety
        static bool s_gdip_ok = false;
        if (!s_gdip_ok)
        {
            Gdiplus::GdiplusStartupInput si{};
            ULONG_PTR tok = 0;
            if (Gdiplus::GdiplusStartup(&tok, &si, nullptr) == Gdiplus::Ok)
                s_gdip_ok = true;
        }

        HDC memDC = ::CreateCompatibleDC(hdc);
        HBITMAP memBmp = ::CreateCompatibleBitmap(hdc, w, h);
        HGDIOBJ oldBmp = ::SelectObject(memDC, memBmp);

        {
            Gdiplus::Graphics g(memDC);
            g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
            g.SetTextRenderingHint(Gdiplus::TextRenderingHintClearTypeGridFit);

            // Sleek dark slate gradient banner (#161A20 -> #212834)
            Gdiplus::LinearGradientBrush bgBrush(
                Gdiplus::PointF(0.0f, 0.0f),
                Gdiplus::PointF(static_cast<Gdiplus::REAL>(w), static_cast<Gdiplus::REAL>(h)),
                Gdiplus::Color(255, 22, 26, 32),
                Gdiplus::Color(255, 33, 40, 52));
            g.FillRectangle(&bgBrush, 0.0f, 0.0f, static_cast<Gdiplus::REAL>(w), static_cast<Gdiplus::REAL>(h));

            // Draw matching dark circular MetricsMonitor icon (no white box!)
            Gdiplus::REAL iconSz = (std::min)(static_cast<Gdiplus::REAL>(h) * 0.68f, S(58.0f));
            Gdiplus::REAL titleSize = S(24.0f);
            Gdiplus::REAL subSize = S(10.5f);
            Gdiplus::FontFamily ff(L"Segoe UI");
            Gdiplus::Font titleFont(&ff, titleSize, Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
            Gdiplus::Font subFont(&ff, subSize, Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);

            Gdiplus::RectF rcMeasure;
            const Gdiplus::StringFormat* pTypo = Gdiplus::StringFormat::GenericTypographic();
            g.MeasureString(L"MetricsMonitor", -1, &titleFont, Gdiplus::PointF(0, 0), pTypo, &rcMeasure);
            Gdiplus::REAL gap = S(14.0f);
            Gdiplus::REAL groupW = iconSz + gap + rcMeasure.Width;
            Gdiplus::REAL startX = (static_cast<Gdiplus::REAL>(w) - groupW) * 0.5f;
            if (startX < S(16.0f)) startX = S(16.0f);
            Gdiplus::REAL iconY = (static_cast<Gdiplus::REAL>(h) - iconSz) * 0.5f;

            // Dark gradient circle + subtle cyan ring
            Gdiplus::LinearGradientBrush discBrush(
                Gdiplus::PointF(startX, iconY),
                Gdiplus::PointF(startX, iconY + iconSz),
                Gdiplus::Color(255, 35, 43, 56),
                Gdiplus::Color(255, 16, 20, 26));
            g.FillEllipse(&discBrush, startX, iconY, iconSz, iconSz);
            Gdiplus::Pen rimPen(Gdiplus::Color(215, 88, 168, 214), (std::max)(1.2f, iconSz * 0.032f));
            g.DrawEllipse(&rimPen, startX, iconY, iconSz, iconSz);

            // Luminous cyan pulse waveform inside circle
            Gdiplus::PointF pts[8] = {
                { startX + iconSz * 0.18f, iconY + iconSz * 0.52f },
                { startX + iconSz * 0.30f, iconY + iconSz * 0.52f },
                { startX + iconSz * 0.37f, iconY + iconSz * 0.34f },
                { startX + iconSz * 0.45f, iconY + iconSz * 0.72f },
                { startX + iconSz * 0.54f, iconY + iconSz * 0.22f },
                { startX + iconSz * 0.63f, iconY + iconSz * 0.64f },
                { startX + iconSz * 0.70f, iconY + iconSz * 0.52f },
                { startX + iconSz * 0.82f, iconY + iconSz * 0.52f }
            };
            Gdiplus::Pen glowPen(Gdiplus::Color(75, 96, 205, 255), iconSz * 0.11f);
            glowPen.SetLineJoin(Gdiplus::LineJoinRound);
            glowPen.SetStartCap(Gdiplus::LineCapRound);
            glowPen.SetEndCap(Gdiplus::LineCapRound);
            g.DrawLines(&glowPen, pts, 8);

            Gdiplus::Pen wavePen(Gdiplus::Color(255, 96, 205, 255), (std::max)(1.8f, iconSz * 0.068f));
            wavePen.SetLineJoin(Gdiplus::LineJoinRound);
            wavePen.SetStartCap(Gdiplus::LineCapRound);
            wavePen.SetEndCap(Gdiplus::LineCapRound);
            g.DrawLines(&wavePen, pts, 8);

            // Title & subtitle next to icon (GenericTypographic + S(1.5f) aligns 'v' directly beneath the stem of 'M')
            Gdiplus::REAL tx = startX + iconSz + gap;
            Gdiplus::REAL ty = (static_cast<Gdiplus::REAL>(h) - (rcMeasure.Height + subSize + S(4.0f))) * 0.5f;
            Gdiplus::SolidBrush titleBrush(Gdiplus::Color(255, 242, 244, 248));
            g.DrawString(L"MetricsMonitor", -1, &titleFont, Gdiplus::PointF(tx, ty), pTypo, &titleBrush);

            Gdiplus::SolidBrush subBrush(Gdiplus::Color(255, 96, 205, 255));
            g.DrawString(L"v" VERSION L"  \u2022  x64 Portable", -1, &subFont, Gdiplus::PointF(tx + S(1.5f), ty + rcMeasure.Height + S(1.0f)), pTypo, &subBrush);

            // Subtle bottom accent divider
            Gdiplus::Pen divPen(Gdiplus::Color(255, 70, 70, 70), 1.0f);
            g.DrawLine(&divPen, 0.0f, static_cast<Gdiplus::REAL>(h - 1), static_cast<Gdiplus::REAL>(w), static_cast<Gdiplus::REAL>(h - 1));
        }

        ::BitBlt(hdc, rcBanner.left, rcBanner.top, w, h, memDC, 0, 0, SRCCOPY);
        ::SelectObject(memDC, oldBmp);
        ::DeleteObject(memBmp);
        ::DeleteDC(memDC);
    }

    namespace TrayTooltipPopup
    {
        inline std::wstring& CurrentText()
        {
            static std::wstring s_text;
            return s_text;
        }
        inline HWND& TipHwnd()
        {
            static HWND s_hwnd = nullptr;
            return s_hwnd;
        }
        inline POINT& LastAnchor()
        {
            static POINT s_pt{ 0, 0 };
            return s_pt;
        }

        inline LRESULT CALLBACK WndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
        {
            switch (uMsg)
            {
            case WM_ERASEBKGND:
                return 1;
            case WM_PAINT:
            {
                PAINTSTRUCT ps{};
                HDC hdc = ::BeginPaint(hWnd, &ps);
                RECT rc{};
                ::GetClientRect(hWnd, &rc);
                int w = rc.right - rc.left;
                int h = rc.bottom - rc.top;
                if (w > 0 && h > 0)
                {
                    HDC memDC = ::CreateCompatibleDC(hdc);
                    HBITMAP memBmp = ::CreateCompatibleBitmap(hdc, w, h);
                    HGDIOBJ oldBmp = ::SelectObject(memDC, memBmp);

                    ::FillRect(memDC, &rc, GetBgBrush());
                    HBRUSH borderBr = ::CreateSolidBrush(BORDER_COLOR);
                    ::FrameRect(memDC, &rc, borderBr);
                    ::DeleteObject(borderBr);

                    int dpi = static_cast<int>(::GetDpiForWindow(hWnd));
                    if (dpi <= 0) dpi = 96;
                    auto S = [dpi](int px) { return ::MulDiv(px, dpi, 96); };

                    HFONT fntNorm = ::CreateFontW(-S(12), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                        DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
                    HFONT fntBold = ::CreateFontW(-S(12), 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                        DEFAULT_PITCH | FF_SWISS, L"Segoe UI");

                    ::SetBkMode(memDC, TRANSPARENT);
                    std::wstring text = CurrentText();
                    int padX = S(10);
                    int y = S(8);
                    size_t pos = 0;
                    bool firstLine = true;
                    while (pos <= text.size())
                    {
                        size_t nl = text.find(L'\n', pos);
                        std::wstring line = (nl == std::wstring::npos) ? text.substr(pos) : text.substr(pos, nl - pos);
                        if (!line.empty() && line.back() == L'\r')
                            line.pop_back();
                        if (!line.empty())
                        {
                            HGDIOBJ oldF = ::SelectObject(memDC, firstLine ? fntBold : fntNorm);
                            ::SetTextColor(memDC, firstLine ? ACCENT_COLOR : TEXT_COLOR);
                            SIZE sz{};
                            ::GetTextExtentPoint32W(memDC, line.c_str(), static_cast<int>(line.size()), &sz);
                            RECT rcLine{ padX, y, w - padX, y + sz.cy + S(2) };
                            ::DrawTextW(memDC, line.c_str(), -1, &rcLine, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
                            ::SelectObject(memDC, oldF);
                            y += sz.cy + (firstLine ? S(4) : S(2));
                            firstLine = false;
                        }
                        if (nl == std::wstring::npos)
                            break;
                        pos = nl + 1;
                    }

                    ::DeleteObject(fntNorm);
                    ::DeleteObject(fntBold);
                    ::BitBlt(hdc, 0, 0, w, h, memDC, 0, 0, SRCCOPY);
                    ::SelectObject(memDC, oldBmp);
                    ::DeleteObject(memBmp);
                    ::DeleteDC(memDC);
                }
                ::EndPaint(hWnd, &ps);
                return 0;
            }
            }
            return ::DefWindowProcW(hWnd, uMsg, wParam, lParam);
        }

        inline void EnsureCreated(HWND hOwner)
        {
            if (TipHwnd() && ::IsWindow(TipHwnd()))
                return;
            static bool s_reg = false;
            HINSTANCE hInst = ::GetModuleHandleW(nullptr);
            if (!s_reg)
            {
                WNDCLASSEXW wc{};
                wc.cbSize = sizeof(wc);
                wc.style = CS_DROPSHADOW;
                wc.lpfnWndProc = WndProc;
                wc.hInstance = hInst;
                wc.lpszClassName = L"MetricsMonitorDarkTrayTip";
                wc.hCursor = ::LoadCursorW(nullptr, IDC_ARROW);
                wc.hbrBackground = GetBgBrush();
                ::RegisterClassExW(&wc);
                s_reg = true;
            }
            HWND hWnd = ::CreateWindowExW(
                WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
                L"MetricsMonitorDarkTrayTip", L"",
                WS_POPUP,
                0, 0, 100, 100,
                hOwner, nullptr, hInst, nullptr);
            if (hWnd)
            {
                if (GetWindowsBuildNumber() >= 22000)
                {
                    DWORD pref = 2; // DWMWCP_ROUND
                    ::DwmSetWindowAttribute(hWnd, 33, &pref, sizeof(pref));
                }
                TipHwnd() = hWnd;
            }
        }

        inline void MeasureAndPosition(HWND hWnd, POINT anchor)
        {
            int dpi = static_cast<int>(::GetDpiForWindow(hWnd));
            if (dpi <= 0) dpi = 96;
            auto S = [dpi](int px) { return ::MulDiv(px, dpi, 96); };

            HDC hdc = ::GetDC(hWnd);
            HFONT fntNorm = ::CreateFontW(-S(12), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
            HFONT fntBold = ::CreateFontW(-S(12), 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                DEFAULT_PITCH | FF_SWISS, L"Segoe UI");

            int maxW = S(140);
            int totalH = S(14);
            std::wstring text = CurrentText();
            size_t pos = 0;
            bool firstLine = true;
            while (pos <= text.size())
            {
                size_t nl = text.find(L'\n', pos);
                std::wstring line = (nl == std::wstring::npos) ? text.substr(pos) : text.substr(pos, nl - pos);
                if (!line.empty() && line.back() == L'\r')
                    line.pop_back();
                if (!line.empty())
                {
                    HGDIOBJ oldF = ::SelectObject(hdc, firstLine ? fntBold : fntNorm);
                    SIZE sz{};
                    ::GetTextExtentPoint32W(hdc, line.c_str(), static_cast<int>(line.size()), &sz);
                    ::SelectObject(hdc, oldF);
                    if (sz.cx > maxW) maxW = sz.cx;
                    totalH += sz.cy + (firstLine ? S(4) : S(2));
                    firstLine = false;
                }
                if (nl == std::wstring::npos)
                    break;
                pos = nl + 1;
            }
            ::DeleteObject(fntNorm);
            ::DeleteObject(fntBold);
            ::ReleaseDC(hWnd, hdc);

            int w = maxW + S(20);
            int h = totalH;
            int x = anchor.x - w / 2;
            int y = anchor.y - h - S(16);

            MONITORINFO mi{};
            mi.cbSize = sizeof(mi);
            HMONITOR hMon = ::MonitorFromPoint(anchor, MONITOR_DEFAULTTONEAREST);
            if (::GetMonitorInfoW(hMon, &mi))
            {
                if (y < mi.rcWork.top + 4)
                    y = anchor.y + S(20);
                if (x + w > mi.rcWork.right - 4)
                    x = mi.rcWork.right - w - 4;
                if (x < mi.rcWork.left + 4)
                    x = mi.rcWork.left + 4;
                if (y + h > mi.rcWork.bottom - 4)
                    y = mi.rcWork.bottom - h - 4;
            }
            ::SetWindowPos(hWnd, HWND_TOPMOST, x, y, w, h, SWP_NOACTIVATE);
        }

        inline void Show(HWND hOwner, POINT anchor)
        {
            EnsureCreated(hOwner);
            HWND hWnd = TipHwnd();
            if (!hWnd)
                return;
            LastAnchor() = anchor;
            MeasureAndPosition(hWnd, anchor);
            ::ShowWindow(hWnd, SW_SHOWNOACTIVATE);
            ::InvalidateRect(hWnd, nullptr, FALSE);
        }

        inline void Hide()
        {
            HWND hWnd = TipHwnd();
            if (hWnd && ::IsWindow(hWnd) && ::IsWindowVisible(hWnd))
                ::ShowWindow(hWnd, SW_HIDE);
        }

        inline void UpdateText(const std::wstring& text)
        {
            CurrentText() = text;
            HWND hWnd = TipHwnd();
            if (hWnd && ::IsWindow(hWnd) && ::IsWindowVisible(hWnd))
            {
                MeasureAndPosition(hWnd, LastAnchor());
                ::InvalidateRect(hWnd, nullptr, FALSE);
            }
        }
    }

    inline void PushRowBelow(CWnd* pDlg, UINT aboveId, UINT labelId, UINT comboId, int dpi, int gapPx = 6)
    {
        if (!pDlg || !::IsWindow(pDlg->GetSafeHwnd()))
            return;
        CWnd* pAbove = pDlg->GetDlgItem(aboveId);
        CWnd* pLbl = labelId ? pDlg->GetDlgItem(labelId) : nullptr;
        CWnd* pCmb = comboId ? pDlg->GetDlgItem(comboId) : nullptr;
        if (!pAbove || (!pLbl && !pCmb))
            return;
        auto S = [dpi](int px) { return ::MulDiv(px, dpi > 0 ? dpi : 96, 96); };
        CRect rcA{};
        pAbove->GetWindowRect(&rcA);
        pDlg->ScreenToClient(&rcA);
        int topRef = 0;
        CRect rcL{}, rcC{};
        if (pCmb) { pCmb->GetWindowRect(&rcC); pDlg->ScreenToClient(&rcC); topRef = rcC.top; }
        if (pLbl) { pLbl->GetWindowRect(&rcL); pDlg->ScreenToClient(&rcL); if (!pCmb) topRef = rcL.top; }
        int minTop = rcA.bottom + S(gapPx);
        if (topRef < minTop)
        {
            int dy = minTop - topRef;
            if (pCmb) pCmb->SetWindowPos(nullptr, rcC.left, rcC.top + dy, 0, 0, SWP_NOZORDER | SWP_NOSIZE | SWP_NOACTIVATE);
            if (pLbl) pLbl->SetWindowPos(nullptr, rcL.left, rcL.top + dy, 0, 0, SWP_NOZORDER | SWP_NOSIZE | SWP_NOACTIVATE);
        }
    }

    inline void AlignLabelAndCombo(CWnd* pDlg, UINT labelId, UINT comboId, int dpi, int minComboW = 90, UINT barrierId = 0)
    {
        if (!pDlg || !::IsWindow(pDlg->GetSafeHwnd()))
            return;
        CWnd* pLabel = pDlg->GetDlgItem(labelId);
        CWnd* pCombo = pDlg->GetDlgItem(comboId);
        if (!pLabel || !pCombo)
            return;

        CRect rcLbl{}, rcCmb{}, rcCli{};
        pLabel->GetWindowRect(&rcLbl);
        pDlg->ScreenToClient(&rcLbl);
        pCombo->GetWindowRect(&rcCmb);
        pDlg->ScreenToClient(&rcCmb);
        pDlg->GetClientRect(&rcCli);

        auto S = [dpi](int px) { return ::MulDiv(px, dpi > 0 ? dpi : 96, 96); };
        int rightLimit = (std::max)(static_cast<int>(rcCmb.right), static_cast<int>(rcCli.right - S(12)));
        if (barrierId != 0)
        {
            if (CWnd* pBarrier = pDlg->GetDlgItem(barrierId))
            {
                CRect rcB{};
                pBarrier->GetWindowRect(&rcB);
                pDlg->ScreenToClient(&rcB);
                if (rcB.left > rcLbl.left + S(120))
                    rightLimit = (std::min)(rightLimit, static_cast<int>(rcB.left - S(14)));
            }
        }

        // Measure full label width so ":" and trailing words ("memória:", "monitorado:", "exibida:") never clip
        int textW = 0;
        {
            CString txt;
            pLabel->GetWindowTextW(txt);
            if (HDC hdc = ::GetDC(pLabel->GetSafeHwnd()))
            {
                HFONT hFont = reinterpret_cast<HFONT>(::SendMessageW(pLabel->GetSafeHwnd(), WM_GETFONT, 0, 0));
                HGDIOBJ oldF = hFont ? ::SelectObject(hdc, hFont) : nullptr;
                RECT rcM{};
                ::DrawTextW(hdc, txt, -1, &rcM, DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX);
                textW = rcM.right - rcM.left;
                if (oldF) ::SelectObject(hdc, oldF);
                ::ReleaseDC(pLabel->GetSafeHwnd(), hdc);
            }
        }

        // Measure widest localized item inside the combobox so the box hugs the end of the text snugly
        int maxItemW = 0;
        if (HDC hdc = ::GetDC(pCombo->GetSafeHwnd()))
        {
            HFONT hFont = reinterpret_cast<HFONT>(::SendMessageW(pCombo->GetSafeHwnd(), WM_GETFONT, 0, 0));
            HGDIOBJ oldF = hFont ? ::SelectObject(hdc, hFont) : nullptr;
            int cnt = static_cast<int>(::SendMessageW(pCombo->GetSafeHwnd(), CB_GETCOUNT, 0, 0));
            for (int i = 0; i < cnt; ++i)
            {
                int len = static_cast<int>(::SendMessageW(pCombo->GetSafeHwnd(), CB_GETLBTEXTLEN, i, 0));
                if (len > 0)
                {
                    std::wstring buf(static_cast<size_t>(len) + 1, L'\0');
                    ::SendMessageW(pCombo->GetSafeHwnd(), CB_GETLBTEXT, i, reinterpret_cast<LPARAM>(&buf[0]));
                    RECT rcM{};
                    ::DrawTextW(hdc, buf.c_str(), -1, &rcM, DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX);
                    if ((rcM.right - rcM.left) > maxItemW)
                        maxItemW = rcM.right - rcM.left;
                }
            }
            if (oldF) ::SelectObject(hdc, oldF);
            ::ReleaseDC(pCombo->GetSafeHwnd(), hdc);
        }

        int gap = S(8);
        int lblW = textW + S(8);
        int maxLblW = rightLimit - rcLbl.left - gap - S(minComboW);
        if (maxLblW > S(40) && lblW > maxLblW)
            lblW = maxLblW;

        int cmbLeft = rcLbl.left + lblW + gap;
        int fitCmbW = (maxItemW > 0) ? (maxItemW + S(32)) : S(minComboW);
        int availW = rightLimit - cmbLeft;
        int cmbW = (std::max)(S(minComboW), fitCmbW);
        if (availW >= S(minComboW) && cmbW > availW)
            cmbW = availW;

        pLabel->SetWindowPos(nullptr, rcLbl.left, rcLbl.top, lblW, rcLbl.Height(), SWP_NOZORDER | SWP_NOACTIVATE);
        pCombo->SetWindowPos(nullptr, cmbLeft, rcCmb.top, cmbW, rcCmb.Height(), SWP_NOZORDER | SWP_NOACTIVATE);
    }

    inline void AutoSizePushButton(CWnd* pDlg, UINT btnId, int dpi, int padPx = 24)
    {
        if (!pDlg || !::IsWindow(pDlg->GetSafeHwnd()))
            return;
        CWnd* pBtn = pDlg->GetDlgItem(btnId);
        if (!pBtn)
            return;
        auto S = [dpi](int px) { return ::MulDiv(px, dpi > 0 ? dpi : 96, 96); };
        CRect rc{};
        pBtn->GetWindowRect(&rc);
        pDlg->ScreenToClient(&rc);
        int textW = 0;
        {
            CString txt;
            pBtn->GetWindowTextW(txt);
            if (HDC hdc = ::GetDC(pBtn->GetSafeHwnd()))
            {
                HFONT hFont = reinterpret_cast<HFONT>(::SendMessageW(pBtn->GetSafeHwnd(), WM_GETFONT, 0, 0));
                HGDIOBJ oldF = hFont ? ::SelectObject(hdc, hFont) : nullptr;
                RECT rcM{};
                ::DrawTextW(hdc, txt, -1, &rcM, DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX);
                textW = rcM.right - rcM.left;
                if (oldF) ::SelectObject(hdc, oldF);
                ::ReleaseDC(pBtn->GetSafeHwnd(), hdc);
            }
        }
        int newW = textW + S(padPx);
        if (newW < S(60)) newW = S(60);
        pBtn->SetWindowPos(nullptr, rc.left, rc.top, newW, rc.Height(), SWP_NOZORDER | SWP_NOACTIVATE);
    }

    inline int MeasureControlTextWidth(HWND hWnd)
    {
        if (!hWnd || !::IsWindow(hWnd))
            return 0;
        int len = ::GetWindowTextLengthW(hWnd);
        if (len <= 0)
            return 0;
        std::wstring buf(static_cast<size_t>(len) + 1, L'\0');
        ::GetWindowTextW(hWnd, &buf[0], len + 1);
        int textW = 0;
        if (HDC hdc = ::GetDC(hWnd))
        {
            HFONT hFont = reinterpret_cast<HFONT>(::SendMessageW(hWnd, WM_GETFONT, 0, 0));
            HGDIOBJ oldF = hFont ? ::SelectObject(hdc, hFont) : nullptr;
            RECT rcM{};
            ::DrawTextW(hdc, buf.c_str(), -1, &rcM, DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX);
            textW = rcM.right - rcM.left;
            if (oldF) ::SelectObject(hdc, oldF);
            ::ReleaseDC(hWnd, hdc);
        }
        return textW;
    }

    // Draws a crisp DPI-scaled #60CDFF dot immediately after a metric label to indicate it is currently in use
    inline void DrawActiveDot(HDC hdc, int textLeft, int rowTop, int rowBottom, const wchar_t* text, HFONT hFont, int maxRight, HWND hWnd)
    {
        if (!hdc || !text || text[0] == L'\0')
            return;
        int dpi = (hWnd && ::IsWindow(hWnd)) ? static_cast<int>(::GetDpiForWindow(hWnd)) : 96;
        if (dpi <= 0) dpi = 96;
        auto S = [dpi](int px) { return ::MulDiv(px, dpi, 96); };
        int dotD = (std::max)(5, S(6));
        int reserveRight = dotD + S(10);
        int textMaxRight = (std::max)(textLeft, maxRight - reserveRight);

        HGDIOBJ oldF = hFont ? ::SelectObject(hdc, hFont) : nullptr;
        RECT rcCalc{ textLeft, rowTop, textMaxRight, rowBottom };
        ::DrawTextW(hdc, text, -1, &rcCalc, DT_CALCRECT | DT_LEFT | DT_SINGLELINE | DT_NOPREFIX);
        if (oldF) ::SelectObject(hdc, oldF);

        int drawRight = (std::min)(static_cast<int>(rcCalc.right), textMaxRight);
        int dotX = drawRight + S(6);
        int dotY = rowTop + ((rowBottom - rowTop) - dotD) / 2;
        if (dotX + dotD > maxRight - S(2))
            dotX = maxRight - S(2) - dotD;
        if (dotX <= textLeft)
            return;

        Gdiplus::Graphics g(hdc);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        Gdiplus::SolidBrush br(Gdiplus::Color(255, 96, 205, 255));
        g.FillEllipse(&br, static_cast<float>(dotX), static_cast<float>(dotY), static_cast<float>(dotD), static_cast<float>(dotD));
    }

    // Shared exact mathematical window size + desktop work-area centering for all 3 sibling metric dialogs
    inline SIZE ApplyPairedMetricsWindowSizeAndCenter(HWND hWnd, int minRows = 13, int rowHeightPx = 0, const std::vector<const wchar_t*>& siblingTitles = {})
    {
        SIZE outSize{ 0, 0 };
        if (!hWnd || !::IsWindow(hWnd))
            return outSize;
        int dpi = static_cast<int>(::GetDpiForWindow(hWnd));
        if (dpi <= 0) dpi = 96;
        auto S = [dpi](int px) { return ::MulDiv(px, dpi, 96); };

        // Center on the monitor where the user is currently interacting (fallback: primary monitor)
        HMONITOR hMon = nullptr;
        POINT ptCursor{};
        if (::GetCursorPos(&ptCursor))
            hMon = ::MonitorFromPoint(ptCursor, MONITOR_DEFAULTTONEAREST);
        if (!hMon)
            hMon = ::MonitorFromWindow(hWnd, MONITOR_DEFAULTTOPRIMARY);

        MONITORINFO mi{ sizeof(mi) };
        int workL = 0, workT = 0, workW = 1920, workH = 1040;
        if (hMon && ::GetMonitorInfoW(hMon, &mi))
        {
            workL = mi.rcWork.left;
            workT = mi.rcWork.top;
            workW = mi.rcWork.right - mi.rcWork.left;
            workH = mi.rcWork.bottom - mi.rcWork.top;
        }

        // Measure the longest title across all 3 sibling dialogs so every sibling gets the exact same width
        int captionNeedW = S(388);
        if (!siblingTitles.empty())
        {
            NONCLIENTMETRICSW ncm{ sizeof(ncm) };
            HFONT hCapFont = nullptr;
            if (::SystemParametersInfoW(SPI_GETNONCLIENTMETRICS, sizeof(ncm), &ncm, 0))
                hCapFont = ::CreateFontIndirectW(&ncm.lfCaptionFont);
            if (HDC hdc = ::GetDC(hWnd))
            {
                HGDIOBJ oldF = hCapFont ? ::SelectObject(hdc, hCapFont) : nullptr;
                for (const wchar_t* title : siblingTitles)
                {
                    if (!title || title[0] == L'\0') continue;
                    RECT rcT{};
                    ::DrawTextW(hdc, title, -1, &rcT, DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX);
                    int needW = (rcT.right - rcT.left) + S(128);
                    if (needW > captionNeedW)
                        captionNeedW = needW;
                }
                if (oldF) ::SelectObject(hdc, oldF);
                ::ReleaseDC(hWnd, hdc);
            }
            if (hCapFont) ::DeleteObject(hCapFont);
        }

        int rows = (minRows > 5) ? minRows : 5;
        int lbItemH = (rowHeightPx > 0) ? rowHeightPx : S(22);
        int listBoxNeedH = rows * lbItemH + S(4);
        int listViewNeedH = S(24) + rows * S(20) + S(6);
        int needListH = (std::max)(listBoxNeedH, listViewNeedH);
        const int tipBandH = S(38); // Dedicated centered blue quick-tip band directly below the tight list box
        const int footerH = S(26);

        RECT rcW{}, rcC{};
        ::GetWindowRect(hWnd, &rcW);
        ::GetClientRect(hWnd, &rcC);
        int ncH = (rcW.bottom - rcW.top) - (rcC.bottom - rcC.top);
        if (ncH < S(28)) ncH = S(40);

        // Exact unified dimensions: all 3 Taskbar dialogs match (13 rows); all 3 Widget dialogs match (skin item count)
        int needClientH = S(12) + needListH + tipBandH + footerH + S(12);
        int needWndH = needClientH + ncH;
        int targetW = (std::min)(captionNeedW, static_cast<int>(workW * 0.85));
        int targetH = (std::min)(needWndH, static_cast<int>(workH * 0.88));
        int x = workL + (workW - targetW) / 2;
        int y = workT + (workH - targetH) / 2;
        ::SetWindowPos(hWnd, nullptr, x, y, targetW, targetH, SWP_NOZORDER | SWP_NOACTIVATE);
        outSize.cx = targetW;
        outSize.cy = targetH;
        return outSize;
    }

    // Measures exact ListView height (header + rows) so its border hugs the bottom edge of the last item
    inline int MeasureListViewTightHeight(HWND hList, int rowCount, int dpi = 0)
    {
        if (dpi <= 0)
            dpi = (hList && ::IsWindow(hList)) ? static_cast<int>(::GetDpiForWindow(hList)) : 96;
        if (dpi <= 0) dpi = 96;
        auto S = [dpi](int px) { return ::MulDiv(px, dpi, 96); };
        int rows = (rowCount > 0) ? rowCount : 5;
        int hdrH = S(24);
        int rowH = S(17);
        if (hList && ::IsWindow(hList))
        {
            if (HWND hHdr = ListView_GetHeader(hList))
            {
                RECT rcH{};
                if (::GetWindowRect(hHdr, &rcH) && (rcH.bottom - rcH.top) > 0)
                    hdrH = rcH.bottom - rcH.top;
            }
            if (ListView_GetItemCount(hList) > 0)
            {
                RECT rcI{};
                if (ListView_GetItemRect(hList, 0, &rcI, LVIR_BOUNDS) && (rcI.bottom - rcI.top) > 0)
                    rowH = rcI.bottom - rcI.top;
            }
        }
        return hdrH + rows * rowH + S(4);
    }

    // Renders a centered accent-blue (#60CDFF) quick-tip label directly on BG_COLOR with zero flicker
    inline LRESULT CALLBACK BlueTipLabelSubclassProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam, UINT_PTR uIdSubclass, DWORD_PTR)
    {
        switch (uMsg)
        {
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT:
        {
            PAINTSTRUCT ps{};
            HDC hdc = ::BeginPaint(hWnd, &ps);
            RECT rc{};
            ::GetClientRect(hWnd, &rc);
            ::FillRect(hdc, &rc, GetBgBrush());
            wchar_t buf[512]{};
            ::GetWindowTextW(hWnd, buf, _countof(buf));
            if (buf[0] != L'\0')
            {
                HFONT hFont = reinterpret_cast<HFONT>(::SendMessageW(hWnd, WM_GETFONT, 0, 0));
                HGDIOBJ oldF = hFont ? ::SelectObject(hdc, hFont) : nullptr;
                ::SetBkMode(hdc, TRANSPARENT);
                ::SetTextColor(hdc, ACCENT_COLOR);
                RECT rcCalc{ rc.left, 0, rc.right, 0 };
                ::DrawTextW(hdc, buf, -1, &rcCalc, DT_CALCRECT | DT_WORDBREAK | DT_CENTER | DT_NOPREFIX);
                int txtH = rcCalc.bottom - rcCalc.top;
                int top = rc.top + ((rc.bottom - rc.top) - txtH) / 2;
                RECT rcDraw{ rc.left, top, rc.right, top + txtH + 2 };
                ::DrawTextW(hdc, buf, -1, &rcDraw, DT_WORDBREAK | DT_CENTER | DT_NOPREFIX);
                if (oldF) ::SelectObject(hdc, oldF);
            }
            ::EndPaint(hWnd, &ps);
            return 0;
        }
        case WM_SETTEXT:
        {
            LRESULT r = ::DefSubclassProc(hWnd, uMsg, wParam, lParam);
            ::InvalidateRect(hWnd, nullptr, FALSE);
            return r;
        }
        case WM_NCDESTROY:
            ::RemoveWindowSubclass(hWnd, BlueTipLabelSubclassProc, uIdSubclass);
            break;
        }
        return ::DefSubclassProc(hWnd, uMsg, wParam, lParam);
    }

    inline void ApplyBlueTipLabel(HWND hWnd)
    {
        if (!hWnd || !::IsWindow(hWnd))
            return;
        ::SetWindowSubclass(hWnd, BlueTipLabelSubclassProc, 0x77E1, 0);
    }

    inline void AutoSizeTogglesSafe(CWnd* pDlg, int dpi = 0)
    {
        if (!pDlg || !::IsWindow(pDlg->GetSafeHwnd()))
            return;
        if (dpi <= 0)
            dpi = static_cast<int>(::GetDpiForWindow(pDlg->GetSafeHwnd()));
        if (dpi <= 0)
            dpi = 96;
        auto S = [dpi](int px) { return ::MulDiv(px, dpi, 96); };

        CRect rcClient{};
        pDlg->GetClientRect(&rcClient);
        if (rcClient.Width() <= 0)
            return;

        struct SibInfo { HWND h; CRect rc; bool isToggle; };
        std::vector<SibInfo> children;
        for (HWND h = ::GetWindow(pDlg->GetSafeHwnd(), GW_CHILD); h != nullptr; h = ::GetWindow(h, GW_HWNDNEXT))
        {
            if (!::IsWindowVisible(h))
                continue;
            wchar_t cls[32]{};
            ::GetClassNameW(h, cls, 32);
            LONG_PTR st = ::GetWindowLongPtrW(h, GWL_STYLE);
            LONG_PTR bt = st & BS_TYPEMASK;
            bool isGroup = (_wcsicmp(cls, L"Button") == 0 && bt == BS_GROUPBOX);
            if (isGroup)
                continue;
            bool isToggle = (_wcsicmp(cls, L"Button") == 0 &&
                (bt == BS_AUTOCHECKBOX || bt == BS_CHECKBOX || bt == BS_AUTORADIOBUTTON || bt == BS_RADIOBUTTON));
            CRect rc{};
            ::GetWindowRect(h, &rc);
            pDlg->ScreenToClient(&rc);
            children.push_back({ h, rc, isToggle });
        }

        const int padGlyph = S(28);
        const int gap = S(8);
        const int rightMargin = S(10);
        for (auto& c : children)
        {
            if (!c.isToggle)
                continue;
            int needW = MeasureControlTextWidth(c.h) + padGlyph;
            if (needW <= c.rc.Width())
                continue;
            int maxRight = rcClient.right - rightMargin;
            int cy = (c.rc.top + c.rc.bottom) / 2;
            for (const auto& o : children)
            {
                if (o.h == c.h)
                    continue;
                int ocy = (o.rc.top + o.rc.bottom) / 2;
                if (o.rc.left > c.rc.left && std::abs(ocy - cy) <= S(8))
                {
                    int limit = o.rc.left - gap;
                    if (limit < maxRight)
                        maxRight = limit;
                }
            }
            int availW = static_cast<int>(maxRight - c.rc.left);
            int newW = (std::min)(needW, availW);
            if (newW > c.rc.Width())
            {
                ::SetWindowPos(c.h, nullptr, c.rc.left, c.rc.top, newW, c.rc.Height(), SWP_NOZORDER | SWP_NOACTIVATE);
                c.rc.right = c.rc.left + newW;
            }
        }
    }

    inline void LayoutInlineRow(CWnd* pDlg, UINT id0, UINT id1, UINT id2, int dpi)
    {
        if (!pDlg || !::IsWindow(pDlg->GetSafeHwnd()))
            return;
        auto S = [dpi](int px) { return ::MulDiv(px, dpi > 0 ? dpi : 96, 96); };
        CWnd* p0 = pDlg->GetDlgItem(id0);
        CWnd* p1 = pDlg->GetDlgItem(id1);
        CWnd* p2 = id2 ? pDlg->GetDlgItem(id2) : nullptr;
        if (!p0 || !p1)
            return;

        CRect rc0{}, rc1{}, rc2{};
        p0->GetWindowRect(&rc0); pDlg->ScreenToClient(&rc0);
        p1->GetWindowRect(&rc1); pDlg->ScreenToClient(&rc1);

        auto isToggle = [](HWND h) {
            wchar_t cls[32]{};
            ::GetClassNameW(h, cls, 32);
            if (_wcsicmp(cls, L"Button") != 0) return false;
            LONG_PTR bt = ::GetWindowLongPtrW(h, GWL_STYLE) & BS_TYPEMASK;
            return (bt == BS_AUTOCHECKBOX || bt == BS_CHECKBOX || bt == BS_AUTORADIOBUTTON || bt == BS_RADIOBUTTON);
        };

        int w0 = MeasureControlTextWidth(p0->GetSafeHwnd()) + (isToggle(p0->GetSafeHwnd()) ? S(28) : S(6));
        int w1 = MeasureControlTextWidth(p1->GetSafeHwnd()) + (isToggle(p1->GetSafeHwnd()) ? S(28) : S(6));
        int x = rc0.left;
        p0->SetWindowPos(nullptr, x, rc0.top, w0, rc0.Height(), SWP_NOZORDER | SWP_NOACTIVATE);
        x += w0 + S(12);
        p1->SetWindowPos(nullptr, x, rc1.top, w1, rc1.Height(), SWP_NOZORDER | SWP_NOACTIVATE);
        if (p2)
        {
            p2->GetWindowRect(&rc2); pDlg->ScreenToClient(&rc2);
            int w2 = MeasureControlTextWidth(p2->GetSafeHwnd()) + (isToggle(p2->GetSafeHwnd()) ? S(28) : S(6));
            x += w1 + S(14);
            p2->SetWindowPos(nullptr, x, rc2.top, w2, rc2.Height(), SWP_NOZORDER | SWP_NOACTIVATE);
        }
    }

    namespace ThinScroll
    {
        struct BarState
        {
            bool horizontal{ false };
            int minVal{ 0 };
            int maxVal{ 100 };
            int page{ 10 };
            int pos{ 0 };
            int cornerPad{ 0 };
            int topPad{ 0 };
            bool isListOverlay{ false };
            bool useCustomBg{ false };
            HBRUSH customBgBrush{ nullptr };
            bool hover{ false };
            bool dragging{ false };
            int dragGrabPx{ 0 };
            std::function<void(int)> onScroll;
        };

        inline int GetBarRange(const BarState* st)
        {
            return (std::max)(0, st->maxVal - st->page);
        }

        inline void ComputeThumbRect(HWND hWnd, const BarState* st, RECT& rcTrack, RECT& rcThumb)
        {
            RECT rc{};
            ::GetClientRect(hWnd, &rc);
            int dpi = static_cast<int>(::GetDpiForWindow(hWnd));
            if (dpi <= 0) dpi = 96;
            auto S = [dpi](int v) { return ::MulDiv(v, dpi, 96); };

            rcTrack = rc;
            if (st->horizontal)
                rcTrack.right = (std::max)(rcTrack.left, rcTrack.right - st->cornerPad);
            else
            {
                rcTrack.top = (std::min)(rcTrack.bottom, rcTrack.top + st->topPad + S(2));
                rcTrack.bottom = (std::max)(rcTrack.top, rcTrack.bottom - st->cornerPad - S(2));
            }

            int trackLen = st->horizontal ? (rcTrack.right - rcTrack.left) : (rcTrack.bottom - rcTrack.top);
            int thickness = (st->hover || st->dragging) ? S(8) : S(6);
            int total = (std::max)(1, st->maxVal - st->minVal);
            int range = GetBarRange(st);
            if (trackLen <= S(8) || range <= 0)
            {
                SetRectEmpty(&rcThumb);
                return;
            }
            int minThumb = (std::min)(trackLen, S(24));
            int thumbLen = (std::max)(minThumb, static_cast<int>(static_cast<long long>(trackLen) * st->page / total));
            if (thumbLen > trackLen) thumbLen = trackLen;
            int travel = trackLen - thumbLen;
            int clampedPos = (std::max)(st->minVal, (std::min)(st->minVal + range, st->pos));
            int offset = 0;
            if (travel > 0)
            {
                if (clampedPos <= st->minVal) offset = 0;
                else if (clampedPos >= st->minVal + range) offset = travel;
                else offset = static_cast<int>((static_cast<long long>(clampedPos - st->minVal) * travel + range / 2) / range);
            }

            if (st->horizontal)
            {
                int cy = (rcTrack.top + rcTrack.bottom) / 2;
                rcThumb = { rcTrack.left + offset, cy - thickness / 2, rcTrack.left + offset + thumbLen, cy - thickness / 2 + thickness };
            }
            else
            {
                int cx = (rcTrack.left + rcTrack.right) / 2;
                rcThumb = { cx - thickness / 2, rcTrack.top + offset, cx - thickness / 2 + thickness, rcTrack.top + offset + thumbLen };
            }
        }

        inline int PosFromCoord(HWND hWnd, const BarState* st, int coord, int grabPx)
        {
            RECT rcTrack{}, rcThumb{};
            ComputeThumbRect(hWnd, st, rcTrack, rcThumb);
            int trackStart = st->horizontal ? rcTrack.left : rcTrack.top;
            int trackLen = st->horizontal ? (rcTrack.right - rcTrack.left) : (rcTrack.bottom - rcTrack.top);
            int thumbLen = st->horizontal ? (rcThumb.right - rcThumb.left) : (rcThumb.bottom - rcThumb.top);
            int travel = trackLen - thumbLen;
            int range = GetBarRange(st);
            if (travel <= 0 || range <= 0) return st->minVal;
            int off = coord - trackStart - grabPx;
            if (off <= 0) return st->minVal;
            if (off >= travel) return st->minVal + range;
            return st->minVal + static_cast<int>((static_cast<long long>(off) * range + travel / 2) / travel);
        }

        inline LRESULT CALLBACK BarWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
        {
            BarState* st = reinterpret_cast<BarState*>(::GetWindowLongPtrW(hWnd, GWLP_USERDATA));
            switch (msg)
            {
            case WM_CREATE:
            {
                auto* cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
                st = reinterpret_cast<BarState*>(cs->lpCreateParams);
                ::SetWindowLongPtrW(hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(st));
                return 0;
            }
            case WM_ERASEBKGND:
                return 1;
            case WM_PAINT:
            {
                PAINTSTRUCT ps{};
                HDC hdc = ::BeginPaint(hWnd, &ps);
                RECT rc{};
                ::GetClientRect(hWnd, &rc);
                int w = rc.right - rc.left;
                int h = rc.bottom - rc.top;
                if (st && w > 0 && h > 0)
                {
                    HDC memDC = ::CreateCompatibleDC(hdc);
                    HBITMAP memBmp = ::CreateCompatibleBitmap(hdc, w, h);
                    HGDIOBJ oldBmp = ::SelectObject(memDC, memBmp);

                    HBRUSH bgBr = (st->useCustomBg && st->customBgBrush)
                        ? st->customBgBrush
                        : (st->isListOverlay ? GetCtrlBrush() : GetBgBrush());
                    ::FillRect(memDC, &rc, bgBr);
                    if (st->isListOverlay && !st->horizontal && st->topPad > 0)
                    {
                        RECT rcHdrTop{ rc.left, rc.top, rc.right, (std::min)(rc.bottom, rc.top + st->topPad) };
                        HBRUSH hdrBr = ::CreateSolidBrush(RGB(36, 36, 36));
                        ::FillRect(memDC, &rcHdrTop, hdrBr);
                        ::DeleteObject(hdrBr);
                        RECT rcSep{ rc.left, (std::max)(rc.top, rcHdrTop.bottom - 1), rc.right, rcHdrTop.bottom };
                        HBRUSH sepBr = ::CreateSolidBrush(RGB(64, 64, 64));
                        ::FillRect(memDC, &rcSep, sepBr);
                        ::DeleteObject(sepBr);
                    }
                    RECT rcTrack{}, rcThumb{};
                    ComputeThumbRect(hWnd, st, rcTrack, rcThumb);
                    if (!::IsRectEmpty(&rcThumb))
                    {
                        Gdiplus::Graphics g(memDC);
                        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
                        Gdiplus::REAL tw = static_cast<Gdiplus::REAL>(rcThumb.right - rcThumb.left);
                        Gdiplus::REAL th = static_cast<Gdiplus::REAL>(rcThumb.bottom - rcThumb.top);
                        Gdiplus::REAL r = (std::min)(tw, th) * 0.5f;
                        Gdiplus::RectF rf(static_cast<Gdiplus::REAL>(rcThumb.left), static_cast<Gdiplus::REAL>(rcThumb.top), tw, th);
                        Gdiplus::GraphicsPath p;
                        p.AddArc(rf.X, rf.Y, r * 2, r * 2, 180, 90);
                        p.AddArc(rf.GetRight() - r * 2, rf.Y, r * 2, r * 2, 270, 90);
                        p.AddArc(rf.GetRight() - r * 2, rf.GetBottom() - r * 2, r * 2, r * 2, 0, 90);
                        p.AddArc(rf.X, rf.GetBottom() - r * 2, r * 2, r * 2, 90, 90);
                        p.CloseFigure();

                        // Subtle blue pill thumb (#3B8FCC resting -> #60CDFF hover -> #80D9FF drag)
                        Gdiplus::Color col = st->dragging
                            ? Gdiplus::Color(255, 128, 217, 255)
                            : st->hover
                                ? Gdiplus::Color(255, 96, 205, 255)
                                : Gdiplus::Color(235, 59, 143, 204);
                        Gdiplus::SolidBrush br(col);
                        g.FillPath(&br, &p);
                    }
                    ::BitBlt(hdc, 0, 0, w, h, memDC, 0, 0, SRCCOPY);
                    ::SelectObject(memDC, oldBmp);
                    ::DeleteObject(memBmp);
                    ::DeleteDC(memDC);
                }
                ::EndPaint(hWnd, &ps);
                return 0;
            }
            case WM_MOUSEMOVE:
                if (st)
                {
                    int coord = st->horizontal ? GET_X_LPARAM(lParam) : GET_Y_LPARAM(lParam);
                    if (st->dragging)
                    {
                        int nextPos = PosFromCoord(hWnd, st, coord, st->dragGrabPx);
                        if (nextPos != st->pos)
                        {
                            st->pos = nextPos;
                            ::InvalidateRect(hWnd, nullptr, FALSE);
                            if (st->onScroll) st->onScroll(nextPos);
                            ::UpdateWindow(hWnd);
                        }
                    }
                    else if (!st->hover)
                    {
                        st->hover = true;
                        TRACKMOUSEEVENT tme{ sizeof(tme), TME_LEAVE, hWnd, 0 };
                        ::TrackMouseEvent(&tme);
                        ::InvalidateRect(hWnd, nullptr, FALSE);
                    }
                }
                return 0;
            case WM_MOUSELEAVE:
                if (st && st->hover)
                {
                    st->hover = false;
                    ::InvalidateRect(hWnd, nullptr, FALSE);
                }
                return 0;
            case WM_LBUTTONDOWN:
                if (st)
                {
                    int coord = st->horizontal ? GET_X_LPARAM(lParam) : GET_Y_LPARAM(lParam);
                    RECT rcTrack{}, rcThumb{};
                    ComputeThumbRect(hWnd, st, rcTrack, rcThumb);
                    if (!::IsRectEmpty(&rcThumb))
                    {
                        int tStart = st->horizontal ? rcThumb.left : rcThumb.top;
                        int tEnd = st->horizontal ? rcThumb.right : rcThumb.bottom;
                        if (coord >= tStart - 2 && coord <= tEnd + 2)
                        {
                            st->dragging = true;
                            st->dragGrabPx = (std::max)(0, (std::min)(tEnd - tStart, coord - tStart));
                            ::SetCapture(hWnd);
                            ::InvalidateRect(hWnd, nullptr, FALSE);
                            ::UpdateWindow(hWnd);
                        }
                        else
                        {
                            int nextPos = (coord < tStart) ? (st->pos - st->page) : (st->pos + st->page);
                            nextPos = (std::max)(st->minVal, (std::min)(st->minVal + GetBarRange(st), nextPos));
                            if (nextPos != st->pos)
                            {
                                st->pos = nextPos;
                                ::InvalidateRect(hWnd, nullptr, FALSE);
                                if (st->onScroll) st->onScroll(nextPos);
                                ::UpdateWindow(hWnd);
                            }
                        }
                    }
                }
                return 0;
            case WM_LBUTTONUP:
                if (st && st->dragging)
                {
                    st->dragging = false;
                    ::ReleaseCapture();
                    ::InvalidateRect(hWnd, nullptr, FALSE);
                }
                return 0;
            case WM_CAPTURECHANGED:
                if (st && st->dragging)
                {
                    st->dragging = false;
                    ::InvalidateRect(hWnd, nullptr, FALSE);
                }
                return 0;
            case WM_NCDESTROY:
                if (st && st->customBgBrush) ::DeleteObject(st->customBgBrush);
                delete st;
                break;
            }
            return ::DefWindowProcW(hWnd, msg, wParam, lParam);
        }

        inline HWND CreateOverlay(HWND hParent, bool horizontal, std::function<void(int)> onScroll)
        {
            if (!hParent || !::IsWindow(hParent))
                return nullptr;
            static const wchar_t* kCls = L"MetricsMonitorThinScrollBar";
            static bool s_reg = false;
            if (!s_reg)
            {
                WNDCLASSEXW wc{};
                wc.cbSize = sizeof(wc);
                wc.lpfnWndProc = BarWndProc;
                wc.hInstance = ::GetModuleHandleW(nullptr);
                wc.hCursor = ::LoadCursorW(nullptr, IDC_ARROW);
                wc.lpszClassName = kCls;
                ::RegisterClassExW(&wc);
                s_reg = true;
            }
            auto* st = new BarState();
            st->horizontal = horizontal;
            st->onScroll = std::move(onScroll);
            HWND hBar = ::CreateWindowExW(0, kCls, L"", WS_CHILD | WS_CLIPSIBLINGS,
                0, 0, 10, 10, hParent, nullptr, ::GetModuleHandleW(nullptr), st);
            if (!hBar)
                delete st;
            return hBar;
        }

        inline void UpdateState(HWND hBar, int minVal, int maxVal, int page, int pos, int cornerPad = 0, int topPad = 0, bool isListOverlay = false)
        {
            if (!hBar || !::IsWindow(hBar)) return;
            BarState* st = reinterpret_cast<BarState*>(::GetWindowLongPtrW(hBar, GWLP_USERDATA));
            if (!st) return;
            if (st->minVal == minVal && st->maxVal == maxVal && st->page == page && st->pos == pos
                && st->cornerPad == cornerPad && st->topPad == topPad && st->isListOverlay == isListOverlay)
                return;
            st->minVal = minVal;
            st->maxVal = maxVal;
            st->page = page;
            st->pos = pos;
            st->cornerPad = cornerPad;
            st->topPad = topPad;
            st->isListOverlay = isListOverlay;
            ::InvalidateRect(hBar, nullptr, FALSE);
        }

        inline void SetCustomBgColor(HWND hBar, COLORREF col)
        {
            if (!hBar || !::IsWindow(hBar)) return;
            BarState* st = reinterpret_cast<BarState*>(::GetWindowLongPtrW(hBar, GWLP_USERDATA));
            if (!st) return;
            if (st->customBgBrush) ::DeleteObject(st->customBgBrush);
            st->customBgBrush = ::CreateSolidBrush(col);
            st->useCustomBg = true;
            ::InvalidateRect(hBar, nullptr, FALSE);
        }

        struct ListScrollState
        {
            HWND hList = nullptr;
            HWND hVBar = nullptr;
            HWND hHBar = nullptr;
            RECT lastVRect{};
            RECT lastHRect{};
            bool lastVVis = false;
            bool lastHVis = false;
        };

        inline void SyncListOverlays(ListScrollState* ls)
        {
            if (!ls || !ls->hList || !::IsWindow(ls->hList)) return;
            HWND hParent = ::GetParent(ls->hList);
            if (!hParent || !::IsWindow(hParent)) return;

            bool listVis = (::IsWindowVisible(ls->hList) != FALSE);
            LONG_PTR style = ::GetWindowLongPtrW(ls->hList, GWL_STYLE);
            bool hasV = listVis && ((style & WS_VSCROLL) != 0);
            bool hasH = listVis && ((style & WS_HSCROLL) != 0);

            SCROLLINFO siv{ sizeof(siv), SIF_ALL };
            SCROLLINFO sih{ sizeof(sih), SIF_ALL };
            if (hasV && ::GetScrollInfo(ls->hList, SB_VERT, &siv))
                hasV = (siv.nPage > 0 && siv.nMax >= static_cast<int>(siv.nPage));
            else
                hasV = false;
            if (hasH && ::GetScrollInfo(ls->hList, SB_HORZ, &sih))
                hasH = (sih.nPage > 0 && sih.nMax >= static_cast<int>(sih.nPage));
            else
                hasH = false;

            RECT rcList{};
            ::GetWindowRect(ls->hList, &rcList);
            ::MapWindowPoints(nullptr, hParent, reinterpret_cast<LPPOINT>(&rcList), 2);
            int dpi = static_cast<int>(::GetDpiForWindow(ls->hList));
            if (dpi <= 0) dpi = 96;
            int vW = ::GetSystemMetricsForDpi(SM_CXVSCROLL, static_cast<UINT>(dpi));
            if (vW <= 0) vW = ::GetSystemMetrics(SM_CXVSCROLL);
            int hH = ::GetSystemMetricsForDpi(SM_CYHSCROLL, static_cast<UINT>(dpi));
            if (hH <= 0) hH = ::GetSystemMetrics(SM_CYHSCROLL);
            int border = ((style & WS_BORDER) || (::GetWindowLongPtrW(ls->hList, GWL_EXSTYLE) & WS_EX_CLIENTEDGE)) ? 1 : 0;

            int headerH = 0;
            if (HWND hHdr = ListView_GetHeader(ls->hList))
            {
                if (::IsWindowVisible(hHdr))
                {
                    RECT rcH{};
                    ::GetWindowRect(hHdr, &rcH);
                    headerH = (std::max)(0, static_cast<int>(rcH.bottom - rcH.top));
                }
            }

            if (ls->hVBar && ::IsWindow(ls->hVBar))
            {
                if (hasV)
                {
                    // Cover full native vertical scrollbar height + its 1px left dark seam so zero leftover line shows beside ThinScroll
                    RECT rcV{ rcList.right - border - vW - 1, rcList.top + border, rcList.right - border, rcList.bottom - border };
                    if (rcV.bottom > rcV.top && rcV.right > rcV.left)
                    {
                        const bool needZ = (::GetWindow(ls->hVBar, GW_HWNDPREV) != nullptr);
                        const bool rectChanged = !::EqualRect(&rcV, &ls->lastVRect);
                        if (rectChanged || !ls->lastVVis || needZ)
                        {
                            ls->lastVRect = rcV;
                            ls->lastVVis = true;
                            ::SetWindowPos(ls->hVBar, HWND_TOP, rcV.left, rcV.top, rcV.right - rcV.left, rcV.bottom - rcV.top, SWP_NOACTIVATE | SWP_SHOWWINDOW);
                            ::UpdateWindow(ls->hVBar);
                        }
                        UpdateState(ls->hVBar, siv.nMin, siv.nMax + 1, static_cast<int>(siv.nPage), siv.nPos, hasH ? hH : 0, headerH, true);
                    }
                }
                else if (ls->lastVVis)
                {
                    ls->lastVVis = false;
                    ::ShowWindow(ls->hVBar, SW_HIDE);
                }
            }

            if (ls->hHBar && ::IsWindow(ls->hHBar))
            {
                if (hasH)
                {
                    int rightCut = hasV ? vW : 0;
                    RECT rcH{ rcList.left + border, rcList.bottom - border - hH, rcList.right - border - rightCut, rcList.bottom - border };
                    if (rcH.bottom > rcH.top && rcH.right > rcH.left)
                    {
                        const bool needZ = (::GetWindow(ls->hHBar, GW_HWNDPREV) != nullptr && ::GetWindow(ls->hHBar, GW_HWNDPREV) != ls->hVBar);
                        const bool rectChanged = !::EqualRect(&rcH, &ls->lastHRect);
                        if (rectChanged || !ls->lastHVis || needZ)
                        {
                            ls->lastHRect = rcH;
                            ls->lastHVis = true;
                            ::SetWindowPos(ls->hHBar, HWND_TOP, rcH.left, rcH.top, rcH.right - rcH.left, rcH.bottom - rcH.top, SWP_NOACTIVATE | SWP_SHOWWINDOW);
                            ::UpdateWindow(ls->hHBar);
                        }
                        UpdateState(ls->hHBar, sih.nMin, sih.nMax + 1, static_cast<int>(sih.nPage), sih.nPos, 0, 0, true);
                    }
                }
                else if (ls->lastHVis)
                {
                    ls->lastHVis = false;
                    ::ShowWindow(ls->hHBar, SW_HIDE);
                }
            }
        }

        inline LRESULT CALLBACK ListHostSubclassProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam, UINT_PTR uId, DWORD_PTR dwRef)
        {
            auto* ls = reinterpret_cast<ListScrollState*>(dwRef);
            if (msg == WM_NCDESTROY)
            {
                ::RemoveWindowSubclass(hWnd, ListHostSubclassProc, uId);
                if (ls)
                {
                    if (ls->hVBar && ::IsWindow(ls->hVBar)) ::DestroyWindow(ls->hVBar);
                    if (ls->hHBar && ::IsWindow(ls->hHBar)) ::DestroyWindow(ls->hHBar);
                    delete ls;
                }
                return ::DefSubclassProc(hWnd, msg, wParam, lParam);
            }
            LRESULT res = ::DefSubclassProc(hWnd, msg, wParam, lParam);
            switch (msg)
            {
            case WM_VSCROLL:
            case WM_HSCROLL:
            case WM_MOUSEWHEEL:
            case WM_MOUSEHWHEEL:
            case WM_KEYUP:
            case WM_SIZE:
            case WM_WINDOWPOSCHANGED:
            case WM_SHOWWINDOW:
            case WM_PAINT:
            case WM_NCPAINT:
            case WM_NCMOUSEMOVE:
            case LVM_INSERTITEMW:
            case LVM_DELETEITEM:
            case LVM_DELETEALLITEMS:
            case LVM_SETCOLUMNWIDTH:
                SyncListOverlays(ls);
                break;
            }
            return res;
        }

        inline void AttachToListView(HWND hList)
        {
            if (!hList || !::IsWindow(hList)) return;
            HWND hParent = ::GetParent(hList);
            if (!hParent || !::IsWindow(hParent)) return;
            DWORD_PTR existing = 0;
            if (::GetWindowSubclass(hList, ListHostSubclassProc, 0x77B2, &existing))
                return;
            // Ensure ListView clips its ThinScroll sibling overlay so native scrollbars never bleed through on hover
            LONG_PTR curStyle = ::GetWindowLongPtrW(hList, GWL_STYLE);
            if (!(curStyle & WS_CLIPSIBLINGS))
                ::SetWindowLongPtrW(hList, GWL_STYLE, curStyle | WS_CLIPSIBLINGS);
            auto* ls = new ListScrollState();
            ls->hList = hList;
            ls->hVBar = CreateOverlay(hParent, false, [hList](int newPos) {
                SCROLLINFO si{ sizeof(si), SIF_ALL };
                if (::GetScrollInfo(hList, SB_VERT, &si))
                {
                    int maxPos = (std::max)(si.nMin, si.nMax - static_cast<int>(si.nPage) + 1);
                    if (newPos <= si.nMin)
                    {
                        ::SendMessageW(hList, WM_VSCROLL, SB_TOP, 0);
                    }
                    else if (newPos >= maxPos)
                    {
                        ::SendMessageW(hList, WM_VSCROLL, SB_BOTTOM, 0);
                    }
                    else
                    {
                        int spacing = 0;
                        RECT rcItem{};
                        if (ListView_GetItemCount(hList) > 0 && ListView_GetItemRect(hList, 0, &rcItem, LVIR_BOUNDS))
                            spacing = rcItem.bottom - rcItem.top;
                        if (spacing <= 0)
                            spacing = static_cast<int>(HIWORD(ListView_GetItemSpacing(hList, TRUE)));
                        if (spacing <= 0)
                            spacing = 18;
                        int dy = (newPos - si.nPos) * spacing;
                        if (dy != 0) ListView_Scroll(hList, 0, dy);
                    }
                }
            });
            ls->hHBar = CreateOverlay(hParent, true, [hList](int newPos) {
                SCROLLINFO si{ sizeof(si), SIF_ALL };
                if (::GetScrollInfo(hList, SB_HORZ, &si))
                {
                    int maxPos = (std::max)(si.nMin, si.nMax - static_cast<int>(si.nPage) + 1);
                    if (newPos <= si.nMin)
                        ::SendMessageW(hList, WM_HSCROLL, SB_LEFT, 0);
                    else if (newPos >= maxPos)
                        ::SendMessageW(hList, WM_HSCROLL, SB_RIGHT, 0);
                    else
                    {
                        int dx = newPos - si.nPos;
                        if (dx != 0) ListView_Scroll(hList, dx, 0);
                    }
                }
            });
            ::SetWindowSubclass(hList, ListHostSubclassProc, 0x77B2, reinterpret_cast<DWORD_PTR>(ls));
            SyncListOverlays(ls);
        }
    }

    struct DarkSliderState
    {
        bool hovered{ false };
        bool pressed{ false };
    };

    inline std::unordered_map<HWND, DarkSliderState>& GetDarkSliderStates()
    {
        static std::unordered_map<HWND, DarkSliderState> s_states;
        return s_states;
    }

    inline void GetSliderTrackBounds(HWND hWnd, int dpi, float& outL, float& outR)
    {
        RECT rc{};
        ::GetClientRect(hWnd, &rc);
        float s = static_cast<float>(dpi > 0 ? dpi : 96) / 96.0f;
        float w = static_cast<float>(rc.right - rc.left);
        float thumbW = 14.0f * s;
        outL = thumbW * 0.5f + 2.0f * s;
        outR = w - thumbW * 0.5f - 2.0f * s;
        if (outR < outL)
            outR = outL;
    }

    inline int SliderPosFromClientX(HWND hWnd, int clientX)
    {
        int dpi = static_cast<int>(::GetDpiForWindow(hWnd));
        if (dpi <= 0) dpi = 96;
        float trackL = 0.0f, trackR = 0.0f;
        GetSliderTrackBounds(hWnd, dpi, trackL, trackR);
        int lo = static_cast<int>(::SendMessageW(hWnd, TBM_GETRANGEMIN, 0, 0));
        int hi = static_cast<int>(::SendMessageW(hWnd, TBM_GETRANGEMAX, 0, 0));
        float t = (trackR > trackL) ? (static_cast<float>(clientX) - trackL) / (trackR - trackL) : 0.0f;
        t = (std::max)(0.0f, (std::min)(1.0f, t));
        return lo + static_cast<int>(std::lround(t * static_cast<float>(hi - lo)));
    }

    inline LRESULT CALLBACK DarkSliderSubclassProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam, UINT_PTR uIdSubclass, DWORD_PTR)
    {
        auto& states = GetDarkSliderStates();
        switch (uMsg)
        {
        case WM_NCDESTROY:
            states.erase(hWnd);
            ::RemoveWindowSubclass(hWnd, DarkSliderSubclassProc, uIdSubclass);
            break;
        case WM_ERASEBKGND:
            return 1;
        case WM_SETCURSOR:
            if (::IsWindowEnabled(hWnd) && LOWORD(lParam) == HTCLIENT)
            {
                ::SetCursor(::LoadCursorW(nullptr, IDC_HAND));
                return TRUE;
            }
            break;
        case WM_SIZE:
            ::InvalidateRect(hWnd, nullptr, FALSE);
            break;
        case WM_MOUSEMOVE:
        {
            auto& st = states[hWnd];
            if (!st.hovered)
            {
                st.hovered = true;
                TRACKMOUSEEVENT tme{ sizeof(tme), TME_LEAVE, hWnd, 0 };
                ::TrackMouseEvent(&tme);
                ::InvalidateRect(hWnd, nullptr, FALSE);
            }
            if (st.pressed && ::IsWindowEnabled(hWnd))
            {
                int oldPos = static_cast<int>(::SendMessageW(hWnd, TBM_GETPOS, 0, 0));
                int newPos = SliderPosFromClientX(hWnd, GET_X_LPARAM(lParam));
                if (newPos != oldPos)
                {
                    ::SendMessageW(hWnd, TBM_SETPOS, TRUE, newPos);
                    ::RedrawWindow(hWnd, nullptr, nullptr, RDW_INVALIDATE | RDW_NOERASE | RDW_UPDATENOW);
                    if (HWND hParent = ::GetParent(hWnd))
                        ::SendMessageW(hParent, WM_HSCROLL, MAKEWPARAM(TB_THUMBTRACK, static_cast<WORD>(newPos)), reinterpret_cast<LPARAM>(hWnd));
                }
                return 0;
            }
            return 0;
        }
        case WM_MOUSELEAVE:
            states[hWnd].hovered = false;
            ::InvalidateRect(hWnd, nullptr, FALSE);
            return 0;
        case WM_LBUTTONDBLCLK:
        case WM_LBUTTONDOWN:
        {
            if (!::IsWindowEnabled(hWnd))
                return 0;
            ::SetFocus(hWnd);
            ::SetCapture(hWnd);
            states[hWnd].pressed = true;
            int oldPos = static_cast<int>(::SendMessageW(hWnd, TBM_GETPOS, 0, 0));
            int newPos = SliderPosFromClientX(hWnd, GET_X_LPARAM(lParam));
            ::SendMessageW(hWnd, TBM_SETPOS, TRUE, newPos);
            ::RedrawWindow(hWnd, nullptr, nullptr, RDW_INVALIDATE | RDW_NOERASE | RDW_UPDATENOW);
            if (newPos != oldPos)
            {
                if (HWND hParent = ::GetParent(hWnd))
                    ::SendMessageW(hParent, WM_HSCROLL, MAKEWPARAM(TB_THUMBTRACK, static_cast<WORD>(newPos)), reinterpret_cast<LPARAM>(hWnd));
            }
            return 0;
        }
        case WM_LBUTTONUP:
        {
            bool wasPressed = states[hWnd].pressed;
            states[hWnd].pressed = false;
            if (wasPressed)
            {
                if (::GetCapture() == hWnd)
                    ::ReleaseCapture();
                int newPos = SliderPosFromClientX(hWnd, GET_X_LPARAM(lParam));
                ::SendMessageW(hWnd, TBM_SETPOS, TRUE, newPos);
                ::RedrawWindow(hWnd, nullptr, nullptr, RDW_INVALIDATE | RDW_NOERASE | RDW_UPDATENOW);
                if (HWND hParent = ::GetParent(hWnd))
                    ::SendMessageW(hParent, WM_HSCROLL, MAKEWPARAM(TB_ENDTRACK, static_cast<WORD>(newPos)), reinterpret_cast<LPARAM>(hWnd));
                return 0;
            }
            ::InvalidateRect(hWnd, nullptr, FALSE);
            return 0;
        }
        case WM_CAPTURECHANGED:
        {
            bool wasPressed = states[hWnd].pressed;
            states[hWnd].pressed = false;
            ::InvalidateRect(hWnd, nullptr, FALSE);
            if (wasPressed)
            {
                int pos = static_cast<int>(::SendMessageW(hWnd, TBM_GETPOS, 0, 0));
                if (HWND hParent = ::GetParent(hWnd))
                    ::SendMessageW(hParent, WM_HSCROLL, MAKEWPARAM(TB_ENDTRACK, static_cast<WORD>(pos)), reinterpret_cast<LPARAM>(hWnd));
            }
            return 0;
        }
        case WM_KEYDOWN:
        {
            if (!::IsWindowEnabled(hWnd))
                return 0;
            int lo = static_cast<int>(::SendMessageW(hWnd, TBM_GETRANGEMIN, 0, 0));
            int hi = static_cast<int>(::SendMessageW(hWnd, TBM_GETRANGEMAX, 0, 0));
            int oldPos = static_cast<int>(::SendMessageW(hWnd, TBM_GETPOS, 0, 0));
            int step = (::GetKeyState(VK_SHIFT) & 0x8000) ? 5 : 1;
            int newPos = oldPos;
            switch (wParam)
            {
            case VK_LEFT:
            case VK_DOWN:  newPos = (std::max)(lo, oldPos - step); break;
            case VK_RIGHT:
            case VK_UP:    newPos = (std::min)(hi, oldPos + step); break;
            case VK_PRIOR: newPos = (std::min)(hi, oldPos + 10); break;
            case VK_NEXT:  newPos = (std::max)(lo, oldPos - 10); break;
            case VK_HOME:  newPos = lo; break;
            case VK_END:   newPos = hi; break;
            default: return ::DefSubclassProc(hWnd, uMsg, wParam, lParam);
            }
            if (newPos != oldPos)
            {
                ::SendMessageW(hWnd, TBM_SETPOS, TRUE, newPos);
                ::RedrawWindow(hWnd, nullptr, nullptr, RDW_INVALIDATE | RDW_NOERASE | RDW_UPDATENOW);
                if (HWND hParent = ::GetParent(hWnd))
                    ::SendMessageW(hParent, WM_HSCROLL, MAKEWPARAM(TB_ENDTRACK, static_cast<WORD>(newPos)), reinterpret_cast<LPARAM>(hWnd));
            }
            return 0;
        }
        case WM_MOUSEWHEEL:
        {
            if (!::IsWindowEnabled(hWnd))
                return 0;
            int delta = GET_WHEEL_DELTA_WPARAM(wParam);
            if (delta != 0)
            {
                int step = (::GetKeyState(VK_SHIFT) & 0x8000) ? 5 : 1;
                int lo = static_cast<int>(::SendMessageW(hWnd, TBM_GETRANGEMIN, 0, 0));
                int hi = static_cast<int>(::SendMessageW(hWnd, TBM_GETRANGEMAX, 0, 0));
                int oldPos = static_cast<int>(::SendMessageW(hWnd, TBM_GETPOS, 0, 0));
                int newPos = (std::max)(lo, (std::min)(hi, oldPos + (delta > 0 ? step : -step)));
                if (newPos != oldPos)
                {
                    ::SendMessageW(hWnd, TBM_SETPOS, TRUE, newPos);
                    ::RedrawWindow(hWnd, nullptr, nullptr, RDW_INVALIDATE | RDW_NOERASE | RDW_UPDATENOW);
                    if (HWND hParent = ::GetParent(hWnd))
                        ::SendMessageW(hParent, WM_HSCROLL, MAKEWPARAM(TB_ENDTRACK, static_cast<WORD>(newPos)), reinterpret_cast<LPARAM>(hWnd));
                }
            }
            return 0;
        }
        case WM_ENABLE:
        case WM_SETFOCUS:
        case WM_KILLFOCUS:
        case TBM_SETPOS:
        case TBM_SETRANGE:
        case TBM_SETRANGEMIN:
        case TBM_SETRANGEMAX:
        {
            LRESULT res = ::DefSubclassProc(hWnd, uMsg, wParam, lParam);
            ::InvalidateRect(hWnd, nullptr, FALSE);
            return res;
        }
        case WM_PAINT:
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

                HBRUSH bgBr = ::CreateSolidBrush(BG_COLOR);
                ::FillRect(memDC, &rc, bgBr);
                ::DeleteObject(bgBr);

                int dpi = static_cast<int>(::GetDpiForWindow(hWnd));
                if (dpi <= 0) dpi = 96;
                auto Sf = [dpi](float v) { return v * static_cast<float>(dpi) / 96.0f; };

                bool enabled = (::IsWindowEnabled(hWnd) != FALSE);
                auto it = states.find(hWnd);
                bool hovered = (it != states.end() && it->second.hovered && enabled);
                bool pressed = (it != states.end() && it->second.pressed && enabled);

                int lo = static_cast<int>(::SendMessageW(hWnd, TBM_GETRANGEMIN, 0, 0));
                int hi = static_cast<int>(::SendMessageW(hWnd, TBM_GETRANGEMAX, 0, 0));
                int pos = static_cast<int>(::SendMessageW(hWnd, TBM_GETPOS, 0, 0));
                float t = (hi > lo) ? static_cast<float>(pos - lo) / static_cast<float>(hi - lo) : 0.0f;
                t = (std::max)(0.0f, (std::min)(1.0f, t));

                float thumbW = Sf(14.0f);
                float thumbH = (std::min)(static_cast<float>(h) - Sf(2.0f), Sf(18.0f));
                float trackH = (std::max)(Sf(4.0f), 3.0f);
                float cy = static_cast<float>(h) * 0.5f;
                float trackL = 0.0f, trackR = 0.0f;
                GetSliderTrackBounds(hWnd, dpi, trackL, trackR);
                float cx = trackL + t * (trackR - trackL);

                Gdiplus::Graphics g(memDC);
                g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
                g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);

                auto addRoundRect = [](Gdiplus::GraphicsPath& path, float x, float y, float rw, float rh, float rad) {
                    float d = (std::min)(rad * 2.0f, (std::min)(rw, rh));
                    if (d <= 0.1f) { path.AddRectangle(Gdiplus::RectF(x, y, rw, rh)); return; }
                    path.AddArc(x, y, d, d, 180.0f, 90.0f);
                    path.AddArc(x + rw - d, y, d, d, 270.0f, 90.0f);
                    path.AddArc(x + rw - d, y + rh - d, d, d, 0.0f, 90.0f);
                    path.AddArc(x, y + rh - d, d, d, 90.0f, 90.0f);
                    path.CloseFigure();
                };

                // Unfilled track groove (pill shape)
                {
                    Gdiplus::GraphicsPath pTrack;
                    addRoundRect(pTrack, trackL, cy - trackH * 0.5f, trackR - trackL, trackH, trackH * 0.5f);
                    Gdiplus::SolidBrush brTrack(enabled ? Gdiplus::Color(255, 76, 76, 76) : Gdiplus::Color(255, 52, 52, 52));
                    g.FillPath(&brTrack, &pTrack);
                }
                // Filled track segment up to thumb center
                if (cx > trackL + 0.5f)
                {
                    Gdiplus::GraphicsPath pFill;
                    addRoundRect(pFill, trackL, cy - trackH * 0.5f, cx - trackL, trackH, trackH * 0.5f);
                    Gdiplus::Color fillClr = !enabled ? Gdiplus::Color(255, 92, 92, 92)
                        : pressed ? Gdiplus::Color(255, 68, 178, 232)
                        : hovered ? Gdiplus::Color(255, 124, 215, 255)
                        : Gdiplus::Color(255, 96, 205, 255);
                    Gdiplus::SolidBrush brFill(fillClr);
                    g.FillPath(&brFill, &pFill);
                }
                // Rounded squircle thumb
                {
                    float tx = cx - thumbW * 0.5f;
                    float ty = cy - thumbH * 0.5f;
                    float rad = Sf(5.0f);
                    Gdiplus::GraphicsPath pThumb;
                    addRoundRect(pThumb, tx, ty, thumbW, thumbH, rad);
                    Gdiplus::Color thumbClr = !enabled ? Gdiplus::Color(255, 108, 108, 108)
                        : pressed ? Gdiplus::Color(255, 60, 168, 224)
                        : hovered ? Gdiplus::Color(255, 134, 220, 255)
                        : Gdiplus::Color(255, 96, 205, 255);
                    Gdiplus::SolidBrush brThumb(thumbClr);
                    g.FillPath(&brThumb, &pThumb);
                    Gdiplus::Pen borderPen(enabled ? Gdiplus::Color(110, 255, 255, 255) : Gdiplus::Color(60, 200, 200, 200), 1.0f);
                    g.DrawPath(&borderPen, &pThumb);
                }

                ::BitBlt(hdc, 0, 0, w, h, memDC, 0, 0, SRCCOPY);
                ::SelectObject(memDC, oldBmp);
                ::DeleteObject(memBmp);
                ::DeleteDC(memDC);
            }
            ::EndPaint(hWnd, &ps);
            return 0;
        }
        }
        return ::DefSubclassProc(hWnd, uMsg, wParam, lParam);
    }

    inline LRESULT CALLBACK DarkDividerSubclassProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam, UINT_PTR uIdSubclass, DWORD_PTR)
    {
        if (uMsg == WM_NCDESTROY)
            ::RemoveWindowSubclass(hWnd, DarkDividerSubclassProc, uIdSubclass);
        else if (uMsg == WM_ERASEBKGND)
            return 1;
        else if (uMsg == WM_PAINT)
        {
            PAINTSTRUCT ps{};
            HDC hdc = ::BeginPaint(hWnd, &ps);
            RECT rc{};
            ::GetClientRect(hWnd, &rc);
            if (hdc)
            {
                HBRUSH br = ::CreateSolidBrush(BORDER_COLOR);
                ::FillRect(hdc, &rc, br);
                ::DeleteObject(br);
            }
            ::EndPaint(hWnd, &ps);
            return 0;
        }
        return ::DefSubclassProc(hWnd, uMsg, wParam, lParam);
    }

    inline void ApplyToControl(HWND hCtrl)
    {
        if (hCtrl == nullptr)
            return;

        wchar_t cls[64]{};
        ::GetClassNameW(hCtrl, cls, _countof(cls));

        if (_wcsicmp(cls, L"Button") == 0)
        {
            LONG_PTR style = ::GetWindowLongPtrW(hCtrl, GWL_STYLE);
            LONG_PTR btnType = (style & BS_TYPEMASK);
            if (btnType == BS_OWNERDRAW)
                return;
            if (btnType == BS_GROUPBOX)
            {
                ::SetWindowTheme(hCtrl, L"", L"");
                ::SetWindowSubclass(hCtrl, DarkGroupBoxSubclassProc, 2, 0);
            }
            else if (btnType == BS_PUSHBUTTON || btnType == BS_DEFPUSHBUTTON
                || btnType == BS_SPLITBUTTON || btnType == BS_DEFSPLITBUTTON
                || (style & BS_PUSHLIKE) != 0)
            {
                AllowDarkModeForWnd(hCtrl);
                ::SetWindowTheme(hCtrl, L"DarkMode_Explorer", nullptr);
            }
            else
            {
                // Custom crisp dark Fluent-style checkbox/radio (no blurry disabled 3D emboss shadow!)
                ::SetWindowTheme(hCtrl, L"", L"");
                ::SetWindowSubclass(hCtrl, DarkToggleButtonSubclassProc, 3, static_cast<DWORD_PTR>(BG_COLOR));
            }
        }
        else if (_wcsicmp(cls, L"ComboBox") == 0)
        {
            AllowDarkModeForWnd(hCtrl);
            ::SetWindowTheme(hCtrl, L"DarkMode_CFD", nullptr);
            COMBOBOXINFO cbi{};
            cbi.cbSize = sizeof(cbi);
            if (::GetComboBoxInfo(hCtrl, &cbi) && cbi.hwndList != nullptr)
            {
                AllowDarkModeForWnd(cbi.hwndList);
                ::SetWindowTheme(cbi.hwndList, L"DarkMode_Explorer", nullptr);
            }
        }
        else if (_wcsicmp(cls, L"SysListView32") == 0)
        {
            AllowDarkModeForWnd(hCtrl);
            ::SetWindowTheme(hCtrl, L"DarkMode_Explorer", nullptr);
            ListView_SetBkColor(hCtrl, CTRL_BG_COLOR);
            ListView_SetTextBkColor(hCtrl, CTRL_BG_COLOR);
            ListView_SetTextColor(hCtrl, TEXT_COLOR);
            if (HWND hHeader = ListView_GetHeader(hCtrl))
            {
                AllowDarkModeForWnd(hHeader);
                ::SetWindowTheme(hHeader, L"", L"");
                ::SetWindowSubclass(hHeader, DarkHeaderSubclassProc, 6, 0);
            }
            if (!(::GetWindowLongPtrW(hCtrl, GWL_STYLE) & LVS_NOSCROLL))
                ThinScroll::AttachToListView(hCtrl);
        }
        else if (_wcsicmp(cls, L"SysTabControl32") == 0)
        {
            AllowDarkModeForWnd(hCtrl);
            ::SetWindowSubclass(hCtrl, DarkTabSubclassProc, 1, 0);
        }
        else if (_wcsicmp(cls, L"msctls_updown32") == 0)
        {
            ::SetWindowTheme(hCtrl, L"", L"");
            ::SetWindowSubclass(hCtrl, DarkUpDownSubclassProc, 4, 0);
        }
        else if (_wcsicmp(cls, L"Edit") == 0)
        {
            AllowDarkModeForWnd(hCtrl);
            ::SetWindowTheme(hCtrl, L"DarkMode_Explorer", nullptr);
            LONG_PTR exStyle = ::GetWindowLongPtrW(hCtrl, GWL_EXSTYLE);
            LONG_PTR style = ::GetWindowLongPtrW(hCtrl, GWL_STYLE);
            // Skip NC-border subclass on multiline/scrollable edits (prevents WM_NCPAINT feedback spin on modern Windows)
            if (((exStyle & WS_EX_CLIENTEDGE) || (style & WS_BORDER)) && !(style & ES_MULTILINE))
                ::SetWindowSubclass(hCtrl, DarkEditBorderSubclassProc, 5, 0);
        }
        else if (_wcsicmp(cls, L"msctls_trackbar32") == 0)
        {
            AllowDarkModeForWnd(hCtrl);
            ::SetWindowTheme(hCtrl, L"DarkMode_Explorer", nullptr);
            ::SetWindowSubclass(hCtrl, DarkSliderSubclassProc, 0x77C1, 0);
        }
        else if (_wcsicmp(cls, L"ListBox") == 0
            || _wcsicmp(cls, L"SysTreeView32") == 0
            || _wcsicmp(cls, L"ScrollBar") == 0)
        {
            AllowDarkModeForWnd(hCtrl);
            ::SetWindowTheme(hCtrl, L"DarkMode_Explorer", nullptr);
        }
    }

    inline BOOL CALLBACK EnumChildDarkProc(HWND hChild, LPARAM)
    {
        ApplyToControl(hChild);
        return TRUE;
    }

    inline void ApplyToDialog(HWND hDlg)
    {
        if (hDlg == nullptr)
            return;
        AllowDarkModeForWnd(hDlg);
        ApplyDarkTitleBar(hDlg);
        ::SetWindowTheme(hDlg, L"DarkMode_Explorer", nullptr);
        ::EnumChildWindows(hDlg, EnumChildDarkProc, 0);
    }

    struct BulletTooltipMetrics
    {
        int lineH{};
        int padL{};
        int padT{};
        int padR{};
        int padB{};
        int textOffset{};
        int dotSz{};
        int needW{};
        int needH{};
    };

    inline BulletTooltipMetrics MeasureBulletTooltip(HWND hWnd, const std::wstring& all)
    {
        BulletTooltipMetrics m{};
        int dpi = static_cast<int>(::GetDpiForWindow(hWnd));
        if (dpi <= 0) dpi = 96;
        m.padL = ::MulDiv(10, dpi, 96);
        m.padT = ::MulDiv(7, dpi, 96);
        m.padR = ::MulDiv(12, dpi, 96);
        m.padB = ::MulDiv(8, dpi, 96);
        m.dotSz = ::MulDiv(5, dpi, 96);
        m.textOffset = ::MulDiv(12, dpi, 96);

        HDC hdc = ::GetDC(hWnd);
        HFONT hFont = reinterpret_cast<HFONT>(::SendMessageW(hWnd, WM_GETFONT, 0, 0));
        HGDIOBJ oldFont = (hdc && hFont) ? ::SelectObject(hdc, hFont) : nullptr;
        TEXTMETRICW tm{};
        if (hdc)
            ::GetTextMetricsW(hdc, &tm);
        else
            tm.tmHeight = ::MulDiv(15, dpi, 96);

        m.lineH = tm.tmHeight + tm.tmExternalLeading + ::MulDiv(2, dpi, 96);
        int maxTextW = 0;
        int lineCount = 0;
        size_t pos = 0;
        while (pos <= all.size())
        {
            size_t nl = all.find(L'\n', pos);
            std::wstring line = (nl == std::wstring::npos) ? all.substr(pos) : all.substr(pos, nl - pos);
            if (!line.empty() && line.back() == L'\r') line.pop_back();
            if (!line.empty())
            {
                bool isBullet = (line.size() >= 2 && line[0] == L'\u2022' && line[1] == L' ');
                const wchar_t* txt = isBullet ? (line.c_str() + 2) : line.c_str();
                int txtLen = static_cast<int>(isBullet ? (line.size() - 2) : line.size());
                SIZE sz{};
                if (hdc && txtLen > 0)
                    ::GetTextExtentPoint32W(hdc, txt, txtLen, &sz);
                int rowW = sz.cx + (isBullet ? m.textOffset : 0);
                if (rowW > maxTextW) maxTextW = rowW;
                ++lineCount;
            }
            if (nl == std::wstring::npos) break;
            pos = nl + 1;
        }
        if (oldFont) ::SelectObject(hdc, oldFont);
        if (hdc) ::ReleaseDC(hWnd, hdc);

        // +2 px accounts for the 1 px dark border painted on each side
        m.needW = m.padL + maxTextW + m.padR + 2;
        m.needH = m.padT + lineCount * m.lineH + m.padB + 2;
        return m;
    }

    namespace Detail
    {
        struct AutoPopTipState
        {
            HWND hOwner{ nullptr };
            bool timerArmed{ false };
            bool mutedUntilLeave{ false };
            int opacityPct{ 100 };
        };

        inline std::map<HWND, AutoPopTipState>& GetAutoPopTipStates()
        {
            static std::map<HWND, AutoPopTipState> s_states;
            return s_states;
        }

        inline void ApplyStoredTooltipAlpha(HWND hTip, int opacityPct)
        {
            if (hTip == nullptr || !::IsWindow(hTip))
                return;
            int clamped = (std::max)(10, (std::min)(100, opacityPct));
            LONG_PTR tipStyle = ::GetWindowLongPtrW(hTip, GWL_STYLE);
            if ((tipStyle & (TTS_NOFADE | TTS_NOANIMATE)) != (TTS_NOFADE | TTS_NOANIMATE))
                ::SetWindowLongPtrW(hTip, GWL_STYLE, tipStyle | TTS_NOFADE | TTS_NOANIMATE);
            LONG_PTR exStyle = ::GetWindowLongPtrW(hTip, GWL_EXSTYLE);
            if (clamped >= 100)
            {
                if (exStyle & WS_EX_LAYERED)
                {
                    ::SetLayeredWindowAttributes(hTip, 0, 255, LWA_ALPHA);
                    ::SetWindowLongPtrW(hTip, GWL_EXSTYLE, exStyle & ~WS_EX_LAYERED);
                    ::SetWindowPos(hTip, nullptr, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
                }
                return;
            }
            bool toggledLayered = false;
            if (!(exStyle & WS_EX_LAYERED))
            {
                ::SetWindowLongPtrW(hTip, GWL_EXSTYLE, exStyle | WS_EX_LAYERED);
                ::SetWindowPos(hTip, nullptr, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
                toggledLayered = true;
            }
            BYTE target = static_cast<BYTE>(std::lround(static_cast<double>(clamped) * 255.0 / 100.0));
            BYTE curAlpha = 255;
            DWORD curFlags = 0;
            if (toggledLayered
                || !::GetLayeredWindowAttributes(hTip, nullptr, &curAlpha, &curFlags)
                || !(curFlags & LWA_ALPHA)
                || curAlpha != target)
            {
                ::SetLayeredWindowAttributes(hTip, 0, target, LWA_ALPHA);
            }
        }
    }

    inline LRESULT CALLBACK DarkTooltipSubclassProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam, UINT_PTR uIdSubclass, DWORD_PTR dwRefData)
    {
        const bool useHardAutoPop = (dwRefData > 0 && dwRefData < 30000);
        if (uMsg == WM_NCDESTROY)
        {
            ::KillTimer(hWnd, 0x77D1);
            ::KillTimer(hWnd, 0x77D2);
            Detail::GetAutoPopTipStates().erase(hWnd);
            ::RemoveWindowSubclass(hWnd, DarkTooltipSubclassProc, uIdSubclass);
            return ::DefSubclassProc(hWnd, uMsg, wParam, lParam);
        }
        if (useHardAutoPop && uMsg == WM_SHOWWINDOW)
        {
            auto& st = Detail::GetAutoPopTipStates()[hWnd];
            if (wParam != FALSE)
            {
                if (st.mutedUntilLeave)
                    return 0;
                if (!st.timerArmed)
                {
                    st.timerArmed = true;
                    ::SetTimer(hWnd, 0x77D1, static_cast<UINT>(dwRefData), nullptr);
                    ::SetTimer(hWnd, 0x77D2, 150, nullptr);
                }
            }
            else
            {
                st.timerArmed = false;
                ::KillTimer(hWnd, 0x77D1);
            }
        }
        if (useHardAutoPop && uMsg == WM_TIMER)
        {
            auto& st = Detail::GetAutoPopTipStates()[hWnd];
            if (wParam == 0x77D1)
            {
                ::KillTimer(hWnd, 0x77D1);
                st.timerArmed = false;
                st.mutedUntilLeave = true;
                ::SendMessageW(hWnd, TTM_POP, 0, 0);
                ::ShowWindow(hWnd, SW_HIDE);
                ::SetTimer(hWnd, 0x77D2, 150, nullptr);
                return 0;
            }
            if (wParam == 0x77D2)
            {
                POINT pt{};
                ::GetCursorPos(&pt);
                HWND hOwner = st.hOwner ? st.hOwner : ::GetWindow(hWnd, GW_OWNER);
                RECT rcOwner{};
                bool inside = (hOwner && ::IsWindow(hOwner) && ::IsWindowVisible(hOwner)
                    && ::GetWindowRect(hOwner, &rcOwner) && ::PtInRect(&rcOwner, pt));
                if (!inside)
                {
                    st.mutedUntilLeave = false;
                    st.timerArmed = false;
                    ::KillTimer(hWnd, 0x77D1);
                    ::KillTimer(hWnd, 0x77D2);
                }
                else if (::IsWindowVisible(hWnd) && !st.timerArmed && !st.mutedUntilLeave)
                {
                    st.timerArmed = true;
                    ::SetTimer(hWnd, 0x77D1, static_cast<UINT>(dwRefData), nullptr);
                }
                return 0;
            }
        }
        if (uMsg == WM_NCHITTEST)
        {
            // Never let the tooltip steal mouse hover from the widget or taskbar (eliminates hover flicker loop)
            return HTTRANSPARENT;
        }
        if (uMsg == WM_ERASEBKGND)
        {
            // Suppress erase flash; WM_PAINT paints the complete double-buffered frame
            return 1;
        }
        if (uMsg == WM_WINDOWPOSCHANGING && lParam != 0)
        {
            auto* wp = reinterpret_cast<WINDOWPOS*>(lParam);
            if (useHardAutoPop)
            {
                auto& st = Detail::GetAutoPopTipStates()[hWnd];
                if (wp->flags & SWP_SHOWWINDOW)
                {
                    if (st.mutedUntilLeave)
                    {
                        wp->flags = (wp->flags & ~SWP_SHOWWINDOW) | SWP_HIDEWINDOW;
                        return 0;
                    }
                    if (!st.timerArmed)
                    {
                        st.timerArmed = true;
                        ::SetTimer(hWnd, 0x77D1, static_cast<UINT>(dwRefData), nullptr);
                        ::SetTimer(hWnd, 0x77D2, 150, nullptr);
                    }
                }
                else if (wp->flags & SWP_HIDEWINDOW)
                {
                    st.timerArmed = false;
                    ::KillTimer(hWnd, 0x77D1);
                }
            }
            wchar_t tipBuf[2048]{};
            int len = ::GetWindowTextW(hWnd, tipBuf, 2048);
            if (len > 0 && wcsstr(tipBuf, L"\u2022 ") != nullptr)
            {
                std::wstring all(tipBuf, len);
                BulletTooltipMetrics m = MeasureBulletTooltip(hWnd, all);
                int dpi = static_cast<int>(::GetDpiForWindow(hWnd));
                if (dpi <= 0) dpi = 96;
                int curW = (wp->flags & SWP_NOSIZE) ? 0 : wp->cx;
                int curH = (wp->flags & SWP_NOSIZE) ? 0 : wp->cy;
                if (wp->flags & SWP_NOSIZE)
                {
                    RECT rcNow{};
                    if (::GetWindowRect(hWnd, &rcNow))
                    {
                        curW = rcNow.right - rcNow.left;
                        curH = rcNow.bottom - rcNow.top;
                    }
                }
                int newW = (std::max)(curW, m.needW);
                int newH = (std::max)(curH, m.needH);
                if (newW != curW || newH != curH)
                {
                    wp->cx = newW;
                    wp->cy = newH;
                    wp->flags &= ~SWP_NOSIZE;
                }
                if (!(wp->flags & SWP_NOMOVE))
                {
                    POINT pt{};
                    ::GetCursorPos(&pt);
                    HMONITOR hMon = ::MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
                    MONITORINFO mi{ sizeof(mi) };
                    if (hMon && ::GetMonitorInfoW(hMon, &mi))
                    {
                        const int gap = ::MulDiv(8, dpi, 96);
                        const int edgePad = ::MulDiv(4, dpi, 96);
                        auto itSt = Detail::GetAutoPopTipStates().find(hWnd);
                        HWND hOwn = (itSt != Detail::GetAutoPopTipStates().end()) ? itSt->second.hOwner : ::GetWindow(hWnd, GW_OWNER);
                        RECT rcOwn{};
                        if (hOwn && ::IsWindow(hOwn) && ::GetWindowRect(hOwn, &rcOwn))
                        {
                            const int ownW = rcOwn.right - rcOwn.left;
                            const int ownH = rcOwn.bottom - rcOwn.top;
                            // Detect whether the owner lies inside the Windows taskbar band (outside work area)
                            const bool onBottomBar = (rcOwn.bottom > mi.rcWork.bottom + 2 && ownH <= ::MulDiv(76, dpi, 96));
                            const bool onTopBar = (rcOwn.top < mi.rcWork.top - 2 && ownH <= ::MulDiv(76, dpi, 96));
                            const bool onLeftBar = (rcOwn.left < mi.rcWork.left - 2 && ownW <= ::MulDiv(120, dpi, 96));
                            const bool onRightBar = (rcOwn.right > mi.rcWork.right + 2 && ownW <= ::MulDiv(120, dpi, 96));

                            if (onBottomBar)
                            {
                                wp->x = rcOwn.left + (ownW - newW) / 2;
                                wp->y = rcOwn.top - newH - gap;
                            }
                            else if (onTopBar)
                            {
                                wp->x = rcOwn.left + (ownW - newW) / 2;
                                wp->y = rcOwn.bottom + gap;
                            }
                            else if (onLeftBar)
                            {
                                wp->x = rcOwn.right + gap;
                                wp->y = rcOwn.top + (ownH - newH) / 2;
                            }
                            else if (onRightBar)
                            {
                                wp->x = rcOwn.left - newW - gap;
                                wp->y = rcOwn.top + (ownH - newH) / 2;
                            }
                            else
                            {
                                // Desktop Widget: never cover the Widget — prefer RIGHT side, flip cleanly to LEFT near right edge
                                const int rightSpace = mi.rcWork.right - rcOwn.right - gap - edgePad;
                                const int leftSpace = rcOwn.left - mi.rcWork.left - gap - edgePad;
                                if (rightSpace >= newW)
                                    wp->x = rcOwn.right + gap;
                                else if (leftSpace >= newW)
                                    wp->x = rcOwn.left - newW - gap;
                                else if (leftSpace > rightSpace)
                                    wp->x = rcOwn.left - newW - gap;
                                else
                                    wp->x = rcOwn.right + gap;
                                wp->y = rcOwn.top + (ownH - newH) / 2;
                            }
                            // Clamp safely inside monitor bounds
                            if (wp->x + newW > mi.rcWork.right - edgePad)
                                wp->x = mi.rcWork.right - edgePad - newW;
                            if (wp->x < mi.rcWork.left + edgePad)
                                wp->x = mi.rcWork.left + edgePad;
                            if (wp->y + newH > mi.rcWork.bottom - edgePad)
                                wp->y = mi.rcWork.bottom - edgePad - newH;
                            if (wp->y < mi.rcWork.top + edgePad)
                                wp->y = mi.rcWork.top + edgePad;
                        }
                        else
                        {
                            // Fallback cursor placement when no owner rect is available
                            int margin = ::MulDiv(12, dpi, 96);
                            if (wp->y + newH > mi.rcMonitor.bottom - 2 || (pt.y >= wp->y && pt.y <= wp->y + newH))
                            {
                                int aboveY = pt.y - newH - margin;
                                wp->y = (aboveY >= mi.rcMonitor.top + 2) ? aboveY : (std::max)(mi.rcMonitor.top + 2, mi.rcMonitor.bottom - newH - 2);
                            }
                            if (wp->x + newW > mi.rcMonitor.right - 2)
                                wp->x = (std::max)(mi.rcMonitor.left + 2, mi.rcMonitor.right - newW - 2);
                            if (wp->x < mi.rcMonitor.left + 2)
                                wp->x = mi.rcMonitor.left + 2;
                        }
                    }
                }
                wp->flags |= SWP_NOACTIVATE;
            }
            else if (!useHardAutoPop && !(wp->flags & SWP_NOMOVE))
            {
                auto itSt = Detail::GetAutoPopTipStates().find(hWnd);
                HWND hOwnerWnd = (itSt != Detail::GetAutoPopTipStates().end()) ? itSt->second.hOwner : ::GetWindow(hWnd, GW_OWNER);
                HWND hRoot = (hOwnerWnd && ::IsWindow(hOwnerWnd)) ? ::GetAncestor(hOwnerWnd, GA_ROOT) : nullptr;
                RECT rcRoot{};
                if (hRoot && ::IsWindow(hRoot) && ::GetWindowRect(hRoot, &rcRoot))
                {
                    int dpi = static_cast<int>(::GetDpiForWindow(hWnd));
                    if (dpi <= 0) dpi = 96;
                    int rootW = rcRoot.right - rcRoot.left;
                    int rootH = rcRoot.bottom - rcRoot.top;
                    if (rootW >= ::MulDiv(260, dpi, 96) && rootH >= ::MulDiv(120, dpi, 96))
                    {
                        int curW = (wp->flags & SWP_NOSIZE) ? 0 : wp->cx;
                        int curH = (wp->flags & SWP_NOSIZE) ? 0 : wp->cy;
                        if (wp->flags & SWP_NOSIZE)
                        {
                            RECT rcNow{};
                            if (::GetWindowRect(hWnd, &rcNow))
                            {
                                curW = rcNow.right - rcNow.left;
                                curH = rcNow.bottom - rcNow.top;
                            }
                        }
                        const int pad = ::MulDiv(10, dpi, 96);
                        if (curW > 0 && rootW > curW + pad * 2)
                        {
                            if (wp->x + curW > rcRoot.right - pad)
                                wp->x = rcRoot.right - pad - curW;
                            if (wp->x < rcRoot.left + pad)
                                wp->x = rcRoot.left + pad;
                        }
                        if (curH > 0 && rootH > curH + pad * 2)
                        {
                            if (wp->y + curH > rcRoot.bottom - pad)
                                wp->y = rcRoot.bottom - pad - curH;
                            if (wp->y < rcRoot.top + pad)
                                wp->y = rcRoot.top + pad;
                        }
                    }
                }
            }
        }
        if (uMsg == WM_PAINT)
        {
            // Double-buffered custom paint for multi-line tooltips starting with "\u2022 " (#60CDFF blue dots)
            wchar_t tipBuf[2048]{};
            int len = ::GetWindowTextW(hWnd, tipBuf, 2048);
            if (len > 0 && wcsstr(tipBuf, L"\u2022 ") != nullptr)
            {
                std::wstring all(tipBuf, len);
                BulletTooltipMetrics m = MeasureBulletTooltip(hWnd, all);

                PAINTSTRUCT ps{};
                HDC hdc = ::BeginPaint(hWnd, &ps);
                RECT rcClient{};
                ::GetClientRect(hWnd, &rcClient);
                int cw = rcClient.right - rcClient.left;
                int ch = rcClient.bottom - rcClient.top;
                if (cw > 0 && ch > 0)
                {
                    HDC memDC = ::CreateCompatibleDC(hdc);
                    HBITMAP memBmp = ::CreateCompatibleBitmap(hdc, cw, ch);
                    HGDIOBJ oldBmp = ::SelectObject(memDC, memBmp);

                    HBRUSH bgBr = ::CreateSolidBrush(BG_COLOR);
                    ::FillRect(memDC, &rcClient, bgBr);
                    ::DeleteObject(bgBr);

                    HFONT hFont = reinterpret_cast<HFONT>(::SendMessageW(hWnd, WM_GETFONT, 0, 0));
                    HGDIOBJ oldFont = hFont ? ::SelectObject(memDC, hFont) : nullptr;
                    TEXTMETRICW tm{};
                    ::GetTextMetricsW(memDC, &tm);
                    Gdiplus::REAL dotSz = static_cast<Gdiplus::REAL>(m.dotSz);

                    ::SetBkMode(memDC, TRANSPARENT);
                    ::SetTextColor(memDC, TEXT_COLOR);

                    Gdiplus::Graphics g(memDC);
                    g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
                    Gdiplus::SolidBrush dotBrush(Gdiplus::Color(255, 96, 205, 255)); // #60CDFF

                    size_t pos = 0;
                    int y = m.padT;
                    while (pos <= all.size())
                    {
                        size_t nl = all.find(L'\n', pos);
                        std::wstring line = (nl == std::wstring::npos) ? all.substr(pos) : all.substr(pos, nl - pos);
                        if (!line.empty() && line.back() == L'\r') line.pop_back();
                        if (!line.empty())
                        {
                            if (line.size() >= 2 && line[0] == L'\u2022' && line[1] == L' ')
                            {
                                Gdiplus::REAL dy = static_cast<Gdiplus::REAL>(y) + (static_cast<Gdiplus::REAL>(tm.tmHeight) - dotSz) * 0.5f;
                                g.FillEllipse(&dotBrush, static_cast<Gdiplus::REAL>(m.padL), dy, dotSz, dotSz);
                                RECT rcT{ m.padL + m.textOffset, y, rcClient.right - m.padR, y + m.lineH };
                                ::DrawTextW(memDC, line.c_str() + 2, static_cast<int>(line.size() - 2), &rcT, DT_LEFT | DT_SINGLELINE | DT_NOPREFIX);
                            }
                            else
                            {
                                RECT rcT{ m.padL, y, rcClient.right - m.padR, y + m.lineH };
                                ::DrawTextW(memDC, line.c_str(), static_cast<int>(line.size()), &rcT, DT_LEFT | DT_SINGLELINE | DT_NOPREFIX);
                            }
                            y += m.lineH;
                        }
                        if (nl == std::wstring::npos) break;
                        pos = nl + 1;
                    }
                    if (oldFont) ::SelectObject(memDC, oldFont);

                    // Paint subtle #464646 outer border directly in the off-screen buffer
                    RECT rcBorder{ 0, 0, cw, ch };
                    HBRUSH outerBr = ::CreateSolidBrush(BORDER_COLOR);
                    ::FrameRect(memDC, &rcBorder, outerBr);
                    ::DeleteObject(outerBr);

                    ::BitBlt(hdc, 0, 0, cw, ch, memDC, 0, 0, SRCCOPY);
                    ::SelectObject(memDC, oldBmp);
                    ::DeleteObject(memBmp);
                    ::DeleteDC(memDC);
                }
                ::EndPaint(hWnd, &ps);
                {
                    auto itOp = Detail::GetAutoPopTipStates().find(hWnd);
                    if (itOp != Detail::GetAutoPopTipStates().end() && itOp->second.opacityPct < 100)
                        Detail::ApplyStoredTooltipAlpha(hWnd, itOp->second.opacityPct);
                }
                return 0;
            }
        }
        LRESULT res = ::DefSubclassProc(hWnd, uMsg, wParam, lParam);
        // Re-enforce custom tooltip opacity whenever comctl32 shows, repositions, paints, or ticks fade timers
        if (uMsg == WM_SHOWWINDOW || uMsg == WM_WINDOWPOSCHANGED || uMsg == WM_PAINT || uMsg == WM_ERASEBKGND || uMsg == WM_TIMER || uMsg == WM_NCPAINT)
        {
            auto itOp = Detail::GetAutoPopTipStates().find(hWnd);
            if (itOp != Detail::GetAutoPopTipStates().end() && itOp->second.opacityPct < 100)
                Detail::ApplyStoredTooltipAlpha(hWnd, itOp->second.opacityPct);
        }
        if (uMsg == WM_NCPAINT || uMsg == WM_PAINT)
        {
            // Replace harsh white classic tooltip frame with subtle #464646 border matching dark mode UI
            if (HDC hdc = ::GetWindowDC(hWnd))
            {
                RECT rc{};
                ::GetWindowRect(hWnd, &rc);
                ::OffsetRect(&rc, -rc.left, -rc.top);
                HBRUSH outerBr = ::CreateSolidBrush(BORDER_COLOR);
                ::FrameRect(hdc, &rc, outerBr);
                ::DeleteObject(outerBr);
                ::InflateRect(&rc, -1, -1);
                HBRUSH innerBr = ::CreateSolidBrush(BG_COLOR);
                ::FrameRect(hdc, &rc, innerBr);
                ::DeleteObject(innerBr);
                ::ReleaseDC(hWnd, hdc);
            }
        }
        return res;
    }

    inline void ApplyToTooltip(HWND hTip, int autoPopMs = 30000, HWND hOwner = nullptr)
    {
        if (hTip == nullptr || !::IsWindow(hTip))
            return;
        AllowDarkModeForWnd(hTip);
        // Disable comctl32 tooltip fade/slide animations so custom LWA_ALPHA opacity is never overwritten back to 255
        LONG_PTR tipStyle = ::GetWindowLongPtrW(hTip, GWL_STYLE);
        if ((tipStyle & (TTS_NOFADE | TTS_NOANIMATE)) != (TTS_NOFADE | TTS_NOANIMATE))
            ::SetWindowLongPtrW(hTip, GWL_STYLE, tipStyle | TTS_NOFADE | TTS_NOANIMATE);
        // Disable visual styles so TTM_SETTIPBKCOLOR/TTM_SETTIPTEXTCOLOR are always honored across all Windows builds
        ::SetWindowTheme(hTip, L"", L"");
        ::SendMessageW(hTip, TTM_SETTIPBKCOLOR, static_cast<WPARAM>(BG_COLOR), 0);
        ::SendMessageW(hTip, TTM_SETTIPTEXTCOLOR, static_cast<WPARAM>(TEXT_COLOR), 0);
        ::SendMessageW(hTip, TTM_SETDELAYTIME, TTDT_AUTOPOP, static_cast<LPARAM>(autoPopMs));
        int dpi = static_cast<int>(::GetDpiForWindow(hTip));
        if (dpi <= 0) dpi = 96;
        RECT rcMargin{ ::MulDiv(10, dpi, 96), ::MulDiv(7, dpi, 96), ::MulDiv(14, dpi, 96), ::MulDiv(10, dpi, 96) };
        ::SendMessageW(hTip, TTM_SETMARGIN, 0, reinterpret_cast<LPARAM>(&rcMargin));
        {
            auto& st = Detail::GetAutoPopTipStates()[hTip];
            st.hOwner = hOwner ? hOwner : ::GetWindow(hTip, GW_OWNER);
            if (autoPopMs > 0 && autoPopMs < 30000)
            {
                st.timerArmed = false;
                st.mutedUntilLeave = false;
            }
            else
            {
                // Default readable wrapping width (2-3 lines) so tips stay inside their parent window
                ::SendMessageW(hTip, TTM_SETMAXTIPWIDTH, 0, static_cast<LPARAM>(::MulDiv(320, dpi, 96)));
            }
        }
        ::SetWindowSubclass(hTip, DarkTooltipSubclassProc, 0x77A1, static_cast<DWORD_PTR>(autoPopMs));
    }

    inline void SetTooltipOpacity(HWND hTip, int opacityPct)
    {
        if (hTip == nullptr || !::IsWindow(hTip))
            return;
        int clamped = (std::max)(10, (std::min)(100, opacityPct));
        auto& st = Detail::GetAutoPopTipStates()[hTip];
        st.opacityPct = clamped;
        LONG_PTR tipStyle = ::GetWindowLongPtrW(hTip, GWL_STYLE);
        if ((tipStyle & (TTS_NOFADE | TTS_NOANIMATE)) != (TTS_NOFADE | TTS_NOANIMATE))
            ::SetWindowLongPtrW(hTip, GWL_STYLE, tipStyle | TTS_NOFADE | TTS_NOANIMATE);
        Detail::ApplyStoredTooltipAlpha(hTip, clamped);
        if (::IsWindowVisible(hTip))
            ::RedrawWindow(hTip, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW | RDW_FRAME);
    }

    inline SIZE MeasurePopupMenuSize(HMENU hMenu, HWND hWnd)
    {
        SIZE out{ 240, 320 };
        if (hMenu == nullptr)
            return out;
        int dpi = (hWnd != nullptr && ::IsWindow(hWnd)) ? static_cast<int>(::GetDpiForWindow(hWnd)) : 96;
        if (dpi <= 0) dpi = 96;
        auto S = [dpi](int v) { return ::MulDiv(v, dpi, 96); };

        NONCLIENTMETRICSW ncm{ sizeof(ncm) };
        HFONT hMenuFont = nullptr;
        if (::SystemParametersInfoForDpi(SPI_GETNONCLIENTMETRICS, sizeof(ncm), &ncm, 0, static_cast<UINT>(dpi)))
            hMenuFont = ::CreateFontIndirectW(&ncm.lfMenuFont);

        HDC hdc = ::GetDC(hWnd);
        HGDIOBJ oldFont = (hdc && hMenuFont) ? ::SelectObject(hdc, hMenuFont) : nullptr;
        TEXTMETRICW tm{};
        if (hdc) ::GetTextMetricsW(hdc, &tm);
        int itemH = (std::max)(S(22), static_cast<int>(tm.tmHeight) + S(10));
        int sepH = S(9);
        int maxTextW = S(120);
        int totalH = S(8); // Top + bottom menu frame padding

        int cnt = ::GetMenuItemCount(hMenu);
        for (int i = 0; i < cnt; ++i)
        {
            MENUITEMINFOW mii{};
            mii.cbSize = sizeof(mii);
            mii.fMask = MIIM_FTYPE | MIIM_STRING | MIIM_SUBMENU;
            if (!::GetMenuItemInfoW(hMenu, static_cast<UINT>(i), TRUE, &mii))
                continue;
            if (mii.fType & MFT_SEPARATOR)
            {
                totalH += sepH;
                continue;
            }
            totalH += itemH;
            if (hdc && mii.cch > 0)
            {
                std::wstring text(mii.cch + 1, L'\0');
                mii.fMask = MIIM_STRING;
                mii.dwTypeData = &text[0];
                mii.cch = static_cast<UINT>(text.size());
                if (::GetMenuItemInfoW(hMenu, static_cast<UINT>(i), TRUE, &mii))
                {
                    RECT rc{};
                    ::DrawTextW(hdc, text.c_str(), -1, &rc, DT_CALCRECT | DT_SINGLELINE);
                    int w = static_cast<int>(rc.right - rc.left);
                    if (w > maxTextW) maxTextW = w;
                }
            }
        }

        if (oldFont && hdc) ::SelectObject(hdc, oldFont);
        if (hdc) ::ReleaseDC(hWnd, hdc);
        if (hMenuFont) ::DeleteObject(hMenuFont);

        // Account for left icon gutter, text padding, submenu chevron, and frame border
        out.cx = (std::max)(S(180), (std::min)(S(560), maxTextW + S(76)));
        out.cy = (std::max)(S(40), totalH);
        return out;
    }

    inline HBRUSH HandleCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
    {
        if (pDC == nullptr)
            return nullptr;

        bool isEnabled = (pWnd == nullptr) || (pWnd->IsWindowEnabled() != FALSE);
        COLORREF textCol = isEnabled ? TEXT_COLOR : DISABLED_TEXT;

        if (nCtlColor == CTLCOLOR_EDIT || nCtlColor == CTLCOLOR_LISTBOX)
        {
            pDC->SetTextColor(textCol);
            pDC->SetBkColor(CTRL_BG_COLOR);
            return GetCtrlBrush();
        }
        if (nCtlColor == CTLCOLOR_DLG)
        {
            pDC->SetBkColor(BG_COLOR);
            return GetBgBrush();
        }
        if (nCtlColor == CTLCOLOR_BTN)
        {
            pDC->SetTextColor(textCol);
            pDC->SetBkColor(BG_COLOR);
            pDC->SetBkMode(OPAQUE);
            return GetBgBrush();
        }
        if (nCtlColor == CTLCOLOR_STATIC)
        {
            if (pWnd != nullptr)
            {
                wchar_t cls[64]{};
                ::GetClassNameW(pWnd->GetSafeHwnd(), cls, _countof(cls));
                if (_wcsicmp(cls, L"Edit") == 0)
                {
                    pDC->SetTextColor(textCol);
                    pDC->SetBkColor(CTRL_BG_COLOR);
                    return GetCtrlBrush();
                }
            }
            pDC->SetTextColor(textCol);
            pDC->SetBkColor(BG_COLOR);
            pDC->SetBkMode(OPAQUE);
            return GetBgBrush();
        }
        return nullptr;
    }

    namespace Detail
    {
        struct MsgBoxState
        {
            LPCWSTR text = L"";
            HICON icon = nullptr;
            bool ownIcon = false;
            HFONT font = nullptr;
            int iconSize = 32;
            int pad = 16;
            int footerH = 52;
            int result = 0;
            int defaultResult = IDOK;
            int cancelResult = IDCANCEL;
            bool done = false;
            bool dlgWasFg = false;
            bool* pDontAsk = nullptr;
            HWND hChk = nullptr;
            HWND hEdit = nullptr;
            RECT rcIcon{};
            RECT rcFooter{};
            RECT rcDivider{};
            HBRUSH bgBrush = nullptr;
            HBRUSH footerBrush = nullptr;
            HBRUSH borderBrush = nullptr;
        };

        inline void CopyTextToClipboard(HWND hWnd, LPCWSTR text)
        {
            if (!text || !::OpenClipboard(hWnd))
                return;
            ::EmptyClipboard();
            size_t len = (wcslen(text) + 1) * sizeof(wchar_t);
            if (HGLOBAL hMem = ::GlobalAlloc(GMEM_MOVEABLE, len))
            {
                if (void* ptr = ::GlobalLock(hMem))
                {
                    memcpy(ptr, text, len);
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

        inline LRESULT CALLBACK MsgBoxWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
        {
            MsgBoxState* st = reinterpret_cast<MsgBoxState*>(::GetWindowLongPtrW(hWnd, GWLP_USERDATA));
            switch (msg)
            {
            case WM_CREATE:
            {
                auto* cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
                st = reinterpret_cast<MsgBoxState*>(cs->lpCreateParams);
                ::SetWindowLongPtrW(hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(st));
                ApplyDarkTitleBar(hWnd);
                return 0;
            }
            case WM_ERASEBKGND:
                if (st)
                {
                    HDC hdc = reinterpret_cast<HDC>(wParam);
                    RECT rc{};
                    ::GetClientRect(hWnd, &rc);
                    ::FillRect(hdc, &rc, st->bgBrush);
                    ::FillRect(hdc, &st->rcFooter, st->footerBrush);
                    ::FillRect(hdc, &st->rcDivider, st->borderBrush);
                    return 1;
                }
                break;
            case WM_PAINT:
                if (st)
                {
                    PAINTSTRUCT ps{};
                    HDC hdc = ::BeginPaint(hWnd, &ps);
                    if (st->icon)
                        ::DrawIconEx(hdc, st->rcIcon.left, st->rcIcon.top, st->icon, st->iconSize, st->iconSize, 0, nullptr, DI_NORMAL);
                    ::EndPaint(hWnd, &ps);
                    return 0;
                }
                break;
            case WM_CTLCOLORSTATIC:
            case WM_CTLCOLORBTN:
                if (st)
                {
                    HDC hdc = reinterpret_cast<HDC>(wParam);
                    HWND hCtrl = reinterpret_cast<HWND>(lParam);
                    ::SetTextColor(hdc, TEXT_COLOR);
                    bool inFooter = (hCtrl == st->hChk);
                    ::SetBkColor(hdc, inFooter ? HEADER_BG_COLOR : BG_COLOR);
                    ::SetBkMode(hdc, TRANSPARENT);
                    return reinterpret_cast<LRESULT>(inFooter ? st->footerBrush : st->bgBrush);
                }
                break;
            case WM_CTLCOLOREDIT:
                if (st)
                {
                    HDC hdc = reinterpret_cast<HDC>(wParam);
                    ::SetTextColor(hdc, TEXT_COLOR);
                    ::SetBkColor(hdc, BG_COLOR);
                    return reinterpret_cast<LRESULT>(st->bgBrush);
                }
                break;
            case WM_COMMAND:
                if (st && HIWORD(wParam) == BN_CLICKED)
                {
                    int id = LOWORD(wParam);
                    if (id == IDOK || id == IDCANCEL || id == IDYES || id == IDNO)
                    {
                        if (st->hChk && st->pDontAsk)
                            *st->pDontAsk = (::SendMessageW(st->hChk, BM_GETCHECK, 0, 0) == BST_CHECKED);
                        st->result = id;
                        st->dlgWasFg = (::GetForegroundWindow() == hWnd);
                        st->done = true;
                        ::DestroyWindow(hWnd);
                        return 0;
                    }
                }
                break;
            case WM_CLOSE:
                if (st)
                {
                    if (st->hChk && st->pDontAsk)
                        *st->pDontAsk = (::SendMessageW(st->hChk, BM_GETCHECK, 0, 0) == BST_CHECKED);
                    st->result = st->cancelResult;
                    st->dlgWasFg = (::GetForegroundWindow() == hWnd);
                    st->done = true;
                    ::DestroyWindow(hWnd);
                    return 0;
                }
                break;
            case WM_DESTROY:
                if (st)
                    st->done = true;
                break;
            }
            return ::DefWindowProcW(hWnd, msg, wParam, lParam);
        }
    }

    inline int ShowMessageBox(
        HWND hParent,
        LPCWSTR text,
        LPCWSTR caption = L"MetricsMonitor",
        UINT type = MB_OK,
        bool* pDontAsk = nullptr,
        LPCWSTR dontAskText = L"Don't show this again",
        LPCWSTR okText = L"OK",
        LPCWSTR cancelText = L"Cancel",
        LPCWSTR yesText = L"Yes",
        LPCWSTR noText = L"No")
    {
        if (text == nullptr)
            text = L"";
        if (caption == nullptr || caption[0] == L'\0')
            caption = L"MetricsMonitor";

        static const wchar_t* kCls = L"TM_DarkMessageBoxWnd";
        static bool s_registered = false;
        if (!s_registered)
        {
            WNDCLASSEXW wc{};
            wc.cbSize = sizeof(wc);
            wc.lpfnWndProc = Detail::MsgBoxWndProc;
            wc.hInstance = ::GetModuleHandleW(nullptr);
            wc.hCursor = ::LoadCursorW(nullptr, IDC_ARROW);
            wc.lpszClassName = kCls;
            wc.hbrBackground = nullptr;
            ::RegisterClassExW(&wc);
            s_registered = true;
        }

        // Normalize CRLF for Edit control
        std::wstring normText;
        normText.reserve(wcslen(text) + 16);
        for (const wchar_t* p = text; *p; ++p)
        {
            if (*p == L'\r')
            {
                normText.push_back(L'\r');
                if (*(p + 1) == L'\n')
                {
                    normText.push_back(L'\n');
                    ++p;
                }
                else
                {
                    normText.push_back(L'\n');
                }
            }
            else if (*p == L'\n')
            {
                normText += L"\r\n";
            }
            else
            {
                normText.push_back(*p);
            }
        }

        HWND hRootOwner = (hParent && ::IsWindow(hParent)) ? ::GetAncestor(hParent, GA_ROOT) : nullptr;
        bool hasVisibleOwner = (hRootOwner && ::IsWindow(hRootOwner) && ::IsWindowVisible(hRootOwner) && !::IsIconic(hRootOwner));

        // Avoid stacking duplicate confirmation dialogs on the same owner window while keeping the owner movable/unlocked
        thread_local std::map<HWND, HWND> s_activeByOwner;
        if (hRootOwner != nullptr)
        {
            auto it = s_activeByOwner.find(hRootOwner);
            if (it != s_activeByOwner.end())
            {
                if (::IsWindow(it->second))
                {
                    ::ShowWindow(it->second, SW_RESTORE);
                    ::SetForegroundWindow(it->second);
                    switch (type & MB_TYPEMASK)
                    {
                    case MB_YESNO: return IDNO;
                    case MB_OKCANCEL:
                    case MB_YESNOCANCEL: return IDCANCEL;
                    default: return IDOK;
                    }
                }
                s_activeByOwner.erase(it);
            }
        }

        UINT dpi = 96;
        HWND hDpiWnd = hRootOwner ? hRootOwner : ::GetActiveWindow();
        HMONITOR hMon = ::MonitorFromWindow(hDpiWnd, MONITOR_DEFAULTTONEAREST);
        if (hDpiWnd && ::IsWindow(hDpiWnd))
        {
            if (HMODULE user32 = ::GetModuleHandleW(L"user32.dll"))
            {
                using GetDpiForWindowFn = UINT(WINAPI*)(HWND);
                if (auto fn = reinterpret_cast<GetDpiForWindowFn>(::GetProcAddress(user32, "GetDpiForWindow")))
                {
                    UINT d = fn(hDpiWnd);
                    if (d >= 96) dpi = d;
                }
            }
        }
        auto S = [dpi](int px) -> int { return ::MulDiv(px, static_cast<int>(dpi), 96); };

        Detail::MsgBoxState st{};
        st.text = normText.c_str();
        st.iconSize = S(32);
        st.pad = S(18);
        st.footerH = S(50);
        st.pDontAsk = pDontAsk;
        st.bgBrush = GetBgBrush();
        st.footerBrush = GetHeaderBrush();
        st.borderBrush = ::CreateSolidBrush(BORDER_COLOR);

        // Pick icon
        LPCWSTR iconId = nullptr;
        switch (type & MB_ICONMASK)
        {
        case MB_ICONINFORMATION: iconId = IDI_INFORMATION; break;
        case MB_ICONWARNING:     iconId = IDI_WARNING;     break;
        case MB_ICONERROR:       iconId = IDI_ERROR;       break;
        case MB_ICONQUESTION:    iconId = IDI_QUESTION;    break;
        default: break;
        }
        if (iconId != nullptr)
        {
            if (SUCCEEDED(::LoadIconWithScaleDown(nullptr, iconId, st.iconSize, st.iconSize, &st.icon)))
                st.ownIcon = true;
            else
                st.icon = ::LoadIconW(nullptr, iconId);
        }

        // Create UI font
        LOGFONTW lf{};
        lf.lfHeight = -S(12);
        lf.lfWeight = FW_NORMAL;
        lf.lfQuality = CLEARTYPE_QUALITY;
        wcscpy_s(lf.lfFaceName, L"Segoe UI");
        st.font = ::CreateFontIndirectW(&lf);

        // Determine buttons
        struct BtnDef { int id; LPCWSTR label; };
        BtnDef btns[3]{};
        int btnCount = 0;
        switch (type & MB_TYPEMASK)
        {
        case MB_OKCANCEL:
            btns[btnCount++] = { IDOK, okText };
            btns[btnCount++] = { IDCANCEL, cancelText };
            st.defaultResult = IDOK;
            st.cancelResult = IDCANCEL;
            break;
        case MB_YESNO:
            btns[btnCount++] = { IDYES, yesText };
            btns[btnCount++] = { IDNO, noText };
            st.defaultResult = IDYES;
            st.cancelResult = IDNO;
            break;
        case MB_YESNOCANCEL:
            btns[btnCount++] = { IDYES, yesText };
            btns[btnCount++] = { IDNO, noText };
            btns[btnCount++] = { IDCANCEL, cancelText };
            st.defaultResult = IDYES;
            st.cancelResult = IDCANCEL;
            break;
        default:
            btns[btnCount++] = { IDOK, okText };
            st.defaultResult = IDOK;
            st.cancelResult = IDOK;
            break;
        }
        st.result = st.cancelResult;

        // Measure message dimensions
        MONITORINFO mi{ sizeof(mi) };
        ::GetMonitorInfoW(hMon, &mi);
        int workW = mi.rcWork.right - mi.rcWork.left;
        int workH = mi.rcWork.bottom - mi.rcWork.top;

        int maxTextW = (std::min)(S(460), (std::max)(S(260), workW - S(160)));
        HDC screenDC = ::GetDC(nullptr);
        HFONT oldFont = static_cast<HFONT>(::SelectObject(screenDC, st.font));
        RECT rcCalc{ 0, 0, maxTextW, 0 };
        ::DrawTextW(screenDC, normText.c_str(), -1, &rcCalc, DT_CALCRECT | DT_WORDBREAK | DT_NOPREFIX);
        ::SelectObject(screenDC, oldFont);
        ::ReleaseDC(nullptr, screenDC);

        int textW = (std::min)(maxTextW, (std::max)(S(180), static_cast<int>(rcCalc.right - rcCalc.left) + S(12)));
        int maxTextH = (std::min)(S(420), (std::max)(S(120), workH - S(200)));
        bool needVScroll = (rcCalc.bottom - rcCalc.top) > maxTextH;
        int textH = needVScroll ? maxTextH : (std::max)(st.icon ? st.iconSize : S(24), static_cast<int>(rcCalc.bottom - rcCalc.top) + S(8));
        if (needVScroll) textW += S(22);

        int btnW = S(84);
        int btnH = S(28);
        int btnGap = S(8);
        int btnsTotalW = btnCount * btnW + (btnCount - 1) * btnGap;
        int chkReserve = (pDontAsk != nullptr) ? S(190) : 0;

        int leftOffset = st.pad + (st.icon ? (st.iconSize + S(14)) : 0);
        int clientW = (std::max)(leftOffset + textW + st.pad, st.pad + chkReserve + btnsTotalW + st.pad);
        clientW = (std::max)(clientW, S(340));
        int bodyH = st.pad + textH + st.pad;
        int clientH = bodyH + st.footerH;

        DWORD style = WS_POPUP | WS_CAPTION | WS_SYSMENU;
        RECT rcWnd{ 0, 0, clientW, clientH };
        ::AdjustWindowRectEx(&rcWnd, style, FALSE, WS_EX_DLGMODALFRAME);
        int winW = rcWnd.right - rcWnd.left;
        int winH = rcWnd.bottom - rcWnd.top;

        // Center on top-level owner window (or active monitor work area)
        int posX = mi.rcWork.left + (workW - winW) / 2;
        int posY = mi.rcWork.top + (workH - winH) / 2;
        if (hasVisibleOwner)
        {
            RECT rcP{};
            ::GetWindowRect(hRootOwner, &rcP);
            posX = rcP.left + ((rcP.right - rcP.left) - winW) / 2;
            posY = rcP.top + ((rcP.bottom - rcP.top) - winH) / 2;
            if (posX < mi.rcWork.left) posX = mi.rcWork.left;
            if (posY < mi.rcWork.top) posY = mi.rcWork.top;
            if (posX + winW > mi.rcWork.right) posX = mi.rcWork.right - winW;
            if (posY + winH > mi.rcWork.bottom) posY = mi.rcWork.bottom - winH;
        }

        st.rcIcon = { st.pad, st.pad, st.pad + st.iconSize, st.pad + st.iconSize };
        st.rcDivider = { 0, bodyH, clientW, bodyH + 1 };
        st.rcFooter = { 0, bodyH + 1, clientW, clientH };

        bool ownerTopMost = hasVisibleOwner && ((::GetWindowLongW(hRootOwner, GWL_EXSTYLE) & WS_EX_TOPMOST) != 0);
        DWORD exStyle = WS_EX_DLGMODALFRAME;
        if (!hasVisibleOwner || ownerTopMost || (type & (MB_TOPMOST | MB_SYSTEMMODAL)))
            exStyle |= WS_EX_TOPMOST;

        HWND hDlg = ::CreateWindowExW(
            exStyle,
            kCls, caption, style,
            posX, posY, winW, winH,
            hasVisibleOwner ? hRootOwner : nullptr, nullptr, ::GetModuleHandleW(nullptr), &st);
        if (!hDlg)
        {
            if (st.ownIcon && st.icon) ::DestroyIcon(st.icon);
            if (st.font) ::DeleteObject(st.font);
            if (st.borderBrush) ::DeleteObject(st.borderBrush);
            return ::MessageBoxW(hParent, text, caption, type);
        }

        int editW = clientW - leftOffset - st.pad;
        DWORD editStyle = WS_CHILD | WS_VISIBLE | ES_LEFT | ES_MULTILINE | ES_READONLY | ES_AUTOVSCROLL | (needVScroll ? WS_VSCROLL : 0);
        int editY = st.pad + ((st.icon && !needVScroll && textH <= st.iconSize) ? (st.iconSize - static_cast<int>(rcCalc.bottom - rcCalc.top)) / 2 : 0);
        if (editY < st.pad) editY = st.pad;
        st.hEdit = ::CreateWindowExW(
            0, L"EDIT", normText.c_str(), editStyle,
            leftOffset, editY, editW, (std::max)(textH, bodyH - editY - st.pad / 2),
            hDlg, reinterpret_cast<HMENU>(static_cast<INT_PTR>(1001)), ::GetModuleHandleW(nullptr), nullptr);
        ::SendMessageW(st.hEdit, WM_SETFONT, reinterpret_cast<WPARAM>(st.font), FALSE);
        AllowDarkModeForWnd(st.hEdit);
        ::SetWindowTheme(st.hEdit, L"DarkMode_Explorer", nullptr);

        int btnY = bodyH + (st.footerH - btnH) / 2;
        int bx = clientW - st.pad - btnsTotalW;
        HWND hDefBtn = nullptr;
        for (int i = 0; i < btnCount; ++i)
        {
            DWORD bs = WS_CHILD | WS_VISIBLE | WS_TABSTOP | ((btns[i].id == st.defaultResult) ? BS_DEFPUSHBUTTON : BS_PUSHBUTTON);
            HWND hBtn = ::CreateWindowExW(
                0, L"BUTTON", btns[i].label, bs,
                bx, btnY, btnW, btnH,
                hDlg, reinterpret_cast<HMENU>(static_cast<INT_PTR>(btns[i].id)), ::GetModuleHandleW(nullptr), nullptr);
            ::SendMessageW(hBtn, WM_SETFONT, reinterpret_cast<WPARAM>(st.font), FALSE);
            AllowDarkModeForWnd(hBtn);
            ::SetWindowTheme(hBtn, L"DarkMode_Explorer", nullptr);
            if (btns[i].id == st.defaultResult) hDefBtn = hBtn;
            bx += btnW + btnGap;
        }

        if (pDontAsk != nullptr)
        {
            st.hChk = ::CreateWindowExW(
                0, L"BUTTON", dontAskText ? dontAskText : L"Don't show this again",
                WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_AUTOCHECKBOX,
                st.pad, btnY + (btnH - S(20)) / 2, clientW - btnsTotalW - st.pad * 3, S(20),
                hDlg, reinterpret_cast<HMENU>(static_cast<INT_PTR>(1002)), ::GetModuleHandleW(nullptr), nullptr);
            ::SendMessageW(st.hChk, WM_SETFONT, reinterpret_cast<WPARAM>(st.font), FALSE);
            ::SetWindowTheme(st.hChk, L"", L"");
            ::SetWindowSubclass(st.hChk, DarkToggleButtonSubclassProc, 3, static_cast<DWORD_PTR>(HEADER_BG_COLOR));
        }

        if ((type & MB_ICONMASK) == MB_ICONWARNING)
            ::MessageBeep(MB_ICONWARNING);
        else if ((type & MB_ICONMASK) == MB_ICONERROR)
            ::MessageBeep(MB_ICONHAND);
        else if ((type & MB_ICONMASK) == MB_ICONINFORMATION)
            ::MessageBeep(MB_ICONASTERISK);

        if (hRootOwner != nullptr)
            s_activeByOwner[hRootOwner] = hDlg;

        // Keep owner and all sibling windows unlocked and movable while the notice dialog is open
        ::ShowWindow(hDlg, SW_SHOW);
        ::UpdateWindow(hDlg);
        if (hDefBtn) ::SetFocus(hDefBtn);

        MSG msg{};
        BOOL gmRet = 0;
        while (!st.done && (gmRet = ::GetMessageW(&msg, nullptr, 0, 0)) > 0)
        {
            bool inMsgBox = (msg.hwnd == hDlg || (::IsWindow(hDlg) && ::IsChild(hDlg, msg.hwnd)));
            if (inMsgBox && msg.message == WM_KEYDOWN)
            {
                if (msg.wParam == VK_ESCAPE)
                {
                    ::PostMessageW(hDlg, WM_CLOSE, 0, 0);
                    continue;
                }
                if (msg.wParam == VK_RETURN)
                {
                    HWND hFocus = ::GetFocus();
                    if (hFocus)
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
                                continue;
                            }
                        }
                    }
                    int focusId = hFocus ? ::GetDlgCtrlID(hFocus) : 0;
                    int sendId = (focusId == IDOK || focusId == IDCANCEL || focusId == IDYES || focusId == IDNO) ? focusId : st.defaultResult;
                    ::PostMessageW(hDlg, WM_COMMAND, MAKEWPARAM(sendId, BN_CLICKED), 0);
                    continue;
                }
                if (msg.wParam == 'C' && (::GetKeyState(VK_CONTROL) & 0x8000))
                {
                    DWORD selStart = 0, selEnd = 0;
                    if (st.hEdit) ::SendMessageW(st.hEdit, EM_GETSEL, reinterpret_cast<WPARAM>(&selStart), reinterpret_cast<LPARAM>(&selEnd));
                    if (selStart == selEnd)
                    {
                        Detail::CopyTextToClipboard(hDlg, normText.c_str());
                        continue;
                    }
                }
            }
            if (!(inMsgBox && ::IsDialogMessageW(hDlg, &msg)))
            {
                ::TranslateMessage(&msg);
                ::DispatchMessageW(&msg);
            }
        }
        if (gmRet == 0)
            ::PostQuitMessage(static_cast<int>(msg.wParam));

        if (hRootOwner != nullptr)
        {
            auto it = s_activeByOwner.find(hRootOwner);
            if (it != s_activeByOwner.end() && it->second == hDlg)
                s_activeByOwner.erase(it);
        }
        if (st.dlgWasFg && hRootOwner && ::IsWindow(hRootOwner))
            ::SetForegroundWindow(hRootOwner);
        if (st.ownIcon && st.icon) ::DestroyIcon(st.icon);
        if (st.font) ::DeleteObject(st.font);
        if (st.borderBrush) ::DeleteObject(st.borderBrush);
        return st.result;
    }

    namespace LicenseWndDetail
    {
        struct State
        {
            HWND hInfo = nullptr;
            HWND hEdit = nullptr;
            HWND hOk = nullptr;
            HFONT hFont = nullptr;
            HFONT hMonoFont = nullptr;
            HBRUSH bgBrush = nullptr;
            HBRUSH editBrush = nullptr;
            HBRUSH footerBrush = nullptr;
            int pad = 16;
            int footerH = 48;
            int infoH = 22;
            RECT rcDivider{};
            RECT rcFooter{};
        };

        inline HWND& ActiveHwnd()
        {
            static HWND s_hWnd = nullptr;
            return s_hWnd;
        }

        inline void Layout(HWND hWnd, State* st)
        {
            if (!st) return;
            RECT rc{};
            ::GetClientRect(hWnd, &rc);
            int w = rc.right - rc.left;
            int h = rc.bottom - rc.top;
            if (w <= 0 || h <= 0) return;

            int dpi = static_cast<int>(::GetDpiForWindow(hWnd));
            if (dpi <= 0) dpi = 96;
            auto S = [dpi](int px) { return ::MulDiv(px, dpi, 96); };
            int pad = S(16);
            int footerH = S(48);
            int infoH = st->infoH;
            int bodyTop = pad + infoH + S(8);
            int footerTop = (std::max)(bodyTop + S(40), h - footerH);
            int editW = (std::max)(S(120), w - pad * 2);
            int editH = (std::max)(S(40), footerTop - S(12) - bodyTop);

            st->rcDivider = { 0, footerTop - 1, w, footerTop };
            st->rcFooter = { 0, footerTop, w, h };

            if (st->hInfo) ::MoveWindow(st->hInfo, pad, pad, editW, infoH, TRUE);
            if (st->hEdit) ::MoveWindow(st->hEdit, pad, bodyTop, editW, editH, TRUE);
            if (st->hOk)
            {
                int btnW = S(88);
                int btnH = S(28);
                ::MoveWindow(st->hOk, w - pad - btnW, footerTop + (footerH - btnH) / 2, btnW, btnH, TRUE);
            }
        }

        inline LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
        {
            State* st = reinterpret_cast<State*>(::GetWindowLongPtrW(hWnd, GWLP_USERDATA));
            switch (msg)
            {
            case WM_CREATE:
            {
                auto* cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
                st = reinterpret_cast<State*>(cs->lpCreateParams);
                ::SetWindowLongPtrW(hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(st));
                ApplyDarkTitleBar(hWnd);
                return 0;
            }
            case WM_SIZE:
                Layout(hWnd, st);
                ::InvalidateRect(hWnd, nullptr, TRUE);
                return 0;
            case WM_GETMINMAXINFO:
            {
                auto* mmi = reinterpret_cast<MINMAXINFO*>(lParam);
                int dpi = static_cast<int>(::GetDpiForWindow(hWnd));
                if (dpi <= 0) dpi = 96;
                mmi->ptMinTrackSize.x = ::MulDiv(460, dpi, 96);
                mmi->ptMinTrackSize.y = ::MulDiv(320, dpi, 96);
                return 0;
            }
            case WM_ERASEBKGND:
                if (st)
                {
                    HDC hdc = reinterpret_cast<HDC>(wParam);
                    RECT rc{};
                    ::GetClientRect(hWnd, &rc);
                    ::FillRect(hdc, &rc, st->bgBrush);
                    ::FillRect(hdc, &st->rcFooter, st->footerBrush);
                    HBRUSH divBr = ::CreateSolidBrush(BORDER_COLOR);
                    ::FillRect(hdc, &st->rcDivider, divBr);
                    ::DeleteObject(divBr);
                    return 1;
                }
                break;
            case WM_CTLCOLORSTATIC:
                if (st)
                {
                    HDC hdc = reinterpret_cast<HDC>(wParam);
                    HWND hCtrl = reinterpret_cast<HWND>(lParam);
                    if (hCtrl == st->hEdit)
                    {
                        ::SetTextColor(hdc, TEXT_COLOR);
                        ::SetBkColor(hdc, RGB(24, 24, 24));
                        return reinterpret_cast<LRESULT>(st->editBrush);
                    }
                    ::SetTextColor(hdc, RGB(205, 210, 220));
                    ::SetBkColor(hdc, BG_COLOR);
                    ::SetBkMode(hdc, OPAQUE);
                    return reinterpret_cast<LRESULT>(st->bgBrush);
                }
                break;
            case WM_CTLCOLOREDIT:
                if (st)
                {
                    HDC hdc = reinterpret_cast<HDC>(wParam);
                    ::SetTextColor(hdc, TEXT_COLOR);
                    ::SetBkColor(hdc, RGB(24, 24, 24));
                    return reinterpret_cast<LRESULT>(st->editBrush);
                }
                break;
            case WM_COMMAND:
                if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
                {
                    ::DestroyWindow(hWnd);
                    return 0;
                }
                break;
            case WM_KEYDOWN:
                if (wParam == VK_ESCAPE || wParam == VK_RETURN)
                {
                    ::DestroyWindow(hWnd);
                    return 0;
                }
                break;
            case WM_CLOSE:
                ::DestroyWindow(hWnd);
                return 0;
            case WM_NCDESTROY:
                if (ActiveHwnd() == hWnd)
                    ActiveHwnd() = nullptr;
                if (st)
                {
                    if (st->hFont) ::DeleteObject(st->hFont);
                    if (st->hMonoFont) ::DeleteObject(st->hMonoFont);
                    if (st->editBrush) ::DeleteObject(st->editBrush);
                    delete st;
                }
                break;
            }
            return ::DefWindowProcW(hWnd, msg, wParam, lParam);
        }
    }

    inline void OpenUrlAsync(const std::wstring& url)
    {
        if (url.empty())
            return;
        if (url.compare(0, 8, L"https://") != 0 && url.compare(0, 7, L"http://") != 0)
            return;
        std::thread([url]() {
            HRESULT hr = ::CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
            ::ShellExecuteW(nullptr, L"open", url.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
            if (SUCCEEDED(hr))
                ::CoUninitialize();
        }).detach();
    }

    inline void OpenLicenseWindow(LPCWSTR title, LPCWSTR info, LPCWSTR body, LPCWSTR okLabel = L"OK")
    {
        HWND hExisting = LicenseWndDetail::ActiveHwnd();
        if (hExisting && ::IsWindow(hExisting))
        {
            ::ShowWindow(hExisting, SW_RESTORE);
            ::SetForegroundWindow(hExisting);
            return;
        }

        static const wchar_t* kCls = L"MetricsMonitorDarkLicenseWnd";
        static bool s_reg = false;
        if (!s_reg)
        {
            WNDCLASSEXW wc{};
            wc.cbSize = sizeof(wc);
            wc.lpfnWndProc = LicenseWndDetail::WndProc;
            wc.hInstance = ::GetModuleHandleW(nullptr);
            wc.hCursor = ::LoadCursorW(nullptr, IDC_ARROW);
            wc.hIcon = CreateMonochromeMenuIcon(1, 32);
            wc.hIconSm = CreateMonochromeMenuIcon(1, 16);
            wc.lpszClassName = kCls;
            wc.hbrBackground = nullptr;
            ::RegisterClassExW(&wc);
            s_reg = true;
        }

        std::wstring normBody;
        if (body)
        {
            normBody.reserve(wcslen(body) + 64);
            for (const wchar_t* p = body; *p; ++p)
            {
                if (*p == L'\r')
                {
                    normBody += L"\r\n";
                    if (*(p + 1) == L'\n') ++p;
                }
                else if (*p == L'\n')
                {
                    normBody += L"\r\n";
                }
                else
                {
                    normBody.push_back(*p);
                }
            }
        }

        HMONITOR hMon = ::MonitorFromWindow(::GetActiveWindow(), MONITOR_DEFAULTTONEAREST);
        MONITORINFO mi{ sizeof(mi) };
        ::GetMonitorInfoW(hMon, &mi);
        UINT dpi = 96;
        if (HWND hAct = ::GetActiveWindow())
        {
            UINT d = ::GetDpiForWindow(hAct);
            if (d >= 96) dpi = d;
        }
        auto S = [dpi](int px) { return ::MulDiv(px, static_cast<int>(dpi), 96); };
        int winW = (std::min)(S(660), static_cast<int>((mi.rcWork.right - mi.rcWork.left) * 85 / 100));
        int winH = (std::min)(S(500), static_cast<int>((mi.rcWork.bottom - mi.rcWork.top) * 85 / 100));
        int posX = mi.rcWork.left + ((mi.rcWork.right - mi.rcWork.left) - winW) / 2;
        int posY = mi.rcWork.top + ((mi.rcWork.bottom - mi.rcWork.top) - winH) / 2;

        auto* st = new LicenseWndDetail::State();
        st->bgBrush = GetBgBrush();
        st->footerBrush = GetHeaderBrush();
        st->editBrush = ::CreateSolidBrush(RGB(24, 24, 24));
        st->hFont = ::CreateFontW(-S(12), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
            DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
        st->hMonoFont = ::CreateFontW(-S(12), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
            FIXED_PITCH | FF_MODERN, L"Consolas");

        // Measure subtitle height accurately
        st->infoH = S(22);
        if (info && info[0])
        {
            if (HDC hdc = ::GetDC(nullptr))
            {
                HGDIOBJ oldF = ::SelectObject(hdc, st->hFont);
                RECT rcM{ 0, 0, (std::max)(S(200), winW - S(48)), 0 };
                ::DrawTextW(hdc, info, -1, &rcM, DT_CALCRECT | DT_WORDBREAK | DT_NOPREFIX);
                st->infoH = (std::max)(S(20), static_cast<int>(rcM.bottom - rcM.top) + S(2));
                if (oldF) ::SelectObject(hdc, oldF);
                ::ReleaseDC(nullptr, hdc);
            }
        }

        HWND hWnd = ::CreateWindowExW(
            0, kCls, (title && title[0]) ? title : L"License",
            WS_OVERLAPPEDWINDOW,
            posX, posY, winW, winH,
            nullptr, nullptr, ::GetModuleHandleW(nullptr), st);
        if (!hWnd)
        {
            ::DeleteObject(st->hFont);
            ::DeleteObject(st->hMonoFont);
            ::DeleteObject(st->editBrush);
            delete st;
            return;
        }
        LicenseWndDetail::ActiveHwnd() = hWnd;

        st->hInfo = ::CreateWindowExW(0, L"STATIC", info ? info : L"",
            WS_CHILD | WS_VISIBLE | SS_LEFT | SS_NOPREFIX,
            0, 0, 100, 20, hWnd, nullptr, ::GetModuleHandleW(nullptr), nullptr);
        ::SendMessageW(st->hInfo, WM_SETFONT, reinterpret_cast<WPARAM>(st->hFont), FALSE);

        st->hEdit = ::CreateWindowExW(0, L"EDIT", normBody.c_str(),
            WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_VSCROLL | ES_LEFT | ES_MULTILINE | ES_READONLY | ES_AUTOVSCROLL,
            0, 0, 100, 100, hWnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(101)), ::GetModuleHandleW(nullptr), nullptr);
        ::SendMessageW(st->hEdit, WM_SETFONT, reinterpret_cast<WPARAM>(st->hMonoFont ? st->hMonoFont : st->hFont), FALSE);
        AllowDarkModeForWnd(st->hEdit);
        ::SetWindowTheme(st->hEdit, L"DarkMode_Explorer", nullptr);
        ::SendMessageW(st->hEdit, EM_SETMARGINS, EC_LEFTMARGIN | EC_RIGHTMARGIN, MAKELPARAM(S(10), S(10)));

        st->hOk = ::CreateWindowExW(0, L"BUTTON", (okLabel && okLabel[0]) ? okLabel : L"OK",
            WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_DEFPUSHBUTTON,
            0, 0, 88, 28, hWnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(IDOK)), ::GetModuleHandleW(nullptr), nullptr);
        ::SendMessageW(st->hOk, WM_SETFONT, reinterpret_cast<WPARAM>(st->hFont), FALSE);
        AllowDarkModeForWnd(st->hOk);
        ::SetWindowTheme(st->hOk, L"DarkMode_Explorer", nullptr);

        LicenseWndDetail::Layout(hWnd, st);
        ::SendMessageW(st->hEdit, EM_SETSEL, 0, 0);
        ::ShowWindow(hWnd, SW_SHOW);
        ::UpdateWindow(hWnd);
        ::SetFocus(st->hOk);
    }
}
