#pragma once

#include "stdafx.h"
#include "MetricsMonitor.h"
#include "MetricsMonitorDlg.h"
#include "OptionsDlg.h"
#include "SkinDlg.h"
#include "SkinManager.h"
#include "CMFCColorDialogEx.h"
#include "DarkFontDlg.h"
#include "DarkModeHelper.h"
#include "LocalizedExtras.h"
#include <gdiplus.h>
#include <vector>
#include <set>
#include <algorithm>

// Unified native Win32 dark modeless panel combining Visibility (checkboxes + active dot),
// Order (Taskbar Up/Down), Editable Labels (double-click inline edit + Abbreviate toggle),
// and Independent Label/Value Colors (single-click swatches) for both Desktop Widget and Taskbar.
namespace UnifiedMetricsDlg
{
    constexpr UINT IDC_UM_GRID     = 0x7901;
    constexpr UINT IDC_UM_ABBREV   = 0x7902;
    constexpr UINT IDC_UM_UP       = 0x7903;
    constexpr UINT IDC_UM_DOWN     = 0x7904;
    constexpr UINT IDC_UM_RESET        = 0x7905;
    constexpr UINT IDC_UM_CLOSE        = 0x7906;
    constexpr UINT IDC_UM_EDIT         = 0x7907;
    constexpr UINT IDC_UM_BOLD         = 0x7908;
    constexpr UINT IDC_UM_RESTORE_PREV = 0x7909;
    constexpr UINT IDC_UM_FONT         = 0x790A;
    constexpr UINT_PTR TIMER_UM_PULSE  = 0x7911;

    struct RestoreSnapshot
    {
        bool valid{ false };
        // Widget snapshot fields
        DisplayItemSet widgetHidden;
        std::vector<int> widgetOrder;
        bool abbrev{ true };
        bool bold{ false };
        bool specEach{ true };
        DispStrings dispStr;
        std::map<CommonDisplayItem, COLORREF> mainLbl;
        std::map<CommonDisplayItem, COLORREF> mainVal;
        // Taskbar snapshot fields
        std::vector<int> tbOrder;
        DisplayItemSet tbDisplayItem;
        StringSet tbPluginDisplayItem;
        std::map<CommonDisplayItem, TaskbarItemColor> tbColors;
    };

    struct State
    {
        bool isDesktop{ false };
        HWND hWnd{ nullptr };
        HWND hGrid{ nullptr };
        HWND hChkAbbrev{ nullptr };
        HWND hChkBold{ nullptr };
        HWND hBtnUp{ nullptr };
        HWND hBtnDown{ nullptr };
        HWND hBtnReset{ nullptr };
        HWND hBtnRestorePrev{ nullptr };
        HWND hBtnFont{ nullptr };
        HWND hBtnClose{ nullptr };
        RestoreSnapshot prevSnap;
        HWND hInlineEdit{ nullptr };
        HFONT hFont{ nullptr };
        HFONT hBoldFont{ nullptr };
        HFONT hTitleFont{ nullptr };
        HFONT hSmallFont{ nullptr };
        HBRUSH hEditBrush{ nullptr };
        int editRow{ -1 };
        bool committingEdit{ false };

        std::vector<CommonDisplayItem> items;
        int selectedRow{ -1 };
        int selectedCol{ -1 };
        int pulseRow{ -1 };
        bool pulseOn{ false };
        int headerH{ 28 };
        int rowH{ 25 };
        int topBandH{ 46 };
        int actionBandH{ 34 };
        int footerH{ 48 };
        int tipsCardH{ 82 };
        int minWinW{ 620 };
        int minWinH{ 420 };
        int minColW0{ 190 };
        int minColW1{ 110 };
        int minColW2{ 108 };
        int minColW3{ 108 };
        int colW0{ 240 };
        int colW1{ 140 };
        int colW2{ 108 };
        int colW3{ 108 };
    };

    inline State& GetState(bool isDesktop)
    {
        static State s_desktop;
        static State s_taskbar;
        if (s_desktop.isDesktop != true) s_desktop.isDesktop = true;
        if (s_taskbar.isDesktop != false) s_taskbar.isDesktop = false;
        return isDesktop ? s_desktop : s_taskbar;
    }

    inline State* FindStateByWnd(HWND hWnd)
    {
        State& d = GetState(true);
        if (d.hWnd == hWnd) return &d;
        State& t = GetState(false);
        if (t.hWnd == hWnd) return &t;
        return nullptr;
    }

    inline std::wstring StripAmp(const std::wstring& s)
    {
        std::wstring out;
        out.reserve(s.size());
        for (wchar_t ch : s) if (ch != L'&') out.push_back(ch);
        return out;
    }

    inline const std::vector<int>& CanonicalWidgetOrder()
    {
        static const std::vector<int> kOrder = {
            TDI_UP, TDI_DOWN, TDI_TOTAL_SPEED, TDI_TODAY_TRAFFIC,
            TDI_CPU, TDI_GPU_USAGE, TDI_MEMORY, TDI_HDD_USAGE,
            TDI_CPU_TEMP, TDI_GPU_TEMP, TDI_MAIN_BOARD_TEMP, TDI_HDD_TEMP, TDI_CPU_FREQ
        };
        return kOrder;
    }

    inline void CollectItems(State& st)
    {
        st.items.clear();
        if (st.isDesktop)
        {
            std::set<CommonDisplayItem> skinItems;
            if (CMetricsMonitorDlg* pMain = CMetricsMonitorDlg::Instance())
                pMain->GetCurSkin().GetSkinDisplayItems(skinItems);
            const auto& customOrder = theApp.m_cfg_data.m_widget_item_order;
            if (!customOrder.empty())
            {
                for (int rawDi : customOrder)
                {
                    DisplayItem di = static_cast<DisplayItem>(rawDi);
                    CommonDisplayItem ci(di);
                    if (skinItems.find(ci) != skinItems.end()
                        && std::find(st.items.begin(), st.items.end(), ci) == st.items.end())
                    {
                        st.items.push_back(ci);
                    }
                }
            }
            for (int rawDi : CanonicalWidgetOrder())
            {
                CommonDisplayItem ci(static_cast<DisplayItem>(rawDi));
                if (skinItems.find(ci) != skinItems.end()
                    && std::find(st.items.begin(), st.items.end(), ci) == st.items.end())
                {
                    st.items.push_back(ci);
                }
            }
            for (const auto& ci : skinItems)
            {
                if (std::find(st.items.begin(), st.items.end(), ci) == st.items.end())
                    st.items.push_back(ci);
            }
        }
        else
        {
            CTaskbarItemOrderHelper orderHelper(false);
            orderHelper.Init();
            orderHelper.SetOrder(theApp.m_taskbar_data.item_order.GetItemOrderConst());
            for (const auto& item : orderHelper.GetAllDisplayItemsWithOrder())
            {
                if (!item.GetItemName().IsEmpty())
                    st.items.push_back(item);
            }
        }
    }

    inline bool IsItemChecked(const State& st, const CommonDisplayItem& item)
    {
        if (st.isDesktop)
        {
            if (item.IsPlugin())
                return true;
            return !theApp.m_cfg_data.m_widget_hidden_items.Contains(item.ItemType());
        }
        if (item.IsPlugin())
            return item.PluginItem() != nullptr && theApp.m_taskbar_data.plugin_display_item.Contains(item.PluginItem()->GetItemId());
        return theApp.m_taskbar_data.display_item.Contains(item.ItemType());
    }

    inline bool IsItemActiveDot(const State& st, const CommonDisplayItem& item)
    {
        return st.isDesktop
            ? CMetricsMonitorDlg::IsWidgetMetricInUse(item)
            : CMetricsMonitorDlg::IsTaskbarMetricInUse(item);
    }

    inline std::wstring GetItemDisplayText(const State& st, const CommonDisplayItem& item)
    {
        if (st.isDesktop)
            return theApp.m_main_wnd_data.disp_str.GetConst(item);
        return theApp.m_taskbar_data.disp_str.GetConst(item);
    }

    inline void GetItemColors(const State& st, const CommonDisplayItem& item, COLORREF& outLabel, COLORREF& outValue)
    {
        if (st.isDesktop)
        {
            outLabel = RGB(255, 255, 255);
            auto itL = theApp.m_main_wnd_data.text_colors.find(item);
            if (itL != theApp.m_main_wnd_data.text_colors.end())
                outLabel = itL->second;
            outValue = outLabel;
            auto itV = theApp.m_main_wnd_data.text_value_colors.find(item);
            if (itV != theApp.m_main_wnd_data.text_value_colors.end())
                outValue = itV->second;
        }
        else
        {
            outLabel = RGB(255, 255, 255);
            outValue = RGB(255, 255, 255);
            auto it = theApp.m_taskbar_data.text_colors.find(item);
            if (it != theApp.m_taskbar_data.text_colors.end())
            {
                outLabel = it->second.label;
                outValue = it->second.value;
            }
        }
    }

    inline int CountActiveItems(const State& st)
    {
        int n = 0;
        for (const auto& it : st.items)
        {
            if (IsItemActiveDot(st, it))
                n++;
        }
        return n;
    }

    inline void SyncLive(State& st, bool persistSkin = false)
    {
        HWND hOpt = CBaseDialog::GetUniqueHandel(_T("OptionsDlg"));
        COptionsDlg* pOpt = (hOpt != NULL && ::IsWindow(hOpt))
            ? dynamic_cast<COptionsDlg*>(CWnd::FromHandlePermanent(hOpt))
            : nullptr;

        if (st.isDesktop)
        {
            if (persistSkin)
            {
                CSkinManager::Instance().AddSkinSettingData(theApp.m_cfg_data.m_skin_name, theApp.m_main_wnd_data.ToSkinSettingData());
                CSkinManager::Instance().Save();
            }
            if (pOpt)
            {
                pOpt->m_tab1_dlg.m_data.disp_str = theApp.m_main_wnd_data.disp_str;
                pOpt->m_tab1_dlg.m_data.specify_each_item_color = theApp.m_main_wnd_data.specify_each_item_color;
                pOpt->m_tab1_dlg.m_data.text_colors = theApp.m_main_wnd_data.text_colors;
                pOpt->m_tab1_dlg.m_data.text_value_colors = theApp.m_main_wnd_data.text_value_colors;
                pOpt->m_tab1_dlg.CheckDlgButton(IDC_SPECIFY_EACH_ITEM_COLOR_CHECK, theApp.m_main_wnd_data.specify_each_item_color ? BST_CHECKED : BST_UNCHECKED);
                pOpt->m_tab1_dlg.ApplyMainWndColorsLive(theApp.m_main_wnd_data.text_colors, theApp.m_main_wnd_data.text_value_colors);
                pOpt->m_tab1_dlg.SyncWidgetExtrasLive();
                pOpt->SnapshotSavedData();
            }
            if (CMetricsMonitorDlg* pMain = CMetricsMonitorDlg::Instance())
            {
                pMain->SetTextFont();
                pMain->Invalidate(FALSE);
                pMain->UpdateWindow();
            }
        }
        else
        {
            if (pOpt)
            {
                pOpt->m_tab2_dlg.m_data.item_order = theApp.m_taskbar_data.item_order;
                pOpt->m_tab2_dlg.m_data.display_item = theApp.m_taskbar_data.display_item;
                pOpt->m_tab2_dlg.m_data.plugin_display_item = theApp.m_taskbar_data.plugin_display_item;
                pOpt->m_tab2_dlg.m_data.disp_str = theApp.m_taskbar_data.disp_str;
                pOpt->m_tab2_dlg.m_data.specify_each_item_color = theApp.m_taskbar_data.specify_each_item_color;
                pOpt->m_tab2_dlg.m_data.text_colors = theApp.m_taskbar_data.text_colors;
                pOpt->m_tab2_dlg.CheckDlgButton(IDC_SPECIFY_EACH_ITEM_COLOR_CHECK, theApp.m_taskbar_data.specify_each_item_color ? BST_CHECKED : BST_UNCHECKED);
                pOpt->m_tab2_dlg.ApplyTaskbarColorsLive(theApp.m_taskbar_data.text_colors);
                pOpt->SnapshotSavedData();
            }
            if (CMetricsMonitorDlg* pMain = CMetricsMonitorDlg::Instance())
            {
                if (CTaskBarDlg* pTB = pMain->GetTaskbarWindow())
                {
                    pTB->WidthChanged();
                    pTB->Invalidate(FALSE);
                    pTB->UpdateWindow();
                }
            }
        }
        theApp.SaveConfig();
        if (st.hWnd && ::IsWindow(st.hWnd))
            ::InvalidateRect(st.hWnd, nullptr, FALSE);
        if (st.hGrid && ::IsWindow(st.hGrid))
            ::InvalidateRect(st.hGrid, nullptr, FALSE);
    }

    inline void UpdateOrderButtons(State& st)
    {
        int n = static_cast<int>(st.items.size());
        bool canUp = (st.selectedRow > 0 && st.selectedRow < n);
        bool canDown = (st.selectedRow >= 0 && st.selectedRow < n - 1);
        if (st.isDesktop)
        {
            if (canUp && (st.items[st.selectedRow].IsPlugin() || st.items[st.selectedRow - 1].IsPlugin()))
                canUp = false;
            if (canDown && (st.items[st.selectedRow].IsPlugin() || st.items[st.selectedRow + 1].IsPlugin()))
                canDown = false;
        }
        if (st.hBtnUp)
            ::EnableWindow(st.hBtnUp, canUp ? TRUE : FALSE);
        if (st.hBtnDown)
            ::EnableWindow(st.hBtnDown, canDown ? TRUE : FALSE);
    }

    inline int MeasureTextW(HDC hdc, HFONT hFont, const wchar_t* text)
    {
        if (!hdc || !text || !text[0]) return 0;
        HGDIOBJ oldF = hFont ? ::SelectObject(hdc, hFont) : nullptr;
        RECT rc{};
        ::DrawTextW(hdc, text, -1, &rc, DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX);
        if (oldF) ::SelectObject(hdc, oldF);
        return rc.right - rc.left;
    }

    inline int MeasureRequiredClientWidth(State& st, int dpi)
    {
        auto S = [dpi](int v) { return ::MulDiv(v, dpi, 96); };
        int padX = S(14);

        int c0 = S(196), c1 = S(112), c2 = S(104), c3 = S(104);
        int topMinW = S(420), actMinW = S(420), footMinW = S(320);
        if (st.hWnd && ::IsWindow(st.hWnd))
        {
            if (HDC hdc = ::GetDC(st.hWnd))
            {
                CString hdrLbls[4] = {
                    CCommon::LoadText(IDS_ITEM),
                    CCommon::LoadText(IDS_VALUE),
                    CCommon::LoadText(IDS_COLOR_LABEL),
                    CCommon::LoadText(IDS_COLOR_VALUE)
                };
                c0 = (std::max)(c0, MeasureTextW(hdc, st.hBoldFont, hdrLbls[0]) + S(24));
                c1 = (std::max)(c1, MeasureTextW(hdc, st.hBoldFont, hdrLbls[1]) + S(24));
                c2 = (std::max)(c2, MeasureTextW(hdc, st.hBoldFont, hdrLbls[2]) + S(24));
                c3 = (std::max)(c3, MeasureTextW(hdc, st.hBoldFont, hdrLbls[3]) + S(24));

                for (const auto& item : st.items)
                {
                    CString name = item.GetItemName();
                    int nw = MeasureTextW(hdc, st.hFont, name) + S(62); // checkbox + gap + active dot + pad
                    if (nw > c0) c0 = nw;
                    std::wstring dispTxt = GetItemDisplayText(st, item);
                    int vw = MeasureTextW(hdc, st.hFont, dispTxt.c_str()) + S(24);
                    if (vw > c1) c1 = vw;
                }

                CString title = LocalizedExtras::GetMetricOptionsMenuLabel(st.isDesktop);
                int badgeW = MeasureTextW(hdc, st.hBoldFont, L"13 / 13") + S(22);
                topMinW = padX + S(18) + S(9) + MeasureTextW(hdc, st.hTitleFont, title) + S(24) + badgeW + padX;

                int abbrevW = MeasureTextW(hdc, st.hFont, LocalizedExtras::GetAbbreviateShortLabel()) + S(32);
                int boldW = MeasureTextW(hdc, st.hFont, LocalizedExtras::GetBoldShortLabel()) + S(32);
                actMinW = padX + abbrevW + S(16) + boldW + padX;
                {
                    std::wstring upTxt = StripAmp(theApp.m_str_table.LoadText(L"TXT_MOVE_UP_BUTTON"));
                    std::wstring dnTxt = StripAmp(theApp.m_str_table.LoadText(L"TXT_MOVE_DOWN_BUTTON"));
                    int wUp = (std::max)(S(92), MeasureTextW(hdc, st.hFont, upTxt.c_str()) + S(28));
                    int wDn = (std::max)(S(92), MeasureTextW(hdc, st.hFont, dnTxt.c_str()) + S(28));
                    actMinW += S(28) + wUp + S(8) + wDn;
                }

                std::wstring rst = theApp.m_str_table.LoadText(L"TXT_RESTORE_DEFAULT_BUTTON");
                if (rst.empty()) rst = theApp.m_str_table.LoadText(L"TXT_RESTORE_DEFAULT");
                if (rst.empty()) rst = L"Restaurar Padr\u00E3o";
                std::wstring cls = theApp.m_str_table.LoadText(L"TXT_CLOSE");
                if (cls.empty()) cls = L"Fechar";
                std::wstring fnt = theApp.m_str_table.LoadText(L"TXT_SET_FONT_BUTTON");
                if (fnt.empty()) fnt = L"Escolher Fonte...";
                int wRst = (std::max)(S(108), MeasureTextW(hdc, st.hFont, StripAmp(rst).c_str()) + S(28));
                int wRstPrev = (std::max)(S(120), MeasureTextW(hdc, st.hFont, LocalizedExtras::GetRestorePreviousStateLabel()) + S(28));
                int wFont = (std::max)(S(106), MeasureTextW(hdc, st.hFont, StripAmp(fnt).c_str()) + S(28));
                int wCls = (std::max)(S(84), MeasureTextW(hdc, st.hFont, StripAmp(cls).c_str()) + S(30));
                footMinW = padX + wRst + S(8) + wRstPrev + S(16) + wFont + S(8) + wCls + padX;

                ::ReleaseDC(st.hWnd, hdc);
            }
        }

        st.minColW0 = c0;
        st.minColW1 = c1;
        st.minColW2 = c2;
        st.minColW3 = c3;
        int gridMinW = 2 + c0 + c1 + c2 + c3;
        int needed = (std::max)({ S(612), gridMinW + padX * 2, topMinW, actMinW, footMinW });

        HMONITOR hMon = st.hWnd ? ::MonitorFromWindow(st.hWnd, MONITOR_DEFAULTTONEAREST) : nullptr;
        if (!hMon)
        {
            POINT pt{}; ::GetCursorPos(&pt);
            hMon = ::MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
        }
        MONITORINFO mi{ sizeof(mi) };
        if (hMon && ::GetMonitorInfoW(hMon, &mi))
        {
            int maxClientW = (mi.rcWork.right - mi.rcWork.left) - S(40);
            if (maxClientW > S(480) && needed > maxClientW)
                needed = maxClientW;
        }
        return needed;
    }

    inline void UpdateColumns(State& st, int gridW)
    {
        int inner = (std::max)(200, gridW - 2);
        int baseSum = st.minColW0 + st.minColW1 + st.minColW2 + st.minColW3;
        if (baseSum <= 0)
        {
            st.colW0 = inner * 40 / 100;
            st.colW1 = inner * 22 / 100;
            st.colW2 = (inner - st.colW0 - st.colW1) / 2;
            st.colW3 = inner - st.colW0 - st.colW1 - st.colW2;
            return;
        }
        if (inner <= baseSum)
        {
            st.colW0 = st.minColW0;
            st.colW1 = st.minColW1;
            st.colW2 = st.minColW2;
            st.colW3 = (std::max)(60, inner - st.colW0 - st.colW1 - st.colW2);
            return;
        }
        int extra = inner - baseSum;
        int e0 = extra * 40 / 100;
        int e1 = extra * 22 / 100;
        int e2 = (extra - e0 - e1) / 2;
        int e3 = extra - e0 - e1 - e2;
        st.colW0 = st.minColW0 + e0;
        st.colW1 = st.minColW1 + e1;
        st.colW2 = st.minColW2 + e2;
        st.colW3 = st.minColW3 + e3;
    }

    inline void CommitInlineEdit(State& st, bool save)
    {
        if (st.committingEdit || !st.hInlineEdit || !::IsWindow(st.hInlineEdit))
            return;
        st.committingEdit = true;
        int row = st.editRow;
        HWND hEd = st.hInlineEdit;
        st.hInlineEdit = nullptr;
        st.editRow = -1;
        if (save && row >= 0 && row < static_cast<int>(st.items.size()))
        {
            int len = ::GetWindowTextLengthW(hEd);
            std::wstring val(static_cast<size_t>((std::max)(0, len)) + 1, L'\0');
            if (len > 0)
                ::GetWindowTextW(hEd, &val[0], len + 1);
            val.resize(static_cast<size_t>((std::max)(0, len)));
            if (st.isDesktop)
                theApp.m_main_wnd_data.disp_str.Get(st.items[row]) = val;
            else
                theApp.m_taskbar_data.disp_str.Get(st.items[row]) = val;
            SyncLive(st, st.isDesktop);
        }
        ::DestroyWindow(hEd);
        st.committingEdit = false;
        if (st.hGrid && ::IsWindow(st.hGrid))
        {
            ::SetFocus(st.hGrid);
            ::InvalidateRect(st.hGrid, nullptr, FALSE);
        }
    }

    inline LRESULT CALLBACK InlineEditProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam, UINT_PTR uId, DWORD_PTR dwRef)
    {
        State* st = reinterpret_cast<State*>(dwRef);
        if (msg == WM_KEYDOWN)
        {
            if (wParam == VK_RETURN && st)
            {
                CommitInlineEdit(*st, true);
                return 0;
            }
            if (wParam == VK_ESCAPE && st)
            {
                CommitInlineEdit(*st, false);
                return 0;
            }
        }
        else if (msg == WM_KILLFOCUS && st)
        {
            CommitInlineEdit(*st, true);
            return 0;
        }
        else if (msg == WM_NCDESTROY)
        {
            ::RemoveWindowSubclass(hWnd, InlineEditProc, uId);
        }
        return ::DefSubclassProc(hWnd, msg, wParam, lParam);
    }

    inline void StartInlineEdit(State& st, int row)
    {
        if (row < 0 || row >= static_cast<int>(st.items.size()) || !st.hGrid)
            return;
        CommitInlineEdit(st, true);
        int dpi = static_cast<int>(::GetDpiForWindow(st.hWnd));
        if (dpi <= 0) dpi = 96;
        auto S = [dpi](int v) { return ::MulDiv(v, dpi, 96); };

        int x = 1 + st.colW0 + S(1);
        int y = 1 + st.headerH + row * st.rowH + S(2);
        int w = (std::max)(40, st.colW1 - S(2));
        int h = (std::max)(16, st.rowH - S(4));
        std::wstring cur = GetItemDisplayText(st, st.items[row]);
        st.editRow = row;
        st.hInlineEdit = ::CreateWindowExW(0, L"EDIT", cur.c_str(),
            WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL | ES_LEFT,
            x, y, w, h, st.hGrid, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(IDC_UM_EDIT)),
            ::GetModuleHandleW(nullptr), nullptr);
        if (st.hInlineEdit)
        {
            if (st.hFont)
                ::SendMessageW(st.hInlineEdit, WM_SETFONT, reinterpret_cast<WPARAM>(st.hFont), FALSE);
            ::SetWindowSubclass(st.hInlineEdit, InlineEditProc, 1, reinterpret_cast<DWORD_PTR>(&st));
            ::SetFocus(st.hInlineEdit);
            ::SendMessageW(st.hInlineEdit, EM_SETSEL, 0, -1);
        }
    }

    inline void ToggleRow(State& st, int row)
    {
        if (row < 0 || row >= static_cast<int>(st.items.size()))
            return;
        const auto& item = st.items[row];
        if (st.isDesktop)
        {
            if (item.IsPlugin())
                return;
            DisplayItem di = item.ItemType();
            if (theApp.m_cfg_data.m_widget_hidden_items.Contains(di))
                theApp.m_cfg_data.m_widget_hidden_items.Remove(di);
            else
                theApp.m_cfg_data.m_widget_hidden_items.Add(di);
        }
        else
        {
            bool cur = IsItemChecked(st, item);
            if (item.IsPlugin())
            {
                if (item.PluginItem())
                    theApp.m_taskbar_data.plugin_display_item.SetStrContained(item.PluginItem()->GetItemId(), !cur);
            }
            else
            {
                if (cur)
                    theApp.m_taskbar_data.display_item.Remove(item.ItemType());
                else
                    theApp.m_taskbar_data.display_item.Add(item.ItemType());
            }
            if (theApp.m_taskbar_data.display_item.IsEmpty() && theApp.m_taskbar_data.plugin_display_item.data().empty())
                theApp.m_taskbar_data.display_item.Add(TDI_UP);
        }
        SyncLive(st, false);
    }

    inline void PulseSingle(State& st, int row)
    {
        if (!st.hWnd || !::IsWindow(st.hWnd) || row < 0 || row >= static_cast<int>(st.items.size()))
            return;
        st.pulseRow = row;
        st.pulseOn = true;
        ::KillTimer(st.hWnd, TIMER_UM_PULSE);
        ::SetTimer(st.hWnd, TIMER_UM_PULSE, 180, nullptr);
        if (st.hGrid)
            ::InvalidateRect(st.hGrid, nullptr, FALSE);
    }

    inline void RepaintColorOnly(bool isDesktop)
    {
        State& cur = GetState(isDesktop);
        if (cur.hGrid && ::IsWindow(cur.hGrid))
            ::InvalidateRect(cur.hGrid, nullptr, FALSE);
        if (CMetricsMonitorDlg* pMain = CMetricsMonitorDlg::Instance())
        {
            if (isDesktop)
            {
                pMain->Invalidate(FALSE);
                pMain->UpdateWindow();
            }
            else if (CTaskBarDlg* pTB = pMain->GetTaskbarWindow())
            {
                pTB->Invalidate(FALSE);
                pTB->UpdateWindow();
            }
        }
    }

    inline void PickColor(State& st, int row, bool isValueCol)
    {
        if (row < 0 || row >= static_cast<int>(st.items.size()) || !st.hWnd || !::IsWindow(st.hWnd))
            return;
        CommonDisplayItem item = st.items[row];
        bool isDesktop = st.isDesktop;
        COLORREF curLbl = RGB(255, 255, 255), curVal = RGB(255, 255, 255);
        GetItemColors(st, item, curLbl, curVal);
        COLORREF startClr = isValueCol ? curVal : curLbl;
        COLORREF companionClr = isValueCol ? curLbl : curVal;

        // Track ONLY this single cell so closing/switching never overwrites other rows (e.g. after Restore Default)
        struct Snap {
            COLORREF color;
            bool previewDirty;
        };
        auto committed = std::make_shared<Snap>(Snap{ startClr, false });

        auto applyInMemory = [isDesktop, item, isValueCol](COLORREF clr) {
            State& cur = GetState(isDesktop);
            if (!cur.hWnd || !::IsWindow(cur.hWnd))
                return;
            if (isDesktop)
            {
                theApp.m_main_wnd_data.specify_each_item_color = true;
                for (const auto& it : cur.items)
                {
                    if (theApp.m_main_wnd_data.text_colors.find(it) == theApp.m_main_wnd_data.text_colors.end())
                        theApp.m_main_wnd_data.text_colors[it] = RGB(255, 255, 255);
                    if (theApp.m_main_wnd_data.text_value_colors.find(it) == theApp.m_main_wnd_data.text_value_colors.end())
                        theApp.m_main_wnd_data.text_value_colors[it] = theApp.m_main_wnd_data.text_colors[it];
                }
                if (isValueCol)
                    theApp.m_main_wnd_data.text_value_colors[item] = clr;
                else
                    theApp.m_main_wnd_data.text_colors[item] = clr;
            }
            else
            {
                theApp.m_taskbar_data.specify_each_item_color = true;
                for (const auto& it : cur.items)
                {
                    if (theApp.m_taskbar_data.text_colors.find(it) == theApp.m_taskbar_data.text_colors.end())
                        theApp.m_taskbar_data.text_colors[it] = TaskbarItemColor{ RGB(255, 255, 255), RGB(255, 255, 255) };
                }
                if (isValueCol)
                    theApp.m_taskbar_data.text_colors[item].value = clr;
                else
                    theApp.m_taskbar_data.text_colors[item].label = clr;
            }
            RepaintColorOnly(isDesktop);
        };

        std::wstring targetKey = (isDesktop ? L"W:" : L"T:");
        const wchar_t* iniKey = item.GetItemIniKeyName();
        targetKey += (iniKey ? iniKey : L"");
        targetKey += (isValueCol ? L":V" : L":L");

        CMFCColorDialogEx::OpenModeless(startClr, st.hWnd,
            [isDesktop, applyInMemory, committed](COLORREF picked) {
                State& cur = GetState(isDesktop);
                if (!cur.hWnd || !::IsWindow(cur.hWnd))
                    return;
                committed->color = picked;
                committed->previewDirty = false;
                applyInMemory(picked);
                SyncLive(cur, isDesktop);
            },
            [applyInMemory, committed]() {
                if (!committed->previewDirty)
                    return;
                committed->previewDirty = false;
                applyInMemory(committed->color);
            },
            companionClr,
            [applyInMemory, committed](COLORREF clr) {
                committed->previewDirty = true;
                applyInMemory(clr);
            },
            targetKey);
    }

    inline void MoveSelectedRow(State& st, int delta)
    {
        CommitInlineEdit(st, true);
        int idx = st.selectedRow;
        int n = static_cast<int>(st.items.size());
        if (idx < 0 || idx >= n || idx + delta < 0 || idx + delta >= n)
            return;
        if (st.isDesktop)
        {
            if (st.items[idx].IsPlugin() || st.items[idx + delta].IsPlugin())
                return;
            // Build full canonical order seeded with existing custom order so other skins stay intact
            const auto& canonical = CanonicalWidgetOrder();
            std::vector<int> fullOrder;
            fullOrder.reserve(canonical.size());
            for (int rawDi : theApp.m_cfg_data.m_widget_item_order)
            {
                if (std::find(canonical.begin(), canonical.end(), rawDi) != canonical.end()
                    && std::find(fullOrder.begin(), fullOrder.end(), rawDi) == fullOrder.end())
                {
                    fullOrder.push_back(rawDi);
                }
            }
            for (int rawDi : canonical)
            {
                if (std::find(fullOrder.begin(), fullOrder.end(), rawDi) == fullOrder.end())
                    fullOrder.push_back(rawDi);
            }
            int diA = static_cast<int>(st.items[idx].ItemType());
            int diB = static_cast<int>(st.items[idx + delta].ItemType());
            auto itA = std::find(fullOrder.begin(), fullOrder.end(), diA);
            auto itB = std::find(fullOrder.begin(), fullOrder.end(), diB);
            if (itA == fullOrder.end() || itB == fullOrder.end())
                return;
            std::iter_swap(itA, itB);
            if (fullOrder == canonical)
                theApp.m_cfg_data.m_widget_item_order.clear();
            else
                theApp.m_cfg_data.m_widget_item_order = std::move(fullOrder);
            st.selectedRow = idx + delta;
            CollectItems(st);
            UpdateOrderButtons(st);
            SyncLive(st, false);
            PulseSingle(st, st.selectedRow);
            return;
        }
        auto& ord = theApp.m_taskbar_data.item_order.GetItemOrder();
        int ordN = static_cast<int>(ord.size());
        if (idx >= ordN || idx + delta >= ordN)
            return;
        std::swap(ord[idx], ord[idx + delta]);
        st.selectedRow = idx + delta;
        CollectItems(st);
        UpdateOrderButtons(st);
        SyncLive(st, false);
        PulseSingle(st, st.selectedRow);
    }

    inline void ToggleAbbreviate(State& st)
    {
        CommitInlineEdit(st, true);
        bool checked = (st.hChkAbbrev && ::SendMessageW(st.hChkAbbrev, BM_GETCHECK, 0, 0) == BST_CHECKED);
        if (st.isDesktop)
        {
            theApp.m_general_data.abbreviate_metric_names = checked;
            if (CMetricsMonitorDlg* pMain = CMetricsMonitorDlg::Instance())
                pMain->ApplyMetricLabelMode(false);
            HWND hSkin = CBaseDialog::GetUniqueHandel(_T("SkinDlg"));
            if (hSkin != NULL && ::IsWindow(hSkin))
            {
                if (auto* pSkin = dynamic_cast<CSkinDlg*>(CWnd::FromHandlePermanent(hSkin)))
                    pSkin->SyncCompactCheckbox();
            }
            SyncLive(st, true);
        }
        else
        {
            theApp.m_general_data.abbreviate_taskbar_metric_names = checked;
            static const DisplayItem kTargets[] = {
                TDI_TODAY_TRAFFIC, TDI_MEMORY, TDI_HDD_USAGE, TDI_HDD_TEMP, TDI_MAIN_BOARD_TEMP, TDI_CPU_FREQ
            };
            for (DisplayItem di : kTargets)
            {
                CommonDisplayItem ci(di);
                theApp.m_taskbar_data.disp_str.Get(ci) = checked
                    ? LocalizedExtras::GetShortMetricLabel(di)
                    : ci.DefaultString(false);
            }
            SyncLive(st, false);
        }
    }

    inline void ToggleBold(State& st)
    {
        CommitInlineEdit(st, true);
        bool checked = (st.hChkBold && ::SendMessageW(st.hChkBold, BM_GETCHECK, 0, 0) == BST_CHECKED);
        if (st.isDesktop)
        {
            theApp.m_main_wnd_data.font.bold = checked;
            CSkinManager::Instance().AddSkinSettingData(theApp.m_cfg_data.m_skin_name, theApp.m_main_wnd_data.ToSkinSettingData());
            CSkinManager::Instance().Save();
            HWND hOpt = CBaseDialog::GetUniqueHandel(_T("OptionsDlg"));
            if (hOpt != NULL && ::IsWindow(hOpt))
            {
                if (COptionsDlg* pOpt = dynamic_cast<COptionsDlg*>(CWnd::FromHandlePermanent(hOpt)))
                {
                    pOpt->m_tab1_dlg.m_data.font.bold = checked;
                    pOpt->SnapshotSavedData();
                }
            }
            if (CMetricsMonitorDlg* pMain = CMetricsMonitorDlg::Instance())
            {
                pMain->SetTextFont();
                pMain->Invalidate(FALSE);
                pMain->UpdateWindow();
            }
        }
        else
        {
            theApp.m_taskbar_data.font.bold = checked;
            HWND hOpt = CBaseDialog::GetUniqueHandel(_T("OptionsDlg"));
            if (hOpt != NULL && ::IsWindow(hOpt))
            {
                if (COptionsDlg* pOpt = dynamic_cast<COptionsDlg*>(CWnd::FromHandlePermanent(hOpt)))
                {
                    pOpt->m_tab2_dlg.m_data.font.bold = checked;
                    pOpt->SnapshotSavedData();
                }
            }
            if (CMetricsMonitorDlg* pMain = CMetricsMonitorDlg::Instance())
            {
                if (pMain->GetTaskbarWindow())
                {
                    pMain->GetTaskbarWindow()->SetTextFont();
                    pMain->GetTaskbarWindow()->WidthChanged();
                }
            }
        }
        theApp.SaveConfig();
    }

    inline void UpdateRestorePrevButton(State& st)
    {
        if (st.hBtnRestorePrev && ::IsWindow(st.hBtnRestorePrev))
            ::EnableWindow(st.hBtnRestorePrev, st.prevSnap.valid ? TRUE : FALSE);
    }

    inline bool GetActiveSkinDefaultData(SkinSettingData& outSkinDef)
    {
        if (CMetricsMonitorDlg* pMain = CMetricsMonitorDlg::Instance())
        {
            CSkinManager::SkinSettingDataFronSkin(outSkinDef, pMain->GetCurSkin());
            return true;
        }
        return false;
    }

    inline bool IsCurrentlyAllDefaultColorsAndFlags(const State& st)
    {
        constexpr COLORREF kWhite = RGB(255, 255, 255);
        if (st.isDesktop)
        {
            if (theApp.m_cfg_data.m_widget_hidden_items.ToInt() != MainConfigData::GetDefaultWidgetHiddenItems().ToInt()) return false;
            if (!theApp.m_cfg_data.m_widget_item_order.empty()) return false;
            if (!theApp.m_general_data.abbreviate_metric_names) return false;
            if (theApp.m_main_wnd_data.font.bold) return false;
            SkinSettingData skinDef;
            bool hasSkinDef = GetActiveSkinDefaultData(skinDef);
            COLORREF fallbackClr = (hasSkinDef && !skinDef.text_colors.empty())
                ? skinDef.text_colors.begin()->second : kWhite;
            for (const auto& it : st.items)
            {
                COLORREF defL = fallbackClr;
                if (hasSkinDef)
                {
                    auto itL = skinDef.text_colors.find(it);
                    if (itL != skinDef.text_colors.end()) defL = itL->second;
                }
                COLORREF defV = defL;
                if (hasSkinDef)
                {
                    auto itV = skinDef.text_value_colors.find(it);
                    if (itV != skinDef.text_value_colors.end()) defV = itV->second;
                }
                COLORREF cL = defL, cV = defV;
                GetItemColors(st, it, cL, cV);
                if (cL != defL || cV != defV) return false;
            }
            return true;
        }
        if (theApp.m_taskbar_data.item_order.GetItemOrderConst() != CTaskbarItemOrderHelper::GetDefaultItemOrder()) return false;
        if (theApp.m_taskbar_data.display_item.ToInt() != CTaskbarItemOrderHelper::GetDefaultDisplayItems().ToInt()) return false;
        if (!theApp.m_taskbar_data.plugin_display_item.data().empty()) return false;
        if (!theApp.m_general_data.abbreviate_taskbar_metric_names) return false;
        if (theApp.m_taskbar_data.font.bold) return false;
        for (const auto& it : st.items)
        {
            COLORREF cL = kWhite, cV = kWhite;
            GetItemColors(st, it, cL, cV);
            if (cL != kWhite || cV != kWhite) return false;
        }
        return true;
    }

    inline void SavePrevSnapshot(State& st)
    {
        st.prevSnap.valid = true;
        if (st.isDesktop)
        {
            st.prevSnap.widgetHidden = theApp.m_cfg_data.m_widget_hidden_items;
            st.prevSnap.widgetOrder = theApp.m_cfg_data.m_widget_item_order;
            st.prevSnap.abbrev = theApp.m_general_data.abbreviate_metric_names;
            st.prevSnap.bold = theApp.m_main_wnd_data.font.bold;
            st.prevSnap.specEach = theApp.m_main_wnd_data.specify_each_item_color;
            st.prevSnap.dispStr = theApp.m_main_wnd_data.disp_str;
            st.prevSnap.mainLbl = theApp.m_main_wnd_data.text_colors;
            st.prevSnap.mainVal = theApp.m_main_wnd_data.text_value_colors;
        }
        else
        {
            st.prevSnap.tbOrder = theApp.m_taskbar_data.item_order.GetItemOrderConst();
            st.prevSnap.tbDisplayItem = theApp.m_taskbar_data.display_item;
            st.prevSnap.tbPluginDisplayItem = theApp.m_taskbar_data.plugin_display_item;
            st.prevSnap.abbrev = theApp.m_general_data.abbreviate_taskbar_metric_names;
            st.prevSnap.bold = theApp.m_taskbar_data.font.bold;
            st.prevSnap.specEach = theApp.m_taskbar_data.specify_each_item_color;
            st.prevSnap.dispStr = theApp.m_taskbar_data.disp_str;
            st.prevSnap.tbColors = theApp.m_taskbar_data.text_colors;
        }
    }

    inline void RestorePreviousState(State& st)
    {
        if (!st.prevSnap.valid)
            return;
        CommitInlineEdit(st, false);
        CMFCColorDialogEx::CloseActiveModeless();
        if (st.isDesktop)
        {
            theApp.m_cfg_data.m_widget_hidden_items = st.prevSnap.widgetHidden;
            theApp.m_cfg_data.m_widget_item_order = st.prevSnap.widgetOrder;
            theApp.m_general_data.abbreviate_metric_names = st.prevSnap.abbrev;
            theApp.m_main_wnd_data.font.bold = st.prevSnap.bold;
            theApp.m_main_wnd_data.specify_each_item_color = st.prevSnap.specEach;
            theApp.m_main_wnd_data.disp_str = st.prevSnap.dispStr;
            theApp.m_main_wnd_data.text_colors = st.prevSnap.mainLbl;
            theApp.m_main_wnd_data.text_value_colors = st.prevSnap.mainVal;
            if (st.hChkAbbrev) ::SendMessageW(st.hChkAbbrev, BM_SETCHECK, st.prevSnap.abbrev ? BST_CHECKED : BST_UNCHECKED, 0);
            if (st.hChkBold) ::SendMessageW(st.hChkBold, BM_SETCHECK, st.prevSnap.bold ? BST_CHECKED : BST_UNCHECKED, 0);
            CollectItems(st);
            UpdateOrderButtons(st);
            if (CMetricsMonitorDlg* pMain = CMetricsMonitorDlg::Instance())
            {
                pMain->SetTextFont();
                pMain->LoadBackGroundImage();
                pMain->SetItemPosition();
                pMain->CheckWindowPos();
            }
            st.prevSnap.valid = false;
            UpdateRestorePrevButton(st);
            SyncLive(st, true);
        }
        else
        {
            theApp.m_taskbar_data.item_order.SetOrder(st.prevSnap.tbOrder);
            theApp.m_taskbar_data.display_item = st.prevSnap.tbDisplayItem;
            theApp.m_taskbar_data.plugin_display_item = st.prevSnap.tbPluginDisplayItem;
            theApp.m_general_data.abbreviate_taskbar_metric_names = st.prevSnap.abbrev;
            theApp.m_taskbar_data.font.bold = st.prevSnap.bold;
            theApp.m_taskbar_data.specify_each_item_color = st.prevSnap.specEach;
            theApp.m_taskbar_data.disp_str = st.prevSnap.dispStr;
            theApp.m_taskbar_data.text_colors = st.prevSnap.tbColors;
            if (st.hChkAbbrev) ::SendMessageW(st.hChkAbbrev, BM_SETCHECK, st.prevSnap.abbrev ? BST_CHECKED : BST_UNCHECKED, 0);
            if (st.hChkBold) ::SendMessageW(st.hChkBold, BM_SETCHECK, st.prevSnap.bold ? BST_CHECKED : BST_UNCHECKED, 0);
            CollectItems(st);
            UpdateOrderButtons(st);
            if (CMetricsMonitorDlg* pMain = CMetricsMonitorDlg::Instance())
            {
                if (pMain->GetTaskbarWindow())
                    pMain->GetTaskbarWindow()->SetTextFont();
            }
            st.prevSnap.valid = false;
            UpdateRestorePrevButton(st);
            SyncLive(st, false);
        }
    }

    inline void RestoreDefaults(State& st)
    {
        CommitInlineEdit(st, false);
        CMFCColorDialogEx::CloseActiveModeless();
        // Save the previous customized state (never overwrite a valid snapshot on double-click of all-white defaults)
        if (!IsCurrentlyAllDefaultColorsAndFlags(st) || !st.prevSnap.valid)
            SavePrevSnapshot(st);
        UpdateRestorePrevButton(st);
        constexpr COLORREF kWhite = RGB(255, 255, 255);
        if (st.isDesktop)
        {
            theApp.m_cfg_data.m_widget_hidden_items = MainConfigData::GetDefaultWidgetHiddenItems();
            theApp.m_cfg_data.m_widget_item_order.clear();
            theApp.m_general_data.abbreviate_metric_names = true;
            theApp.m_main_wnd_data.font.bold = false;
            if (st.hChkAbbrev) ::SendMessageW(st.hChkAbbrev, BM_SETCHECK, BST_CHECKED, 0);
            if (st.hChkBold) ::SendMessageW(st.hChkBold, BM_SETCHECK, BST_UNCHECKED, 0);
            CollectItems(st);
            UpdateOrderButtons(st);
            if (CMetricsMonitorDlg* pMain = CMetricsMonitorDlg::Instance())
            {
                // Restore each native skin's authentic default text colors (e.g. #8CE2FF for Skin 01 Blue, #004000 for Skin 03)
                SkinSettingData skinDef;
                CSkinManager::SkinSettingDataFronSkin(skinDef, pMain->GetCurSkin());
                COLORREF fallbackClr = skinDef.text_colors.empty() ? kWhite : skinDef.text_colors.begin()->second;
                for (const auto& it : st.items)
                {
                    COLORREF defL = fallbackClr;
                    auto itL = skinDef.text_colors.find(it);
                    if (itL != skinDef.text_colors.end()) defL = itL->second;
                    COLORREF defV = defL;
                    auto itV = skinDef.text_value_colors.find(it);
                    if (itV != skinDef.text_value_colors.end()) defV = itV->second;
                    theApp.m_main_wnd_data.disp_str.Get(it) = it.DefaultString(true);
                    theApp.m_main_wnd_data.text_colors[it] = defL;
                    theApp.m_main_wnd_data.text_value_colors[it] = defV;
                }
                theApp.m_main_wnd_data.specify_each_item_color = skinDef.specify_each_item_color;
                pMain->ApplyMetricLabelMode(false);
            }
            SyncLive(st, true);
        }
        else
        {
            theApp.m_taskbar_data.item_order.SetOrder(CTaskbarItemOrderHelper::GetDefaultItemOrder());
            theApp.m_taskbar_data.display_item = CTaskbarItemOrderHelper::GetDefaultDisplayItems();
            theApp.m_taskbar_data.plugin_display_item = StringSet();
            theApp.m_general_data.abbreviate_taskbar_metric_names = true;
            theApp.m_taskbar_data.font.bold = false;
            if (st.hChkAbbrev) ::SendMessageW(st.hChkAbbrev, BM_SETCHECK, BST_CHECKED, 0);
            if (st.hChkBold) ::SendMessageW(st.hChkBold, BM_SETCHECK, BST_UNCHECKED, 0);
            CollectItems(st);
            for (const auto& it : st.items)
            {
                theApp.m_taskbar_data.disp_str.Get(it) = it.DefaultString(false);
                theApp.m_taskbar_data.text_colors[it] = TaskbarItemColor{ kWhite, kWhite };
            }
            static const DisplayItem kTargets[] = {
                TDI_TODAY_TRAFFIC, TDI_MEMORY, TDI_HDD_USAGE, TDI_HDD_TEMP, TDI_MAIN_BOARD_TEMP, TDI_CPU_FREQ
            };
            for (DisplayItem di : kTargets)
                theApp.m_taskbar_data.disp_str.Get(CommonDisplayItem(di)) = LocalizedExtras::GetShortMetricLabel(di);
            theApp.m_taskbar_data.specify_each_item_color = true;
            UpdateOrderButtons(st);
            SyncLive(st, false);
        }
    }

    inline int HitTestCell(const State& st, int x, int y, int& outCol)
    {
        outCol = -1;
        if (y < 1 + st.headerH)
            return -1;
        int row = (y - 1 - st.headerH) / st.rowH;
        if (row < 0 || row >= static_cast<int>(st.items.size()))
            return -1;
        int cx = x - 1;
        if (cx < 0) return -1;
        if (cx < st.colW0) outCol = 0;
        else if (cx < st.colW0 + st.colW1) outCol = 1;
        else if (cx < st.colW0 + st.colW1 + st.colW2) outCol = 2;
        else if (cx < st.colW0 + st.colW1 + st.colW2 + st.colW3) outCol = 3;
        return row;
    }

    inline void PaintGrid(State& st, HDC hdc)
    {
        RECT rc{};
        ::GetClientRect(st.hGrid, &rc);
        int w = rc.right - rc.left;
        int h = rc.bottom - rc.top;
        if (w <= 0 || h <= 0) return;
        UpdateColumns(st, w);

        int dpi = static_cast<int>(::GetDpiForWindow(st.hGrid));
        if (dpi <= 0) dpi = 96;
        auto S = [dpi](int v) { return ::MulDiv(v, dpi, 96); };

        HDC memDC = ::CreateCompatibleDC(hdc);
        HBITMAP memBmp = ::CreateCompatibleBitmap(hdc, w, h);
        HGDIOBJ oldBmp = ::SelectObject(memDC, memBmp);

        static HBRUSH s_bgBr = ::CreateSolidBrush(RGB(28, 28, 28));
        static HBRUSH s_hdrBr = ::CreateSolidBrush(RGB(40, 40, 40));
        static HBRUSH s_pulseBr = ::CreateSolidBrush(RGB(34, 92, 130));
        static HBRUSH s_selBr = ::CreateSolidBrush(RGB(58, 70, 84));
        static HBRUSH s_evenBr = ::CreateSolidBrush(RGB(30, 30, 30));
        static HBRUSH s_oddBr = ::CreateSolidBrush(RGB(35, 35, 35));
        static HBRUSH s_accentBr = ::CreateSolidBrush(DarkMode::ACCENT_COLOR);
        static HBRUSH s_swBorderNorm = ::CreateSolidBrush(RGB(192, 192, 192));
        static HBRUSH s_cellFocus0 = ::CreateSolidBrush(RGB(88, 146, 184));
        static HBRUSH s_cellFocus1 = ::CreateSolidBrush(RGB(110, 128, 144));
        static HBRUSH s_outBr = ::CreateSolidBrush(DarkMode::BORDER_COLOR);
        static HPEN s_divPen = ::CreatePen(PS_SOLID, 1, DarkMode::BORDER_COLOR);
        static HPEN s_rowLinePen = ::CreatePen(PS_SOLID, 1, RGB(44, 44, 44));

        ::FillRect(memDC, &rc, s_bgBr);

        // Column header strip (#282828 with #60CDFF accent text)
        RECT rcHdr{ 1, 1, w - 1, 1 + st.headerH };
        ::FillRect(memDC, &rcHdr, s_hdrBr);

        HGDIOBJ oldF = st.hBoldFont ? ::SelectObject(memDC, st.hBoldFont) : nullptr;
        ::SetBkMode(memDC, TRANSPARENT);
        ::SetTextColor(memDC, DarkMode::ACCENT_COLOR);

        const int colX[4] = { 1, 1 + st.colW0, 1 + st.colW0 + st.colW1, 1 + st.colW0 + st.colW1 + st.colW2 };
        const int colW[4] = { st.colW0, st.colW1, st.colW2, st.colW3 };
        CString hdrLbls[4] = {
            CCommon::LoadText(IDS_ITEM),
            CCommon::LoadText(IDS_VALUE),
            CCommon::LoadText(IDS_COLOR_LABEL),
            CCommon::LoadText(IDS_COLOR_VALUE)
        };
        HGDIOBJ oldDiv = ::SelectObject(memDC, s_divPen);
        for (int c = 0; c < 4; ++c)
        {
            RECT rcC{ colX[c] + S(8), rcHdr.top, colX[c] + colW[c] - S(4), rcHdr.bottom };
            UINT align = (c >= 2) ? DT_CENTER : DT_LEFT;
            ::DrawTextW(memDC, hdrLbls[c], -1, &rcC, align | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
            if (c > 0)
            {
                ::MoveToEx(memDC, colX[c], rcHdr.top + S(4), nullptr);
                ::LineTo(memDC, colX[c], rcHdr.bottom - S(4));
            }
        }
        ::MoveToEx(memDC, 1, rcHdr.bottom, nullptr);
        ::LineTo(memDC, w - 1, rcHdr.bottom);
        ::SelectObject(memDC, oldDiv);

        // Rows
        if (st.hFont) ::SelectObject(memDC, st.hFont);
        int boxSz = S(14);
        int padX = S(8);
        for (int i = 0; i < static_cast<int>(st.items.size()); ++i)
        {
            const auto& item = st.items[i];
            int yTop = 1 + st.headerH + i * st.rowH;
            int yBot = yTop + st.rowH;
            RECT rcRow{ 1, yTop, w - 1, yBot };

            bool isPulse = (st.pulseOn && i == st.pulseRow);
            bool isSel = (i == st.selectedRow);
            HBRUSH rowBr = isPulse ? s_pulseBr : (isSel ? s_selBr : ((i % 2 == 0) ? s_evenBr : s_oddBr));
            ::FillRect(memDC, &rcRow, rowBr);

            // Row hairline divider
            if (i > 0 && !isSel && !isPulse)
            {
                HGDIOBJ op = ::SelectObject(memDC, s_rowLinePen);
                ::MoveToEx(memDC, 1, yTop, nullptr);
                ::LineTo(memDC, w - 1, yTop);
                ::SelectObject(memDC, op);
            }

            // Column 0: Fluent checkbox + metric name + #60CDFF active dot
            bool checked = IsItemChecked(st, item);
            bool activeDot = IsItemActiveDot(st, item);
            int boxX = colX[0] + padX;
            int boxY = yTop + (st.rowH - boxSz) / 2;
            {
                Gdiplus::Graphics g(memDC);
                g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
                float fx = static_cast<float>(boxX);
                float fy = static_cast<float>(boxY);
                float sz = static_cast<float>(boxSz - 1);
                float rad = static_cast<float>(S(2));
                Gdiplus::GraphicsPath path;
                path.AddArc(fx, fy, rad * 2, rad * 2, 180, 90);
                path.AddArc(fx + sz - rad * 2, fy, rad * 2, rad * 2, 270, 90);
                path.AddArc(fx + sz - rad * 2, fy + sz - rad * 2, rad * 2, rad * 2, 0, 90);
                path.AddArc(fx, fy + sz - rad * 2, rad * 2, rad * 2, 90, 90);
                path.CloseFigure();
                if (checked)
                {
                    Gdiplus::SolidBrush fillBr(Gdiplus::Color(255, 96, 205, 255));
                    g.FillPath(&fillBr, &path);
                    Gdiplus::Pen tickPen(Gdiplus::Color(255, 18, 18, 18), (std::max)(1.5f, static_cast<float>(S(2)) * 0.85f));
                    tickPen.SetLineCap(Gdiplus::LineCapRound, Gdiplus::LineCapRound, Gdiplus::DashCapRound);
                    tickPen.SetLineJoin(Gdiplus::LineJoinRound);
                    Gdiplus::PointF pts[3] = {
                        { fx + sz * 0.23f, fy + sz * 0.53f },
                        { fx + sz * 0.43f, fy + sz * 0.72f },
                        { fx + sz * 0.78f, fy + sz * 0.30f }
                    };
                    g.DrawLines(&tickPen, pts, 3);
                }
                else
                {
                    Gdiplus::SolidBrush fillBr(Gdiplus::Color(255, 34, 34, 34));
                    g.FillPath(&fillBr, &path);
                    Gdiplus::Pen borderPen(Gdiplus::Color(255, 148, 148, 148), 1.2f);
                    g.DrawPath(&borderPen, &path);
                }
            }

            CString name = item.GetItemName();
            int nameLeft = boxX + boxSz + S(7);
            int dotReserve = activeDot ? (S(6) + S(10)) : 0;
            RECT rcName{ nameLeft, yTop, colX[0] + colW[0] - S(4) - dotReserve, yBot };
            ::SetTextColor(memDC, isPulse ? RGB(255, 255, 255) : DarkMode::TEXT_COLOR);
            ::DrawTextW(memDC, name, -1, &rcName, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
            if (activeDot)
                DarkMode::DrawActiveDot(memDC, nameLeft, yTop, yBot, name, st.hFont, colX[0] + colW[0] - S(2), st.hGrid);

            // Column 1: Editable text/label value
            std::wstring dispTxt = GetItemDisplayText(st, item);
            RECT rcVal{ colX[1] + S(8), yTop, colX[1] + colW[1] - S(4), yBot };
            ::SetTextColor(memDC, isPulse ? RGB(255, 255, 255) : RGB(224, 224, 224));
            ::DrawTextW(memDC, dispTxt.c_str(), -1, &rcVal, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);

            // Columns 2 & 3: Label color & Value color swatches
            COLORREF cLbl = RGB(255, 255, 255), cVal = RGB(255, 255, 255);
            GetItemColors(st, item, cLbl, cVal);
            COLORREF swColors[2] = { cLbl, cVal };
            for (int k = 0; k < 2; ++k)
            {
                int cx = colX[2 + k];
                int cw = colW[2 + k];
                int swPadX = S(8);
                int swPadY = S(4);
                RECT rcSw{ cx + swPadX, yTop + swPadY, cx + cw - swPadX, yBot - swPadY };
                HBRUSH sBr = ::CreateSolidBrush(swColors[k]);
                ::FillRect(memDC, &rcSw, sBr);
                ::DeleteObject(sBr);
                ::FrameRect(memDC, &rcSw, isPulse ? s_accentBr : s_swBorderNorm);
            }

            if (isPulse)
            {
                ::FrameRect(memDC, &rcRow, s_accentBr);
            }
            else if (isSel && (st.selectedCol == 0 || st.selectedCol == 1))
            {
                // Subtle focused-cell indicator: Item name accepts Enter to toggle; Value accepts F2 / double-click to edit
                int cIdx = st.selectedCol;
                RECT rcCell{ colX[cIdx], yTop, colX[cIdx] + colW[cIdx], yBot };
                ::FrameRect(memDC, &rcCell, cIdx == 0 ? s_cellFocus0 : s_cellFocus1);
                if (cIdx == 0)
                {
                    RECT rcEdge{ colX[0], yTop + 1, colX[0] + (std::max)(2, S(2)), yBot - 1 };
                    ::FillRect(memDC, &rcEdge, s_accentBr);
                }
            }
        }

        if (oldF) ::SelectObject(memDC, oldF);

        // Subtle outer border (#464646)
        ::FrameRect(memDC, &rc, s_outBr);

        ::BitBlt(hdc, 0, 0, w, h, memDC, 0, 0, SRCCOPY);
        ::SelectObject(memDC, oldBmp);
        ::DeleteObject(memBmp);
        ::DeleteDC(memDC);
    }

    inline bool HandleGridKey(State& st, WPARAM wParam, LPARAM lParam = 0)
    {
        int n = static_cast<int>(st.items.size());
        // Alt+Arrow arrives as WM_SYSKEYDOWN with bit 29 set in lParam
        const bool altDown = ((::GetKeyState(VK_MENU) & 0x8000) != 0) || ((lParam & (1L << 29)) != 0);
        if (altDown && wParam == VK_UP)
        {
            MoveSelectedRow(st, -1);
            return true;
        }
        if (altDown && wParam == VK_DOWN)
        {
            MoveSelectedRow(st, +1);
            return true;
        }
        if (wParam == VK_UP && st.selectedRow > 0)
        {
            st.selectedRow--;
            if (st.selectedCol < 0) st.selectedCol = 0;
            UpdateOrderButtons(st);
            if (st.hGrid) ::InvalidateRect(st.hGrid, nullptr, FALSE);
            return true;
        }
        if (wParam == VK_DOWN && st.selectedRow < n - 1)
        {
            st.selectedRow = (st.selectedRow < 0) ? 0 : st.selectedRow + 1;
            if (st.selectedCol < 0) st.selectedCol = 0;
            UpdateOrderButtons(st);
            if (st.hGrid) ::InvalidateRect(st.hGrid, nullptr, FALSE);
            return true;
        }
        if (wParam == VK_LEFT && st.selectedRow >= 0 && st.selectedCol != 0)
        {
            st.selectedCol = 0;
            if (st.hGrid) ::InvalidateRect(st.hGrid, nullptr, FALSE);
            return true;
        }
        if (wParam == VK_RIGHT && st.selectedRow >= 0 && st.selectedCol != 1)
        {
            st.selectedCol = 1;
            if (st.hGrid) ::InvalidateRect(st.hGrid, nullptr, FALSE);
            return true;
        }
        // Enter toggles when the Item name column (col 0) is selected, never when Value (col 1) is selected
        if (wParam == VK_RETURN && st.selectedRow >= 0 && st.selectedCol == 0)
        {
            ToggleRow(st, st.selectedRow);
            return true;
        }
        if (wParam == VK_SPACE && st.selectedRow >= 0 && st.selectedCol != 1)
        {
            ToggleRow(st, st.selectedRow);
            return true;
        }
        if (wParam == VK_F2 && st.selectedRow >= 0)
        {
            StartInlineEdit(st, st.selectedRow);
            return true;
        }
        if (wParam == VK_ESCAPE)
        {
            if (st.hWnd && ::IsWindow(st.hWnd))
                ::PostMessageW(st.hWnd, WM_CLOSE, 0, 0);
            return true;
        }
        return false;
    }

    inline LRESULT CALLBACK GridWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
    {
        State* st = reinterpret_cast<State*>(::GetWindowLongPtrW(hWnd, GWLP_USERDATA));
        switch (msg)
        {
        case WM_CREATE:
        {
            auto* cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
            ::SetWindowLongPtrW(hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(cs->lpCreateParams));
            return 0;
        }
        case WM_GETDLGCODE:
            return DLGC_WANTALLKEYS | DLGC_WANTARROWS;
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT:
        {
            PAINTSTRUCT ps{};
            HDC hdc = ::BeginPaint(hWnd, &ps);
            if (st) PaintGrid(*st, hdc);
            ::EndPaint(hWnd, &ps);
            return 0;
        }
        case WM_CTLCOLOREDIT:
        {
            HDC hdc = reinterpret_cast<HDC>(wParam);
            ::SetTextColor(hdc, RGB(240, 240, 240));
            ::SetBkColor(hdc, RGB(24, 24, 24));
            if (st && st->hEditBrush)
                return reinterpret_cast<LRESULT>(st->hEditBrush);
            break;
        }
        case WM_SETCURSOR:
            if (st && LOWORD(lParam) == HTCLIENT)
            {
                POINT pt{};
                if (::GetCursorPos(&pt))
                {
                    ::ScreenToClient(hWnd, &pt);
                    int col = -1;
                    int row = HitTestCell(*st, pt.x, pt.y, col);
                    if (row >= 0 && (col == 2 || col == 3))
                    {
                        ::SetCursor(::LoadCursorW(nullptr, IDC_HAND));
                        return TRUE;
                    }
                    if (row >= 0 && col == 1)
                    {
                        ::SetCursor(::LoadCursorW(nullptr, IDC_IBEAM));
                        return TRUE;
                    }
                }
            }
            break;
        case WM_LBUTTONDOWN:
            if (st)
            {
                CommitInlineEdit(*st, true);
                ::SetFocus(hWnd);
                int x = GET_X_LPARAM(lParam);
                int y = GET_Y_LPARAM(lParam);
                int col = -1;
                int row = HitTestCell(*st, x, y, col);
                if (row >= 0)
                {
                    int dpi = static_cast<int>(::GetDpiForWindow(hWnd));
                    if (dpi <= 0) dpi = 96;
                    int checkRight = 1 + ::MulDiv(28, dpi, 96);
                    st->selectedRow = row;
                    st->selectedCol = col;
                    UpdateOrderButtons(*st);
                    if (col == 0)
                    {
                        if (x <= checkRight)
                            ToggleRow(*st, row);
                        else
                            PulseSingle(*st, row);
                    }
                    else if (col == 1)
                    {
                        PulseSingle(*st, row);
                    }
                    else if (col == 2)
                    {
                        PickColor(*st, row, false);
                    }
                    else if (col == 3)
                    {
                        PickColor(*st, row, true);
                    }
                    ::InvalidateRect(hWnd, nullptr, FALSE);
                }
                return 0;
            }
            break;
        case WM_LBUTTONDBLCLK:
            if (st)
            {
                int x = GET_X_LPARAM(lParam);
                int y = GET_Y_LPARAM(lParam);
                int col = -1;
                int row = HitTestCell(*st, x, y, col);
                if (row >= 0)
                {
                    st->selectedRow = row;
                    st->selectedCol = col;
                    UpdateOrderButtons(*st);
                    if (col == 0)
                        ToggleRow(*st, row);
                    else if (col == 1)
                        StartInlineEdit(*st, row);
                    ::InvalidateRect(hWnd, nullptr, FALSE);
                }
                return 0;
            }
            break;
        case WM_KEYDOWN:
        case WM_SYSKEYDOWN:
            if (st && HandleGridKey(*st, wParam, lParam))
                return 0;
            break;
        }
        return ::DefWindowProcW(hWnd, msg, wParam, lParam);
    }

    inline int MeasureTipsCardHeight(const State& st, int cardW, int dpi)
    {
        auto S = [dpi](int v) { return ::MulDiv(v, dpi, 96); };
        const wchar_t* tips[4] = {
            LocalizedExtras::GetMetricDisplayedTip(),
            LocalizedExtras::GetMetricTextsTip(),
            LocalizedExtras::GetMetricColorsTip(),
            LocalizedExtras::GetMetricCompanionPulseTip()
        };
        int hSum = S(8);
        if (HDC hdc = ::GetDC(st.hWnd))
        {
            HGDIOBJ oldF = st.hSmallFont ? ::SelectObject(hdc, st.hSmallFont) : nullptr;
            int textW = (std::max)(120, cardW - S(24));
            int bulletW = MeasureTextW(hdc, st.hSmallFont, L"\u2022 ");
            int bodyW = (std::max)(80, textW - bulletW);
            for (const wchar_t* tip : tips)
            {
                RECT rcC{ 0, 0, bodyW, 0 };
                ::DrawTextW(hdc, tip, -1, &rcC, DT_CALCRECT | DT_WORDBREAK | DT_NOPREFIX);
                hSum += (rcC.bottom - rcC.top) + S(3);
            }
            if (oldF) ::SelectObject(hdc, oldF);
            ::ReleaseDC(st.hWnd, hdc);
        }
        else
        {
            hSum += S(78);
        }
        return hSum + S(6);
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

        int padX = S(14);
        int contentW = (std::max)(S(300), static_cast<int>(rc.right) - padX * 2);

        // Action strip right below header banner
        int actY = st.topBandH + S(6);
        int chkH = S(22);
        int nextChkX = padX;
        if (st.hChkAbbrev)
        {
            int chkW = (std::max)(S(80), DarkMode::MeasureControlTextWidth(st.hChkAbbrev) + S(28));
            ::SetWindowPos(st.hChkAbbrev, nullptr, padX, actY + (st.actionBandH - chkH) / 2, chkW, chkH, SWP_NOZORDER | SWP_NOACTIVATE);
            nextChkX = padX + chkW + S(16);
        }
        if (st.hChkBold)
        {
            int boldW = (std::max)(S(72), DarkMode::MeasureControlTextWidth(st.hChkBold) + S(28));
            ::SetWindowPos(st.hChkBold, nullptr, nextChkX, actY + (st.actionBandH - chkH) / 2, boldW, chkH, SWP_NOZORDER | SWP_NOACTIVATE);
        }
        if (st.hBtnUp && st.hBtnDown)
        {
            int btnH = S(24);
            int btnY = actY + (st.actionBandH - btnH) / 2;
            int wDown = (std::max)(S(92), DarkMode::MeasureControlTextWidth(st.hBtnDown) + S(24));
            int wUp = (std::max)(S(92), DarkMode::MeasureControlTextWidth(st.hBtnUp) + S(24));
            int xDown = rc.right - padX - wDown;
            int xUp = xDown - S(8) - wUp;
            ::SetWindowPos(st.hBtnDown, nullptr, xDown, btnY, wDown, btnH, SWP_NOZORDER | SWP_NOACTIVATE);
            ::SetWindowPos(st.hBtnUp, nullptr, xUp, btnY, wUp, btnH, SWP_NOZORDER | SWP_NOACTIVATE);
        }

        // Tight grid border hugging last row with ZERO dead space and ZERO scrollbars
        int gridY = st.topBandH + st.actionBandH + S(8);
        int rows = (std::max)(1, static_cast<int>(st.items.size()));
        int gridH = 1 + st.headerH + rows * st.rowH + 1;
        UpdateColumns(st, contentW);
        if (st.hGrid)
            ::SetWindowPos(st.hGrid, nullptr, padX, gridY, contentW, gridH, SWP_NOZORDER | SWP_NOACTIVATE);

        // Quick tips card height measured accurately for active language
        st.tipsCardH = MeasureTipsCardHeight(st, contentW, dpi);

        // Footer buttons
        int btnH = S(26);
        int footY = rc.bottom - S(11) - btnH;
        int nextFootX = padX;
        if (st.hBtnReset)
        {
            int rstW = (std::max)(S(108), DarkMode::MeasureControlTextWidth(st.hBtnReset) + S(26));
            ::SetWindowPos(st.hBtnReset, nullptr, nextFootX, footY, rstW, btnH, SWP_NOZORDER | SWP_NOACTIVATE);
            nextFootX += rstW + S(8);
        }
        if (st.hBtnRestorePrev)
        {
            int rpW = (std::max)(S(120), DarkMode::MeasureControlTextWidth(st.hBtnRestorePrev) + S(26));
            ::SetWindowPos(st.hBtnRestorePrev, nullptr, nextFootX, footY, rpW, btnH, SWP_NOZORDER | SWP_NOACTIVATE);
            nextFootX += rpW + S(8);
        }
        if (st.hBtnFont)
        {
            int fntW = (std::max)(S(106), DarkMode::MeasureControlTextWidth(st.hBtnFont) + S(26));
            ::SetWindowPos(st.hBtnFont, nullptr, nextFootX, footY, fntW, btnH, SWP_NOZORDER | SWP_NOACTIVATE);
        }
        if (st.hBtnClose)
        {
            int clsW = (std::max)(S(84), DarkMode::MeasureControlTextWidth(st.hBtnClose) + S(28));
            int clsX = rc.right - padX - clsW;
            ::SetWindowPos(st.hBtnClose, nullptr, clsX, footY, clsW, btnH, SWP_NOZORDER | SWP_NOACTIVATE);
        }
    }

    inline void PaintMain(State& st, HDC hdc)
    {
        RECT rc{};
        ::GetClientRect(st.hWnd, &rc);
        int w = rc.right - rc.left;
        int h = rc.bottom - rc.top;
        if (w <= 0 || h <= 0) return;

        int dpi = static_cast<int>(::GetDpiForWindow(st.hWnd));
        if (dpi <= 0) dpi = 96;
        auto S = [dpi](int v) { return ::MulDiv(v, dpi, 96); };

        HDC memDC = ::CreateCompatibleDC(hdc);
        HBITMAP memBmp = ::CreateCompatibleBitmap(hdc, w, h);
        HGDIOBJ oldBmp = ::SelectObject(memDC, memBmp);

        // Background #202020
        ::FillRect(memDC, &rc, DarkMode::GetBgBrush());

        // Top header banner (#282828)
        RECT rcTop{ 0, 0, w, st.topBandH };
        HBRUSH topBr = ::CreateSolidBrush(RGB(40, 40, 40));
        ::FillRect(memDC, &rcTop, topBr);
        ::DeleteObject(topBr);

        HPEN divPen = ::CreatePen(PS_SOLID, 1, DarkMode::BORDER_COLOR);
        HGDIOBJ oldP = ::SelectObject(memDC, divPen);
        ::MoveToEx(memDC, 0, st.topBandH, nullptr);
        ::LineTo(memDC, w, st.topBandH);

        // Footer divider
        int footerTop = h - st.footerH;
        RECT rcFoot{ 0, footerTop, w, h };
        HBRUSH footBr = ::CreateSolidBrush(RGB(38, 38, 38));
        ::FillRect(memDC, &rcFoot, footBr);
        ::DeleteObject(footBr);
        ::MoveToEx(memDC, 0, footerTop, nullptr);
        ::LineTo(memDC, w, footerTop);
        ::SelectObject(memDC, oldP);
        ::DeleteObject(divPen);

        // Header icon + title + active count badge
        int padX = S(14);
        int iconSz = S(18);
        if (HICON hIcon = theApp.GetMenuIcon(st.isDesktop ? IDI_MAIN_WINDOW : IDI_TASKBAR_WINDOW))
            ::DrawIconEx(memDC, padX, (st.topBandH - iconSz) / 2, hIcon, iconSz, iconSz, 0, nullptr, DI_NORMAL);

        HGDIOBJ oldF = st.hTitleFont ? ::SelectObject(memDC, st.hTitleFont) : nullptr;
        ::SetBkMode(memDC, TRANSPARENT);
        ::SetTextColor(memDC, RGB(242, 242, 242));
        CString title = LocalizedExtras::GetMetricOptionsMenuLabel(st.isDesktop);
        RECT rcTitle{ padX + iconSz + S(9), 0, w - S(100), st.topBandH };
        ::DrawTextW(memDC, title, -1, &rcTitle, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);

        // Active count badge pill (#60CDFF)
        int actCnt = CountActiveItems(st);
        int totCnt = static_cast<int>(st.items.size());
        wchar_t badge[32]{};
        swprintf_s(badge, L"%d / %d", actCnt, totCnt);
        if (st.hBoldFont) ::SelectObject(memDC, st.hBoldFont);
        RECT rcBadgeTxt{};
        ::DrawTextW(memDC, badge, -1, &rcBadgeTxt, DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX);
        int badgeW = (rcBadgeTxt.right - rcBadgeTxt.left) + S(18);
        int badgeH = S(22);
        RECT rcBadge{ w - padX - badgeW, (st.topBandH - badgeH) / 2, w - padX, (st.topBandH + badgeH) / 2 };
        {
            Gdiplus::Graphics g(memDC);
            g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
            float fx = static_cast<float>(rcBadge.left);
            float fy = static_cast<float>(rcBadge.top);
            float fw = static_cast<float>(rcBadge.right - rcBadge.left - 1);
            float fh = static_cast<float>(rcBadge.bottom - rcBadge.top - 1);
            float rad = fh * 0.5f;
            Gdiplus::GraphicsPath p;
            p.AddArc(fx, fy, rad * 2, rad * 2, 180, 90);
            p.AddArc(fx + fw - rad * 2, fy, rad * 2, rad * 2, 270, 90);
            p.AddArc(fx + fw - rad * 2, fy + fh - rad * 2, rad * 2, rad * 2, 0, 90);
            p.AddArc(fx, fy + fh - rad * 2, rad * 2, rad * 2, 90, 90);
            p.CloseFigure();
            Gdiplus::SolidBrush fillBr(Gdiplus::Color(48, 96, 205, 255));
            Gdiplus::Pen borderPen(Gdiplus::Color(160, 96, 205, 255), 1.0f);
            g.FillPath(&fillBr, &p);
            g.DrawPath(&borderPen, &p);
        }
        ::SetTextColor(memDC, DarkMode::ACCENT_COLOR);
        ::DrawTextW(memDC, badge, -1, &rcBadge, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

        // Quick-tips card (#191919 bg, #464646 border, all 4 tips in #60CDFF blue)
        int rows = (std::max)(1, static_cast<int>(st.items.size()));
        int gridY = st.topBandH + st.actionBandH + S(8);
        int gridH = 1 + st.headerH + rows * st.rowH + 1;
        int cardTop = gridY + gridH + S(10);
        int cardBot = footerTop - S(10);
        if (cardBot > cardTop + S(20))
        {
            RECT rcCard{ padX, cardTop, w - padX, cardBot };
            HBRUSH cBr = ::CreateSolidBrush(RGB(25, 25, 25));
            ::FillRect(memDC, &rcCard, cBr);
            ::DeleteObject(cBr);
            HBRUSH cbBr = ::CreateSolidBrush(DarkMode::BORDER_COLOR);
            ::FrameRect(memDC, &rcCard, cbBr);
            ::DeleteObject(cbBr);

            if (st.hSmallFont) ::SelectObject(memDC, st.hSmallFont);
            ::SetTextColor(memDC, DarkMode::ACCENT_COLOR);
            const wchar_t* tips[4] = {
                LocalizedExtras::GetMetricDisplayedTip(),
                LocalizedExtras::GetMetricTextsTip(),
                LocalizedExtras::GetMetricColorsTip(),
                LocalizedExtras::GetMetricCompanionPulseTip()
            };
            int tx = rcCard.left + S(12);
            int tw = (std::max)(80, static_cast<int>(rcCard.right - rcCard.left) - S(24));
            int bulletW = MeasureTextW(memDC, st.hSmallFont, L"\u2022 ");
            int bodyW = (std::max)(60, tw - bulletW);
            int ty = rcCard.top + S(7);
            for (const wchar_t* tip : tips)
            {
                RECT rcC{ tx + bulletW, ty, tx + bulletW + bodyW, cardBot - S(4) };
                ::DrawTextW(memDC, tip, -1, &rcC, DT_CALCRECT | DT_WORDBREAK | DT_NOPREFIX);
                int lh = rcC.bottom - rcC.top;
                RECT rcB{ tx, ty, tx + bulletW, ty + S(20) };
                ::DrawTextW(memDC, L"\u2022 ", -1, &rcB, DT_LEFT | DT_TOP | DT_SINGLELINE | DT_NOPREFIX);
                RECT rcD{ tx + bulletW, ty, tx + bulletW + bodyW, ty + lh + 2 };
                ::DrawTextW(memDC, tip, -1, &rcD, DT_WORDBREAK | DT_NOPREFIX);
                ty += lh + S(3);
            }
        }

        if (oldF) ::SelectObject(memDC, oldF);

        ::BitBlt(hdc, 0, 0, w, h, memDC, 0, 0, SRCCOPY);
        ::SelectObject(memDC, oldBmp);
        ::DeleteObject(memBmp);
        ::DeleteDC(memDC);
    }

    inline void UpdateTexts(State& st)
    {
        if (!st.hWnd || !::IsWindow(st.hWnd))
            return;
        ::SetWindowTextW(st.hWnd, LocalizedExtras::GetMetricOptionsMenuLabel(st.isDesktop).GetString());
        if (st.hChkAbbrev)
        {
            ::SetWindowTextW(st.hChkAbbrev, LocalizedExtras::GetAbbreviateShortLabel());
            bool ab = st.isDesktop ? theApp.m_general_data.abbreviate_metric_names : theApp.m_general_data.abbreviate_taskbar_metric_names;
            ::SendMessageW(st.hChkAbbrev, BM_SETCHECK, ab ? BST_CHECKED : BST_UNCHECKED, 0);
        }
        if (st.hChkBold)
        {
            ::SetWindowTextW(st.hChkBold, LocalizedExtras::GetBoldShortLabel());
            bool bld = st.isDesktop ? theApp.m_main_wnd_data.font.bold : theApp.m_taskbar_data.font.bold;
            ::SendMessageW(st.hChkBold, BM_SETCHECK, bld ? BST_CHECKED : BST_UNCHECKED, 0);
        }
        if (st.hBtnUp)
            ::SetWindowTextW(st.hBtnUp, StripAmp(theApp.m_str_table.LoadText(L"TXT_MOVE_UP_BUTTON")).c_str());
        if (st.hBtnDown)
            ::SetWindowTextW(st.hBtnDown, StripAmp(theApp.m_str_table.LoadText(L"TXT_MOVE_DOWN_BUTTON")).c_str());
        if (st.hBtnReset)
        {
            std::wstring rst = theApp.m_str_table.LoadText(L"TXT_RESTORE_DEFAULT_BUTTON");
            if (rst.empty()) rst = theApp.m_str_table.LoadText(L"TXT_RESTORE_DEFAULT");
            if (rst.empty()) rst = L"Restaurar padr\u00E3o";
            ::SetWindowTextW(st.hBtnReset, StripAmp(rst).c_str());
        }
        if (st.hBtnRestorePrev)
        {
            ::SetWindowTextW(st.hBtnRestorePrev, LocalizedExtras::GetRestorePreviousStateLabel());
            UpdateRestorePrevButton(st);
        }
        if (st.hBtnFont)
        {
            std::wstring fnt = theApp.m_str_table.LoadText(L"TXT_SET_FONT_BUTTON");
            if (fnt.empty()) fnt = L"Escolher Fonte...";
            ::SetWindowTextW(st.hBtnFont, StripAmp(fnt).c_str());
        }
        if (st.hBtnClose)
        {
            std::wstring cls = theApp.m_str_table.LoadText(L"TXT_CLOSE");
            if (cls.empty()) cls = L"Fechar";
            ::SetWindowTextW(st.hBtnClose, StripAmp(cls).c_str());
        }
        CollectItems(st);
        UpdateOrderButtons(st);
        LayoutControls(st);
        ::InvalidateRect(st.hWnd, nullptr, FALSE);
        if (st.hGrid) ::InvalidateRect(st.hGrid, nullptr, FALSE);
    }

    inline void OpenFontPicker(State& st)
    {
        CommitInlineEdit(st, true);
        const bool isDesktop = st.isDesktop;
        const std::wstring key = isDesktop ? L"FontDlg_Widget" : L"FontDlg_Taskbar";
        const std::wstring suffix = LocalizedExtras::GetScopeName(isDesktop);
        const FontInfo curFont = isDesktop ? theApp.m_main_wnd_data.font : theApp.m_taskbar_data.font;
        const int maxSz = isDesktop ? MAX_FONT_SIZE : MAX_TASKBAR_FONT_SIZE;

        CDarkFontDlg::OpenOrFocus(key, curFont, MIN_FONT_SIZE, maxSz, suffix,
            [isDesktop](const FontInfo& picked) {
                HWND hOpt = CBaseDialog::GetUniqueHandel(_T("OptionsDlg"));
                COptionsDlg* pOpt = (hOpt != NULL && ::IsWindow(hOpt))
                    ? dynamic_cast<COptionsDlg*>(CWnd::FromHandlePermanent(hOpt))
                    : nullptr;
                if (isDesktop)
                {
                    theApp.m_main_wnd_data.font = picked;
                    CSkinManager::Instance().AddSkinSettingData(theApp.m_cfg_data.m_skin_name, theApp.m_main_wnd_data.ToSkinSettingData());
                    CSkinManager::Instance().Save();
                    if (pOpt)
                    {
                        auto& tab = pOpt->m_tab1_dlg;
                        tab.m_data.font = picked;
                        tab.SetDlgItemText(IDC_FONT_NAME_EDIT, picked.name);
                        if (CEdit* pEdit = static_cast<CEdit*>(tab.GetDlgItem(IDC_FONT_NAME_EDIT)))
                            pEdit->SetSel(0, 0);
                        tab.SetDlgItemText(IDC_FONT_SIZE_EDIT, std::to_wstring(picked.size).c_str());
                        {
                            CRect rcTab{};
                            tab.GetClientRect(&rcTab);
                            tab.SendMessage(WM_SIZE, SIZE_RESTORED, MAKELPARAM(rcTab.Width(), rcTab.Height()));
                        }
                        pOpt->SnapshotSavedData();
                    }
                    if (CMetricsMonitorDlg* pMain = CMetricsMonitorDlg::Instance())
                    {
                        pMain->SetTextFont();
                        pMain->LoadBackGroundImage();
                        pMain->SetItemPosition();
                        pMain->CheckWindowPos();
                        pMain->Invalidate(FALSE);
                        pMain->UpdateWindow();
                    }
                }
                else
                {
                    theApp.m_taskbar_data.font = picked;
                    if (pOpt)
                    {
                        auto& tab = pOpt->m_tab2_dlg;
                        tab.m_data.font = picked;
                        tab.SetDlgItemText(IDC_FONT_NAME_EDIT1, picked.name);
                        if (CEdit* pEdit = static_cast<CEdit*>(tab.GetDlgItem(IDC_FONT_NAME_EDIT1)))
                            pEdit->SetSel(0, 0);
                        wchar_t buff[16]{};
                        swprintf_s(buff, L"%d", picked.size);
                        tab.SetDlgItemText(IDC_FONT_SIZE_EDIT1, buff);
                        {
                            CRect rcTab{};
                            tab.GetClientRect(&rcTab);
                            tab.SendMessage(WM_SIZE, SIZE_RESTORED, MAKELPARAM(rcTab.Width(), rcTab.Height()));
                        }
                        pOpt->SnapshotSavedData();
                    }
                    if (CMetricsMonitorDlg* pMain = CMetricsMonitorDlg::Instance())
                    {
                        if (CTaskBarDlg* pTB = pMain->GetTaskbarWindow())
                        {
                            pTB->SetTextFont();
                            pTB->WidthChanged();
                            pTB->Invalidate(FALSE);
                            pTB->UpdateWindow();
                        }
                    }
                }
                State& cur = GetState(isDesktop);
                if (cur.hChkBold && ::IsWindow(cur.hChkBold))
                    ::SendMessageW(cur.hChkBold, BM_SETCHECK, picked.bold ? BST_CHECKED : BST_UNCHECKED, 0);
                theApp.SaveConfig();
            });
    }

    inline LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
    {
        State* st = reinterpret_cast<State*>(::GetWindowLongPtrW(hWnd, GWLP_USERDATA));
        switch (msg)
        {
        case WM_CREATE:
        {
            auto* cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
            ::SetWindowLongPtrW(hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(cs->lpCreateParams));
            return 0;
        }
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT:
        {
            PAINTSTRUCT ps{};
            HDC hdc = ::BeginPaint(hWnd, &ps);
            if (st) PaintMain(*st, hdc);
            ::EndPaint(hWnd, &ps);
            return 0;
        }
        case WM_CTLCOLORBTN:
        case WM_CTLCOLORSTATIC:
        {
            HDC hdc = reinterpret_cast<HDC>(wParam);
            ::SetTextColor(hdc, DarkMode::TEXT_COLOR);
            ::SetBkColor(hdc, DarkMode::BG_COLOR);
            return reinterpret_cast<LRESULT>(DarkMode::GetBgBrush());
        }
        case WM_COMMAND:
            if (st)
            {
                UINT id = LOWORD(wParam);
                if (id == IDC_UM_ABBREV) { ToggleAbbreviate(*st); if (st->hGrid) ::SetFocus(st->hGrid); return 0; }
                if (id == IDC_UM_BOLD)   { ToggleBold(*st); if (st->hGrid) ::SetFocus(st->hGrid); return 0; }
                if (id == IDC_UM_UP)     { MoveSelectedRow(*st, -1); if (st->hGrid) ::SetFocus(st->hGrid); return 0; }
                if (id == IDC_UM_DOWN)   { MoveSelectedRow(*st, +1); if (st->hGrid) ::SetFocus(st->hGrid); return 0; }
                if (id == IDC_UM_RESET)        { RestoreDefaults(*st); return 0; }
                if (id == IDC_UM_RESTORE_PREV) { RestorePreviousState(*st); return 0; }
                if (id == IDC_UM_FONT)         { OpenFontPicker(*st); return 0; }
                if (id == IDC_UM_CLOSE || id == IDCANCEL) { ::DestroyWindow(hWnd); return 0; }
            }
            break;
        case WM_TIMER:
            if (st && wParam == TIMER_UM_PULSE)
            {
                ::KillTimer(hWnd, TIMER_UM_PULSE);
                st->pulseOn = false;
                st->pulseRow = -1;
                if (st->hGrid && ::IsWindow(st->hGrid))
                    ::InvalidateRect(st->hGrid, nullptr, FALSE);
                return 0;
            }
            break;
        case WM_SIZE:
            if (st && wParam != SIZE_MINIMIZED)
            {
                LayoutControls(*st);
                ::InvalidateRect(hWnd, nullptr, FALSE);
                if (st->hGrid) ::InvalidateRect(st->hGrid, nullptr, FALSE);
            }
            return 0;
        case WM_GETMINMAXINFO:
            if (st)
            {
                auto* mmi = reinterpret_cast<MINMAXINFO*>(lParam);
                mmi->ptMinTrackSize.x = st->minWinW;
                mmi->ptMinTrackSize.y = st->minWinH;
                return 0;
            }
            break;
        case WM_KEYDOWN:
        case WM_SYSKEYDOWN:
            if (st && HandleGridKey(*st, wParam, lParam))
                return 0;
            if (wParam == VK_ESCAPE) { ::DestroyWindow(hWnd); return 0; }
            break;
        case WM_CLOSE:
            if (st) CommitInlineEdit(*st, true);
            ::DestroyWindow(hWnd);
            return 0;
        case WM_DESTROY:
            if (st)
            {
                ::KillTimer(hWnd, TIMER_UM_PULSE);
                if (st->hInlineEdit && ::IsWindow(st->hInlineEdit))
                    ::DestroyWindow(st->hInlineEdit);
                st->hInlineEdit = nullptr;
                if (st->hFont) { ::DeleteObject(st->hFont); st->hFont = nullptr; }
                if (st->hBoldFont) { ::DeleteObject(st->hBoldFont); st->hBoldFont = nullptr; }
                if (st->hTitleFont) { ::DeleteObject(st->hTitleFont); st->hTitleFont = nullptr; }
                if (st->hSmallFont) { ::DeleteObject(st->hSmallFont); st->hSmallFont = nullptr; }
                if (st->hEditBrush) { ::DeleteObject(st->hEditBrush); st->hEditBrush = nullptr; }
                st->hWnd = nullptr;
                st->hGrid = nullptr;
                st->hChkAbbrev = nullptr;
                st->hChkBold = nullptr;
                st->hBtnUp = nullptr;
                st->hBtnDown = nullptr;
                st->hBtnReset = nullptr;
                st->hBtnRestorePrev = nullptr;
                st->hBtnFont = nullptr;
                st->hBtnClose = nullptr;
                st->selectedRow = -1;
                st->selectedCol = -1;
                st->pulseRow = -1;
                st->pulseOn = false;
                st->items.clear();
            }
            return 0;
        }
        return ::DefWindowProcW(hWnd, msg, wParam, lParam);
    }

    inline void RefreshIfOpen(bool isDesktop);

    inline void OpenOrFocus(bool isDesktop)
    {
        State& st = GetState(isDesktop);
        if (st.hWnd && ::IsWindow(st.hWnd))
        {
            RefreshIfOpen(isDesktop);
            ::ShowWindow(st.hWnd, SW_RESTORE);
            ::SetForegroundWindow(st.hWnd);
            return;
        }

        static const wchar_t* kMainCls = L"MetricsMonitorUnifiedMetricsDlg";
        static const wchar_t* kGridCls = L"MetricsMonitorUnifiedMetricsGrid";
        static bool s_reg = false;
        if (!s_reg)
        {
            WNDCLASSEXW wc{};
            wc.cbSize = sizeof(wc);
            wc.lpfnWndProc = WndProc;
            wc.hInstance = ::GetModuleHandleW(nullptr);
            wc.hCursor = ::LoadCursorW(nullptr, IDC_ARROW);
            wc.hbrBackground = DarkMode::GetBgBrush();
            wc.lpszClassName = kMainCls;
            ::RegisterClassExW(&wc);

            WNDCLASSEXW gwc{};
            gwc.cbSize = sizeof(gwc);
            gwc.style = CS_DBLCLKS;
            gwc.lpfnWndProc = GridWndProc;
            gwc.hInstance = ::GetModuleHandleW(nullptr);
            gwc.hCursor = ::LoadCursorW(nullptr, IDC_ARROW);
            gwc.hbrBackground = DarkMode::GetCtrlBrush();
            gwc.lpszClassName = kGridCls;
            ::RegisterClassExW(&gwc);
            s_reg = true;
        }

        int dpi = theApp.DPI(96);
        if (dpi <= 0) dpi = 96;
        auto S = [dpi](int v) { return ::MulDiv(v, dpi, 96); };

        st.headerH = S(28);
        st.rowH = S(25);
        st.topBandH = S(46);
        st.actionBandH = S(34);
        st.footerH = S(48);
        st.selectedRow = -1;
        st.selectedCol = -1;
        st.pulseRow = -1;
        st.pulseOn = false;
        CollectItems(st);

        st.hFont = ::CreateFontW(-::MulDiv(9, dpi, 72), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
            DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
        st.hBoldFont = ::CreateFontW(-::MulDiv(9, dpi, 72), 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
            DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
        st.hTitleFont = ::CreateFontW(-::MulDiv(10, dpi, 72), 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
            DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
        st.hSmallFont = ::CreateFontW(-::MulDiv(9, dpi, 72), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
            DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
        st.hEditBrush = ::CreateSolidBrush(RGB(24, 24, 24));

        // Create hidden first so we can measure exact tips height across any of the 21 languages
        DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_THICKFRAME | WS_CLIPCHILDREN;
        int clientW = S(612);
        int rows = (std::max)(1, static_cast<int>(st.items.size()));
        int estClientH = st.topBandH + st.actionBandH + S(8) + (1 + st.headerH + rows * st.rowH + 1) + S(10) + S(66) + S(10) + st.footerH;
        RECT rcWin{ 0, 0, clientW, estClientH };
        ::AdjustWindowRectEx(&rcWin, style, FALSE, 0);

        st.hWnd = ::CreateWindowExW(0, kMainCls, LocalizedExtras::GetMetricOptionsMenuLabel(isDesktop).GetString(),
            style, 200, 200, rcWin.right - rcWin.left, rcWin.bottom - rcWin.top,
            nullptr, nullptr, ::GetModuleHandleW(nullptr), &st);
        if (!st.hWnd)
            return;

        DarkMode::AllowDarkModeForWnd(st.hWnd);
        DarkMode::ApplyDarkTitleBar(st.hWnd);
        if (HICON hIcon = theApp.GetMenuIcon(isDesktop ? IDI_MAIN_WINDOW : IDI_TASKBAR_WINDOW))
        {
            ::SendMessageW(st.hWnd, WM_SETICON, ICON_SMALL, reinterpret_cast<LPARAM>(hIcon));
            ::SendMessageW(st.hWnd, WM_SETICON, ICON_BIG, reinterpret_cast<LPARAM>(hIcon));
        }

        // Measure exact client width & tips height in active language (zero clipping across all 21 languages)
        int reqClientW = MeasureRequiredClientWidth(st, dpi);
        clientW = reqClientW;
        st.tipsCardH = MeasureTipsCardHeight(st, clientW - S(28), dpi);
        int finalClientH = st.topBandH + st.actionBandH + S(8) + (1 + st.headerH + rows * st.rowH + 1) + S(10) + st.tipsCardH + S(10) + st.footerH;
        RECT rcFinal{ 0, 0, clientW, finalClientH };
        ::AdjustWindowRectEx(&rcFinal, style, FALSE, 0);
        st.minWinW = rcFinal.right - rcFinal.left;
        st.minWinH = rcFinal.bottom - rcFinal.top;

        MONITORINFO mi{ sizeof(mi) };
        POINT ptCursor{};
        ::GetCursorPos(&ptCursor);
        HMONITOR hMon = ::MonitorFromPoint(ptCursor, MONITOR_DEFAULTTONEAREST);
        int posX = 200, posY = 200;
        if (hMon && ::GetMonitorInfoW(hMon, &mi))
        {
            int workW = mi.rcWork.right - mi.rcWork.left;
            int workH = mi.rcWork.bottom - mi.rcWork.top;
            posX = mi.rcWork.left + (workW - st.minWinW) / 2;
            posY = mi.rcWork.top + (workH - st.minWinH) / 2;
        }
        ::SetWindowPos(st.hWnd, nullptr, posX, posY, st.minWinW, st.minWinH, SWP_NOZORDER | SWP_NOACTIVATE);

        st.hChkAbbrev = ::CreateWindowExW(0, L"BUTTON", L"",
            WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_AUTOCHECKBOX,
            0, 0, 100, 22, st.hWnd, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(IDC_UM_ABBREV)),
            ::GetModuleHandleW(nullptr), nullptr);
        st.hChkBold = ::CreateWindowExW(0, L"BUTTON", L"",
            WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_AUTOCHECKBOX,
            0, 0, 90, 22, st.hWnd, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(IDC_UM_BOLD)),
            ::GetModuleHandleW(nullptr), nullptr);
        {
            st.hBtnUp = ::CreateWindowExW(0, L"BUTTON", L"",
                WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
                0, 0, 100, 24, st.hWnd, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(IDC_UM_UP)),
                ::GetModuleHandleW(nullptr), nullptr);
            st.hBtnDown = ::CreateWindowExW(0, L"BUTTON", L"",
                WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
                0, 0, 100, 24, st.hWnd, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(IDC_UM_DOWN)),
                ::GetModuleHandleW(nullptr), nullptr);
        }
        st.hGrid = ::CreateWindowExW(0, kGridCls, L"",
            WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_CLIPCHILDREN,
            0, 0, 400, 200, st.hWnd, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(IDC_UM_GRID)),
            ::GetModuleHandleW(nullptr), &st);
        st.hBtnReset = ::CreateWindowExW(0, L"BUTTON", L"",
            WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
            0, 0, 110, 26, st.hWnd, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(IDC_UM_RESET)),
            ::GetModuleHandleW(nullptr), nullptr);
        st.hBtnRestorePrev = ::CreateWindowExW(0, L"BUTTON", L"",
            WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
            0, 0, 150, 26, st.hWnd, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(IDC_UM_RESTORE_PREV)),
            ::GetModuleHandleW(nullptr), nullptr);
        st.hBtnFont = ::CreateWindowExW(0, L"BUTTON", L"",
            WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
            0, 0, 120, 26, st.hWnd, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(IDC_UM_FONT)),
            ::GetModuleHandleW(nullptr), nullptr);
        st.hBtnClose = ::CreateWindowExW(0, L"BUTTON", L"",
            WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
            0, 0, 88, 26, st.hWnd, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(IDC_UM_CLOSE)),
            ::GetModuleHandleW(nullptr), nullptr);

        if (st.hFont)
        {
            ::SendMessageW(st.hChkAbbrev, WM_SETFONT, reinterpret_cast<WPARAM>(st.hFont), FALSE);
            ::SendMessageW(st.hChkBold, WM_SETFONT, reinterpret_cast<WPARAM>(st.hFont), FALSE);
            if (st.hBtnUp) ::SendMessageW(st.hBtnUp, WM_SETFONT, reinterpret_cast<WPARAM>(st.hFont), FALSE);
            if (st.hBtnDown) ::SendMessageW(st.hBtnDown, WM_SETFONT, reinterpret_cast<WPARAM>(st.hFont), FALSE);
            ::SendMessageW(st.hBtnReset, WM_SETFONT, reinterpret_cast<WPARAM>(st.hFont), FALSE);
            ::SendMessageW(st.hBtnRestorePrev, WM_SETFONT, reinterpret_cast<WPARAM>(st.hFont), FALSE);
            ::SendMessageW(st.hBtnFont, WM_SETFONT, reinterpret_cast<WPARAM>(st.hFont), FALSE);
            ::SendMessageW(st.hBtnClose, WM_SETFONT, reinterpret_cast<WPARAM>(st.hFont), FALSE);
        }
        DarkMode::ApplyToControl(st.hChkAbbrev);
        DarkMode::ApplyToControl(st.hChkBold);
        if (st.hBtnUp) DarkMode::ApplyToControl(st.hBtnUp);
        if (st.hBtnDown) DarkMode::ApplyToControl(st.hBtnDown);
        DarkMode::ApplyToControl(st.hBtnReset);
        DarkMode::ApplyToControl(st.hBtnRestorePrev);
        DarkMode::ApplyToControl(st.hBtnFont);
        DarkMode::ApplyToControl(st.hBtnClose);

        UpdateTexts(st);
        ::ShowWindow(st.hWnd, SW_SHOW);
        ::UpdateWindow(st.hWnd);
    }

    inline void RefreshIfOpen(bool isDesktop)
    {
        State& st = GetState(isDesktop);
        if (st.hWnd && ::IsWindow(st.hWnd))
        {
            CollectItems(st);
            int dpi = static_cast<int>(::GetDpiForWindow(st.hWnd));
            if (dpi <= 0) dpi = 96;
            auto S = [dpi](int v) { return ::MulDiv(v, dpi, 96); };
            int reqClientW = MeasureRequiredClientWidth(st, dpi);
            RECT rcC{};
            ::GetClientRect(st.hWnd, &rcC);
            int curW = static_cast<int>(rcC.right - rcC.left);
            int clientW = (std::max)(reqClientW, curW);
            st.tipsCardH = MeasureTipsCardHeight(st, clientW - S(28), dpi);
            int rows = (std::max)(1, static_cast<int>(st.items.size()));
            int finalClientH = st.topBandH + st.actionBandH + S(8) + (1 + st.headerH + rows * st.rowH + 1) + S(10) + st.tipsCardH + S(10) + st.footerH;
            DWORD style = static_cast<DWORD>(::GetWindowLongPtrW(st.hWnd, GWL_STYLE));
            RECT rcMin{ 0, 0, reqClientW, finalClientH };
            ::AdjustWindowRectEx(&rcMin, style, FALSE, 0);
            st.minWinW = rcMin.right - rcMin.left;
            st.minWinH = rcMin.bottom - rcMin.top;
            RECT rcFinal{ 0, 0, clientW, finalClientH };
            ::AdjustWindowRectEx(&rcFinal, style, FALSE, 0);
            int targetW = rcFinal.right - rcFinal.left;
            int targetH = rcFinal.bottom - rcFinal.top;
            // Clamp X so auto-widening never pushes the window off-screen
            RECT rcWnd{};
            ::GetWindowRect(st.hWnd, &rcWnd);
            int posX = rcWnd.left;
            int posY = rcWnd.top;
            HMONITOR hMon = ::MonitorFromWindow(st.hWnd, MONITOR_DEFAULTTONEAREST);
            MONITORINFO mi{ sizeof(mi) };
            if (hMon && ::GetMonitorInfoW(hMon, &mi))
            {
                if (posX + targetW > mi.rcWork.right - S(8)) posX = mi.rcWork.right - S(8) - targetW;
                if (posX < mi.rcWork.left + S(8)) posX = mi.rcWork.left + S(8);
                if (posY + targetH > mi.rcWork.bottom - S(8)) posY = mi.rcWork.bottom - S(8) - targetH;
                if (posY < mi.rcWork.top + S(8)) posY = mi.rcWork.top + S(8);
            }
            ::SetWindowPos(st.hWnd, nullptr, posX, posY, targetW, targetH, SWP_NOZORDER | SWP_NOACTIVATE);
            UpdateTexts(st);
        }
    }

    inline void RefreshAllIfOpen()
    {
        RefreshIfOpen(true);
        RefreshIfOpen(false);
    }

    inline void CloseIfOpen()
    {
        for (bool isD : { true, false })
        {
            State& st = GetState(isD);
            if (st.hWnd && ::IsWindow(st.hWnd))
                ::DestroyWindow(st.hWnd);
        }
    }
}
