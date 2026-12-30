#pragma once
#include "stdafx.h"
#include "DarkModeHelper.h"
#include "LocalizedExtras.h"
#include "MetricsMonitor.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cwctype>
#include <functional>
#include <string>
#include <vector>
#include <windowsx.h>
#include <dwmapi.h>

namespace DarkColorDlg
{
    constexpr UINT IDC_DC_HEX = 0x7B01;
    constexpr UINT IDC_DC_H   = 0x7B02;
    constexpr UINT IDC_DC_S   = 0x7B03;
    constexpr UINT IDC_DC_L   = 0x7B04;
    constexpr UINT IDC_DC_R   = 0x7B05;
    constexpr UINT IDC_DC_G   = 0x7B06;
    constexpr UINT IDC_DC_B   = 0x7B07;
    constexpr UINT_PTR TIMER_DC_COMP_PULSE = 0x7B21;

    struct HexCell
    {
        float cx{};
        float cy{};
        float r{};
        COLORREF clr{};
    };

    enum class HitZone
    {
        None,
        TabStandard,
        TabCustom,
        BtnClose,
        BtnSelect,
        SwatchCurrent,
        Spectrum,
        LumBar,
        HexCell
    };

    struct State
    {
        HWND hWnd{ nullptr };
        HWND hOwner{ nullptr };
        RECT lastOwnerRect{};
        bool hasLastOwnerRect{ false };
        HWND hEdHex{ nullptr };
        HWND hEdH{ nullptr };
        HWND hEdS{ nullptr };
        HWND hEdL{ nullptr };
        HWND hEdR{ nullptr };
        HWND hEdG{ nullptr };
        HWND hEdB{ nullptr };
        HFONT hFont{ nullptr };
        HFONT hBoldFont{ nullptr };
        HFONT hSmallFont{ nullptr };
        HBRUSH hEditBrush{ nullptr };
        HBITMAP hSpecBmp{ nullptr };
        int specBmpW{ 0 };
        int specBmpH{ 0 };

        COLORREF origColor{ RGB(255, 255, 255) };
        COLORREF curColor{ RGB(255, 255, 255) };
        COLORREF previewColor{ RGB(255, 255, 255) };
        COLORREF preDropColor{ RGB(255, 255, 255) };
        COLORREF companionColor{ CLR_INVALID };
        int compHexIdx{ -1 };
        int compPulseTicks{ 0 };
        bool compPulseOn{ false };
        std::wstring targetKey;
        bool hoverPreviewActive{ false };
        bool trackingLeave{ false };
        double hue{ 0.0 }; // 0..360
        double sat{ 0.0 }; // 0..1
        double lum{ 1.0 }; // 0..1

        int activeTab{ 0 }; // 0 = Standard, 1 = Custom
        bool updatingEdits{ false };
        bool draggingSpec{ false };
        bool draggingLum{ false };
        bool eyedropper{ false };
        HitZone hoverZone{ HitZone::None };
        int hoverHex{ -1 };

        int dpi{ 96 };
        int minWinW{ 460 };
        int minWinH{ 410 };
        int tipBarH{ 40 };
        int sideW{ 118 };
        int lblW{ 62 };
        RECT rcTab0{}, rcTab1{};
        RECT rcCard{};
        RECT rcSpec{}, rcLum{};
        RECT rcBtnClose{}, rcBtnSelect{};
        RECT rcSwatchNew{}, rcSwatchCur{};
        RECT rcHexBox{};
        RECT rcTipBar{};
        RECT rcEditBoxes[6]{}; // H, S, L, R, G, B
        RECT rcEditLabels[6]{};
        std::vector<HexCell> hexCells;

        std::function<void(COLORREF)> onOk;
        std::function<void()> onClose;
        std::function<void(COLORREF)> onPreview;
    };

    inline State& GetState()
    {
        static State s;
        return s;
    }

    inline int Sc(const State& st, int px) { return ::MulDiv(px, st.dpi > 0 ? st.dpi : 96, 96); }

    inline COLORREF HsvToRgb(double h, double s, double v)
    {
        while (h < 0.0) h += 360.0;
        while (h >= 360.0) h -= 360.0;
        s = (std::max)(0.0, (std::min)(1.0, s));
        v = (std::max)(0.0, (std::min)(1.0, v));
        double c = v * s;
        double x = c * (1.0 - std::fabs(std::fmod(h / 60.0, 2.0) - 1.0));
        double m = v - c;
        double r = 0, g = 0, b = 0;
        if (h < 60) { r = c; g = x; }
        else if (h < 120) { r = x; g = c; }
        else if (h < 180) { g = c; b = x; }
        else if (h < 240) { g = x; b = c; }
        else if (h < 300) { r = x; b = c; }
        else { r = c; b = x; }
        return RGB(
            static_cast<BYTE>(std::lround((r + m) * 255.0)),
            static_cast<BYTE>(std::lround((g + m) * 255.0)),
            static_cast<BYTE>(std::lround((b + m) * 255.0)));
    }

    inline double Hue2Rgb(double p, double q, double t)
    {
        if (t < 0.0) t += 1.0;
        if (t > 1.0) t -= 1.0;
        if (t < 1.0 / 6.0) return p + (q - p) * 6.0 * t;
        if (t < 1.0 / 2.0) return q;
        if (t < 2.0 / 3.0) return p + (q - p) * (2.0 / 3.0 - t) * 6.0;
        return p;
    }

    inline COLORREF HslToRgb(double hDeg, double s, double l)
    {
        double h = std::fmod(hDeg, 360.0);
        if (h < 0.0) h += 360.0;
        h /= 360.0;
        s = (std::max)(0.0, (std::min)(1.0, s));
        l = (std::max)(0.0, (std::min)(1.0, l));
        double r, g, b;
        if (s < 1e-6)
        {
            r = g = b = l;
        }
        else
        {
            double q = (l < 0.5) ? (l * (1.0 + s)) : (l + s - l * s);
            double p = 2.0 * l - q;
            r = Hue2Rgb(p, q, h + 1.0 / 3.0);
            g = Hue2Rgb(p, q, h);
            b = Hue2Rgb(p, q, h - 1.0 / 3.0);
        }
        return RGB(
            static_cast<BYTE>(std::lround(r * 255.0)),
            static_cast<BYTE>(std::lround(g * 255.0)),
            static_cast<BYTE>(std::lround(b * 255.0)));
    }

    inline void RgbToHsl(COLORREF rgb, double& hDeg, double& s, double& l)
    {
        double r = GetRValue(rgb) / 255.0;
        double g = GetGValue(rgb) / 255.0;
        double b = GetBValue(rgb) / 255.0;
        double mx = (std::max)({ r, g, b });
        double mn = (std::min)({ r, g, b });
        l = (mx + mn) * 0.5;
        if (mx - mn < 1e-6)
        {
            s = 0.0;
            // Keep existing hue if achromatic
        }
        else
        {
            double d = mx - mn;
            s = (l > 0.5) ? (d / (2.0 - mx - mn)) : (d / (mx + mn));
            if (mx == r) hDeg = (g - b) / d + (g < b ? 6.0 : 0.0);
            else if (mx == g) hDeg = (b - r) / d + 2.0;
            else hDeg = (r - g) / d + 4.0;
            hDeg *= 60.0;
        }
    }

    inline void BuildHexPalette(State& st)
    {
        st.hexCells.clear();
        const float cardW = static_cast<float>(st.rcCard.right - st.rcCard.left);
        const float hexR = static_cast<float>(Sc(st, 9)) * 0.96f;
        const float stepX = hexR * 1.7320508f; // sqrt(3) * r (pointy-top)
        const float stepY = hexR * 1.5f;
        const float centerX = static_cast<float>(st.rcCard.left) + cardW * 0.5f;
        const float centerY = static_cast<float>(st.rcCard.top) + static_cast<float>(Sc(st, 128));

        constexpr int kRings = 6;
        for (int q = -kRings; q <= kRings; ++q)
        {
            for (int r = -kRings; r <= kRings; ++r)
            {
                int s = -q - r;
                int dist = (std::max)({ std::abs(q), std::abs(r), std::abs(s) });
                if (dist > kRings) continue;
                float px = centerX + stepX * (static_cast<float>(q) + static_cast<float>(r) * 0.5f);
                float py = centerY + stepY * static_cast<float>(r);
                COLORREF clr = RGB(255, 255, 255);
                if (dist > 0)
                {
                    double ang = std::atan2(std::sqrt(3.0) * (r + q * 0.5), 1.5 * q) * (180.0 / 3.14159265358979323846);
                    // Rotate so blue sits near top-left, red near right, green near bottom just like classic Office honeycomb
                    double h = std::fmod(ang + 360.0, 360.0);
                    double sat = 1.0, val = 1.0;
                    if (dist <= 4) { sat = dist / 4.0; val = 1.0; }
                    else if (dist == 5) { sat = 1.0; val = 0.82; }
                    else { sat = 1.0; val = 0.58; }
                    clr = HsvToRgb(h, sat, val);
                }
                st.hexCells.push_back({ px, py, hexR - 0.35f, clr });
            }
        }

        // Grayscale strip underneath: pure white hex + 14 staggered grays + pure black hex
        const float grayR = static_cast<float>(Sc(st, 10));
        const float gStepX = grayR * 1.7320508f;
        const float gBaseY = centerY + static_cast<float>(kRings + 1.8f) * stepY + static_cast<float>(Sc(st, 12));
        const float bigR = static_cast<float>(Sc(st, 19));
        const float rowCenter = centerX - static_cast<float>(Sc(st, 1));
        const float stripTotalW = 7.0f * gStepX + bigR * 2.1f + gStepX * 1.8f;
        const float leftStart = rowCenter - stripTotalW * 0.5f;

        st.hexCells.push_back({ leftStart + bigR * 0.65f, gBaseY + grayR * 0.72f, bigR * 0.76f, RGB(255, 255, 255) });
        const float midStart = leftStart + bigR * 2.0f + grayR * 0.9f;
        const BYTE grays[14] = { 238, 221, 204, 187, 170, 153, 136, 119, 102, 85, 68, 51, 34, 20 };
        for (int i = 0; i < 7; ++i)
        {
            BYTE vTop = grays[i * 2];
            BYTE vBot = grays[i * 2 + 1];
            float xTop = midStart + i * gStepX;
            float xBot = xTop + gStepX * 0.5f;
            st.hexCells.push_back({ xTop, gBaseY, grayR - 0.35f, RGB(vTop, vTop, vTop) });
            st.hexCells.push_back({ xBot, gBaseY + grayR * 1.5f, grayR - 0.35f, RGB(vBot, vBot, vBot) });
        }
        st.hexCells.push_back({ midStart + 7.5f * gStepX + bigR * 0.75f, gBaseY + grayR * 0.72f, bigR * 0.76f, RGB(0, 0, 0) });
    }

    inline void EnsureSpectrumBitmap(State& st)
    {
        int w = st.rcSpec.right - st.rcSpec.left;
        int h = st.rcSpec.bottom - st.rcSpec.top;
        if (w <= 0 || h <= 0) return;
        if (st.hSpecBmp && st.specBmpW == w && st.specBmpH == h) return;
        if (st.hSpecBmp) { ::DeleteObject(st.hSpecBmp); st.hSpecBmp = nullptr; }

        BITMAPINFO bi{};
        bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bi.bmiHeader.biWidth = w;
        bi.bmiHeader.biHeight = -h; // top-down
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;
        bi.bmiHeader.biCompression = BI_RGB;
        void* bits = nullptr;
        st.hSpecBmp = ::CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
        if (!st.hSpecBmp || !bits) return;
        st.specBmpW = w;
        st.specBmpH = h;
        DWORD* px = static_cast<DWORD*>(bits);
        for (int y = 0; y < h; ++y)
        {
            double s = 1.0 - (h > 1 ? static_cast<double>(y) / (h - 1) : 0.0);
            for (int x = 0; x < w; ++x)
            {
                double hDeg = (w > 1 ? static_cast<double>(x) / (w - 1) : 0.0) * 360.0;
                COLORREF c = HslToRgb(hDeg, s, 0.5);
                px[y * w + x] = (static_cast<DWORD>(GetRValue(c)) << 16) |
                                (static_cast<DWORD>(GetGValue(c)) << 8) |
                                static_cast<DWORD>(GetBValue(c));
            }
        }
    }

    inline void SyncEditsFromColor(State& st)
    {
        if (!st.hWnd || !::IsWindow(st.hWnd)) return;
        st.updatingEdits = true;
        wchar_t buf[32]{};
        swprintf_s(buf, L"#%02X%02X%02X", GetRValue(st.curColor), GetGValue(st.curColor), GetBValue(st.curColor));
        if (st.hEdHex) ::SetWindowTextW(st.hEdHex, buf);
        swprintf_s(buf, L"%d", (std::max)(0, (std::min)(359, static_cast<int>(std::lround(st.hue)) % 360)));
        if (st.hEdH) ::SetWindowTextW(st.hEdH, buf);
        swprintf_s(buf, L"%d", (std::max)(0, (std::min)(100, static_cast<int>(std::lround(st.sat * 100.0)))));
        if (st.hEdS) ::SetWindowTextW(st.hEdS, buf);
        swprintf_s(buf, L"%d", (std::max)(0, (std::min)(100, static_cast<int>(std::lround(st.lum * 100.0)))));
        if (st.hEdL) ::SetWindowTextW(st.hEdL, buf);
        swprintf_s(buf, L"%d", static_cast<int>(GetRValue(st.curColor)));
        if (st.hEdR) ::SetWindowTextW(st.hEdR, buf);
        swprintf_s(buf, L"%d", static_cast<int>(GetGValue(st.curColor)));
        if (st.hEdG) ::SetWindowTextW(st.hEdG, buf);
        swprintf_s(buf, L"%d", static_cast<int>(GetBValue(st.curColor)));
        if (st.hEdB) ::SetWindowTextW(st.hEdB, buf);
        st.updatingEdits = false;
    }

    inline void EmitPreview(State& st, COLORREF c)
    {
        if (st.hoverPreviewActive && st.previewColor == c)
            return;
        st.hoverPreviewActive = true;
        st.previewColor = c;
        if (st.onPreview)
            st.onPreview(c);
    }

    inline void RevertPreviewToCur(State& st)
    {
        if (!st.hoverPreviewActive && st.previewColor == st.curColor)
            return;
        st.hoverPreviewActive = false;
        st.previewColor = st.curColor;
        if (st.onPreview)
            st.onPreview(st.curColor);
    }

    inline void ApplyCommitted(State& st, COLORREF c)
    {
        if (st.onOk)
            st.onOk(c);
    }

    inline void SetColorRgb(State& st, COLORREF c, bool syncEdits = true, bool emitPreview = false, bool commitNow = false)
    {
        st.curColor = c;
        st.previewColor = c;
        st.hoverPreviewActive = false;
        RgbToHsl(c, st.hue, st.sat, st.lum);
        if (syncEdits) SyncEditsFromColor(st);
        if (commitNow) ApplyCommitted(st, c);
        else if (emitPreview && st.onPreview) st.onPreview(c);
        if (st.hWnd && ::IsWindow(st.hWnd)) ::InvalidateRect(st.hWnd, nullptr, FALSE);
    }

    inline void ApplyTabVisibility(State& st)
    {
        int showCustom = (st.activeTab == 1) ? SW_SHOW : SW_HIDE;
        HWND customEdits[] = { st.hEdH, st.hEdS, st.hEdL, st.hEdR, st.hEdG, st.hEdB };
        for (HWND h : customEdits)
        {
            if (h && ::IsWindow(h))
            {
                ::ShowWindow(h, showCustom);
                ::EnableWindow(h, st.activeTab == 1);
            }
        }
        if (st.hWnd && ::IsWindow(st.hWnd)) ::InvalidateRect(st.hWnd, nullptr, FALSE);
    }

    inline int MeasureTipBarHeight(const State& st, int tipW)
    {
        auto tx = LocalizedExtras::GetColorPickerTexts();
        int needH = Sc(st, 34);
        if (st.hWnd && ::IsWindow(st.hWnd))
        {
            if (HDC hdc = ::GetDC(st.hWnd))
            {
                HGDIOBJ oldF = st.hSmallFont ? ::SelectObject(hdc, st.hSmallFont) : nullptr;
                RECT rcC{ 0, 0, (std::max)(120, tipW - Sc(st, 16)), 0 };
                ::DrawTextW(hdc, tx.tip_auto_apply, -1, &rcC, DT_CALCRECT | DT_WORDBREAK | DT_CENTER | DT_NOPREFIX);
                needH = (std::max)(Sc(st, 30), static_cast<int>(rcC.bottom - rcC.top) + Sc(st, 12));
                if (oldF) ::SelectObject(hdc, oldF);
                ::ReleaseDC(st.hWnd, hdc);
            }
        }
        return needH;
    }

    inline int MeasureRequiredClientWidth(State& st)
    {
        auto tx = LocalizedExtras::GetColorPickerTexts();
        int pad = Sc(st, 14);
        int sideW = Sc(st, 118);
        int leftW = Sc(st, 300);
        int lblW = Sc(st, 62);
        if (st.hWnd && ::IsWindow(st.hWnd))
        {
            if (HDC hdc = ::GetDC(st.hWnd))
            {
                auto mw = [&](HFONT hf, const wchar_t* s) -> int {
                    if (!s || !s[0]) return 0;
                    HGDIOBJ of = hf ? ::SelectObject(hdc, hf) : nullptr;
                    RECT rc{};
                    ::DrawTextW(hdc, s, -1, &rc, DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX);
                    if (of) ::SelectObject(hdc, of);
                    return rc.right - rc.left;
                };
                int tabW = (std::max)(mw(st.hBoldFont, tx.tab_standard), mw(st.hBoldFont, tx.tab_custom)) + Sc(st, 30);
                leftW = (std::max)(leftW, tabW * 2 + Sc(st, 4));
                const wchar_t* lbls[6] = { tx.lbl_hue, tx.lbl_sat, tx.lbl_lum, tx.lbl_red, tx.lbl_green, tx.lbl_blue };
                for (const wchar_t* l : lbls)
                    lblW = (std::max)(lblW, mw(st.hSmallFont, l) + Sc(st, 8));
                leftW = (std::max)(leftW, 2 * (lblW + Sc(st, 58)) + Sc(st, 36));
                int wSel = mw(st.hFont, tx.btn_select) + Sc(st, 42);
                int wCls = mw(st.hBoldFont, tx.btn_close) + Sc(st, 28);
                int wNew = mw(st.hSmallFont, tx.lbl_new) + Sc(st, 16);
                int wCur = mw(st.hSmallFont, tx.lbl_current) + Sc(st, 16);
                sideW = (std::max)({ sideW, wSel, wCls, wNew, wCur });
                ::ReleaseDC(st.hWnd, hdc);
            }
        }
        st.sideW = sideW;
        st.lblW = lblW;
        int needed = (std::max)(Sc(st, 476), leftW + sideW + pad * 3);
        HMONITOR hMon = st.hWnd ? ::MonitorFromWindow(st.hWnd, MONITOR_DEFAULTTONEAREST) : nullptr;
        MONITORINFO mi{ sizeof(mi) };
        if (hMon && ::GetMonitorInfoW(hMon, &mi))
        {
            int maxW = (mi.rcWork.right - mi.rcWork.left) - Sc(st, 36);
            if (maxW > Sc(st, 400) && needed > maxW) needed = maxW;
        }
        return needed;
    }

    inline void ComputeLayout(State& st, int clientW, int clientH)
    {
        int pad = Sc(st, 14);
        int sideW = (std::max)(Sc(st, 118), st.sideW);
        int leftW = (std::max)(Sc(st, 280), clientW - pad * 3 - sideW);
        int tabH = Sc(st, 30);

        st.tipBarH = MeasureTipBarHeight(st, clientW - pad * 2);
        int mainBottom = clientH - pad - st.tipBarH - Sc(st, 8);
        st.rcTipBar = { pad, mainBottom + Sc(st, 8), clientW - pad, clientH - pad };

        st.rcTab0 = { pad, pad, pad + leftW / 2 - Sc(st, 2), pad + tabH };
        st.rcTab1 = { st.rcTab0.right + Sc(st, 4), pad, pad + leftW, pad + tabH };
        st.rcCard = { pad, pad + tabH + Sc(st, 8), pad + leftW, mainBottom };

        // Custom tab geometry inside rcCard (scales responsively on resize)
        int cp = Sc(st, 12);
        int lumW = Sc(st, 20);
        int specGap = Sc(st, 12);
        int gridH = Sc(st, 24) * 3 + Sc(st, 6) * 2 + Sc(st, 10);
        int specTop = st.rcCard.top + Sc(st, 26);
        int specH = (std::max)(Sc(st, 120), static_cast<int>(st.rcCard.bottom - specTop - gridH - Sc(st, 14)));
        int specW = (std::max)(Sc(st, 140), static_cast<int>((st.rcCard.right - st.rcCard.left) - cp * 2 - specGap - lumW - Sc(st, 8)));
        st.rcSpec = { st.rcCard.left + cp, specTop, st.rcCard.left + cp + specW, specTop + specH };
        st.rcLum = { st.rcSpec.right + specGap, specTop, st.rcSpec.right + specGap + lumW, specTop + specH };

        int gridTop = st.rcSpec.bottom + Sc(st, 12);
        int rowH = Sc(st, 24);
        int rowGap = Sc(st, 6);
        int colW = ((st.rcCard.right - st.rcCard.left) - cp * 2 - Sc(st, 12)) / 2;
        int lblW = (std::max)(Sc(st, 62), st.lblW);
        int edW = (std::max)(Sc(st, 44), colW - lblW - Sc(st, 4));
        for (int r = 0; r < 3; ++r)
        {
            int y = gridTop + r * (rowH + rowGap);
            int lx0 = st.rcCard.left + cp;
            st.rcEditLabels[r] = { lx0, y, lx0 + lblW, y + rowH };
            st.rcEditBoxes[r]  = { lx0 + lblW + Sc(st, 4), y, lx0 + lblW + Sc(st, 4) + edW, y + rowH };
            int lx1 = st.rcCard.left + cp + colW + Sc(st, 12);
            st.rcEditLabels[r + 3] = { lx1, y, lx1 + lblW, y + rowH };
            st.rcEditBoxes[r + 3]  = { lx1 + lblW + Sc(st, 4), y, lx1 + lblW + Sc(st, 4) + edW, y + rowH };
        }

        // Right sidebar (no redundant OK button — clicking applies immediately!)
        int sx = st.rcCard.right + pad;
        int btnH = Sc(st, 30);
        st.rcBtnSelect = { sx, pad, sx + sideW, pad + btnH };

        int swTop = st.rcBtnSelect.bottom + Sc(st, 30);
        int swH = Sc(st, 46);
        st.rcSwatchNew = { sx, swTop, sx + sideW, swTop + swH };
        st.rcSwatchCur = { sx, swTop + swH, sx + sideW, swTop + swH * 2 };

        int hexTop = st.rcSwatchCur.bottom + Sc(st, 38);
        st.rcHexBox = { sx, hexTop, sx + sideW, hexTop + Sc(st, 24) };

        st.rcBtnClose = { sx, mainBottom - btnH, sx + sideW, mainBottom };

        HWND eds[6] = { st.hEdH, st.hEdS, st.hEdL, st.hEdR, st.hEdG, st.hEdB };
        for (int i = 0; i < 6; ++i)
        {
            if (eds[i])
                ::MoveWindow(eds[i], st.rcEditBoxes[i].left + Sc(st, 4), st.rcEditBoxes[i].top + Sc(st, 3),
                    (st.rcEditBoxes[i].right - st.rcEditBoxes[i].left) - Sc(st, 8),
                    (st.rcEditBoxes[i].bottom - st.rcEditBoxes[i].top) - Sc(st, 6), TRUE);
        }
        if (st.hEdHex)
            ::MoveWindow(st.hEdHex, st.rcHexBox.left + Sc(st, 6), st.rcHexBox.top + Sc(st, 3),
                (st.rcHexBox.right - st.rcHexBox.left) - Sc(st, 12),
                (st.rcHexBox.bottom - st.rcHexBox.top) - Sc(st, 6), TRUE);

        BuildHexPalette(st);
        EnsureSpectrumBitmap(st);
    }

    inline int HitTestHex(const State& st, int x, int y)
    {
        for (int i = static_cast<int>(st.hexCells.size()) - 1; i >= 0; --i)
        {
            const auto& hc = st.hexCells[i];
            float dx = static_cast<float>(x) - hc.cx;
            float dy = static_cast<float>(y) - hc.cy;
            if (dx * dx + dy * dy <= hc.r * hc.r * 0.96f)
                return i;
        }
        return -1;
    }

    inline HitZone HitTest(const State& st, int x, int y, int& outHex)
    {
        outHex = -1;
        POINT pt{ x, y };
        if (::PtInRect(&st.rcTab0, pt)) return HitZone::TabStandard;
        if (::PtInRect(&st.rcTab1, pt)) return HitZone::TabCustom;
        if (::PtInRect(&st.rcBtnClose, pt)) return HitZone::BtnClose;
        if (::PtInRect(&st.rcBtnSelect, pt)) return HitZone::BtnSelect;
        if (::PtInRect(&st.rcSwatchCur, pt)) return HitZone::SwatchCurrent;
        if (st.activeTab == 0)
        {
            int idx = HitTestHex(st, x, y);
            if (idx >= 0) { outHex = idx; return HitZone::HexCell; }
        }
        else
        {
            if (::PtInRect(&st.rcSpec, pt)) return HitZone::Spectrum;
            if (::PtInRect(&st.rcLum, pt)) return HitZone::LumBar;
        }
        return HitZone::None;
    }

    inline void AddRoundRectPath(Gdiplus::GraphicsPath& path, float x, float y, float w, float h, float r)
    {
        float d = r * 2.0f;
        path.AddArc(x, y, d, d, 180, 90);
        path.AddArc(x + w - d, y, d, d, 270, 90);
        path.AddArc(x + w - d, y + h - d, d, d, 0, 90);
        path.AddArc(x, y + h - d, d, d, 90, 90);
        path.CloseFigure();
    }

    inline void DrawHexagon(Gdiplus::Graphics& g, float cx, float cy, float r, COLORREF clr, bool selected, bool hovered)
    {
        Gdiplus::PointF pts[6];
        for (int i = 0; i < 6; ++i)
        {
            double ang = (60.0 * i - 30.0) * 3.14159265358979323846 / 180.0;
            pts[i] = Gdiplus::PointF(cx + static_cast<float>(std::cos(ang)) * r, cy + static_cast<float>(std::sin(ang)) * r);
        }
        Gdiplus::SolidBrush br(Gdiplus::Color(255, GetRValue(clr), GetGValue(clr), GetBValue(clr)));
        g.FillPolygon(&br, pts, 6);
        int brightness = GetRValue(clr) + GetGValue(clr) + GetBValue(clr);
        if (brightness < 110)
        {
            Gdiplus::Pen dimPen(Gdiplus::Color(150, 98, 98, 98), 1.0f);
            g.DrawPolygon(&dimPen, pts, 6);
        }
        if (selected)
        {
            Gdiplus::Pen outerPen(Gdiplus::Color(255, 16, 16, 16), 2.8f);
            Gdiplus::Pen innerPen(Gdiplus::Color(255, 255, 255, 255), 1.4f);
            g.DrawPolygon(&outerPen, pts, 6);
            g.DrawPolygon(&innerPen, pts, 6);
        }
        else if (hovered)
        {
            Gdiplus::Pen hovPen(Gdiplus::Color(220, 96, 205, 255), 1.6f);
            g.DrawPolygon(&hovPen, pts, 6);
        }
    }

    inline void DrawRoundedButton(Gdiplus::Graphics& g, HDC hdc, const RECT& rc, const wchar_t* text, HFONT hFont, bool primary, bool hovered, bool active, bool showEyedropper)
    {
        float x = static_cast<float>(rc.left);
        float y = static_cast<float>(rc.top);
        float w = static_cast<float>(rc.right - rc.left);
        float h = static_cast<float>(rc.bottom - rc.top);

        Gdiplus::GraphicsPath path;
        AddRoundRectPath(path, x + 0.5f, y + 0.5f, w - 1.0f, h - 1.0f, 5.0f);
        Gdiplus::Color fill, border;
        COLORREF textClr;
        if (primary)
        {
            fill = hovered ? Gdiplus::Color(255, 128, 217, 255) : Gdiplus::Color(255, 96, 205, 255);
            border = fill;
            textClr = RGB(12, 22, 28);
        }
        else if (active)
        {
            fill = Gdiplus::Color(255, 34, 92, 130);
            border = Gdiplus::Color(255, 96, 205, 255);
            textClr = RGB(240, 248, 255);
        }
        else
        {
            fill = hovered ? Gdiplus::Color(255, 56, 56, 56) : Gdiplus::Color(255, 44, 44, 44);
            border = hovered ? Gdiplus::Color(255, 96, 205, 255) : Gdiplus::Color(255, 78, 78, 78);
            textClr = RGB(240, 240, 240);
        }
        Gdiplus::SolidBrush br(fill);
        Gdiplus::Pen pen(border, 1.0f);
        g.FillPath(&br, &path);
        g.DrawPath(&pen, &path);

        RECT rcText = rc;
        if (showEyedropper)
        {
            float icx = x + 15.0f;
            float icy = y + h * 0.5f;
            Gdiplus::Pen iconPen(Gdiplus::Color(255, GetRValue(textClr), GetGValue(textClr), GetBValue(textClr)), 1.6f);
            iconPen.SetStartCap(Gdiplus::LineCapRound);
            iconPen.SetEndCap(Gdiplus::LineCapRound);
            // Crisp minimal dropper vector icon
            g.DrawLine(&iconPen, icx - 5.0f, icy + 5.0f, icx + 1.5f, icy - 1.5f);
            g.DrawLine(&iconPen, icx - 1.0f, icy - 4.0f, icx + 4.0f, icy + 1.0f);
            g.DrawLine(&iconPen, icx + 1.8f, icy - 2.0f, icx + 4.8f, icy - 5.0f);
            g.DrawLine(&iconPen, icx + 3.0f, icy - 0.8f, icx + 6.0f, icy - 3.8f);
            rcText.left += 22;
        }
        HGDIOBJ oldF = ::SelectObject(hdc, hFont);
        ::SetBkMode(hdc, TRANSPARENT);
        ::SetTextColor(hdc, textClr);
        ::DrawTextW(hdc, text, -1, &rcText, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
        ::SelectObject(hdc, oldF);
    }

    inline void Paint(State& st, HDC hdc)
    {
        RECT rcC{};
        ::GetClientRect(st.hWnd, &rcC);
        int w = rcC.right, h = rcC.bottom;
        if (w <= 0 || h <= 0) return;

        HDC memDC = ::CreateCompatibleDC(hdc);
        HBITMAP memBmp = ::CreateCompatibleBitmap(hdc, w, h);
        HGDIOBJ oldBmp = ::SelectObject(memDC, memBmp);

        HBRUSH bgBr = ::CreateSolidBrush(RGB(32, 32, 32));
        ::FillRect(memDC, &rcC, bgBr);
        ::DeleteObject(bgBr);

        auto tx = LocalizedExtras::GetColorPickerTexts();
        Gdiplus::Graphics g(memDC);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);

        // Top segmented tabs
        auto drawTab = [&](const RECT& rc, const wchar_t* lbl, bool sel, bool hov) {
            Gdiplus::GraphicsPath p;
            AddRoundRectPath(p, static_cast<float>(rc.left) + 0.5f, static_cast<float>(rc.top) + 0.5f,
                static_cast<float>(rc.right - rc.left) - 1.0f, static_cast<float>(rc.bottom - rc.top) - 1.0f, 5.0f);
            Gdiplus::Color fill = sel ? Gdiplus::Color(255, 42, 52, 64) : (hov ? Gdiplus::Color(255, 48, 48, 48) : Gdiplus::Color(255, 38, 38, 38));
            Gdiplus::Color border = sel ? Gdiplus::Color(255, 96, 205, 255) : Gdiplus::Color(255, 68, 68, 68);
            Gdiplus::SolidBrush br(fill);
            Gdiplus::Pen pen(border, 1.0f);
            g.FillPath(&br, &p);
            g.DrawPath(&pen, &p);
            if (sel)
            {
                Gdiplus::SolidBrush bar(Gdiplus::Color(255, 96, 205, 255));
                g.FillRectangle(&bar, static_cast<float>(rc.left + 12), static_cast<float>(rc.bottom - 3),
                    static_cast<float>((rc.right - rc.left) - 24), 2.5f);
            }
            RECT rt = rc;
            HGDIOBJ oldF = ::SelectObject(memDC, sel ? st.hBoldFont : st.hFont);
            ::SetBkMode(memDC, TRANSPARENT);
            ::SetTextColor(memDC, sel ? RGB(96, 205, 255) : RGB(215, 215, 215));
            ::DrawTextW(memDC, lbl, -1, &rt, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
            ::SelectObject(memDC, oldF);
        };
        drawTab(st.rcTab0, tx.tab_standard, st.activeTab == 0, st.hoverZone == HitZone::TabStandard);
        drawTab(st.rcTab1, tx.tab_custom, st.activeTab == 1, st.hoverZone == HitZone::TabCustom);

        // Dark card container
        {
            Gdiplus::GraphicsPath cp;
            AddRoundRectPath(cp, static_cast<float>(st.rcCard.left) + 0.5f, static_cast<float>(st.rcCard.top) + 0.5f,
                static_cast<float>(st.rcCard.right - st.rcCard.left) - 1.0f, static_cast<float>(st.rcCard.bottom - st.rcCard.top) - 1.0f, 6.0f);
            Gdiplus::SolidBrush cbr(Gdiplus::Color(255, 26, 26, 26));
            Gdiplus::Pen cpen(Gdiplus::Color(255, 68, 68, 68), 1.0f);
            g.FillPath(&cbr, &cp);
            g.DrawPath(&cpen, &cp);
        }

        // Card header label
        {
            RECT rcHdr{ st.rcCard.left + Sc(st, 12), st.rcCard.top + Sc(st, 6), st.rcCard.right - Sc(st, 12), st.rcCard.top + Sc(st, 24) };
            HGDIOBJ oldF = ::SelectObject(memDC, st.hSmallFont);
            ::SetBkMode(memDC, TRANSPARENT);
            ::SetTextColor(memDC, st.eyedropper ? RGB(96, 205, 255) : RGB(195, 195, 195));
            ::DrawTextW(memDC, st.eyedropper ? tx.tip_eyedropper : tx.lbl_colors, -1, &rcHdr, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
            ::SelectObject(memDC, oldF);
        }

        if (st.activeTab == 0)
        {
            for (int i = 0; i < static_cast<int>(st.hexCells.size()); ++i)
            {
                const auto& hc = st.hexCells[i];
                bool isSel = (hc.clr == st.curColor);
                DrawHexagon(g, hc.cx, hc.cy, hc.r, hc.clr, isSel, i == st.hoverHex);
            }
            // Flash the neighbor metric color's hexagon 3 times on open to show where it lives
            if (st.compPulseOn && st.compHexIdx >= 0 && st.compHexIdx < static_cast<int>(st.hexCells.size()))
            {
                const auto& ch = st.hexCells[st.compHexIdx];
                Gdiplus::PointF pts[6];
                float rr = ch.r + 2.4f;
                for (int i = 0; i < 6; ++i)
                {
                    double ang = (60.0 * i - 30.0) * 3.14159265358979323846 / 180.0;
                    pts[i] = Gdiplus::PointF(ch.cx + static_cast<float>(std::cos(ang)) * rr, ch.cy + static_cast<float>(std::sin(ang)) * rr);
                }
                Gdiplus::Pen glowPen(Gdiplus::Color(255, 96, 205, 255), 3.6f);
                Gdiplus::Pen corePen(Gdiplus::Color(255, 255, 255, 255), 1.4f);
                g.DrawPolygon(&glowPen, pts, 6);
                g.DrawPolygon(&corePen, pts, 6);
            }
        }
        else
        {
            // Spectrum bitmap
            EnsureSpectrumBitmap(st);
            if (st.hSpecBmp)
            {
                HDC sdc = ::CreateCompatibleDC(memDC);
                HGDIOBJ os = ::SelectObject(sdc, st.hSpecBmp);
                ::BitBlt(memDC, st.rcSpec.left, st.rcSpec.top, st.specBmpW, st.specBmpH, sdc, 0, 0, SRCCOPY);
                ::SelectObject(sdc, os);
                ::DeleteDC(sdc);
            }
            // Spectrum frame
            {
                Gdiplus::Pen bp(Gdiplus::Color(255, 76, 76, 76), 1.0f);
                g.DrawRectangle(&bp, static_cast<int>(st.rcSpec.left - 1), static_cast<int>(st.rcSpec.top - 1),
                    static_cast<int>((st.rcSpec.right - st.rcSpec.left) + 1), static_cast<int>((st.rcSpec.bottom - st.rcSpec.top) + 1));
            }
            // Crosshair at (hue, sat)
            {
                float cx = st.rcSpec.left + static_cast<float>(st.hue / 360.0) * (st.rcSpec.right - st.rcSpec.left - 1);
                float cy = st.rcSpec.top + static_cast<float>(1.0 - st.sat) * (st.rcSpec.bottom - st.rcSpec.top - 1);
                Gdiplus::Pen po(Gdiplus::Color(255, 0, 0, 0), 2.8f);
                Gdiplus::Pen pi(Gdiplus::Color(255, 255, 255, 255), 1.4f);
                g.DrawEllipse(&po, cx - 6.0f, cy - 6.0f, 12.0f, 12.0f);
                g.DrawEllipse(&pi, cx - 6.0f, cy - 6.0f, 12.0f, 12.0f);
            }

            // Luminance vertical bar
            int lh = st.rcLum.bottom - st.rcLum.top;
            for (int y = 0; y < lh; ++y)
            {
                double lv = 1.0 - (lh > 1 ? static_cast<double>(y) / (lh - 1) : 0.0);
                COLORREF c = HslToRgb(st.hue, st.sat, lv);
                HPEN hp = ::CreatePen(PS_SOLID, 1, c);
                HGDIOBJ op = ::SelectObject(memDC, hp);
                ::MoveToEx(memDC, st.rcLum.left, st.rcLum.top + y, nullptr);
                ::LineTo(memDC, st.rcLum.right, st.rcLum.top + y);
                ::SelectObject(memDC, op);
                ::DeleteObject(hp);
            }
            {
                Gdiplus::Pen bp(Gdiplus::Color(255, 76, 76, 76), 1.0f);
                g.DrawRectangle(&bp, static_cast<int>(st.rcLum.left - 1), static_cast<int>(st.rcLum.top - 1),
                    static_cast<int>((st.rcLum.right - st.rcLum.left) + 1), lh + 1);
                float ay = st.rcLum.top + static_cast<float>(1.0 - st.lum) * (lh - 1);
                float ax = static_cast<float>(st.rcLum.right) + 2.0f;
                Gdiplus::PointF tri[3] = { { ax, ay }, { ax + 7.0f, ay - 4.5f }, { ax + 7.0f, ay + 4.5f } };
                Gdiplus::SolidBrush tbr(Gdiplus::Color(255, 96, 205, 255));
                g.FillPolygon(&tbr, tri, 3);
            }

            // Labels & dark input frames for H/S/L and R/G/B
            const wchar_t* lbls[6] = { tx.lbl_hue, tx.lbl_sat, tx.lbl_lum, tx.lbl_red, tx.lbl_green, tx.lbl_blue };
            HGDIOBJ oldF = ::SelectObject(memDC, st.hSmallFont);
            ::SetBkMode(memDC, TRANSPARENT);
            ::SetTextColor(memDC, RGB(215, 215, 215));
            for (int i = 0; i < 6; ++i)
            {
                RECT rl = st.rcEditLabels[i];
                ::DrawTextW(memDC, lbls[i], -1, &rl, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
                Gdiplus::GraphicsPath ep;
                AddRoundRectPath(ep, static_cast<float>(st.rcEditBoxes[i].left) + 0.5f, static_cast<float>(st.rcEditBoxes[i].top) + 0.5f,
                    static_cast<float>(st.rcEditBoxes[i].right - st.rcEditBoxes[i].left) - 1.0f,
                    static_cast<float>(st.rcEditBoxes[i].bottom - st.rcEditBoxes[i].top) - 1.0f, 3.0f);
                Gdiplus::SolidBrush ebr(Gdiplus::Color(255, 20, 20, 20));
                Gdiplus::Pen epen(Gdiplus::Color(255, 78, 78, 78), 1.0f);
                g.FillPath(&ebr, &ep);
                g.DrawPath(&epen, &ep);
            }
            ::SelectObject(memDC, oldF);
        }

        // Right sidebar buttons (no redundant OK button; clicks apply immediately)
        DrawRoundedButton(g, memDC, st.rcBtnSelect, tx.btn_select, st.hFont, false, st.hoverZone == HitZone::BtnSelect, st.eyedropper, true);
        DrawRoundedButton(g, memDC, st.rcBtnClose, tx.btn_close, st.hBoldFont, false, st.hoverZone == HitZone::BtnClose, false, false);

        // Centered blue quick-tip card at the bottom across all 21 languages
        {
            Gdiplus::GraphicsPath tp;
            AddRoundRectPath(tp, static_cast<float>(st.rcTipBar.left) + 0.5f, static_cast<float>(st.rcTipBar.top) + 0.5f,
                static_cast<float>(st.rcTipBar.right - st.rcTipBar.left) - 1.0f,
                static_cast<float>(st.rcTipBar.bottom - st.rcTipBar.top) - 1.0f, 5.0f);
            Gdiplus::SolidBrush tbr(Gdiplus::Color(255, 25, 25, 25));
            Gdiplus::Pen tpen(Gdiplus::Color(255, 68, 68, 68), 1.0f);
            g.FillPath(&tbr, &tp);
            g.DrawPath(&tpen, &tp);

            RECT rTip = st.rcTipBar;
            rTip.left += Sc(st, 10);
            rTip.right -= Sc(st, 10);
            rTip.top += Sc(st, 4);
            rTip.bottom -= Sc(st, 4);
            HGDIOBJ oldF = ::SelectObject(memDC, st.hSmallFont);
            ::SetBkMode(memDC, TRANSPARENT);
            ::SetTextColor(memDC, RGB(96, 205, 255));
            RECT rCalc = rTip;
            int th = ::DrawTextW(memDC, tx.tip_auto_apply, -1, &rCalc, DT_CALCRECT | DT_WORDBREAK | DT_CENTER | DT_NOPREFIX);
            rTip.top = st.rcTipBar.top + ((st.rcTipBar.bottom - st.rcTipBar.top) - th) / 2;
            rTip.bottom = rTip.top + th + Sc(st, 2);
            ::DrawTextW(memDC, tx.tip_auto_apply, -1, &rTip, DT_WORDBREAK | DT_CENTER | DT_NOPREFIX);
            ::SelectObject(memDC, oldF);
        }

        // New / Current split preview swatch
        {
            HGDIOBJ oldF = ::SelectObject(memDC, st.hSmallFont);
            ::SetBkMode(memDC, TRANSPARENT);
            ::SetTextColor(memDC, RGB(205, 205, 205));
            RECT rNewLbl{ st.rcSwatchNew.left, st.rcSwatchNew.top - Sc(st, 20), st.rcSwatchNew.right, st.rcSwatchNew.top - Sc(st, 2) };
            RECT rCurLbl{ st.rcSwatchCur.left, st.rcSwatchCur.bottom + Sc(st, 2), st.rcSwatchCur.right, st.rcSwatchCur.bottom + Sc(st, 20) };
            ::DrawTextW(memDC, tx.lbl_new, -1, &rNewLbl, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
            ::DrawTextW(memDC, tx.lbl_current, -1, &rCurLbl, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

            COLORREF displayNew = st.hoverPreviewActive ? st.previewColor : st.curColor;
            Gdiplus::SolidBrush brNew(Gdiplus::Color(255, GetRValue(displayNew), GetGValue(displayNew), GetBValue(displayNew)));
            Gdiplus::SolidBrush brCur(Gdiplus::Color(255, GetRValue(st.origColor), GetGValue(st.origColor), GetBValue(st.origColor)));
            g.FillRectangle(&brNew, static_cast<int>(st.rcSwatchNew.left), static_cast<int>(st.rcSwatchNew.top),
                static_cast<int>(st.rcSwatchNew.right - st.rcSwatchNew.left), static_cast<int>(st.rcSwatchNew.bottom - st.rcSwatchNew.top));
            g.FillRectangle(&brCur, static_cast<int>(st.rcSwatchCur.left), static_cast<int>(st.rcSwatchCur.top),
                static_cast<int>(st.rcSwatchCur.right - st.rcSwatchCur.left), static_cast<int>(st.rcSwatchCur.bottom - st.rcSwatchCur.top));
            Gdiplus::Pen sp(Gdiplus::Color(255, 86, 86, 86), 1.0f);
            g.DrawRectangle(&sp, static_cast<int>(st.rcSwatchNew.left), static_cast<int>(st.rcSwatchNew.top),
                static_cast<int>(st.rcSwatchNew.right - st.rcSwatchNew.left - 1), static_cast<int>((st.rcSwatchCur.bottom - st.rcSwatchNew.top) - 1));
            g.DrawLine(&sp, static_cast<int>(st.rcSwatchNew.left), static_cast<int>(st.rcSwatchNew.bottom),
                static_cast<int>(st.rcSwatchNew.right - 1), static_cast<int>(st.rcSwatchNew.bottom));

            // HEX label + dark edit border
            RECT rHexLbl{ st.rcHexBox.left, st.rcHexBox.top - Sc(st, 18), st.rcHexBox.right, st.rcHexBox.top - Sc(st, 2) };
            ::SetTextColor(memDC, RGB(195, 195, 195));
            ::DrawTextW(memDC, tx.lbl_hex, -1, &rHexLbl, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
            Gdiplus::GraphicsPath hp;
            AddRoundRectPath(hp, static_cast<float>(st.rcHexBox.left) + 0.5f, static_cast<float>(st.rcHexBox.top) + 0.5f,
                static_cast<float>(st.rcHexBox.right - st.rcHexBox.left) - 1.0f,
                static_cast<float>(st.rcHexBox.bottom - st.rcHexBox.top) - 1.0f, 3.0f);
            Gdiplus::SolidBrush hbr(Gdiplus::Color(255, 20, 20, 20));
            Gdiplus::Pen hpen(Gdiplus::Color(255, 78, 78, 78), 1.0f);
            g.FillPath(&hbr, &hp);
            g.DrawPath(&hpen, &hp);
            ::SelectObject(memDC, oldF);
        }

        ::BitBlt(hdc, 0, 0, w, h, memDC, 0, 0, SRCCOPY);
        ::SelectObject(memDC, oldBmp);
        ::DeleteObject(memBmp);
        ::DeleteDC(memDC);
    }

    inline void UpdateFromSpectrumPoint(State& st, int x, int y, bool commitNow)
    {
        int sw = (std::max)(1, static_cast<int>(st.rcSpec.right - st.rcSpec.left - 1));
        int sh = (std::max)(1, static_cast<int>(st.rcSpec.bottom - st.rcSpec.top - 1));
        double nx = (std::max)(0.0, (std::min)(1.0, static_cast<double>(x - st.rcSpec.left) / sw));
        double ny = (std::max)(0.0, (std::min)(1.0, static_cast<double>(y - st.rcSpec.top) / sh));
        st.hue = nx * 359.99;
        st.sat = 1.0 - ny;
        st.curColor = HslToRgb(st.hue, st.sat, st.lum);
        st.previewColor = st.curColor;
        st.hoverPreviewActive = false;
        SyncEditsFromColor(st);
        if (commitNow) ApplyCommitted(st, st.curColor);
        else if (st.onPreview) st.onPreview(st.curColor);
        ::InvalidateRect(st.hWnd, nullptr, FALSE);
    }

    inline void UpdateFromLumPoint(State& st, int y, bool commitNow)
    {
        int lh = (std::max)(1, static_cast<int>(st.rcLum.bottom - st.rcLum.top - 1));
        double ny = (std::max)(0.0, (std::min)(1.0, static_cast<double>(y - st.rcLum.top) / lh));
        st.lum = 1.0 - ny;
        st.curColor = HslToRgb(st.hue, st.sat, st.lum);
        st.previewColor = st.curColor;
        st.hoverPreviewActive = false;
        SyncEditsFromColor(st);
        if (commitNow) ApplyCommitted(st, st.curColor);
        else if (st.onPreview) st.onPreview(st.curColor);
        ::InvalidateRect(st.hWnd, nullptr, FALSE);
    }

    inline void EndEyedropper(State& st, bool cancel)
    {
        if (!st.eyedropper) return;
        st.eyedropper = false;
        ::ReleaseCapture();
        if (cancel)
            SetColorRgb(st, st.preDropColor, true, true, false);
        else
            ApplyCommitted(st, st.curColor);
        if (st.hWnd && ::IsWindow(st.hWnd))
            ::InvalidateRect(st.hWnd, nullptr, FALSE);
    }

    inline void ConfirmOk(State& st)
    {
        ApplyCommitted(st, st.curColor);
        if (st.hWnd && ::IsWindow(st.hWnd))
            ::DestroyWindow(st.hWnd);
    }

    inline int ParseClampedInt(HWND hEdit, int minV, int maxV, bool& ok)
    {
        ok = false;
        if (!hEdit) return minV;
        wchar_t buf[32]{};
        ::GetWindowTextW(hEdit, buf, 32);
        if (buf[0] == L'\0') return minV;
        wchar_t* endp = nullptr;
        long v = wcstol(buf, &endp, 10);
        if (endp == buf) return minV;
        ok = true;
        return static_cast<int>((std::max)(static_cast<long>(minV), (std::min)(static_cast<long>(maxV), v)));
    }

    inline void HandleEditChange(State& st, UINT id)
    {
        if (st.updatingEdits) return;
        if (id == IDC_DC_HEX)
        {
            wchar_t buf[32]{};
            ::GetWindowTextW(st.hEdHex, buf, 32);
            std::wstring s;
            for (int i = 0; buf[i]; ++i)
                if (std::iswxdigit(buf[i])) s.push_back(buf[i]);
            if (s.size() == 6)
            {
                unsigned long val = wcstoul(s.c_str(), nullptr, 16);
                COLORREF c = RGB((val >> 16) & 0xFF, (val >> 8) & 0xFF, val & 0xFF);
                st.updatingEdits = true;
                st.curColor = c;
                RgbToHsl(c, st.hue, st.sat, st.lum);
                wchar_t num[16]{};
                swprintf_s(num, L"%d", static_cast<int>(std::lround(st.hue)) % 360); if (st.hEdH) ::SetWindowTextW(st.hEdH, num);
                swprintf_s(num, L"%d", static_cast<int>(std::lround(st.sat * 100.0))); if (st.hEdS) ::SetWindowTextW(st.hEdS, num);
                swprintf_s(num, L"%d", static_cast<int>(std::lround(st.lum * 100.0))); if (st.hEdL) ::SetWindowTextW(st.hEdL, num);
                swprintf_s(num, L"%d", static_cast<int>(GetRValue(c))); if (st.hEdR) ::SetWindowTextW(st.hEdR, num);
                swprintf_s(num, L"%d", static_cast<int>(GetGValue(c))); if (st.hEdG) ::SetWindowTextW(st.hEdG, num);
                swprintf_s(num, L"%d", static_cast<int>(GetBValue(c))); if (st.hEdB) ::SetWindowTextW(st.hEdB, num);
                st.updatingEdits = false;
                st.previewColor = st.curColor;
                st.hoverPreviewActive = false;
                ApplyCommitted(st, st.curColor);
                ::InvalidateRect(st.hWnd, nullptr, FALSE);
            }
            return;
        }
        bool ok = false;
        if (id == IDC_DC_H || id == IDC_DC_S || id == IDC_DC_L)
        {
            int hh = ParseClampedInt(st.hEdH, 0, 359, ok);
            int ss = ParseClampedInt(st.hEdS, 0, 100, ok);
            int ll = ParseClampedInt(st.hEdL, 0, 100, ok);
            if (!ok) return;
            st.hue = hh;
            st.sat = ss / 100.0;
            st.lum = ll / 100.0;
            st.curColor = HslToRgb(st.hue, st.sat, st.lum);
            st.updatingEdits = true;
            wchar_t num[16]{};
            swprintf_s(num, L"#%02X%02X%02X", GetRValue(st.curColor), GetGValue(st.curColor), GetBValue(st.curColor));
            if (st.hEdHex) ::SetWindowTextW(st.hEdHex, num);
            swprintf_s(num, L"%d", static_cast<int>(GetRValue(st.curColor))); if (st.hEdR) ::SetWindowTextW(st.hEdR, num);
            swprintf_s(num, L"%d", static_cast<int>(GetGValue(st.curColor))); if (st.hEdG) ::SetWindowTextW(st.hEdG, num);
            swprintf_s(num, L"%d", static_cast<int>(GetBValue(st.curColor))); if (st.hEdB) ::SetWindowTextW(st.hEdB, num);
            st.updatingEdits = false;
            st.previewColor = st.curColor;
            st.hoverPreviewActive = false;
            ApplyCommitted(st, st.curColor);
            ::InvalidateRect(st.hWnd, nullptr, FALSE);
        }
        else
        {
            int r = ParseClampedInt(st.hEdR, 0, 255, ok);
            int g = ParseClampedInt(st.hEdG, 0, 255, ok);
            int b = ParseClampedInt(st.hEdB, 0, 255, ok);
            if (!ok) return;
            st.curColor = RGB(r, g, b);
            RgbToHsl(st.curColor, st.hue, st.sat, st.lum);
            st.updatingEdits = true;
            wchar_t num[16]{};
            swprintf_s(num, L"#%02X%02X%02X", r, g, b); if (st.hEdHex) ::SetWindowTextW(st.hEdHex, num);
            swprintf_s(num, L"%d", static_cast<int>(std::lround(st.hue)) % 360); if (st.hEdH) ::SetWindowTextW(st.hEdH, num);
            swprintf_s(num, L"%d", static_cast<int>(std::lround(st.sat * 100.0))); if (st.hEdS) ::SetWindowTextW(st.hEdS, num);
            swprintf_s(num, L"%d", static_cast<int>(std::lround(st.lum * 100.0))); if (st.hEdL) ::SetWindowTextW(st.hEdL, num);
            st.updatingEdits = false;
            st.previewColor = st.curColor;
            st.hoverPreviewActive = false;
            ApplyCommitted(st, st.curColor);
            ::InvalidateRect(st.hWnd, nullptr, FALSE);
        }
    }

    inline LRESULT CALLBACK EditSubclassProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
    {
        WNDPROC orig = reinterpret_cast<WNDPROC>(::GetPropW(hWnd, L"DCOrigProc"));
        if (msg == WM_KEYDOWN)
        {
            if (wParam == VK_RETURN) { ConfirmOk(GetState()); return 0; }
            if (wParam == VK_ESCAPE)
            {
                State& st = GetState();
                if (st.eyedropper) EndEyedropper(st, true);
                else if (st.hWnd && ::IsWindow(st.hWnd)) ::DestroyWindow(st.hWnd);
                return 0;
            }
        }
        return orig ? ::CallWindowProcW(orig, hWnd, msg, wParam, lParam) : ::DefWindowProcW(hWnd, msg, wParam, lParam);
    }

    inline HWND CreateDarkEdit(State& st, UINT id, bool numOnly)
    {
        DWORD style = WS_CHILD | WS_TABSTOP | ES_AUTOHSCROLL | (numOnly ? ES_NUMBER : 0);
        HWND h = ::CreateWindowExW(0, L"EDIT", L"", style, 0, 0, 40, 18, st.hWnd, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(id)), ::GetModuleHandleW(nullptr), nullptr);
        if (h)
        {
            ::SendMessageW(h, WM_SETFONT, reinterpret_cast<WPARAM>(st.hFont), TRUE);
            ::SendMessageW(h, EM_SETLIMITTEXT, numOnly ? 3 : 7, 0);
            WNDPROC orig = reinterpret_cast<WNDPROC>(::SetWindowLongPtrW(h, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(EditSubclassProc)));
            ::SetPropW(h, L"DCOrigProc", reinterpret_cast<HANDLE>(orig));
        }
        return h;
    }

    inline LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
    {
        State& st = GetState();
        switch (msg)
        {
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT:
        {
            PAINTSTRUCT ps{};
            HDC hdc = ::BeginPaint(hWnd, &ps);
            Paint(st, hdc);
            ::EndPaint(hWnd, &ps);
            return 0;
        }
        case WM_CTLCOLOREDIT:
        {
            HDC hdc = reinterpret_cast<HDC>(wParam);
            ::SetTextColor(hdc, RGB(240, 240, 240));
            ::SetBkColor(hdc, RGB(20, 20, 20));
            return reinterpret_cast<LRESULT>(st.hEditBrush);
        }
        case WM_COMMAND:
            if (HIWORD(wParam) == EN_CHANGE)
            {
                HandleEditChange(st, LOWORD(wParam));
                return 0;
            }
            break;
        case WM_SETCURSOR:
            if (st.eyedropper)
            {
                ::SetCursor(::LoadCursorW(nullptr, IDC_CROSS));
                return TRUE;
            }
            if (LOWORD(lParam) == HTCLIENT)
            {
                POINT pt{};
                if (::GetCursorPos(&pt))
                {
                    ::ScreenToClient(hWnd, &pt);
                    int hx = -1;
                    HitZone hz = HitTest(st, pt.x, pt.y, hx);
                    if (hz == HitZone::Spectrum || hz == HitZone::LumBar)
                    {
                        ::SetCursor(::LoadCursorW(nullptr, IDC_CROSS));
                        return TRUE;
                    }
                    if (hz != HitZone::None)
                    {
                        ::SetCursor(::LoadCursorW(nullptr, IDC_HAND));
                        return TRUE;
                    }
                }
            }
            break;
        case WM_MOUSEMOVE:
        {
            if (st.eyedropper)
            {
                POINT pt{};
                if (::GetCursorPos(&pt))
                {
                    if (HDC sdc = ::GetDC(nullptr))
                    {
                        COLORREF px = ::GetPixel(sdc, pt.x, pt.y);
                        ::ReleaseDC(nullptr, sdc);
                        if (px != CLR_INVALID)
                            SetColorRgb(st, px, true, true);
                    }
                }
                return 0;
            }
            if (!st.trackingLeave)
            {
                TRACKMOUSEEVENT tme{ sizeof(tme), TME_LEAVE, hWnd, 0 };
                ::TrackMouseEvent(&tme);
                st.trackingLeave = true;
            }
            int x = GET_X_LPARAM(lParam);
            int y = GET_Y_LPARAM(lParam);
            if (st.draggingSpec) { UpdateFromSpectrumPoint(st, x, y, false); return 0; }
            if (st.draggingLum)  { UpdateFromLumPoint(st, y, false); return 0; }
            int hx = -1;
            HitZone hz = HitTest(st, x, y, hx);
            bool needRepaint = (hz != st.hoverZone || hx != st.hoverHex);
            st.hoverZone = hz;
            st.hoverHex = hx;
            // Live hover preview without committing until user clicks OK
            if (hz == HitZone::HexCell && hx >= 0 && hx < static_cast<int>(st.hexCells.size()))
            {
                EmitPreview(st, st.hexCells[hx].clr);
                needRepaint = true;
            }
            else if (hz == HitZone::Spectrum)
            {
                int sw = (std::max)(1, static_cast<int>(st.rcSpec.right - st.rcSpec.left - 1));
                int sh = (std::max)(1, static_cast<int>(st.rcSpec.bottom - st.rcSpec.top - 1));
                double nx = (std::max)(0.0, (std::min)(1.0, static_cast<double>(x - st.rcSpec.left) / sw));
                double ny = (std::max)(0.0, (std::min)(1.0, static_cast<double>(y - st.rcSpec.top) / sh));
                EmitPreview(st, HslToRgb(nx * 359.99, 1.0 - ny, st.lum));
                needRepaint = true;
            }
            else if (hz == HitZone::LumBar)
            {
                int lh = (std::max)(1, static_cast<int>(st.rcLum.bottom - st.rcLum.top - 1));
                double ny = (std::max)(0.0, (std::min)(1.0, static_cast<double>(y - st.rcLum.top) / lh));
                EmitPreview(st, HslToRgb(st.hue, st.sat, 1.0 - ny));
                needRepaint = true;
            }
            else if (st.hoverPreviewActive)
            {
                RevertPreviewToCur(st);
                needRepaint = true;
            }
            if (needRepaint)
                ::InvalidateRect(hWnd, nullptr, FALSE);
            return 0;
        }
        case WM_MOUSELEAVE:
            st.trackingLeave = false;
            if (!st.draggingSpec && !st.draggingLum && !st.eyedropper)
            {
                st.hoverZone = HitZone::None;
                st.hoverHex = -1;
                RevertPreviewToCur(st);
                ::InvalidateRect(hWnd, nullptr, FALSE);
            }
            return 0;
        case WM_LBUTTONDOWN:
        {
            if (st.eyedropper)
            {
                POINT pt{};
                if (::GetCursorPos(&pt))
                {
                    if (HDC sdc = ::GetDC(nullptr))
                    {
                        COLORREF px = ::GetPixel(sdc, pt.x, pt.y);
                        ::ReleaseDC(nullptr, sdc);
                        if (px != CLR_INVALID)
                            SetColorRgb(st, px, true);
                    }
                }
                EndEyedropper(st, false);
                return 0;
            }
            int x = GET_X_LPARAM(lParam);
            int y = GET_Y_LPARAM(lParam);
            int hx = -1;
            HitZone hz = HitTest(st, x, y, hx);
            switch (hz)
            {
            case HitZone::TabStandard:
                st.activeTab = 0; ApplyTabVisibility(st); break;
            case HitZone::TabCustom:
                st.activeTab = 1; ApplyTabVisibility(st); break;
            case HitZone::BtnClose:
                ::DestroyWindow(hWnd); break;
            case HitZone::BtnSelect:
                st.preDropColor = st.curColor;
                st.eyedropper = true;
                ::SetCapture(hWnd);
                ::SetCursor(::LoadCursorW(nullptr, IDC_CROSS));
                ::InvalidateRect(hWnd, nullptr, FALSE);
                break;
            case HitZone::SwatchCurrent:
                SetColorRgb(st, st.origColor, true, false, true); break;
            case HitZone::HexCell:
                if (hx >= 0 && hx < static_cast<int>(st.hexCells.size()))
                    SetColorRgb(st, st.hexCells[hx].clr, true, false, true);
                break;
            case HitZone::Spectrum:
                st.draggingSpec = true;
                ::SetCapture(hWnd);
                UpdateFromSpectrumPoint(st, x, y, true);
                break;
            case HitZone::LumBar:
                st.draggingLum = true;
                ::SetCapture(hWnd);
                UpdateFromLumPoint(st, y, true);
                break;
            default:
                ::SetFocus(hWnd);
                break;
            }
            return 0;
        }
        case WM_LBUTTONUP:
            if (st.draggingSpec || st.draggingLum)
            {
                st.draggingSpec = false;
                st.draggingLum = false;
                ::ReleaseCapture();
                ApplyCommitted(st, st.curColor);
                return 0;
            }
            break;
        case WM_SIZE:
            if (wParam != SIZE_MINIMIZED)
            {
                ComputeLayout(st, LOWORD(lParam), HIWORD(lParam));
                ::InvalidateRect(hWnd, nullptr, FALSE);
            }
            return 0;
        case WM_GETMINMAXINFO:
        {
            auto* mmi = reinterpret_cast<MINMAXINFO*>(lParam);
            mmi->ptMinTrackSize.x = st.minWinW;
            mmi->ptMinTrackSize.y = st.minWinH;
            return 0;
        }
        case WM_RBUTTONDOWN:
            if (st.eyedropper) { EndEyedropper(st, true); return 0; }
            break;
        case WM_KEYDOWN:
            if (wParam == VK_ESCAPE)
            {
                if (st.eyedropper) EndEyedropper(st, true);
                else ::DestroyWindow(hWnd);
                return 0;
            }
            if (wParam == VK_RETURN) { ConfirmOk(st); return 0; }
            break;
        case WM_TIMER:
            if (wParam == TIMER_DC_COMP_PULSE)
            {
                st.compPulseTicks--;
                st.compPulseOn = !st.compPulseOn;
                if (st.compPulseTicks <= 0)
                {
                    ::KillTimer(hWnd, TIMER_DC_COMP_PULSE);
                    st.compPulseOn = false;
                }
                ::InvalidateRect(hWnd, nullptr, FALSE);
                return 0;
            }
            break;
        case WM_CLOSE:
            if (st.eyedropper) EndEyedropper(st, true);
            ::DestroyWindow(hWnd);
            return 0;
        case WM_DESTROY:
        {
            ::KillTimer(hWnd, TIMER_DC_COMP_PULSE);
            st.compPulseOn = false;
            st.compPulseTicks = 0;
            st.compHexIdx = -1;
            if (st.draggingSpec || st.draggingLum || st.eyedropper)
            {
                st.draggingSpec = false;
                st.draggingLum = false;
                st.eyedropper = false;
                ::ReleaseCapture();
            }
            if (st.hSpecBmp) { ::DeleteObject(st.hSpecBmp); st.hSpecBmp = nullptr; }
            if (st.hFont) { ::DeleteObject(st.hFont); st.hFont = nullptr; }
            if (st.hBoldFont) { ::DeleteObject(st.hBoldFont); st.hBoldFont = nullptr; }
            if (st.hSmallFont) { ::DeleteObject(st.hSmallFont); st.hSmallFont = nullptr; }
            if (st.hEditBrush) { ::DeleteObject(st.hEditBrush); st.hEditBrush = nullptr; }
            st.hEdHex = st.hEdH = st.hEdS = st.hEdL = st.hEdR = st.hEdG = st.hEdB = nullptr;
            st.hWnd = nullptr;
            st.targetKey.clear();
            st.hasLastOwnerRect = false;
            st.specBmpW = st.specBmpH = 0;
            HWND hOwner = st.hOwner;
            auto onClose = std::move(st.onClose);
            st.onClose = nullptr;
            st.onOk = nullptr;
            st.onPreview = nullptr;
            st.trackingLeave = false;
            st.hoverPreviewActive = false;
            if (onClose && (!hOwner || ::IsWindow(hOwner)))
                onClose();
            return 0;
        }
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
        if (st.hWnd && ::IsWindow(st.hWnd))
        {
            auto tx = LocalizedExtras::GetColorPickerTexts();
            ::SetWindowTextW(st.hWnd, tx.title);
            int reqW = MeasureRequiredClientWidth(st);
            RECT rcC{};
            ::GetClientRect(st.hWnd, &rcC);
            int clientW = (std::max)(reqW, static_cast<int>(rcC.right - rcC.left));
            int baseH = Sc(st, 408);
            int tipH = MeasureTipBarHeight(st, clientW - Sc(st, 28));
            int reqH = baseH + (tipH > Sc(st, 36) ? (tipH - Sc(st, 36)) : 0);
            int clientH = (std::max)(reqH, static_cast<int>(rcC.bottom - rcC.top));
            DWORD style = static_cast<DWORD>(::GetWindowLongPtrW(st.hWnd, GWL_STYLE));
            RECT rcMin{ 0, 0, reqW, reqH };
            ::AdjustWindowRectEx(&rcMin, style, FALSE, 0);
            st.minWinW = rcMin.right - rcMin.left;
            st.minWinH = rcMin.bottom - rcMin.top;
            RECT rcF{ 0, 0, clientW, clientH };
            ::AdjustWindowRectEx(&rcF, style, FALSE, 0);
            ::SetWindowPos(st.hWnd, nullptr, 0, 0, rcF.right - rcF.left, rcF.bottom - rcF.top, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
            ComputeLayout(st, clientW, clientH);
            ::InvalidateRect(st.hWnd, nullptr, FALSE);
        }
    }

    inline int FindClosestHexIndex(const State& st, COLORREF target)
    {
        if (st.hexCells.empty()) return -1;
        int tr = GetRValue(target), tg = GetGValue(target), tb = GetBValue(target);
        int bestIdx = -1;
        int bestDist = 0x7FFFFFFF;
        for (int i = 0; i < static_cast<int>(st.hexCells.size()); ++i)
        {
            COLORREF c = st.hexCells[i].clr;
            if (c == target) return i;
            int dr = tr - GetRValue(c);
            int dg = tg - GetGValue(c);
            int db = tb - GetBValue(c);
            int d = dr * dr + dg * dg + db * db;
            if (d < bestDist) { bestDist = d; bestIdx = i; }
        }
        return bestIdx;
    }

    inline void ComputeDockedPos(HWND hOwner, int winW, int winH, int& outX, int& outY)
    {
        outX = 220;
        outY = 180;
        if (!hOwner || !::IsWindow(hOwner))
            return;
        RECT rcOwner{};
        if (!::GetWindowRect(hOwner, &rcOwner))
            return;
        HMONITOR hMon = ::MonitorFromWindow(hOwner, MONITOR_DEFAULTTONEAREST);
        MONITORINFO mi{ sizeof(mi) };
        RECT rcWork{ 0, 0, 1920, 1040 };
        if (hMon && ::GetMonitorInfoW(hMon, &mi)) rcWork = mi.rcWork;
        outX = rcOwner.right + 12;
        if (outX + winW > rcWork.right - 8) outX = rcOwner.left - winW - 12;
        if (outX < rcWork.left + 8) outX = rcWork.left + ((rcWork.right - rcWork.left) - winW) / 2;
        outY = rcOwner.top + ((rcOwner.bottom - rcOwner.top) - winH) / 2;
        if (outY + winH > rcWork.bottom - 8) outY = rcWork.bottom - 8 - winH;
        if (outY < rcWork.top + 8) outY = rcWork.top + 8;
    }

    inline bool DidOwnerMove(const State& st, HWND newOwner, RECT& outCurOwner)
    {
        outCurOwner = {};
        if (!newOwner || !::IsWindow(newOwner) || !::GetWindowRect(newOwner, &outCurOwner))
            return false;
        if (!st.hasLastOwnerRect || newOwner != st.hOwner)
            return true;
        return outCurOwner.left != st.lastOwnerRect.left || outCurOwner.top != st.lastOwnerRect.top
            || outCurOwner.right != st.lastOwnerRect.right || outCurOwner.bottom != st.lastOwnerRect.bottom;
    }

    inline void OpenModeless(
        COLORREF clrInit,
        HWND hOwner,
        std::function<void(COLORREF)> onOk,
        std::function<void()> onClose = nullptr,
        COLORREF companionColor = CLR_INVALID,
        std::function<void(COLORREF)> onPreview = nullptr,
        const std::wstring& targetKey = L"")
    {
        State& st = GetState();
        HWND newOwner = (hOwner && ::IsWindow(hOwner)) ? hOwner : nullptr;
        int newDpi = newOwner ? static_cast<int>(::GetDpiForWindow(newOwner)) : theApp.DPI(96);
        if (newDpi <= 0) newDpi = 96;
        RECT rcCurOwner{};
        bool ownerMoved = DidOwnerMove(st, newOwner, rcCurOwner);

        // If the user clicks the exact same swatch/option again, keep the window completely still
        // (zero close/reopen flicker, zero shrink animation), re-dock ONLY if the owner moved,
        // and always re-pulse the neighbor color 3 times
        if (st.hWnd && ::IsWindow(st.hWnd) && st.dpi == newDpi && !targetKey.empty() && st.targetKey == targetKey)
        {
            ::KillTimer(st.hWnd, TIMER_DC_COMP_PULSE);
            RevertPreviewToCur(st);
            st.origColor = clrInit;
            st.curColor = clrInit;
            st.previewColor = clrInit;
            st.companionColor = companionColor;
            st.onOk = std::move(onOk);
            st.onClose = std::move(onClose);
            st.onPreview = std::move(onPreview);
            RgbToHsl(clrInit, st.hue, st.sat, st.lum);
            SyncEditsFromColor(st);
            if (ownerMoved && newOwner)
            {
                RECT rcSelf{};
                if (::GetWindowRect(st.hWnd, &rcSelf))
                {
                    int nx = 0, ny = 0;
                    ComputeDockedPos(newOwner, rcSelf.right - rcSelf.left, rcSelf.bottom - rcSelf.top, nx, ny);
                    ::SetWindowPos(st.hWnd, nullptr, nx, ny, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
                }
                st.lastOwnerRect = rcCurOwner;
                st.hasLastOwnerRect = true;
            }
            st.compHexIdx = -1;
            st.compPulseOn = false;
            st.compPulseTicks = 0;
            if (st.companionColor != CLR_INVALID)
            {
                st.compHexIdx = FindClosestHexIndex(st, st.companionColor);
                if (st.compHexIdx >= 0)
                {
                    st.compPulseOn = true;
                    st.compPulseTicks = 5; // 3 crisp reference blinks on every click
                    ::SetTimer(st.hWnd, TIMER_DC_COMP_PULSE, 220, nullptr);
                }
            }
            if (st.hOwner && ::IsWindow(st.hOwner))
                ::EnableWindow(st.hOwner, TRUE);
            if (::IsIconic(st.hWnd))
                ::ShowWindow(st.hWnd, SW_RESTORE);
            ::InvalidateRect(st.hWnd, nullptr, FALSE);
            return;
        }

        // Preserve user-dragged picker position ONLY if the owner window did not move;
        // if the owner moved, re-dock beside it when clicking a color
        bool keepPrevPos = false;
        RECT rcPrev{};
        if (st.hWnd && ::IsWindow(st.hWnd) && !ownerMoved)
        {
            keepPrevPos = (::GetWindowRect(st.hWnd, &rcPrev) != FALSE);
        }

        CloseIfOpen();

        static const wchar_t* kCls = L"MetricsMonitorDarkColorDlg";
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

        st.dpi = newDpi;
        st.hOwner = newOwner;
        st.targetKey = targetKey;
        st.origColor = clrInit;
        st.curColor = clrInit;
        st.previewColor = clrInit;
        st.hoverPreviewActive = false;
        st.trackingLeave = false;
        st.companionColor = companionColor;
        st.compHexIdx = -1;
        st.compPulseTicks = 0;
        st.compPulseOn = false;
        st.hue = 0.0;
        RgbToHsl(clrInit, st.hue, st.sat, st.lum);
        st.activeTab = 0;
        st.hoverZone = HitZone::None;
        st.hoverHex = -1;
        st.onOk = std::move(onOk);
        st.onClose = std::move(onClose);
        st.onPreview = std::move(onPreview);

        st.hFont = ::CreateFontW(-::MulDiv(9, st.dpi, 72), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
        st.hBoldFont = ::CreateFontW(-::MulDiv(9, st.dpi, 72), 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
        st.hSmallFont = ::CreateFontW(-::MulDiv(9, st.dpi, 72), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
        st.hEditBrush = ::CreateSolidBrush(RGB(20, 20, 20));

        int clientW = Sc(st, 476);
        int clientH = Sc(st, 408);
        DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_THICKFRAME | WS_CLIPCHILDREN;
        RECT rcW{ 0, 0, clientW, clientH };
        ::AdjustWindowRectEx(&rcW, style, FALSE, 0);
        int winW = rcW.right - rcW.left;
        int winH = rcW.bottom - rcW.top;
        st.minWinW = winW;
        st.minWinH = winH;

        int posX = 220, posY = 180;
        if (keepPrevPos)
        {
            posX = rcPrev.left;
            posY = rcPrev.top;
        }
        else if (st.hOwner && ::IsWindow(st.hOwner))
        {
            ComputeDockedPos(st.hOwner, winW, winH, posX, posY);
        }
        if (st.hOwner && ::IsWindow(st.hOwner))
        {
            st.hasLastOwnerRect = (::GetWindowRect(st.hOwner, &st.lastOwnerRect) != FALSE);
        }

        auto tx = LocalizedExtras::GetColorPickerTexts();
        st.hWnd = ::CreateWindowExW(0, kCls, tx.title, style, posX, posY, winW, winH,
            st.hOwner, nullptr, ::GetModuleHandleW(nullptr), nullptr);
        if (!st.hWnd) return;

        DarkMode::AllowDarkModeForWnd(st.hWnd);
        DarkMode::ApplyDarkTitleBar(st.hWnd);
        DWORD roundPref = 2; // DWMWCP_ROUND (keeps standard DWM switch transition when changing option)
        ::DwmSetWindowAttribute(st.hWnd, 33, &roundPref, sizeof(roundPref));
        if (HICON hIcon = theApp.GetMenuIcon(IDI_SETTINGS))
            ::SendMessageW(st.hWnd, WM_SETICON, ICON_SMALL, reinterpret_cast<LPARAM>(hIcon));

        st.hEdHex = CreateDarkEdit(st, IDC_DC_HEX, false);
        ::ShowWindow(st.hEdHex, SW_SHOW);
        st.hEdH = CreateDarkEdit(st, IDC_DC_H, true);
        st.hEdS = CreateDarkEdit(st, IDC_DC_S, true);
        st.hEdL = CreateDarkEdit(st, IDC_DC_L, true);
        st.hEdR = CreateDarkEdit(st, IDC_DC_R, true);
        st.hEdG = CreateDarkEdit(st, IDC_DC_G, true);
        st.hEdB = CreateDarkEdit(st, IDC_DC_B, true);

        ComputeLayout(st, clientW, clientH);
        SyncEditsFromColor(st);
        ApplyTabVisibility(st);
        // Re-check final required width & tip bar height after font creation (guarantees zero clipping in all 21 languages)
        int reqClientW = MeasureRequiredClientWidth(st);
        if (reqClientW > clientW) clientW = reqClientW;
        st.tipBarH = MeasureTipBarHeight(st, clientW - Sc(st, 28));
        if (st.tipBarH > Sc(st, 36))
            clientH += (st.tipBarH - Sc(st, 36));
        RECT rcAdj{ 0, 0, clientW, clientH };
        ::AdjustWindowRectEx(&rcAdj, style, FALSE, 0);
        st.minWinW = rcAdj.right - rcAdj.left;
        st.minWinH = rcAdj.bottom - rcAdj.top;
        ::SetWindowPos(st.hWnd, nullptr, 0, 0, st.minWinW, st.minWinH, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
        ComputeLayout(st, clientW, clientH);

        // Pulse the companion (neighbor label/value) color 3 times in Standard hex grid when provided
        if (st.companionColor != CLR_INVALID)
        {
            st.compHexIdx = FindClosestHexIndex(st, st.companionColor);
            if (st.compHexIdx >= 0)
            {
                st.compPulseOn = true;
                st.compPulseTicks = 5; // ON(init) -> OFF -> ON -> OFF -> ON -> OFF = 3 crisp blinks
                ::SetTimer(st.hWnd, TIMER_DC_COMP_PULSE, 220, nullptr);
            }
        }

        // Keep owner window 100% enabled and draggable in real time
        if (st.hOwner && ::IsWindow(st.hOwner))
            ::EnableWindow(st.hOwner, TRUE);

        ::ShowWindow(st.hWnd, SW_SHOW);
        ::UpdateWindow(st.hWnd);
    }
}
