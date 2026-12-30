#pragma once
#include "stdafx.h"
#include "MetricsMonitor.h"
#include "SkinManager.h"
#include "DarkModeHelper.h"
#include "LocalizedExtras.h"
#include <algorithm>
#include <cstdio>
#include <functional>
#include <string>
#include <dwmapi.h>

// Native Win32 dark modeless popup matching CSkinAutoAdaptSettingDlg for choosing two skins
// and their seamless linked 24-hour active ranges (Slot 1: from -> to, Slot 2: from -> to).
namespace SkinScheduleSettingDlg
{
    constexpr UINT IDC_SS_SKIN1   = 0x7C01;
    constexpr UINT IDC_SS_FROM1   = 0x7C02;
    constexpr UINT IDC_SS_TO1     = 0x7C03;
    constexpr UINT IDC_SS_SKIN2   = 0x7C04;
    constexpr UINT IDC_SS_FROM2   = 0x7C05;
    constexpr UINT IDC_SS_TO2     = 0x7C06;
    constexpr UINT IDC_SS_CLOSE   = 0x7C07;

    struct State
    {
        HWND hWnd{ nullptr };
        HWND hAnchor{ nullptr };
        HWND hLblSkin1{ nullptr };
        HWND hCmbSkin1{ nullptr };
        HWND hLblFrom1{ nullptr };
        HWND hCmbFrom1{ nullptr };
        HWND hLblTo1{ nullptr };
        HWND hCmbTo1{ nullptr };
        HWND hLblSkin2{ nullptr };
        HWND hCmbSkin2{ nullptr };
        HWND hLblFrom2{ nullptr };
        HWND hCmbFrom2{ nullptr };
        HWND hLblTo2{ nullptr };
        HWND hCmbTo2{ nullptr };
        HWND hLblTip{ nullptr };
        HWND hBtnClose{ nullptr };
        HFONT hFont{ nullptr };
        int dpi{ 96 };
        bool syncing{ false };
        std::function<void()> onChanged;
    };

    inline State& GetState()
    {
        static State s;
        return s;
    }

    inline int Sc(const State& st, int v) { return ::MulDiv(v, st.dpi > 0 ? st.dpi : 96, 96); }

    inline void PopulateHalfHours(HWND hCmb)
    {
        if (!hCmb) return;
        ::SendMessageW(hCmb, CB_RESETCONTENT, 0, 0);
        wchar_t buf[16]{};
        for (int h = 0; h < 24; ++h)
        {
            for (int m = 0; m < 60; m += 30)
            {
                swprintf_s(buf, L"%02d:%02d", h, m);
                ::SendMessageW(hCmb, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(buf));
            }
        }
    }

    inline int TimeToIdx(int h, int m)
    {
        return (std::max)(0, (std::min)(47, h * 2 + (m >= 30 ? 1 : 0)));
    }

    inline void IdxToTime(int idx, int& h, int& m)
    {
        idx = (std::max)(0, (std::min)(47, idx));
        h = idx / 2;
        m = (idx % 2) ? 30 : 0;
    }

    inline int MeasureW(HDC hdc, HFONT hf, const wchar_t* s)
    {
        if (!hdc || !s || !s[0]) return 0;
        HGDIOBJ of = hf ? ::SelectObject(hdc, hf) : nullptr;
        RECT rc{};
        ::DrawTextW(hdc, s, -1, &rc, DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX);
        if (of) ::SelectObject(hdc, of);
        return rc.right - rc.left;
    }

    inline void SyncCombosFromConfig(State& st)
    {
        st.syncing = true;
        int idx1 = CSkinManager::Instance().FindSkinIndex(theApp.m_cfg_data.skin_schedule_dark_skin);
        int idx2 = CSkinManager::Instance().FindSkinIndex(theApp.m_cfg_data.skin_schedule_light_skin);
        ::SendMessageW(st.hCmbSkin1, CB_SETCURSEL, idx1, 0);
        ::SendMessageW(st.hCmbSkin2, CB_SETCURSEL, idx2, 0);

        int t1 = TimeToIdx(theApp.m_cfg_data.skin_schedule_dark_hour, theApp.m_cfg_data.skin_schedule_dark_min);
        int t2 = TimeToIdx(theApp.m_cfg_data.skin_schedule_light_hour, theApp.m_cfg_data.skin_schedule_light_min);
        ::SendMessageW(st.hCmbFrom1, CB_SETCURSEL, t1, 0);
        ::SendMessageW(st.hCmbTo1, CB_SETCURSEL, t2, 0);
        ::SendMessageW(st.hCmbFrom2, CB_SETCURSEL, t2, 0);
        ::SendMessageW(st.hCmbTo2, CB_SETCURSEL, t1, 0);
        st.syncing = false;
    }

    inline void ApplyLayoutAndCenter(State& st, bool centerOnAnchor)
    {
        if (!st.hWnd || !::IsWindow(st.hWnd))
            return;
        auto tx = LocalizedExtras::GetSkinScheduleTexts();
        int padX = Sc(st, 16);
        int padY = Sc(st, 16);
        int rowGap = Sc(st, 12);
        int colGap = Sc(st, 8);
        int comboH = Sc(st, 24);
        int lblH = Sc(st, 20);
        int btnH = Sc(st, 26);

        int lblSkinW = Sc(st, 56);
        int lblFromW = Sc(st, 28);
        int lblToW = Sc(st, 28);
        int skinCmbW = Sc(st, 155);
        int timeCmbW = Sc(st, 72);
        int btnW = Sc(st, 84);
        int titleMinW = Sc(st, 300);

        if (HDC hdc = ::GetDC(st.hWnd))
        {
            lblSkinW = (std::max)(MeasureW(hdc, st.hFont, tx.lbl_skin1), MeasureW(hdc, st.hFont, tx.lbl_skin2)) + Sc(st, 6);
            lblFromW = MeasureW(hdc, st.hFont, tx.lbl_from) + Sc(st, 6);
            lblToW = MeasureW(hdc, st.hFont, tx.lbl_to) + Sc(st, 6);
            for (const auto& s : CSkinManager::Instance().GetSkinNames())
                skinCmbW = (std::max)(skinCmbW, MeasureW(hdc, st.hFont, s.c_str()) + Sc(st, 36));
            btnW = (std::max)(Sc(st, 84), MeasureW(hdc, st.hFont, tx.btn_close) + Sc(st, 28));
            titleMinW = MeasureW(hdc, st.hFont, tx.dlg_title) + Sc(st, 96);
            ::ReleaseDC(st.hWnd, hdc);
        }

        int rowW = padX * 2 + lblSkinW + colGap + skinCmbW + Sc(st, 14) + lblFromW + Sc(st, 4) + timeCmbW + Sc(st, 10) + lblToW + Sc(st, 4) + timeCmbW;
        int clientW = (std::max)(rowW, titleMinW);

        int tipW = clientW - padX * 2;
        int tipH = Sc(st, 24);
        if (HDC hdc = ::GetDC(st.hWnd))
        {
            HGDIOBJ of = st.hFont ? ::SelectObject(hdc, st.hFont) : nullptr;
            RECT rcT{ 0, 0, (std::max)(120, tipW), 0 };
            ::DrawTextW(hdc, tx.tip_schedule, -1, &rcT, DT_CALCRECT | DT_WORDBREAK | DT_NOPREFIX);
            tipH = (std::max)(Sc(st, 20), static_cast<int>(rcT.bottom - rcT.top) + Sc(st, 4));
            if (of) ::SelectObject(hdc, of);
            ::ReleaseDC(st.hWnd, hdc);
        }

        int y1 = padY;
        int y2 = y1 + comboH + rowGap;
        int yTip = y2 + comboH + Sc(st, 12);
        int yBtn = yTip + tipH + Sc(st, 12);
        int clientH = yBtn + btnH + padY;

        DWORD style = static_cast<DWORD>(::GetWindowLongPtrW(st.hWnd, GWL_STYLE));
        RECT rcW{ 0, 0, clientW, clientH };
        ::AdjustWindowRectEx(&rcW, style, FALSE, 0);
        int winW = rcW.right - rcW.left;
        int winH = rcW.bottom - rcW.top;

        if (centerOnAnchor)
        {
            HWND hRef = (st.hAnchor && ::IsWindow(st.hAnchor)) ? st.hAnchor : nullptr;
            HMONITOR hMon = ::MonitorFromWindow(hRef ? hRef : st.hWnd, MONITOR_DEFAULTTONEAREST);
            MONITORINFO mi{ sizeof(mi) };
            int posX = 220, posY = 180;
            if (hMon && ::GetMonitorInfoW(hMon, &mi))
            {
                posX = mi.rcWork.left + (mi.rcWork.right - mi.rcWork.left - winW) / 2;
                posY = mi.rcWork.top + (mi.rcWork.bottom - mi.rcWork.top - winH) / 2;
            }
            if (hRef)
            {
                RECT rcA{};
                if (::GetWindowRect(hRef, &rcA))
                {
                    posX = rcA.left + ((rcA.right - rcA.left) - winW) / 2;
                    posY = rcA.top + ((rcA.bottom - rcA.top) - winH) / 2;
                }
            }
            if (hMon && ::GetMonitorInfoW(hMon, &mi))
            {
                if (posX + winW > mi.rcWork.right - 8) posX = mi.rcWork.right - 8 - winW;
                if (posY + winH > mi.rcWork.bottom - 8) posY = mi.rcWork.bottom - 8 - winH;
                if (posX < mi.rcWork.left + 8) posX = mi.rcWork.left + 8;
                if (posY < mi.rcWork.top + 8) posY = mi.rcWork.top + 8;
            }
            ::SetWindowPos(st.hWnd, nullptr, posX, posY, winW, winH, SWP_NOZORDER | SWP_NOACTIVATE);
        }
        else
        {
            ::SetWindowPos(st.hWnd, nullptr, 0, 0, winW, winH, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
        }

        auto placeRow = [&](int y, HWND hLblS, HWND hCmbS, HWND hLblF, HWND hCmbF, HWND hLblT, HWND hCmbT) {
            int x = padX;
            ::SetWindowPos(hLblS, nullptr, x, y + (comboH - lblH) / 2, lblSkinW, lblH, SWP_NOZORDER | SWP_NOACTIVATE);
            x += lblSkinW + colGap;
            ::SetWindowPos(hCmbS, nullptr, x, y, skinCmbW, Sc(st, 220), SWP_NOZORDER | SWP_NOACTIVATE);
            ::SendMessageW(hCmbS, CB_SETDROPPEDWIDTH, static_cast<WPARAM>(skinCmbW), 0);
            x += skinCmbW + Sc(st, 14);
            ::SetWindowPos(hLblF, nullptr, x, y + (comboH - lblH) / 2, lblFromW, lblH, SWP_NOZORDER | SWP_NOACTIVATE);
            x += lblFromW + Sc(st, 4);
            ::SetWindowPos(hCmbF, nullptr, x, y, timeCmbW, Sc(st, 220), SWP_NOZORDER | SWP_NOACTIVATE);
            x += timeCmbW + Sc(st, 10);
            ::SetWindowPos(hLblT, nullptr, x, y + (comboH - lblH) / 2, lblToW, lblH, SWP_NOZORDER | SWP_NOACTIVATE);
            x += lblToW + Sc(st, 4);
            ::SetWindowPos(hCmbT, nullptr, x, y, timeCmbW, Sc(st, 220), SWP_NOZORDER | SWP_NOACTIVATE);
        };
        placeRow(y1, st.hLblSkin1, st.hCmbSkin1, st.hLblFrom1, st.hCmbFrom1, st.hLblTo1, st.hCmbTo1);
        placeRow(y2, st.hLblSkin2, st.hCmbSkin2, st.hLblFrom2, st.hCmbFrom2, st.hLblTo2, st.hCmbTo2);

        ::SetWindowPos(st.hLblTip, nullptr, padX, yTip, tipW, tipH, SWP_NOZORDER | SWP_NOACTIVATE);
        ::SetWindowPos(st.hBtnClose, nullptr, clientW - padX - btnW, yBtn, btnW, btnH, SWP_NOZORDER | SWP_NOACTIVATE);
        ::InvalidateRect(st.hWnd, nullptr, TRUE);
    }

    inline void CommitControlChange(State& st, UINT id)
    {
        if (st.syncing) return;
        const auto& skins = CSkinManager::Instance().GetSkinNames();
        if (id == IDC_SS_SKIN1)
        {
            int s = static_cast<int>(::SendMessageW(st.hCmbSkin1, CB_GETCURSEL, 0, 0));
            if (s >= 0 && s < static_cast<int>(skins.size()))
                theApp.m_cfg_data.skin_schedule_dark_skin = skins[s];
        }
        else if (id == IDC_SS_SKIN2)
        {
            int s = static_cast<int>(::SendMessageW(st.hCmbSkin2, CB_GETCURSEL, 0, 0));
            if (s >= 0 && s < static_cast<int>(skins.size()))
                theApp.m_cfg_data.skin_schedule_light_skin = skins[s];
        }
        else if (id == IDC_SS_FROM1 || id == IDC_SS_TO2)
        {
            int idx = static_cast<int>(::SendMessageW(id == IDC_SS_FROM1 ? st.hCmbFrom1 : st.hCmbTo2, CB_GETCURSEL, 0, 0));
            IdxToTime(idx, theApp.m_cfg_data.skin_schedule_dark_hour, theApp.m_cfg_data.skin_schedule_dark_min);
            st.syncing = true;
            ::SendMessageW(st.hCmbFrom1, CB_SETCURSEL, idx, 0);
            ::SendMessageW(st.hCmbTo2, CB_SETCURSEL, idx, 0);
            st.syncing = false;
        }
        else if (id == IDC_SS_TO1 || id == IDC_SS_FROM2)
        {
            int idx = static_cast<int>(::SendMessageW(id == IDC_SS_TO1 ? st.hCmbTo1 : st.hCmbFrom2, CB_GETCURSEL, 0, 0));
            IdxToTime(idx, theApp.m_cfg_data.skin_schedule_light_hour, theApp.m_cfg_data.skin_schedule_light_min);
            st.syncing = true;
            ::SendMessageW(st.hCmbTo1, CB_SETCURSEL, idx, 0);
            ::SendMessageW(st.hCmbFrom2, CB_SETCURSEL, idx, 0);
            st.syncing = false;
        }
        theApp.SaveConfig();
        if (st.onChanged)
            st.onChanged();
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
        case WM_CTLCOLORSTATIC:
        {
            HDC hdc = reinterpret_cast<HDC>(wParam);
            HWND hc = reinterpret_cast<HWND>(lParam);
            ::SetTextColor(hdc, (hc == st.hLblTip) ? DarkMode::ACCENT_COLOR : DarkMode::TEXT_COLOR);
            ::SetBkColor(hdc, DarkMode::BG_COLOR);
            return reinterpret_cast<LRESULT>(DarkMode::GetBgBrush());
        }
        case WM_CTLCOLORBTN:
        {
            HDC hdc = reinterpret_cast<HDC>(wParam);
            ::SetTextColor(hdc, DarkMode::TEXT_COLOR);
            ::SetBkColor(hdc, DarkMode::BG_COLOR);
            return reinterpret_cast<LRESULT>(DarkMode::GetBgBrush());
        }
        case WM_CTLCOLORLISTBOX:
        case WM_CTLCOLOREDIT:
        {
            HDC hdc = reinterpret_cast<HDC>(wParam);
            ::SetTextColor(hdc, DarkMode::TEXT_COLOR);
            ::SetBkColor(hdc, DarkMode::CTRL_BG_COLOR);
            return reinterpret_cast<LRESULT>(DarkMode::GetCtrlBrush());
        }
        case WM_COMMAND:
        {
            UINT id = LOWORD(wParam);
            UINT code = HIWORD(wParam);
            if ((id == IDC_SS_CLOSE || id == IDCANCEL) && code == BN_CLICKED)
            {
                ::DestroyWindow(hWnd);
                return 0;
            }
            if (code == CBN_SELCHANGE && id >= IDC_SS_SKIN1 && id <= IDC_SS_TO2)
            {
                CommitControlChange(st, id);
                return 0;
            }
            break;
        }
        case WM_KEYDOWN:
            if (wParam == VK_ESCAPE) { ::DestroyWindow(hWnd); return 0; }
            break;
        case WM_CLOSE:
            ::DestroyWindow(hWnd);
            return 0;
        case WM_DESTROY:
            if (st.hFont) { ::DeleteObject(st.hFont); st.hFont = nullptr; }
            st.hWnd = nullptr;
            st.hAnchor = nullptr;
            st.hLblSkin1 = st.hCmbSkin1 = st.hLblFrom1 = st.hCmbFrom1 = st.hLblTo1 = st.hCmbTo1 = nullptr;
            st.hLblSkin2 = st.hCmbSkin2 = st.hLblFrom2 = st.hCmbFrom2 = st.hLblTo2 = st.hCmbTo2 = nullptr;
            st.hLblTip = st.hBtnClose = nullptr;
            st.onChanged = nullptr;
            return 0;
        }
        return ::DefWindowProcW(hWnd, msg, wParam, lParam);
    }

    inline void CloseIfOpen()
    {
        State& st = GetState();
        if (st.hWnd && ::IsWindow(st.hWnd))
            ::DestroyWindow(st.hWnd);
    }

    inline void RefreshLanguageIfOpen()
    {
        State& st = GetState();
        if (!st.hWnd || !::IsWindow(st.hWnd))
            return;
        auto tx = LocalizedExtras::GetSkinScheduleTexts();
        ::SetWindowTextW(st.hWnd, tx.dlg_title);
        if (st.hLblSkin1) ::SetWindowTextW(st.hLblSkin1, tx.lbl_skin1);
        if (st.hLblSkin2) ::SetWindowTextW(st.hLblSkin2, tx.lbl_skin2);
        if (st.hLblFrom1) ::SetWindowTextW(st.hLblFrom1, tx.lbl_from);
        if (st.hLblFrom2) ::SetWindowTextW(st.hLblFrom2, tx.lbl_from);
        if (st.hLblTo1)   ::SetWindowTextW(st.hLblTo1, tx.lbl_to);
        if (st.hLblTo2)   ::SetWindowTextW(st.hLblTo2, tx.lbl_to);
        if (st.hLblTip)   ::SetWindowTextW(st.hLblTip, tx.tip_schedule);
        if (st.hBtnClose) ::SetWindowTextW(st.hBtnClose, tx.btn_close);
        ApplyLayoutAndCenter(st, false);
    }

    inline void OpenOrFocus(HWND hAnchor, std::function<void()> onChanged)
    {
        State& st = GetState();
        if (st.hWnd && ::IsWindow(st.hWnd))
        {
            st.hAnchor = hAnchor;
            st.onChanged = std::move(onChanged);
            SyncCombosFromConfig(st);
            ::ShowWindow(st.hWnd, SW_RESTORE);
            ::SetForegroundWindow(st.hWnd);
            return;
        }

        static const wchar_t* kCls = L"MetricsMonitorSkinScheduleDlg";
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

        st.dpi = (hAnchor && ::IsWindow(hAnchor)) ? static_cast<int>(::GetDpiForWindow(hAnchor)) : theApp.DPI(96);
        if (st.dpi <= 0) st.dpi = 96;
        st.hAnchor = hAnchor;
        st.onChanged = std::move(onChanged);
        st.hFont = ::CreateFontW(-::MulDiv(9, st.dpi, 72), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
            DEFAULT_PITCH | FF_SWISS, L"Segoe UI");

        auto tx = LocalizedExtras::GetSkinScheduleTexts();
        DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_CLIPCHILDREN;
        st.hWnd = ::CreateWindowExW(0, kCls, tx.dlg_title, style,
            220, 180, Sc(st, 520), Sc(st, 180),
            (hAnchor && ::IsWindow(hAnchor)) ? hAnchor : nullptr,
            nullptr, ::GetModuleHandleW(nullptr), nullptr);
        if (!st.hWnd) return;

        DarkMode::AllowDarkModeForWnd(st.hWnd);
        DarkMode::ApplyDarkTitleBar(st.hWnd);
        DWORD roundPref = 2; // DWMWCP_ROUND
        ::DwmSetWindowAttribute(st.hWnd, 33, &roundPref, sizeof(roundPref));

        HINSTANCE hInst = ::GetModuleHandleW(nullptr);
        auto mkLbl = [&](const wchar_t* text, UINT align = SS_LEFT) {
            HWND h = ::CreateWindowExW(0, L"STATIC", text, WS_CHILD | WS_VISIBLE | align | SS_CENTERIMAGE,
                0, 0, 40, 20, st.hWnd, nullptr, hInst, nullptr);
            if (st.hFont) ::SendMessageW(h, WM_SETFONT, reinterpret_cast<WPARAM>(st.hFont), FALSE);
            return h;
        };
        auto mkCmb = [&](UINT id) {
            HWND h = ::CreateWindowExW(0, L"COMBOBOX", L"", WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_VSCROLL | CBS_DROPDOWNLIST,
                0, 0, 80, 180, st.hWnd, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(id)), hInst, nullptr);
            if (st.hFont) ::SendMessageW(h, WM_SETFONT, reinterpret_cast<WPARAM>(st.hFont), FALSE);
            DarkMode::ApplyToControl(h);
            return h;
        };

        st.hLblSkin1 = mkLbl(tx.lbl_skin1);
        st.hCmbSkin1 = mkCmb(IDC_SS_SKIN1);
        st.hLblFrom1 = mkLbl(tx.lbl_from);
        st.hCmbFrom1 = mkCmb(IDC_SS_FROM1);
        st.hLblTo1   = mkLbl(tx.lbl_to);
        st.hCmbTo1   = mkCmb(IDC_SS_TO1);

        st.hLblSkin2 = mkLbl(tx.lbl_skin2);
        st.hCmbSkin2 = mkCmb(IDC_SS_SKIN2);
        st.hLblFrom2 = mkLbl(tx.lbl_from);
        st.hCmbFrom2 = mkCmb(IDC_SS_FROM2);
        st.hLblTo2   = mkLbl(tx.lbl_to);
        st.hCmbTo2   = mkCmb(IDC_SS_TO2);

        st.hLblTip = ::CreateWindowExW(0, L"STATIC", tx.tip_schedule, WS_CHILD | WS_VISIBLE | SS_CENTER,
            0, 0, 200, 20, st.hWnd, nullptr, hInst, nullptr);
        if (st.hFont) ::SendMessageW(st.hLblTip, WM_SETFONT, reinterpret_cast<WPARAM>(st.hFont), FALSE);

        st.hBtnClose = ::CreateWindowExW(0, L"BUTTON", tx.btn_close, WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
            0, 0, 84, 26, st.hWnd, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(IDC_SS_CLOSE)), hInst, nullptr);
        if (st.hFont) ::SendMessageW(st.hBtnClose, WM_SETFONT, reinterpret_cast<WPARAM>(st.hFont), FALSE);
        DarkMode::ApplyToControl(st.hBtnClose);

        for (const auto& name : CSkinManager::Instance().GetSkinNames())
        {
            ::SendMessageW(st.hCmbSkin1, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(name.c_str()));
            ::SendMessageW(st.hCmbSkin2, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(name.c_str()));
        }
        PopulateHalfHours(st.hCmbFrom1);
        PopulateHalfHours(st.hCmbTo1);
        PopulateHalfHours(st.hCmbFrom2);
        PopulateHalfHours(st.hCmbTo2);
        SyncCombosFromConfig(st);

        ApplyLayoutAndCenter(st, true);
        if (st.hAnchor && ::IsWindow(st.hAnchor))
            ::EnableWindow(st.hAnchor, TRUE);
        ::ShowWindow(st.hWnd, SW_SHOW);
        ::UpdateWindow(st.hWnd);
    }
}
