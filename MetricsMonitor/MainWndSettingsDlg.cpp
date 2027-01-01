// MainWndSettingsDlg.cpp : implementation file
//

#include "stdafx.h"
#include "MetricsMonitor.h"
#include "MainWndSettingsDlg.h"
#include "UnifiedMetricsDlg.h"
#include "afxdialogex.h"
#include "CMFCColorDialogEx.h"
#include "DisplayTextSettingDlg.h"
#include "FileDialogEx.h"
#include "MetricsMonitorDlg.h"
#include "OptionsDlg.h"
#include "LocalizedExtras.h"
#include "SkinManager.h"
#include "DarkModeHelper.h"
#include "DarkFontDlg.h"
#include "BackupDlg.h"

// CMainWndSettingsDlg dialog

IMPLEMENT_DYNAMIC(CMainWndSettingsDlg, CTabDlg)

CMainWndSettingsDlg::CMainWndSettingsDlg(CWnd* pParent /*=NULL*/)
    : CTabDlg(IDD_MAIN_WND_SETTINGS_DIALOG, pParent)
{

}

CMainWndSettingsDlg::~CMainWndSettingsDlg()
{
}

void CMainWndSettingsDlg::SetControlMouseWheelEnable(bool enable)
{
    m_unit_combo.SetMouseWheelEnable(enable);
    m_double_click_combo.SetMouseWheelEnable(enable);
    m_font_size_edit.SetMouseWheelEnable(enable);
    m_memory_display_combo.SetMouseWheelEnable(enable);
}

bool CMainWndSettingsDlg::InitializeControls()
{
    RepositionTextBasedControls({
        { CtrlTextInfo::L4, IDC_FONT_STATIC },
        { CtrlTextInfo::C0, IDC_FONT_NAME_EDIT },
        { CtrlTextInfo::R1, IDC_FONT_SIZE_STATIC },
        { CtrlTextInfo::R2, IDC_FONT_SIZE_EDIT },
        { CtrlTextInfo::R3, IDC_SET_FONT_BUTTON, CtrlTextInfo::W16 }
        });
    RepositionTextBasedControls({
        { CtrlTextInfo::L2, IDC_TXT_COLOR_LABEL_STATIC },
        { CtrlTextInfo::L1, IDC_TEXT_COLOR_STATIC },
        { CtrlTextInfo::C0, IDC_SPECIFY_EACH_ITEM_COLOR_CHECK, CtrlTextInfo::W16 },
        { CtrlTextInfo::R1, IDC_RESOTRE_SKIN_DEFAULT_BUTTON, CtrlTextInfo::W16 }
    });

    RepositionTextBasedControls({
        { CtrlTextInfo::L4, IDC_DISPLAY_TEXT_SETTING_BUTTON, CtrlTextInfo::W16 }
    });

    RepositionTextBasedControls({
        { CtrlTextInfo::L1, IDC_MEMORY_DISPLAY_MODE_STATIC },
        { CtrlTextInfo::C0, IDC_MEMORY_DISPLAY_COMBO }
    });

    RepositionTextBasedControls({
        { CtrlTextInfo::L1, IDC_DOUBLE_CLICK_ACTION_STATIC },
        { CtrlTextInfo::C0, IDC_DOUBLE_CLICK_COMBO },
        { CtrlTextInfo::L1, IDC_EXE_PATH_STATIC },
        { CtrlTextInfo::C0, IDC_EXE_PATH_EDIT },
        { CtrlTextInfo::R1, IDC_BROWSE_BUTTON }
    });
    auto AlignMainCombos = [this]() {
        int dpi = static_cast<int>(::GetDpiForWindow(m_hWnd));
        if (dpi <= 0) dpi = 96;
        auto pushBelow = [&](UINT chkId, UINT lblId, UINT cmbId) {
            CWnd* pChk = GetDlgItem(chkId);
            CWnd* pLbl = GetDlgItem(lblId);
            CWnd* pCmb = GetDlgItem(cmbId);
            if (!pChk || !pLbl || !pCmb) return;
            CRect rcChk{}, rcLbl{}, rcCmb{};
            pChk->GetWindowRect(&rcChk); ScreenToClient(&rcChk);
            pLbl->GetWindowRect(&rcLbl); ScreenToClient(&rcLbl);
            pCmb->GetWindowRect(&rcCmb); ScreenToClient(&rcCmb);
            int minTop = rcChk.bottom + ::MulDiv(5, dpi, 96);
            if (rcCmb.top < minTop)
            {
                int dy = minTop - rcCmb.top;
                pCmb->SetWindowPos(nullptr, rcCmb.left, rcCmb.top + dy, 0, 0, SWP_NOZORDER | SWP_NOSIZE | SWP_NOACTIVATE);
                pLbl->SetWindowPos(nullptr, rcLbl.left, rcLbl.top + dy, 0, 0, SWP_NOZORDER | SWP_NOSIZE | SWP_NOACTIVATE);
            }
        };
        pushBelow(IDC_SHOW_TOOL_TIP_CHK, IDC_MEMORY_DISPLAY_MODE_STATIC, IDC_MEMORY_DISPLAY_COMBO);
        pushBelow(IDC_FULLSCREEN_HIDE_CHECK, IDC_DOUBLE_CLICK_ACTION_STATIC, IDC_DOUBLE_CLICK_COMBO);
        DarkMode::AlignLabelAndCombo(this, IDC_MEMORY_DISPLAY_MODE_STATIC, IDC_MEMORY_DISPLAY_COMBO, dpi, 90);
        DarkMode::AlignLabelAndCombo(this, IDC_DOUBLE_CLICK_ACTION_STATIC, IDC_DOUBLE_CLICK_COMBO, dpi, 100);
        DarkMode::AutoSizeTogglesSafe(this, dpi);
    };
    AlignMainCombos();

    return true;
}

namespace
{
    constexpr UINT IDC_MAIN_OTHER_FUNCS_GROUP = 0x7600;
    constexpr UINT IDC_MAIN_QUICK_SKIN_BTN    = 0x7601;
    constexpr UINT IDC_MAIN_RESET_POS_BTN     = 0x7602;
    constexpr UINT IDC_MAIN_TOGGLE_VIS_BTN    = 0x7603;
    constexpr UINT IDC_MAIN_MORE_INFO_CHK     = 0x7604;
    constexpr UINT IDC_MAIN_ABBREV_CHK        = 0x7605;
    constexpr UINT IDC_MAIN_OPACITY_LBL       = 0x7606;
    constexpr UINT IDC_MAIN_OPACITY_SLIDER    = 0x7607;
    constexpr UINT IDC_MAIN_OPACITY_VAL       = 0x7608;
    constexpr UINT IDC_MAIN_METRIC_TEXTS_BTN  = 0x7609;
    constexpr UINT IDC_MAIN_CORNER_LBL        = 0x760A;
    constexpr UINT IDC_MAIN_CORNER_CMB        = 0x760B;
    constexpr UINT IDC_MAIN_MARGIN_LBL        = 0x760C;
    constexpr UINT IDC_MAIN_MARGIN_CMB        = 0x760D;
    constexpr UINT IDC_MAIN_TIP_OPACITY_LBL   = 0x7610;
    constexpr UINT IDC_MAIN_TIP_OPACITY_SLDR  = 0x7611;
    constexpr UINT IDC_MAIN_TIP_OPACITY_VAL   = 0x7612;

    CString StripMenuMnemonic(const std::wstring& s)
    {
        CString out;
        for (wchar_t ch : s)
        {
            if (ch != L'&')
                out.AppendChar(ch);
        }
        out.Trim();
        return out;
    }

    HWND FindUnitSettingsGroupBox(CWnd* pDlg, HWND hOtherGroup)
    {
        if (!pDlg || !::IsWindow(pDlg->GetSafeHwnd()))
            return nullptr;
        CWnd* pByteRadio = pDlg->GetDlgItem(IDC_UNIT_BYTE_RADIO);
        if (!pByteRadio)
            return nullptr;
        CRect rcByte{};
        pByteRadio->GetWindowRect(&rcByte); pDlg->ScreenToClient(&rcByte);
        for (HWND h = ::GetWindow(pDlg->GetSafeHwnd(), GW_CHILD); h != nullptr; h = ::GetWindow(h, GW_HWNDNEXT))
        {
            if (h == hOtherGroup)
                continue;
            wchar_t cls[32]{};
            ::GetClassNameW(h, cls, _countof(cls));
            if (_wcsicmp(cls, L"Button") != 0)
                continue;
            if ((::GetWindowLongW(h, GWL_STYLE) & BS_TYPEMASK) != BS_GROUPBOX)
                continue;
            CRect rc{};
            ::GetWindowRect(h, &rc); pDlg->ScreenToClient(&rc);
            if (rc.left <= rcByte.left && rc.right >= rcByte.left && rc.top <= rcByte.top && rc.bottom >= rcByte.top)
                return h;
        }
        return nullptr;
    }

    // Keep all left-column behavior controls strictly inside the left pane so no checkbox background
    // ever overlaps or erases the vertical divider on the left edge of "Unit Settings", and align
    // the two bottom "Hide..." checkboxes inside "Unit Settings" with clean vertical spacing.
    void LayoutUnitAndBehaviorControls(CWnd* pDlg, HWND hOtherGroup)
    {
        if (!pDlg || !::IsWindow(pDlg->GetSafeHwnd()))
            return;
        HWND hUnitGrp = FindUnitSettingsGroupBox(pDlg, hOtherGroup);
        if (!hUnitGrp)
            return;

        int dpi = static_cast<int>(::GetDpiForWindow(pDlg->GetSafeHwnd()));
        if (dpi <= 0) dpi = 96;
        auto S = [dpi](int v) { return ::MulDiv(v, dpi, 96); };

        CRect rcUnit{};
        ::GetWindowRect(hUnitGrp, &rcUnit); pDlg->ScreenToClient(&rcUnit);
        int unitLeft = rcUnit.left;
        int leftLimit = unitLeft - S(12);

        // 1. Align "Hide unit" and "Hide percentage" neatly under the unit combobox inside Unit Settings
        CWnd* pByteRadio = pDlg->GetDlgItem(IDC_UNIT_BYTE_RADIO);
        CWnd* pUnitCombo = pDlg->GetDlgItem(IDC_UNIT_COMBO);
        CWnd* pHideUnit  = pDlg->GetDlgItem(IDC_HIDE_UNIT_CHECK);
        CWnd* pHidePct   = pDlg->GetDlgItem(IDC_HIDE_PERCENTAGE_CHECK);
        if (pByteRadio && pUnitCombo && pHideUnit && pHidePct)
        {
            CRect rcByte{}, rcCmb{};
            pByteRadio->GetWindowRect(&rcByte); pDlg->ScreenToClient(&rcByte);
            pUnitCombo->GetWindowRect(&rcCmb);  pDlg->ScreenToClient(&rcCmb);
            int uX = rcByte.left;
            int uMaxW = (std::max)(S(80), static_cast<int>(rcUnit.right) - uX - S(6));
            int huW = (std::min)(uMaxW, (std::max)(S(80), DarkMode::MeasureControlTextWidth(pHideUnit->GetSafeHwnd()) + S(26)));
            int hpW = (std::min)(uMaxW, (std::max)(S(80), DarkMode::MeasureControlTextWidth(pHidePct->GetSafeHwnd()) + S(26)));
            int rowH = S(18);
            int yHU = rcCmb.bottom + S(7);
            int yHP = yHU + rowH + S(3);
            pHideUnit->SetWindowPos(nullptr, uX, yHU, huW, rowH, SWP_NOZORDER | SWP_NOACTIVATE);
            pHidePct->SetWindowPos(nullptr, uX, yHP, hpW, rowH, SWP_NOZORDER | SWP_NOACTIVATE);
        }

        // 2. Place behavior checkboxes strictly inside [x1, leftLimit] so none cross the divider
        CWnd* pOnTop  = pDlg->GetDlgItem(IDC_ALWAYS_ON_TOP_CHECK);
        CWnd* pPenet  = pDlg->GetDlgItem(IDC_MOUSE_PENETRATE_CHECK);
        CWnd* pLock   = pDlg->GetDlgItem(IDC_LOCK_WINDOW_POS_CHECK);
        CWnd* pOutBdr = pDlg->GetDlgItem(IDC_ALOW_OUT_OF_BORDER_CHECK);
        CWnd* pFull   = pDlg->GetDlgItem(IDC_FULLSCREEN_HIDE_CHECK);
        CWnd* pMemCmb = pDlg->GetDlgItem(IDC_MEMORY_DISPLAY_COMBO);
        CWnd* pDblLbl = pDlg->GetDlgItem(IDC_DOUBLE_CLICK_ACTION_STATIC);
        CWnd* pDblCmb = pDlg->GetDlgItem(IDC_DOUBLE_CLICK_COMBO);
        if (!pOnTop || !pPenet || !pLock || !pOutBdr || !pFull)
            return;

        CRect rcOnTop{};
        pOnTop->GetWindowRect(&rcOnTop); pDlg->ScreenToClient(&rcOnTop);
        int x1 = rcOnTop.left;
        int paneW = leftLimit - x1;
        if (paneW < S(120))
            return;

        int startY = rcOnTop.top;
        if (pMemCmb)
        {
            CRect rcMem{};
            pMemCmb->GetWindowRect(&rcMem); pDlg->ScreenToClient(&rcMem);
            startY = (std::max)(startY, static_cast<int>(rcMem.bottom) + S(12));
            for (HWND h = ::GetWindow(pDlg->GetSafeHwnd(), GW_CHILD); h != nullptr; h = ::GetWindow(h, GW_HWNDNEXT))
            {
                if (h == hUnitGrp || h == hOtherGroup) continue;
                wchar_t cls[32]{}; ::GetClassNameW(h, cls, _countof(cls));
                if (_wcsicmp(cls, L"Button") != 0 || (::GetWindowLongW(h, GWL_STYLE) & BS_TYPEMASK) != BS_GROUPBOX) continue;
                CRect rc{}; ::GetWindowRect(h, &rc); pDlg->ScreenToClient(&rc);
                if (rc.left <= rcMem.left && rc.right >= rcMem.left && rc.top <= rcMem.top && rc.bottom >= rcMem.top)
                {
                    startY = (std::max)(startY, static_cast<int>(rc.bottom) + S(6));
                    break;
                }
            }
        }

        auto measureChk = [S](CWnd* pW) {
            return DarkMode::MeasureControlTextWidth(pW->GetSafeHwnd()) + S(26);
        };
        int wOnTop  = measureChk(pOnTop);
        int wLock   = measureChk(pLock);
        int wPenet  = measureChk(pPenet);
        int wOutBdr = measureChk(pOutBdr);
        int wFull   = measureChk(pFull);
        int col1W   = (std::max)(wOnTop, wLock);
        int col2W   = (std::max)(wPenet, wOutBdr);
        int colGap  = S(14);
        int rowH    = S(18);
        int rowStep = S(20);
        int curY    = startY;

        if (col1W + colGap + col2W <= paneW)
        {
            int x2 = x1 + col1W + colGap;
            pOnTop->SetWindowPos(nullptr, x1, curY, col1W, rowH, SWP_NOZORDER | SWP_NOACTIVATE);
            pPenet->SetWindowPos(nullptr, x2, curY, col2W, rowH, SWP_NOZORDER | SWP_NOACTIVATE);
            curY += rowStep;
            pLock->SetWindowPos(nullptr, x1, curY, col1W, rowH, SWP_NOZORDER | SWP_NOACTIVATE);
            pOutBdr->SetWindowPos(nullptr, x2, curY, col2W, rowH, SWP_NOZORDER | SWP_NOACTIVATE);
            curY += rowStep;
        }
        else
        {
            auto placeFull = [&](CWnd* pW, int needW) {
                pW->SetWindowPos(nullptr, x1, curY, (std::min)(paneW, needW), rowH, SWP_NOZORDER | SWP_NOACTIVATE);
                curY += rowStep;
            };
            placeFull(pOnTop, wOnTop);
            placeFull(pLock, wLock);
            placeFull(pPenet, wPenet);
            placeFull(pOutBdr, wOutBdr);
        }

        pFull->SetWindowPos(nullptr, x1, curY, (std::min)(paneW, wFull), rowH, SWP_NOZORDER | SWP_NOACTIVATE);
        curY += rowStep + S(4);

        if (pDblLbl && pDblCmb)
        {
            CRect rcLbl{}, rcCmb{};
            pDblLbl->GetWindowRect(&rcLbl); pDlg->ScreenToClient(&rcLbl);
            pDblCmb->GetWindowRect(&rcCmb); pDlg->ScreenToClient(&rcCmb);
            int dy = curY - rcCmb.top;
            pDblLbl->SetWindowPos(nullptr, x1, rcLbl.top + dy, 0, 0, SWP_NOZORDER | SWP_NOSIZE | SWP_NOACTIVATE);
            pDblCmb->SetWindowPos(nullptr, rcCmb.left, curY, 0, 0, SWP_NOZORDER | SWP_NOSIZE | SWP_NOACTIVATE);
            DarkMode::AlignLabelAndCombo(pDlg, IDC_DOUBLE_CLICK_ACTION_STATIC, IDC_DOUBLE_CLICK_COMBO, dpi, 100);
            pDblCmb->GetWindowRect(&rcCmb); pDlg->ScreenToClient(&rcCmb);
            if (rcCmb.right > leftLimit)
            {
                int newW = (std::max)(S(90), leftLimit - static_cast<int>(rcCmb.left));
                pDblCmb->SetWindowPos(nullptr, rcCmb.left, rcCmb.top, newW, rcCmb.Height(), SWP_NOZORDER | SWP_NOACTIVATE);
            }
            int exeY = curY + rcCmb.Height() + S(8);
            for (UINT id : { IDC_EXE_PATH_STATIC, IDC_EXE_PATH_EDIT, IDC_BROWSE_BUTTON })
            {
                if (CWnd* pW = pDlg->GetDlgItem(id))
                {
                    CRect rcW{}; pW->GetWindowRect(&rcW); pDlg->ScreenToClient(&rcW);
                    int offsetY = (id == IDC_EXE_PATH_STATIC) ? S(3) : (id == IDC_BROWSE_BUTTON ? -S(1) : S(1));
                    pW->SetWindowPos(nullptr, rcW.left, exeY + offsetY, 0, 0, SWP_NOZORDER | SWP_NOSIZE | SWP_NOACTIVATE);
                }
            }
        }
    }

    HWND FindColorAndFontGroupBox(CWnd* pDlg, HWND hOtherGroup)
    {
        if (!pDlg || !::IsWindow(pDlg->GetSafeHwnd()))
            return nullptr;
        CWnd* pFontEdit = pDlg->GetDlgItem(IDC_FONT_NAME_EDIT);
        if (!pFontEdit)
            return nullptr;
        CRect rcF{};
        pFontEdit->GetWindowRect(&rcF); pDlg->ScreenToClient(&rcF);
        for (HWND h = ::GetWindow(pDlg->GetSafeHwnd(), GW_CHILD); h != nullptr; h = ::GetWindow(h, GW_HWNDNEXT))
        {
            if (h == hOtherGroup)
                continue;
            wchar_t cls[32]{};
            ::GetClassNameW(h, cls, _countof(cls));
            if (_wcsicmp(cls, L"Button") != 0 || (::GetWindowLongW(h, GWL_STYLE) & BS_TYPEMASK) != BS_GROUPBOX)
                continue;
            CRect rc{};
            ::GetWindowRect(h, &rc); pDlg->ScreenToClient(&rc);
            if (rc.left <= rcF.left && rc.right >= rcF.left && rc.top <= rcF.top && rc.bottom >= rcF.top)
                return h;
        }
        return nullptr;
    }

    // Shift the "Color and Font" section dynamically beneath "Display Text / Unit Settings / Double-click"
    // so the top section never overlaps whether behavior checkboxes are 2x2 or stacked or Browse is visible.
    HWND ShiftColorAndFontGroupBelow(CWnd* pDlg, HWND hOtherGroup)
    {
        HWND hColorGrp = FindColorAndFontGroupBox(pDlg, hOtherGroup);
        if (!hColorGrp)
            return nullptr;
        int dpi = static_cast<int>(::GetDpiForWindow(pDlg->GetSafeHwnd()));
        if (dpi <= 0) dpi = 96;
        auto S = [dpi](int v) { return ::MulDiv(v, dpi, 96); };

        int topAnchorBottom = S(100);
        for (UINT id : { IDC_DOUBLE_CLICK_COMBO, IDC_HIDE_PERCENTAGE_CHECK })
        {
            if (CWnd* pW = pDlg->GetDlgItem(id))
            {
                CRect rc{}; pW->GetWindowRect(&rc); pDlg->ScreenToClient(&rc);
                topAnchorBottom = (std::max)(topAnchorBottom, static_cast<int>(rc.bottom));
            }
        }
        if (CWnd* pBrowse = pDlg->GetDlgItem(IDC_BROWSE_BUTTON))
        {
            if (pBrowse->IsWindowVisible())
            {
                CRect rc{}; pBrowse->GetWindowRect(&rc); pDlg->ScreenToClient(&rc);
                topAnchorBottom = (std::max)(topAnchorBottom, static_cast<int>(rc.bottom));
            }
        }
        int targetTop = topAnchorBottom + S(16);
        CRect rcGrp{};
        ::GetWindowRect(hColorGrp, &rcGrp); pDlg->ScreenToClient(&rcGrp);
        int dy = targetTop - rcGrp.top;
        if (dy != 0)
        {
            static const UINT kColorIds[] = {
                IDC_FONT_STATIC, IDC_FONT_NAME_EDIT, IDC_FONT_SIZE_STATIC, IDC_FONT_SIZE_EDIT, IDC_SET_FONT_BUTTON,
                IDC_TXT_COLOR_LABEL_STATIC, IDC_TEXT_COLOR_STATIC, IDC_SPECIFY_EACH_ITEM_COLOR_CHECK, IDC_RESOTRE_SKIN_DEFAULT_BUTTON
            };
            ::SetWindowPos(hColorGrp, nullptr, rcGrp.left, rcGrp.top + dy, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
            for (UINT id : kColorIds)
            {
                if (CWnd* pW = pDlg->GetDlgItem(id))
                {
                    CRect rc{}; pW->GetWindowRect(&rc); pDlg->ScreenToClient(&rc);
                    pW->SetWindowPos(nullptr, rc.left, rc.top + dy, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
                }
            }
            pDlg->RedrawWindow(nullptr, nullptr, RDW_ERASE | RDW_INVALIDATE | RDW_ALLCHILDREN);
        }
        return hColorGrp;
    }

    // Extend the left vertical divider of "Unit Settings" down to the "Color and Font" divider,
    // matching the Taskbar tab, while stopping cleanly above any visible control below it.
    void ExtendUnitSettingsDivider(CWnd* pDlg, HWND hOtherGroup)
    {
        if (!pDlg || !::IsWindow(pDlg->GetSafeHwnd()) || !hOtherGroup || !::IsWindow(hOtherGroup))
            return;
        int dpi = static_cast<int>(::GetDpiForWindow(pDlg->GetSafeHwnd()));
        if (dpi <= 0) dpi = 96;
        CWnd* pHidePct = pDlg->GetDlgItem(IDC_HIDE_PERCENTAGE_CHECK);
        HWND hUnitGrp = FindUnitSettingsGroupBox(pDlg, hOtherGroup);
        if (!pHidePct || !hUnitGrp)
            return;

        auto S = [dpi](int v) { return ::MulDiv(v, dpi, 96); };
        CRect rcHidePct{}, rcStop{}, rcUnit{};
        pHidePct->GetWindowRect(&rcHidePct);     pDlg->ScreenToClient(&rcHidePct);
        HWND hStopGrp = FindColorAndFontGroupBox(pDlg, hOtherGroup);
        if (!hStopGrp) hStopGrp = hOtherGroup;
        ::GetWindowRect(hStopGrp, &rcStop);      pDlg->ScreenToClient(&rcStop);
        ::GetWindowRect(hUnitGrp, &rcUnit);      pDlg->ScreenToClient(&rcUnit);

        int minBottom = rcHidePct.bottom + S(8);
        int targetBottom = rcStop.top - S(6);
        for (HWND h = ::GetWindow(pDlg->GetSafeHwnd(), GW_CHILD); h != nullptr; h = ::GetWindow(h, GW_HWNDNEXT))
        {
            if (h == hUnitGrp || h == hOtherGroup || h == hStopGrp || (::GetWindowLongW(h, GWL_STYLE) & WS_VISIBLE) == 0)
                continue;
            CRect rcCtrl{};
            ::GetWindowRect(h, &rcCtrl); pDlg->ScreenToClient(&rcCtrl);
            if (rcCtrl.top < rcHidePct.bottom - S(2) || rcCtrl.top >= rcStop.top)
                continue;
            if (rcCtrl.right > rcUnit.left - S(4) && rcCtrl.left < rcUnit.right)
                targetBottom = (std::min)(targetBottom, static_cast<int>(rcCtrl.top) - S(4));
        }

        int newBottom = (std::max)(minBottom, targetBottom);
        int newH = newBottom - rcUnit.top;
        if (newH > 0)
        {
            int maxY = (std::max)(static_cast<int>(rcUnit.bottom), newBottom);
            RECT rcStrip{ rcUnit.left - S(1), rcUnit.top, rcUnit.left + S(2), maxY };
            if (newH != rcUnit.Height())
                ::SetWindowPos(hUnitGrp, nullptr, rcUnit.left, rcUnit.top, rcUnit.Width(), newH, SWP_NOZORDER | SWP_NOACTIVATE);
            ::InvalidateRect(pDlg->GetSafeHwnd(), &rcStrip, TRUE);
            ::InvalidateRect(hUnitGrp, nullptr, TRUE);
        }
    }
}

void CMainWndSettingsDlg::CreateOtherFunctionsSection()
{
    if (m_other_funcs_group.GetSafeHwnd())
        return;

    CFont* pFont = GetFont();
    DWORD btnStyle = WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON;
    DWORD chkStyle = WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_AUTOCHECKBOX;
    CRect rcZero(0, 0, 10, 10);

    m_other_funcs_group.Create(L"", WS_CHILD | WS_VISIBLE | BS_GROUPBOX, rcZero, this, IDC_MAIN_OTHER_FUNCS_GROUP);
    m_quick_skin_btn.Create(L"", btnStyle, rcZero, this, IDC_MAIN_QUICK_SKIN_BTN);
    m_reset_pos_btn.Create(L"", btnStyle, rcZero, this, IDC_MAIN_RESET_POS_BTN);
    m_metric_texts_btn.Create(L"", btnStyle, rcZero, this, IDC_MAIN_METRIC_TEXTS_BTN);
    m_toggle_vis_btn.Create(L"", btnStyle, rcZero, this, IDC_MAIN_TOGGLE_VIS_BTN);
    m_chk_more_info.Create(L"", chkStyle, rcZero, this, IDC_MAIN_MORE_INFO_CHK);
    m_chk_abbreviate.Create(L"", chkStyle, rcZero, this, IDC_MAIN_ABBREV_CHK);
    m_lbl_opacity.Create(L"", WS_CHILD | WS_VISIBLE | SS_LEFT | SS_CENTERIMAGE, rcZero, this, IDC_MAIN_OPACITY_LBL);
    m_slider_opacity.Create(WS_CHILD | WS_VISIBLE | WS_TABSTOP | TBS_HORZ | TBS_NOTICKS, rcZero, this, IDC_MAIN_OPACITY_SLIDER);
    m_lbl_opacity_val.Create(L"", WS_CHILD | WS_VISIBLE | SS_RIGHT | SS_CENTERIMAGE, rcZero, this, IDC_MAIN_OPACITY_VAL);
    m_lbl_tip_opacity.Create(L"", WS_CHILD | WS_VISIBLE | SS_LEFT | SS_CENTERIMAGE, rcZero, this, IDC_MAIN_TIP_OPACITY_LBL);
    m_slider_tip_opacity.Create(WS_CHILD | WS_VISIBLE | WS_TABSTOP | TBS_HORZ | TBS_NOTICKS, rcZero, this, IDC_MAIN_TIP_OPACITY_SLDR);
    m_lbl_tip_opacity_val.Create(L"", WS_CHILD | WS_VISIBLE | SS_RIGHT | SS_CENTERIMAGE, rcZero, this, IDC_MAIN_TIP_OPACITY_VAL);
    m_lbl_corner.Create(L"", WS_CHILD | WS_VISIBLE | SS_LEFT | SS_CENTERIMAGE, rcZero, this, IDC_MAIN_CORNER_LBL);
    m_cmb_corner.Create(WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_VSCROLL | CBS_DROPDOWNLIST, CRect(0, 0, 160, 140), this, IDC_MAIN_CORNER_CMB);
    m_lbl_margin.Create(L"", WS_CHILD | WS_VISIBLE | SS_LEFT | SS_CENTERIMAGE, rcZero, this, IDC_MAIN_MARGIN_LBL);
    m_cmb_margin.Create(WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_VSCROLL | CBS_DROPDOWNLIST, CRect(0, 0, 80, 140), this, IDC_MAIN_MARGIN_CMB);

    m_slider_opacity.SetRange(10, 100, FALSE);
    m_slider_tip_opacity.SetRange(10, 100, FALSE);
    m_cmb_corner.SetMouseWheelEnable(false);
    m_cmb_margin.SetMouseWheelEnable(false);

    if (pFont)
    {
        m_other_funcs_group.SetFont(pFont);
        m_quick_skin_btn.SetFont(pFont);
        m_reset_pos_btn.SetFont(pFont);
        m_metric_texts_btn.SetFont(pFont);
        m_toggle_vis_btn.SetFont(pFont);
        m_chk_more_info.SetFont(pFont);
        m_chk_abbreviate.SetFont(pFont);
        m_lbl_opacity.SetFont(pFont);
        m_lbl_opacity_val.SetFont(pFont);
        m_lbl_tip_opacity.SetFont(pFont);
        m_lbl_tip_opacity_val.SetFont(pFont);
        m_lbl_corner.SetFont(pFont);
        m_cmb_corner.SetFont(pFont);
        m_lbl_margin.SetFont(pFont);
        m_cmb_margin.SetFont(pFont);
    }

    m_quick_skin_btn.SetIcon(theApp.GetMenuIcon(IDI_SKIN));
    m_reset_pos_btn.SetIcon(DarkMode::CreateMonochromeMenuIcon(9, theApp.DPI(16)));
    m_metric_texts_btn.SetIcon(theApp.GetMenuIcon(IDI_ITEM));
    m_toggle_vis_btn.SetIcon(theApp.GetMenuIcon(IDI_MAIN_WINDOW));

    DarkMode::ApplyToControl(m_other_funcs_group.GetSafeHwnd());
    DarkMode::ApplyToControl(m_quick_skin_btn.GetSafeHwnd());
    DarkMode::ApplyToControl(m_reset_pos_btn.GetSafeHwnd());
    DarkMode::ApplyToControl(m_metric_texts_btn.GetSafeHwnd());
    DarkMode::ApplyToControl(m_toggle_vis_btn.GetSafeHwnd());
    DarkMode::ApplyToControl(m_chk_more_info.GetSafeHwnd());
    DarkMode::ApplyToControl(m_chk_abbreviate.GetSafeHwnd());
    DarkMode::ApplyToControl(m_slider_opacity.GetSafeHwnd());
    DarkMode::ApplyToControl(m_slider_tip_opacity.GetSafeHwnd());
    DarkMode::ApplyToControl(m_cmb_corner.GetSafeHwnd());
    DarkMode::ApplyToControl(m_cmb_margin.GetSafeHwnd());

    UpdateOtherFunctionsTexts();
    LayoutUnitAndBehaviorControls(this, m_other_funcs_group.GetSafeHwnd());
    ShiftColorAndFontGroupBelow(this, m_other_funcs_group.GetSafeHwnd());
    LayoutOtherFunctionsSection();
    ExtendUnitSettingsDivider(this, m_other_funcs_group.GetSafeHwnd());
}

void CMainWndSettingsDlg::UpdateOtherFunctionsTexts()
{
    if (!m_other_funcs_group.GetSafeHwnd())
        return;
    auto wx = LocalizedExtras::GetWidgetExtrasTexts();
    m_other_funcs_group.SetWindowTextW(StripMenuMnemonic(theApp.m_str_table.LoadMenuText(L"TXT_OTHER_FUNCTIONS")));
    m_quick_skin_btn.SetWindowTextW(L" " + StripMenuMnemonic(theApp.m_str_table.LoadMenuText(L"TXT_CHANGE_SKIN")));
    m_reset_pos_btn.SetWindowTextW(CString(L" ") + wx.btn_reset_pos);
    CString optBtn = LocalizedExtras::StripQuotedScope(LocalizedExtras::GetMetricOptionsMenuLabel(true)) + L"...";
    m_metric_texts_btn.SetWindowTextW(L" " + optBtn);
    m_toggle_vis_btn.SetWindowTextW(CString(L" ") + LocalizedExtras::GetDesktopWidgetsToggleText(!theApp.m_cfg_data.m_hide_main_window));
    m_chk_more_info.SetWindowTextW(wx.chk_more_info);
    m_chk_abbreviate.SetWindowTextW(wx.chk_abbreviate);
    m_lbl_opacity.SetWindowTextW(wx.lbl_opacity);
    auto tipTx = LocalizedExtras::GetTooltipOpacityTexts();
    m_lbl_tip_opacity.SetWindowTextW(tipTx.lbl_widget);
    m_lbl_corner.SetWindowTextW(wx.lbl_corner);
    m_lbl_margin.SetWindowTextW(wx.lbl_margin);

    m_updating_widget_extras = true;
    m_chk_more_info.SetCheck(theApp.m_cfg_data.m_show_more_info ? BST_CHECKED : BST_UNCHECKED);
    m_chk_abbreviate.SetCheck(theApp.m_general_data.abbreviate_metric_names ? BST_CHECKED : BST_UNCHECKED);
    int pct = (std::max)(10, (std::min)(100, theApp.m_cfg_data.m_transparency));
    m_slider_opacity.SetPos(pct);
    wchar_t pctBuf[16]{};
    swprintf_s(pctBuf, L"%d%%", pct);
    m_lbl_opacity_val.SetWindowTextW(pctBuf);
    int tipPct = (std::max)(10, (std::min)(100, theApp.m_cfg_data.m_widget_tooltip_opacity));
    m_slider_tip_opacity.SetPos(tipPct);
    wchar_t tipPctBuf[16]{};
    swprintf_s(tipPctBuf, L"%d%%", tipPct);
    m_lbl_tip_opacity_val.SetWindowTextW(tipPctBuf);

    m_cmb_corner.ResetContent();
    m_cmb_corner.AddString(wx.corner_br);
    m_cmb_corner.AddString(wx.corner_bl);
    m_cmb_corner.AddString(wx.corner_tr);
    m_cmb_corner.AddString(wx.corner_tl);
    m_cmb_corner.SetCurSel((std::max)(0, (std::min)(3, theApp.m_cfg_data.m_widget_default_corner)));

    m_cmb_margin.ResetContent();
    const std::wstring bcp = LocalizedExtras::CurrentBcp47();
    const bool useDot = (bcp.rfind(L"en", 0) == 0 || bcp.rfind(L"ja", 0) == 0 || bcp.rfind(L"ko", 0) == 0 || bcp.rfind(L"zh", 0) == 0 || bcp.rfind(L"he", 0) == 0);
    const wchar_t* marginLabels[5] = {
        useDot ? L"0.5 cm" : L"0,5 cm",
        useDot ? L"1.0 cm" : L"1,0 cm",
        useDot ? L"1.5 cm" : L"1,5 cm",
        useDot ? L"2.0 cm" : L"2,0 cm",
        useDot ? L"2.5 cm" : L"2,5 cm"
    };
    for (const wchar_t* lbl : marginLabels)
        m_cmb_margin.AddString(lbl);
    int mIdx = (std::max)(0, (std::min)(4, (theApp.m_cfg_data.m_widget_corner_margin_mm + 2) / 5 - 1));
    m_cmb_margin.SetCurSel(mIdx);
    m_updating_widget_extras = false;
}

void CMainWndSettingsDlg::LayoutOtherFunctionsSection()
{
    if (!m_other_funcs_group.GetSafeHwnd() || !::IsWindow(m_hWnd))
        return;
    CWnd* pAnchor = GetDlgItem(IDC_DOUBLE_CLICK_COMBO);
    CWnd* pAnchorLbl = GetDlgItem(IDC_DOUBLE_CLICK_ACTION_STATIC);
    CWnd* pRightRef = GetDlgItem(IDC_RESOTRE_SKIN_DEFAULT_BUTTON);
    if (!pAnchor || !pAnchorLbl)
        return;

    int dpi = static_cast<int>(::GetDpiForWindow(m_hWnd));
    if (dpi <= 0) dpi = 96;
    auto S = [dpi](int v) { return ::MulDiv(v, dpi, 96); };

    CRect rcClient{}, rcAnchor{}, rcLbl{}, rcRight{};
    GetClientRect(&rcClient);
    pAnchor->GetWindowRect(&rcAnchor); ScreenToClient(&rcAnchor);
    pAnchorLbl->GetWindowRect(&rcLbl); ScreenToClient(&rcLbl);

    int grpLeft = (std::max)(S(6), static_cast<int>(rcLbl.left) - S(6));
    int grpRight = rcClient.right - S(10);
    if (pRightRef)
    {
        pRightRef->GetWindowRect(&rcRight); ScreenToClient(&rcRight);
        if (rcRight.right + S(8) > grpLeft + S(260))
            grpRight = (std::max)(grpRight, static_cast<int>(rcRight.right) + S(8));
        if (grpRight > rcClient.right - S(6))
            grpRight = rcClient.right - S(6);
    }
    int grpTop = rcAnchor.bottom + S(18);
    if (HWND hColorGrp = FindColorAndFontGroupBox(this, m_other_funcs_group.GetSafeHwnd()))
    {
        CRect rcC{}; ::GetWindowRect(hColorGrp, &rcC); ScreenToClient(&rcC);
        grpLeft = rcC.left;
        grpRight = rcC.right;
        grpTop = rcC.bottom + S(12);
    }
    int padX = S(10);
    int padTop = S(26);
    int btnH = S(28);
    int colGap = S(12);
    int rowGap = S(10);
    int availW = (std::max)(S(260), (grpRight - grpLeft) - padX * 2);

    // Single-row compact action bar in requested order:
    // Opções de Métricas... | Restaurar Posição | Ocultar/Mostrar Widget da Área de Trabalho | Trocar Skin...
    CButton* rowBtns[4] = { &m_metric_texts_btn, &m_reset_pos_btn, &m_toggle_vis_btn, &m_quick_skin_btn };
    int textW[4] = {};
    int btnW[4] = {};
    int sumNat = 0;
    for (int i = 0; i < 4; ++i)
    {
        textW[i] = DarkMode::MeasureControlTextWidth(rowBtns[i]->GetSafeHwnd());
        btnW[i] = (std::max)(S(84), textW[i] + S(34));
        sumNat += btnW[i];
    }

    int x1 = grpLeft + padX;
    int y1 = grpTop + padTop;
    int btnGap = S(6);
    bool singleRow = true;

    if (sumNat + btnGap * 3 > availW)
    {
        // Try slightly tighter icon/text padding to stay on one clean row across longer languages
        int tightGap = S(4);
        int sumTight = 0;
        for (int i = 0; i < 4; ++i)
        {
            btnW[i] = (std::max)(S(72), textW[i] + S(26));
            sumTight += btnW[i];
        }
        if (sumTight + tightGap * 3 <= availW)
        {
            btnGap = tightGap;
            sumNat = sumTight;
        }
        else
        {
            singleRow = false;
        }
    }

    int yAfterBtns = y1 + btnH;
    if (singleRow)
    {
        // Add subtle balanced breathing room without stretching boxes oversized
        int slack = availW - (sumNat + btnGap * 3);
        int perBtnExtra = (slack > 0) ? (std::min)(S(6), slack / 4) : 0;
        int cx = x1;
        for (int i = 0; i < 4; ++i)
        {
            int w = btnW[i] + perBtnExtra;
            rowBtns[i]->SetWindowPos(nullptr, cx, y1, w, btnH, SWP_NOZORDER | SWP_NOACTIVATE);
            cx += w + btnGap;
        }
    }
    else
    {
        int colW = (std::max)(S(120), (availW - colGap) / 2);
        int x2 = x1 + colW + colGap;
        int y2 = y1 + btnH + rowGap;
        rowBtns[0]->SetWindowPos(nullptr, x1, y1, colW, btnH, SWP_NOZORDER | SWP_NOACTIVATE);
        rowBtns[1]->SetWindowPos(nullptr, x2, y1, colW, btnH, SWP_NOZORDER | SWP_NOACTIVATE);
        rowBtns[2]->SetWindowPos(nullptr, x1, y2, colW, btnH, SWP_NOZORDER | SWP_NOACTIVATE);
        rowBtns[3]->SetWindowPos(nullptr, x2, y2, colW, btnH, SWP_NOZORDER | SWP_NOACTIVATE);
        yAfterBtns = y2 + btnH;
    }

    int y3 = yAfterBtns + S(12);
    int chkH = S(20);
    int y4 = y3 + chkH + S(6);
    int y5 = y4 + chkH + S(12);
    int y5b = y5 + S(28);
    int y6 = y5b + S(28) + S(8);

    int lblOpW = (std::max)(S(90), DarkMode::MeasureControlTextWidth(m_lbl_opacity.GetSafeHwnd()) + S(8));
    int valOpW = S(42);
    int lblTipOpW = (std::max)(lblOpW, DarkMode::MeasureControlTextWidth(m_lbl_tip_opacity.GetSafeHwnd()) + S(8));
    int maxLblTipOpW = (std::max)(S(120), availW - S(120) - valOpW - S(14));
    if (lblTipOpW > maxLblTipOpW) lblTipOpW = maxLblTipOpW;
    // Align both opacity sliders vertically using the wider label width
    int sharedLblW = (std::max)(lblOpW, lblTipOpW);
    if (sharedLblW > maxLblTipOpW) sharedLblW = maxLblTipOpW;
    lblOpW = sharedLblW;
    lblTipOpW = sharedLblW;
    int sliderX = x1 + sharedLblW + S(6);
    int sliderW = (std::max)(S(100), (std::min)(S(280), (x1 + availW) - sliderX - valOpW - S(8)));
    int tipSliderX = sliderX;
    int tipSliderW = sliderW;

    int lblCornerW = (std::max)(S(72), DarkMode::MeasureControlTextWidth(m_lbl_corner.GetSafeHwnd()) + S(8));
    int maxCornerW = S(130);
    if (HDC hdc = ::GetDC(m_cmb_corner.GetSafeHwnd()))
    {
        HFONT hF = reinterpret_cast<HFONT>(::SendMessageW(m_cmb_corner.GetSafeHwnd(), WM_GETFONT, 0, 0));
        HGDIOBJ oldF = hF ? ::SelectObject(hdc, hF) : nullptr;
        for (int i = 0; i < m_cmb_corner.GetCount(); ++i)
        {
            CString item; m_cmb_corner.GetLBText(i, item);
            RECT rcM{}; ::DrawTextW(hdc, item, -1, &rcM, DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX);
            maxCornerW = (std::max)(maxCornerW, static_cast<int>(rcM.right - rcM.left) + S(32));
        }
        if (oldF) ::SelectObject(hdc, oldF);
        ::ReleaseDC(m_cmb_corner.GetSafeHwnd(), hdc);
    }
    int lblMarginW = (std::max)(S(50), DarkMode::MeasureControlTextWidth(m_lbl_margin.GetSafeHwnd()) + S(8));
    int cmbMarginW = S(76);
    int cmbCornerX = x1 + lblCornerW + S(4);
    int marginLblX = cmbCornerX + maxCornerW + S(16);
    if (marginLblX + lblMarginW + S(4) + cmbMarginW > x1 + availW)
    {
        maxCornerW = (std::max)(S(100), (x1 + availW) - cmbCornerX - S(16) - lblMarginW - S(4) - cmbMarginW);
        marginLblX = cmbCornerX + maxCornerW + S(12);
    }

    int grpH = (y6 + S(24) + S(14)) - grpTop;
    m_other_funcs_group.SetWindowPos(nullptr, grpLeft, grpTop, grpRight - grpLeft, grpH, SWP_NOZORDER | SWP_NOACTIVATE);

    m_chk_more_info.SetWindowPos(nullptr, x1, y3, availW, chkH, SWP_NOZORDER | SWP_NOACTIVATE);
    m_chk_abbreviate.SetWindowPos(nullptr, x1, y4, availW, chkH, SWP_NOZORDER | SWP_NOACTIVATE);
    m_lbl_opacity.SetWindowPos(nullptr, x1, y5, lblOpW, S(22), SWP_NOZORDER | SWP_NOACTIVATE);
    m_slider_opacity.SetWindowPos(nullptr, sliderX, y5, sliderW, S(24), SWP_NOZORDER | SWP_NOACTIVATE);
    m_lbl_opacity_val.SetWindowPos(nullptr, sliderX + sliderW + S(6), y5, valOpW, S(22), SWP_NOZORDER | SWP_NOACTIVATE);
    m_lbl_tip_opacity.SetWindowPos(nullptr, x1, y5b, lblTipOpW, S(22), SWP_NOZORDER | SWP_NOACTIVATE);
    m_slider_tip_opacity.SetWindowPos(nullptr, tipSliderX, y5b, tipSliderW, S(24), SWP_NOZORDER | SWP_NOACTIVATE);
    m_lbl_tip_opacity_val.SetWindowPos(nullptr, tipSliderX + tipSliderW + S(6), y5b, valOpW, S(22), SWP_NOZORDER | SWP_NOACTIVATE);
    m_lbl_corner.SetWindowPos(nullptr, x1, y6, lblCornerW, S(22), SWP_NOZORDER | SWP_NOACTIVATE);
    m_cmb_corner.SetWindowPos(nullptr, cmbCornerX, y6, maxCornerW, S(120), SWP_NOZORDER | SWP_NOACTIVATE);
    m_lbl_margin.SetWindowPos(nullptr, marginLblX, y6, lblMarginW, S(22), SWP_NOZORDER | SWP_NOACTIVATE);
    m_cmb_margin.SetWindowPos(nullptr, marginLblX + lblMarginW + S(4), y6, cmbMarginW, S(120), SWP_NOZORDER | SWP_NOACTIVATE);
    RedrawWindow(nullptr, nullptr, RDW_ERASE | RDW_INVALIDATE | RDW_ALLCHILDREN);
}

void CMainWndSettingsDlg::PostResizeLayout()
{
    if (!::IsWindow(m_hWnd))
        return;
    int dpi = static_cast<int>(::GetDpiForWindow(m_hWnd));
    if (dpi <= 0) dpi = 96;
    // Hide redundant Textos das Métricas button on Main Window tab (kept on Taskbar tab)
    // and shift the Display Text controls up idempotently to start at the button's top.
    if (CWnd* pBtn = GetDlgItem(IDC_DISPLAY_TEXT_SETTING_BUTTON))
    {
        pBtn->ShowWindow(SW_HIDE);
        pBtn->EnableWindow(FALSE);
        pBtn->ModifyStyle(WS_TABSTOP, 0);

        CRect rcBtn{}, rcSwap{};
        pBtn->GetWindowRect(&rcBtn); ScreenToClient(&rcBtn);
        if (CWnd* pSwap = GetDlgItem(IDC_SWITCH_UP_DOWN_CHECK))
        {
            pSwap->GetWindowRect(&rcSwap); ScreenToClient(&rcSwap);
            int curY = rcBtn.top;
            int rowStep = ::MulDiv(20, dpi, 96);
            UINT rowIds[4] = {
                IDC_SWITCH_UP_DOWN_CHECK,
                IDC_SPEED_SHORT_MODE_CHECK2,
                IDC_SEPARATE_VALUE_UNIT_CHECK,
                IDC_SHOW_TOOL_TIP_CHK
            };
            for (UINT id : rowIds)
            {
                if (CWnd* pRow = GetDlgItem(id))
                {
                    CRect rcR{};
                    pRow->GetWindowRect(&rcR); ScreenToClient(&rcR);
                    pRow->SetWindowPos(nullptr, rcR.left, curY, 0, 0, SWP_NOZORDER | SWP_NOSIZE | SWP_NOACTIVATE);
                    curY += rowStep;
                }
            }
        }
    }
    DarkMode::PushRowBelow(this, IDC_SHOW_TOOL_TIP_CHK, IDC_MEMORY_DISPLAY_MODE_STATIC, IDC_MEMORY_DISPLAY_COMBO, dpi, 6);
    DarkMode::PushRowBelow(this, IDC_FULLSCREEN_HIDE_CHECK, IDC_DOUBLE_CLICK_ACTION_STATIC, IDC_DOUBLE_CLICK_COMBO, dpi, 6);
    DarkMode::AlignLabelAndCombo(this, IDC_MEMORY_DISPLAY_MODE_STATIC, IDC_MEMORY_DISPLAY_COMBO, dpi, 90, IDC_HIDE_PERCENTAGE_CHECK);
    DarkMode::AlignLabelAndCombo(this, IDC_DOUBLE_CLICK_ACTION_STATIC, IDC_DOUBLE_CLICK_COMBO, dpi, 100);
    DarkMode::AutoSizeTogglesSafe(this, dpi);
    // Modular single-row font layout matching the Taskbar tab (keeps full font name unclipped and button beside spinner)
    CWnd* pFontLbl  = GetDlgItem(IDC_FONT_STATIC);
    CWnd* pEditWnd  = GetDlgItem(IDC_FONT_NAME_EDIT);
    CWnd* pSizeLbl  = GetDlgItem(IDC_FONT_SIZE_STATIC);
    CWnd* pSizeEdit = GetDlgItem(IDC_FONT_SIZE_EDIT);
    CWnd* pSetBtn   = GetDlgItem(IDC_SET_FONT_BUTTON);
    if (pFontLbl && pEditWnd && pSizeLbl && pSizeEdit && pSetBtn)
    {
        auto S = [dpi](int v) { return ::MulDiv(v, dpi, 96); };
        CRect rcClient{}, rcLbl{}, rcEdit{}, rcSizeLbl{}, rcSizeEdit{}, rcBtn{};
        GetClientRect(&rcClient);
        pFontLbl->GetWindowRect(&rcLbl);       ScreenToClient(&rcLbl);
        pEditWnd->GetWindowRect(&rcEdit);      ScreenToClient(&rcEdit);
        pSizeLbl->GetWindowRect(&rcSizeLbl);   ScreenToClient(&rcSizeLbl);
        pSizeEdit->GetWindowRect(&rcSizeEdit); ScreenToClient(&rcSizeEdit);
        pSetBtn->GetWindowRect(&rcBtn);        ScreenToClient(&rcBtn);

        int fontLblW  = DarkMode::MeasureControlTextWidth(pFontLbl->GetSafeHwnd()) + S(4);
        int editTextW = DarkMode::MeasureControlTextWidth(pEditWnd->GetSafeHwnd()) + S(20);
        int sizeLblW  = DarkMode::MeasureControlTextWidth(pSizeLbl->GetSafeHwnd()) + S(4);
        int sizeEditW = (std::max)(S(48), rcSizeEdit.Width());
        int btnW      = (std::max)(S(76), DarkMode::MeasureControlTextWidth(pSetBtn->GetSafeHwnd()) + S(22));
        int gap       = S(6);

        int rightLimit = rcClient.right - S(16);
        if (CWnd* pRestoreBtn = GetDlgItem(IDC_RESOTRE_SKIN_DEFAULT_BUTTON))
        {
            CRect rcRestore{};
            pRestoreBtn->GetWindowRect(&rcRestore); ScreenToClient(&rcRestore);
            if (rcRestore.right > rightLimit - S(4))
                rightLimit = rcRestore.right;
        }
        else if (rcBtn.right > rightLimit - S(4))
        {
            rightLimit = rcBtn.right;
        }

        int editX = rcLbl.left + fontLblW + gap;
        int fixedTailW = gap + sizeLblW + gap + sizeEditW + gap + btnW;
        int maxEditW = (std::max)(S(90), rightLimit - editX - fixedTailW);
        int editW = (std::min)(maxEditW, (std::max)(S(120), editTextW));

        int sizeLblX  = editX + editW + gap;
        int sizeEditX = sizeLblX + sizeLblW + gap;
        int btnX      = sizeEditX + sizeEditW + gap;
        int row1MidY  = rcEdit.top + rcEdit.Height() / 2;
        int fontLblY  = row1MidY - rcLbl.Height() / 2;
        int sizeLblY  = row1MidY - rcSizeLbl.Height() / 2;
        int sizeEditY = row1MidY - rcSizeEdit.Height() / 2;
        int btnY      = row1MidY - rcBtn.Height() / 2;

        pFontLbl->SetWindowPos(nullptr, rcLbl.left, fontLblY, fontLblW, rcLbl.Height(), SWP_NOZORDER | SWP_NOACTIVATE);
        pEditWnd->SetWindowPos(nullptr, editX, rcEdit.top, editW, rcEdit.Height(), SWP_NOZORDER | SWP_NOACTIVATE);
        pSizeLbl->SetWindowPos(nullptr, sizeLblX, sizeLblY, sizeLblW, rcSizeLbl.Height(), SWP_NOZORDER | SWP_NOACTIVATE);
        pSizeEdit->SetWindowPos(nullptr, sizeEditX, sizeEditY, sizeEditW, rcSizeEdit.Height(), SWP_NOZORDER | SWP_NOACTIVATE);
        pSetBtn->SetWindowPos(nullptr, btnX, btnY, btnW, rcBtn.Height(), SWP_NOZORDER | SWP_NOACTIVATE);

        CEdit* pEdit = static_cast<CEdit*>(pEditWnd);
        pEdit->SetSel(0, 0);
        pEdit->SendMessage(EM_SCROLLCARET, 0, 0);
    }
    // Enforce exact color swatch size (44x21 at 96 DPI, matching Taskbar tab) and crisp label/checkbox spacing
    {
        auto S = [dpi](int v) { return ::MulDiv(v, dpi, 96); };
        CWnd* pTxtLbl = GetDlgItem(IDC_TXT_COLOR_LABEL_STATIC);
        CWnd* pSwatch = GetDlgItem(IDC_TEXT_COLOR_STATIC);
        CWnd* pEachChk = GetDlgItem(IDC_SPECIFY_EACH_ITEM_COLOR_CHECK);
        if (pTxtLbl && pSwatch)
        {
            CRect rcLbl{}, rcSw{};
            pTxtLbl->GetWindowRect(&rcLbl); ScreenToClient(&rcLbl);
            pSwatch->GetWindowRect(&rcSw);  ScreenToClient(&rcSw);
            int swTop = rcSw.top;
            if (pEditWnd)
            {
                CRect rcFontEdit{};
                pEditWnd->GetWindowRect(&rcFontEdit); ScreenToClient(&rcFontEdit);
                int minRow2Top = rcFontEdit.bottom + S(10);
                if (swTop < minRow2Top)
                    swTop = minRow2Top;
            }
            int lblW = DarkMode::MeasureControlTextWidth(pTxtLbl->GetSafeHwnd()) + S(4);
            int swW = S(44);
            int swH = S(21);
            int swX = rcLbl.left + lblW + S(8);
            int row2MidY = swTop + swH / 2;
            pTxtLbl->SetWindowPos(nullptr, rcLbl.left, row2MidY - rcLbl.Height() / 2, lblW, rcLbl.Height(), SWP_NOZORDER | SWP_NOACTIVATE);
            pSwatch->SetWindowPos(nullptr, swX, swTop, swW, swH, SWP_NOZORDER | SWP_NOACTIVATE);
            if (pEachChk)
            {
                CRect rcChk{};
                pEachChk->GetWindowRect(&rcChk); ScreenToClient(&rcChk);
                int chkX = swX + swW + S(10);
                int chkW = DarkMode::MeasureControlTextWidth(pEachChk->GetSafeHwnd()) + S(24);
                if (CWnd* pRestoreBtn = GetDlgItem(IDC_RESOTRE_SKIN_DEFAULT_BUTTON))
                {
                    CRect rcRestore{};
                    pRestoreBtn->GetWindowRect(&rcRestore); ScreenToClient(&rcRestore);
                    int maxChkW = rcRestore.left - chkX - S(8);
                    if (maxChkW > S(40) && chkW > maxChkW)
                        chkW = maxChkW;
                }
                pEachChk->SetWindowPos(nullptr, chkX, row2MidY - rcChk.Height() / 2, chkW, rcChk.Height(), SWP_NOZORDER | SWP_NOACTIVATE);
            }
        }
    }
    LayoutUnitAndBehaviorControls(this, m_other_funcs_group.GetSafeHwnd());
    ShiftColorAndFontGroupBelow(this, m_other_funcs_group.GetSafeHwnd());
    LayoutOtherFunctionsSection();
    ExtendUnitSettingsDivider(this, m_other_funcs_group.GetSafeHwnd());
    RedrawWindow(nullptr, nullptr, RDW_ERASE | RDW_INVALIDATE | RDW_ALLCHILDREN);
}

int CMainWndSettingsDlg::GetDesiredHeight() const
{
    int dpi = ::IsWindow(m_hWnd) ? static_cast<int>(::GetDpiForWindow(m_hWnd)) : 96;
    if (dpi <= 0) dpi = 96;
    if (m_other_funcs_group.GetSafeHwnd())
    {
        RECT rc{};
        ::GetWindowRect(m_other_funcs_group.GetSafeHwnd(), &rc);
        ::MapWindowPoints(nullptr, m_hWnd, reinterpret_cast<LPPOINT>(&rc), 2);
        return rc.bottom + m_last_pos + ::MulDiv(16, dpi, 96);
    }
    RECT rc{};
    if (::IsWindow(m_hWnd))
        ::GetWindowRect(m_hWnd, &rc);
    return (rc.bottom - rc.top) + ::MulDiv(180, dpi, 96);
}

void CMainWndSettingsDlg::DrawStaticColor()
{
    //CCommon::FillStaticColor(m_color_static, m_data.text_color);
    if (m_data.text_colors.empty())
        return;
    if (m_data.specify_each_item_color)
    {
        int color_num{ static_cast<int>(m_data.text_colors.size()) * 2 };
        if (color_num > 16)
            color_num = 16;
        m_color_static.SetColorNum(color_num);
        int index{};
        for (const auto& item : m_data.text_colors)
        {
            if (index >= color_num) break;
            m_color_static.SetFillColor(index, item.second);
            COLORREF valClr = item.second;
            auto itV = m_data.text_value_colors.find(item.first);
            if (itV != m_data.text_value_colors.end())
                valClr = itV->second;
            if (index + 1 < color_num)
                m_color_static.SetFillColor(index + 1, valClr);
            index += 2;
        }
        m_color_static.Invalidate();
    }
    else
    {
        m_color_static.SetColorNum(1);
        m_color_static.SetFillColor(m_data.text_colors.begin()->second);
        m_color_static.Invalidate();
    }
}

void CMainWndSettingsDlg::ApplyMainWndColorsLive(const std::map<CommonDisplayItem, COLORREF>& colors, const std::map<CommonDisplayItem, COLORREF>& value_colors)
{
    m_data.specify_each_item_color = true;
    m_data.text_colors = colors;
    m_data.text_value_colors = value_colors;
    if (::IsWindow(GetSafeHwnd()))
        CheckDlgButton(IDC_SPECIFY_EACH_ITEM_COLOR_CHECK, BST_CHECKED);
    DrawStaticColor();
}

void CMainWndSettingsDlg::SyncSkinSettings(const SkinSettingData& data)
{
    m_data.FormSkinSettingData(data);
    if (!GetSafeHwnd() || !::IsWindow(GetSafeHwnd()))
        return;
    CheckDlgButton(IDC_SPECIFY_EACH_ITEM_COLOR_CHECK, m_data.specify_each_item_color ? BST_CHECKED : BST_UNCHECKED);
    DrawStaticColor();
    CString curFont;
    GetDlgItemText(IDC_FONT_NAME_EDIT, curFont);
    if (curFont != m_data.font.name)
        SetDlgItemText(IDC_FONT_NAME_EDIT, m_data.font.name);
    if (m_font_size_edit.GetValue() != m_data.font.size)
        m_font_size_edit.SetValue(m_data.font.size);
    if (CMetricsMonitorDlg* pMainWnd = CMetricsMonitorDlg::Instance())
    {
        m_text_disable = pMainWnd->GetCurSkin().GetLayoutInfo().no_label;
        if (CWnd* pSwap = GetDlgItem(IDC_SWITCH_UP_DOWN_CHECK))
        {
            pSwap->EnableWindow(!m_text_disable);
            if (m_text_disable)
            {
                m_data.swap_up_down = false;
                static_cast<CButton*>(pSwap)->SetCheck(BST_UNCHECKED);
            }
        }
    }
    PostResizeLayout();
}

void CMainWndSettingsDlg::IniUnitCombo()
{
    m_unit_combo.ResetContent();
    m_unit_combo.AddString(CCommon::LoadText(IDS_AUTO));
    if (m_data.unit_byte)
    {
        m_unit_combo.AddString(CCommon::LoadText(IDS_FIXED_AS, _T(" KB/s")));
        m_unit_combo.AddString(CCommon::LoadText(IDS_FIXED_AS, _T(" MB/s")));
    }
    else
    {
        m_unit_combo.AddString(CCommon::LoadText(IDS_FIXED_AS, _T(" Kb/s")));
        m_unit_combo.AddString(CCommon::LoadText(IDS_FIXED_AS, _T(" Mb/s")));
    }
    m_unit_combo.SetCurSel(static_cast<int>(m_data.speed_unit));
}

void CMainWndSettingsDlg::EnableControl()
{
    bool exe_path_enable = (m_data.double_click_action == DoubleClickAction::SEPCIFIC_APP);
    CWnd* pWnd{};
    pWnd = GetDlgItem(IDC_EXE_PATH_STATIC);
    if (pWnd != nullptr)
        pWnd->ShowWindow(exe_path_enable ? SW_SHOW : SW_HIDE);
    pWnd = GetDlgItem(IDC_EXE_PATH_EDIT);
    if (pWnd != nullptr)
        pWnd->ShowWindow(exe_path_enable ? SW_SHOW : SW_HIDE);
    pWnd = GetDlgItem(IDC_BROWSE_BUTTON);
    if (pWnd != nullptr)
        pWnd->ShowWindow(exe_path_enable ? SW_SHOW : SW_HIDE);
    ShiftColorAndFontGroupBelow(this, m_other_funcs_group.GetSafeHwnd());
    LayoutOtherFunctionsSection();
    ExtendUnitSettingsDivider(this, m_other_funcs_group.GetSafeHwnd());
    RedrawWindow(nullptr, nullptr, RDW_ERASE | RDW_INVALIDATE | RDW_ALLCHILDREN);
}

void CMainWndSettingsDlg::DoDataExchange(CDataExchange* pDX)
{
    DDX_Control(pDX, IDC_TEXT_COLOR_STATIC, m_color_static);
    CTabDlg::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_HIDE_UNIT_CHECK, m_hide_unit_chk);
    DDX_Control(pDX, IDC_UNIT_COMBO, m_unit_combo);
    DDX_Control(pDX, IDC_FONT_SIZE_EDIT, m_font_size_edit);
    DDX_Control(pDX, IDC_DOUBLE_CLICK_COMBO, m_double_click_combo);
    DDX_Control(pDX, IDC_MEMORY_DISPLAY_COMBO, m_memory_display_combo);
}


BEGIN_MESSAGE_MAP(CMainWndSettingsDlg, CTabDlg)
    //ON_EN_CHANGE(IDC_UPLOAD_EDIT, &CMainWndSettingsDlg::OnEnChangeUploadEdit)
    //ON_EN_CHANGE(IDC_DOWNLOAD_EDIT, &CMainWndSettingsDlg::OnEnChangeDownloadEdit)
    //ON_EN_CHANGE(IDC_CPU_EDIT, &CMainWndSettingsDlg::OnEnChangeCpuEdit)
    //ON_EN_CHANGE(IDC_MEMORY_EDIT, &CMainWndSettingsDlg::OnEnChangeMemoryEdit)
    //ON_BN_CLICKED(IDC_SET_COLOR_BUTTON1, &CMainWndSettingsDlg::OnBnClickedSetColorButton1)
    //ON_BN_CLICKED(IDC_SET_DEFAULT_BUTTON, &CMainWndSettingsDlg::OnBnClickedSetDefaultButton)
    ON_BN_CLICKED(IDC_SET_FONT_BUTTON, &CMainWndSettingsDlg::OnBnClickedSetFontButton)
    ON_BN_CLICKED(IDC_SWITCH_UP_DOWN_CHECK, &CMainWndSettingsDlg::OnBnClickedSwitchUpDownCheck)
    ON_BN_CLICKED(IDC_FULLSCREEN_HIDE_CHECK, &CMainWndSettingsDlg::OnBnClickedFullscreenHideCheck)
    ON_BN_CLICKED(IDC_SPEED_SHORT_MODE_CHECK2, &CMainWndSettingsDlg::OnBnClickedSpeedShortModeCheck2)
    ON_CBN_SELCHANGE(IDC_UNIT_COMBO, &CMainWndSettingsDlg::OnCbnSelchangeUnitCombo)
    ON_BN_CLICKED(IDC_HIDE_UNIT_CHECK, &CMainWndSettingsDlg::OnBnClickedHideUnitCheck)
    ON_BN_CLICKED(IDC_HIDE_PERCENTAGE_CHECK, &CMainWndSettingsDlg::OnBnClickedHidePercentageCheck)
    ON_MESSAGE(WM_STATIC_CLICKED, &CMainWndSettingsDlg::OnStaticClicked)
    ON_BN_CLICKED(IDC_SPECIFY_EACH_ITEM_COLOR_CHECK, &CMainWndSettingsDlg::OnBnClickedSpecifyEachItemColorCheck)
    ON_CBN_SELCHANGE(IDC_DOUBLE_CLICK_COMBO, &CMainWndSettingsDlg::OnCbnSelchangeDoubleClickCombo)
    ON_CBN_CLOSEUP(IDC_DOUBLE_CLICK_COMBO, &CMainWndSettingsDlg::OnCbnCloseupDoubleClickCombo)
    ON_BN_CLICKED(IDC_SEPARATE_VALUE_UNIT_CHECK, &CMainWndSettingsDlg::OnBnClickedSeparateValueUnitCheck)
    ON_BN_CLICKED(IDC_UNIT_BYTE_RADIO, &CMainWndSettingsDlg::OnBnClickedUnitByteRadio)
    ON_BN_CLICKED(IDC_UNIT_BIT_RADIO, &CMainWndSettingsDlg::OnBnClickedUnitBitRadio)
    ON_BN_CLICKED(IDC_SHOW_TOOL_TIP_CHK, &CMainWndSettingsDlg::OnBnClickedShowToolTipChk)
    ON_BN_CLICKED(IDC_BROWSE_BUTTON, &CMainWndSettingsDlg::OnBnClickedBrowseButton)
    ON_BN_CLICKED(IDC_DISPLAY_TEXT_SETTING_BUTTON, &CMainWndSettingsDlg::OnBnClickedDisplayTextSettingButton)
    ON_CBN_SELCHANGE(IDC_MEMORY_DISPLAY_COMBO, &CMainWndSettingsDlg::OnCbnSelchangeMemoryDisplayCombo)
    ON_BN_CLICKED(IDC_ALWAYS_ON_TOP_CHECK, &CMainWndSettingsDlg::OnBnClickedAlwaysOnTopCheck)
    ON_BN_CLICKED(IDC_MOUSE_PENETRATE_CHECK, &CMainWndSettingsDlg::OnBnClickedMousePenetrateCheck)
    ON_BN_CLICKED(IDC_LOCK_WINDOW_POS_CHECK, &CMainWndSettingsDlg::OnBnClickedLockWindowPosCheck)
    ON_BN_CLICKED(IDC_ALOW_OUT_OF_BORDER_CHECK, &CMainWndSettingsDlg::OnBnClickedAlowOutOfBorderCheck)
    ON_BN_CLICKED(IDC_RESOTRE_SKIN_DEFAULT_BUTTON, &CMainWndSettingsDlg::OnBnClickedResotreSkinDefaultButton)
    ON_EN_CHANGE(IDC_FONT_SIZE_EDIT, &CMainWndSettingsDlg::OnEnChangeFontSizeEdit)
    ON_BN_CLICKED(IDC_MAIN_QUICK_SKIN_BTN, &CMainWndSettingsDlg::OnBnClickedQuickSkin)
    ON_BN_CLICKED(IDC_MAIN_RESET_POS_BTN, &CMainWndSettingsDlg::OnBnClickedResetWidgetPos)
    ON_BN_CLICKED(IDC_MAIN_METRIC_TEXTS_BTN, &CMainWndSettingsDlg::OnBnClickedWidgetMetricTexts)
    ON_BN_CLICKED(IDC_MAIN_TOGGLE_VIS_BTN, &CMainWndSettingsDlg::OnBnClickedToggleWidgetVis)
    ON_BN_CLICKED(IDC_MAIN_MORE_INFO_CHK, &CMainWndSettingsDlg::OnBnClickedWidgetMoreInfo)
    ON_BN_CLICKED(IDC_MAIN_ABBREV_CHK, &CMainWndSettingsDlg::OnBnClickedWidgetAbbreviate)
    ON_CBN_SELCHANGE(IDC_MAIN_CORNER_CMB, &CMainWndSettingsDlg::OnCbnSelchangeWidgetCorner)
    ON_CBN_SELCHANGE(IDC_MAIN_MARGIN_CMB, &CMainWndSettingsDlg::OnCbnSelchangeWidgetMargin)
    ON_WM_HSCROLL()
END_MESSAGE_MAP()


// CMainWndSettingsDlg message handlers


BOOL CMainWndSettingsDlg::OnInitDialog()
{
    CTabDlg::OnInitDialog();

    // TODO:  Add extra initialization here

    //Initialize states of all controls
    SetDlgItemText(IDC_FONT_NAME_EDIT, m_data.font.name);
    if (CEdit* pEdit = static_cast<CEdit*>(GetDlgItem(IDC_FONT_NAME_EDIT)))
        pEdit->SetSel(0, 0);
    //wchar_t buff[16];
    //swprintf_s(buff, L"%d", m_data.font_size);
    //SetDlgItemText(IDC_FONT_SIZE_EDIT, buff);
    m_font_size_edit.SetRange(MIN_FONT_SIZE, MAX_FONT_SIZE);
    m_font_size_edit.SetValue(m_data.font.size);

    //SetDlgItemText(IDC_UPLOAD_EDIT, m_data.disp_str.Get(TDI_UP).c_str());
    //SetDlgItemText(IDC_DOWNLOAD_EDIT, m_data.disp_str.Get(TDI_DOWN).c_str());
    //SetDlgItemText(IDC_CPU_EDIT, m_data.disp_str.Get(TDI_CPU).c_str());
    //SetDlgItemText(IDC_MEMORY_EDIT, m_data.disp_str.Get(TDI_MEMORY).c_str());

    ((CButton*)GetDlgItem(IDC_SWITCH_UP_DOWN_CHECK))->SetCheck(m_data.swap_up_down);
    ((CButton*)GetDlgItem(IDC_FULLSCREEN_HIDE_CHECK))->SetCheck(m_data.hide_main_wnd_when_fullscreen);
    ((CButton*)GetDlgItem(IDC_SPEED_SHORT_MODE_CHECK2))->SetCheck(m_data.speed_short_mode);
    ((CButton*)GetDlgItem(IDC_SEPARATE_VALUE_UNIT_CHECK))->SetCheck(m_data.separate_value_unit_with_space);
    ((CButton*)GetDlgItem(IDC_SHOW_TOOL_TIP_CHK))->SetCheck(m_data.show_tool_tip);

    if (CWnd* pBtn = GetDlgItem(IDC_DISPLAY_TEXT_SETTING_BUTTON))
    {
        pBtn->ShowWindow(SW_HIDE);
        pBtn->EnableWindow(FALSE);
        pBtn->ModifyStyle(WS_TABSTOP, 0);
    }
    m_color_static.SetLinkCursor();
    DrawStaticColor();

    m_toolTip.Create(this);
    DarkMode::ApplyToTooltip(m_toolTip.GetSafeHwnd());
    m_toolTip.SetMaxTipWidth(theApp.DPI(320));
    m_toolTip.AddTool(GetDlgItem(IDC_SPEED_SHORT_MODE_CHECK2), CCommon::LoadText(IDS_SPEED_SHORT_MODE_TIP));

    if (m_data.unit_byte)
        ((CButton*)GetDlgItem(IDC_UNIT_BYTE_RADIO))->SetCheck(TRUE);
    else
        ((CButton*)GetDlgItem(IDC_UNIT_BIT_RADIO))->SetCheck(TRUE);

    IniUnitCombo();

    m_hide_unit_chk.SetCheck(m_data.hide_unit);
    if (m_data.speed_unit == SpeedUnit::AUTO)
    {
        m_hide_unit_chk.SetCheck(FALSE);
        m_data.hide_unit = false;
        m_hide_unit_chk.EnableWindow(FALSE);
    }
    ((CButton*)GetDlgItem(IDC_HIDE_PERCENTAGE_CHECK))->SetCheck(m_data.hide_percent);

    if (m_text_disable)
    {
        //GetDlgItem(IDC_UPLOAD_EDIT)->EnableWindow(FALSE);
        //GetDlgItem(IDC_DOWNLOAD_EDIT)->EnableWindow(FALSE);
        //GetDlgItem(IDC_CPU_EDIT)->EnableWindow(FALSE);
        //GetDlgItem(IDC_MEMORY_EDIT)->EnableWindow(FALSE);
        m_data.swap_up_down = false;
        ((CButton*)GetDlgItem(IDC_SWITCH_UP_DOWN_CHECK))->SetCheck(FALSE);
        GetDlgItem(IDC_SWITCH_UP_DOWN_CHECK)->EnableWindow(FALSE);
        //GetDlgItem(IDC_SET_DEFAULT_BUTTON)->EnableWindow(FALSE);
    }

    CheckDlgButton(IDC_SPECIFY_EACH_ITEM_COLOR_CHECK, m_data.specify_each_item_color);

    m_double_click_combo.AddString(CCommon::LoadText(IDS_OPEN_CONNECTION_DETIAL));
    m_double_click_combo.AddString(CCommon::LoadText(IDS_OPEN_HISTORICAL_TRAFFIC));
    m_double_click_combo.AddString(CCommon::LoadText(IDS_SHOW_HIDE_MORE_INFO));
    m_double_click_combo.AddString(CCommon::LoadText(IDS_OPEN_OPTION_SETTINGS));
    m_double_click_combo.AddString(CCommon::LoadText(IDS_OPEN_TASK_MANAGER));
    m_double_click_combo.AddString(CCommon::LoadText(IDS_SPECIFIC_APP));
    m_double_click_combo.AddString(CCommon::LoadText(IDS_CHANGE_SKIN));
    m_double_click_combo.AddString(CCommon::LoadText(IDS_NONE));
    m_double_click_combo.SetCurSel(static_cast<int>(m_data.double_click_action));

    SetDlgItemText(IDC_EXE_PATH_EDIT, m_data.double_click_exe.c_str());
    EnableControl();

    //Initialize memory display mode dropdown list
    m_memory_display_combo.AddString(CCommon::LoadText(IDS_USAGE_PERCENTAGE));
    m_memory_display_combo.AddString(CCommon::LoadText(IDS_MEMORY_USED));
    m_memory_display_combo.AddString(CCommon::LoadText(IDS_MEMORY_AVAILABLE));
    m_memory_display_combo.SetCurSel(static_cast<int>(m_data.memory_display));

    CheckDlgButton(IDC_ALWAYS_ON_TOP_CHECK, m_data.m_always_on_top);
    CheckDlgButton(IDC_MOUSE_PENETRATE_CHECK, m_data.m_mouse_penetrate);
    CheckDlgButton(IDC_LOCK_WINDOW_POS_CHECK, m_data.m_lock_window_pos);
    CheckDlgButton(IDC_ALOW_OUT_OF_BORDER_CHECK, m_data.m_alow_out_of_border);

    {
        int dpi = static_cast<int>(::GetDpiForWindow(m_hWnd));
        if (dpi <= 0) dpi = 96;
        DarkMode::AlignLabelAndCombo(this, IDC_MEMORY_DISPLAY_MODE_STATIC, IDC_MEMORY_DISPLAY_COMBO, dpi, 90);
        DarkMode::AlignLabelAndCombo(this, IDC_DOUBLE_CLICK_ACTION_STATIC, IDC_DOUBLE_CLICK_COMBO, dpi, 100);
        DarkMode::AutoSizeTogglesSafe(this, dpi);
    }
    CreateOtherFunctionsSection();
    {
        auto tips = LocalizedExtras::GetUiTips();
        auto addTip = [&](CWnd* pW, const wchar_t* txt) {
            if (pW && ::IsWindow(pW->GetSafeHwnd())) m_toolTip.AddTool(pW, txt);
        };
        addTip(&m_quick_skin_btn, tips.skin);
        {
            auto wx = LocalizedExtras::GetWidgetExtrasTexts();
            addTip(&m_reset_pos_btn, wx.tip_reset_pos);
            addTip(&m_metric_texts_btn, wx.tip_metric_options);
            addTip(&m_toggle_vis_btn, wx.tip_toggle_vis);
            addTip(&m_chk_more_info, wx.tip_more_info);
            addTip(&m_chk_abbreviate, wx.tip_abbreviate);
            addTip(&m_lbl_opacity, wx.tip_opacity);
            addTip(&m_slider_opacity, wx.tip_opacity);
            {
                auto tipTx = LocalizedExtras::GetTooltipOpacityTexts();
                addTip(&m_lbl_tip_opacity, tipTx.tip_widget);
                addTip(&m_slider_tip_opacity, tipTx.tip_widget);
            }
            addTip(&m_lbl_corner, wx.tip_corner);
            addTip(&m_cmb_corner, wx.tip_corner);
            addTip(&m_lbl_margin, wx.tip_margin);
            addTip(&m_cmb_margin, wx.tip_margin);
        }
        addTip(GetDlgItem(IDC_SET_FONT_BUTTON), tips.widget_font);
        addTip(GetDlgItem(IDC_FONT_SIZE_EDIT), tips.widget_font_sz);
        addTip(GetDlgItem(IDC_RESOTRE_SKIN_DEFAULT_BUTTON), tips.widget_reset_skin);
        addTip(GetDlgItem(IDC_SPECIFY_EACH_ITEM_COLOR_CHECK), tips.widget_each_color);
        addTip(GetDlgItem(IDC_ALWAYS_ON_TOP_CHECK), tips.widget_ontop);
        addTip(GetDlgItem(IDC_MOUSE_PENETRATE_CHECK), tips.widget_penetrate);
        addTip(GetDlgItem(IDC_LOCK_WINDOW_POS_CHECK), tips.widget_lock);
        addTip(GetDlgItem(IDC_ALOW_OUT_OF_BORDER_CHECK), tips.widget_outborder);
        addTip(GetDlgItem(IDC_FULLSCREEN_HIDE_CHECK), tips.widget_fullscreen);
    }

    ////Make control ignore mouse wheel messages
    //m_unit_combo.SetMouseWheelEnable(false);
    //m_double_click_combo.SetMouseWheelEnable(false);

    return TRUE;  // return TRUE unless you set the focus to a control
                  // Exception: OCX property pages should return FALSE
}


//void CMainWndSettingsDlg::OnEnChangeUploadEdit()
//{
//  // TODO:  If this is a RICHEDIT control, the control will not
//  // send this notification unless you override CTabDlg::OnInitDialog()
//  // function and call CRichEditCtrl().SetEventMask()
//  // with the ENM_CHANGE flag ORed into the mask.
//
//  // TODO:  Add your control notification handler code here
//  CString tmp;
//  GetDlgItemText(IDC_UPLOAD_EDIT, tmp);
//  m_data.disp_str.Get(TDI_UP) = tmp;
//}
//
//
//void CMainWndSettingsDlg::OnEnChangeDownloadEdit()
//{
//  // TODO:  If this is a RICHEDIT control, the control will not
//  // send this notification unless you override CTabDlg::OnInitDialog()
//  // function and call CRichEditCtrl().SetEventMask()
//  // with the ENM_CHANGE flag ORed into the mask.
//
//  // TODO:  Add your control notification handler code here
//  CString tmp;
//  GetDlgItemText(IDC_DOWNLOAD_EDIT, tmp);
//  m_data.disp_str.Get(TDI_DOWN) = tmp;
//}
//
//
//void CMainWndSettingsDlg::OnEnChangeCpuEdit()
//{
//  // TODO:  If this is a RICHEDIT control, the control will not
//  // send this notification unless you override CTabDlg::OnInitDialog()
//  // function and call CRichEditCtrl().SetEventMask()
//  // with the ENM_CHANGE flag ORed into the mask.
//
//  // TODO:  Add your control notification handler code here
//  CString tmp;
//  GetDlgItemText(IDC_CPU_EDIT, tmp);
//  m_data.disp_str.Get(TDI_CPU) = tmp;
//}
//
//
//void CMainWndSettingsDlg::OnEnChangeMemoryEdit()
//{
//  // TODO:  If this is a RICHEDIT control, the control will not
//  // send this notification unless you override CTabDlg::OnInitDialog()
//  // function and call CRichEditCtrl().SetEventMask()
//  // with the ENM_CHANGE flag ORed into the mask.
//
//  // TODO:  Add your control notification handler code here
//  CString tmp;
//  GetDlgItemText(IDC_MEMORY_EDIT, tmp);
//  m_data.disp_str.Get(TDI_MEMORY) = tmp;
//}


//void CMainWndSettingsDlg::OnBnClickedSetDefaultButton()
//{
//  // TODO: Add your control notification handler code here
//  m_data.disp_str.Get(TDI_UP) = CCommon::LoadText(IDS_UPLOAD_DISP, _T(": "));
//  m_data.disp_str.Get(TDI_DOWN) = CCommon::LoadText(IDS_DOWNLOAD_DISP, _T(": "));
//  m_data.disp_str.Get(TDI_CPU) = L"CPU: ";
//  m_data.disp_str.Get(TDI_MEMORY) = CCommon::LoadText(IDS_MEMORY_DISP, _T(": "));
//  SetDlgItemText(IDC_UPLOAD_EDIT, m_data.disp_str.Get(TDI_UP).c_str());
//  SetDlgItemText(IDC_DOWNLOAD_EDIT, m_data.disp_str.Get(TDI_DOWN).c_str());
//  SetDlgItemText(IDC_CPU_EDIT, m_data.disp_str.Get(TDI_CPU).c_str());
//  SetDlgItemText(IDC_MEMORY_EDIT, m_data.disp_str.Get(TDI_MEMORY).c_str());
//}


void CMainWndSettingsDlg::OnBnClickedSetFontButton()
{
    std::wstring suffix = LocalizedExtras::GetScopeName(true);
    CDarkFontDlg::OpenOrFocus(L"FontDlg_Widget", m_data.font, MIN_FONT_SIZE, MAX_FONT_SIZE, suffix,
        [](const FontInfo& picked) {
            theApp.m_main_wnd_data.font = picked;
            HWND hOpt = CBaseDialog::GetUniqueHandel(_T("OptionsDlg"));
            if (hOpt != NULL && ::IsWindow(hOpt))
            {
                if (COptionsDlg* pOpt = dynamic_cast<COptionsDlg*>(CWnd::FromHandlePermanent(hOpt)))
                {
                    auto& tab = pOpt->m_tab1_dlg;
                    tab.m_data.font = picked;
                    tab.SetDlgItemText(IDC_FONT_NAME_EDIT, picked.name);
                    if (CEdit* pEdit = static_cast<CEdit*>(tab.GetDlgItem(IDC_FONT_NAME_EDIT)))
                        pEdit->SetSel(0, 0);
                    tab.SetDlgItemText(IDC_FONT_SIZE_EDIT, std::to_wstring(picked.size).c_str());
                    tab.PostResizeLayout();
                    pOpt->SnapshotSavedData();
                }
            }
            if (CMetricsMonitorDlg* pMain = CMetricsMonitorDlg::Instance())
            {
                pMain->SetTextFont();
                pMain->Invalidate(FALSE);
                pMain->UpdateWindow();
            }
            theApp.SaveConfig();
        });
}


void CMainWndSettingsDlg::OnBnClickedSwitchUpDownCheck()
{
    // TODO: Add control notification handler code here
    m_data.swap_up_down = (((CButton*)GetDlgItem(IDC_SWITCH_UP_DOWN_CHECK))->GetCheck() != 0);
}


void CMainWndSettingsDlg::OnBnClickedFullscreenHideCheck()
{
    // TODO: Add control notification handler code here
    m_data.hide_main_wnd_when_fullscreen = (((CButton*)GetDlgItem(IDC_FULLSCREEN_HIDE_CHECK))->GetCheck() != 0);
}


void CMainWndSettingsDlg::OnBnClickedSpeedShortModeCheck2()
{
    // TODO: Add control notification handler code here
    m_data.speed_short_mode = (((CButton*)GetDlgItem(IDC_SPEED_SHORT_MODE_CHECK2))->GetCheck() != 0);
}


void CMainWndSettingsDlg::OnCbnSelchangeUnitCombo()
{
    // TODO: Add control notification handler code here
    m_data.speed_unit = static_cast<SpeedUnit>(m_unit_combo.GetCurSel());
    if (m_data.speed_unit == SpeedUnit::AUTO)
    {
        m_hide_unit_chk.SetCheck(FALSE);
        m_data.hide_unit = false;
        m_hide_unit_chk.EnableWindow(FALSE);
    }
    else
    {
        m_hide_unit_chk.EnableWindow(TRUE);
    }
}


void CMainWndSettingsDlg::OnBnClickedHideUnitCheck()
{
    // TODO: Add control notification handler code here
    m_data.hide_unit = (m_hide_unit_chk.GetCheck() != 0);
}


BOOL CMainWndSettingsDlg::PreTranslateMessage(MSG* pMsg)
{
    // TODO: Add specialized code here and/or call the base class
    if (pMsg->message == WM_MOUSEMOVE)
        m_toolTip.RelayEvent(pMsg);

    return CTabDlg::PreTranslateMessage(pMsg);
}


void CMainWndSettingsDlg::OnOK()
{
    // TODO: Add specialized code here and/or call the base class
    //Get font settings
    int font_size;
    font_size = m_font_size_edit.GetValue();
    if (font_size > MAX_FONT_SIZE || font_size < MIN_FONT_SIZE)
    {
        CString info;
        info.Format(CCommon::LoadText(IDS_FONT_SIZE_WARNING), MIN_FONT_SIZE, MAX_FONT_SIZE);
        CCommon::MessageBoxDark(m_hWnd, info, APP_NAME, MB_OK | MB_ICONWARNING);
    }
    else
    {
        m_data.font.size = font_size;
    }
    GetDlgItemText(IDC_FONT_NAME_EDIT, m_data.font.name);

    CTabDlg::OnOK();
}


void CMainWndSettingsDlg::OnBnClickedHidePercentageCheck()
{
    // TODO: Add control notification handler code here
    m_data.hide_percent = (((CButton*)GetDlgItem(IDC_HIDE_PERCENTAGE_CHECK))->GetCheck() != 0);
}


afx_msg LRESULT CMainWndSettingsDlg::OnStaticClicked(WPARAM wParam, LPARAM lParam)
{
    switch (::GetDlgCtrlID(((CWnd*)wParam)->m_hWnd))
    {
    case IDC_TEXT_COLOR_STATIC:
    {
        //Set text color
        if (m_data.specify_each_item_color)
        {
            UnifiedMetricsDlg::OpenOrFocus(true);
            break;
        }
        else if (!m_data.text_colors.empty())
        {
            HWND hSelf = GetSafeHwnd();
            struct MwPreviewState { COLORREF label; COLORREF value; bool dirty; };
            COLORREF initLbl = m_data.text_colors.begin()->second;
            COLORREF initVal = !m_data.text_value_colors.empty() ? m_data.text_value_colors.begin()->second : initLbl;
            auto st = std::make_shared<MwPreviewState>(MwPreviewState{ initLbl, initVal, false });
            auto applyLive = [this, hSelf](COLORREF lblClr, COLORREF valClr) {
                if (!::IsWindow(hSelf) || theApp.m_main_wnd_data.text_colors.empty()) return;
                theApp.m_main_wnd_data.text_colors.begin()->second = lblClr;
                if (!theApp.m_main_wnd_data.text_value_colors.empty())
                    theApp.m_main_wnd_data.text_value_colors.begin()->second = valClr;
                else
                    theApp.m_main_wnd_data.text_value_colors[theApp.m_main_wnd_data.text_colors.begin()->first] = valClr;
                m_color_static.SetColorNum(1);
                m_color_static.SetFillColor(lblClr);
                m_color_static.Invalidate();
                if (CMetricsMonitorDlg* pMain = CMetricsMonitorDlg::Instance())
                {
                    pMain->Invalidate(FALSE);
                    pMain->UpdateWindow();
                }
            };
            CMFCColorDialogEx::OpenModeless(initLbl, hSelf,
                [this, hSelf, st, applyLive](COLORREF picked) {
                    if (!::IsWindow(hSelf) || m_data.text_colors.empty())
                        return;
                    st->label = picked;
                    st->value = picked;
                    st->dirty = false;
                    m_data.text_colors.begin()->second = picked;
                    if (!m_data.text_value_colors.empty())
                        m_data.text_value_colors.begin()->second = picked;
                    else
                        m_data.text_value_colors[m_data.text_colors.begin()->first] = picked;
                    applyLive(picked, picked);
                    CSkinManager::Instance().AddSkinSettingData(theApp.m_cfg_data.m_skin_name, m_data.ToSkinSettingData());
                    CSkinManager::Instance().Save();
                    DrawStaticColor();
                    theApp.SaveConfig();
                },
                [st, applyLive]() {
                    if (!st->dirty) return;
                    st->dirty = false;
                    applyLive(st->label, st->value);
                },
                CLR_INVALID,
                [st, applyLive](COLORREF clr) {
                    st->dirty = true;
                    applyLive(clr, clr);
                },
                L"MW_OPT:TEXT");
        }
        break;
    }
    default:
        break;
    }
    return 0;
}


void CMainWndSettingsDlg::OnBnClickedSpecifyEachItemColorCheck()
{
    m_data.specify_each_item_color = (((CButton*)GetDlgItem(IDC_SPECIFY_EACH_ITEM_COLOR_CHECK))->GetCheck() != 0);
    if (m_data.specify_each_item_color)
    {
        // Default every item color to pure white when enabling per-item colors
        constexpr COLORREF kWhite = RGB(255, 255, 255);
        for (auto& kv : m_data.text_colors)
            kv.second = kWhite;
        for (auto& kv : m_data.text_value_colors)
            kv.second = kWhite;
        if (CMetricsMonitorDlg* pMainWnd = CMetricsMonitorDlg::Instance())
        {
            std::set<CommonDisplayItem> all_skin_items;
            pMainWnd->GetCurSkin().GetSkinDisplayItems(all_skin_items);
            for (const auto& it : all_skin_items)
            {
                m_data.text_colors[it] = kWhite;
                m_data.text_value_colors[it] = kWhite;
            }
        }
        HWND hCol = CBaseDialog::GetUniqueHandel(_T("MainWndColorDlg"));
        if (hCol != NULL && ::IsWindow(hCol))
        {
            if (auto* pCol = dynamic_cast<CMainWndColorDlg*>(CWnd::FromHandlePermanent(hCol)))
                pCol->ReloadColors(m_data.text_colors, m_data.text_value_colors);
        }
    }
    DrawStaticColor();
}


void CMainWndSettingsDlg::OnCbnSelchangeDoubleClickCombo()
{
    // TODO: Add control notification handler code here
    m_data.double_click_action = static_cast<DoubleClickAction>(m_double_click_combo.GetCurSel());
    EnableControl();
}

void CMainWndSettingsDlg::OnCbnCloseupDoubleClickCombo()
{
    RedrawWindow(nullptr, nullptr, RDW_ERASE | RDW_INVALIDATE | RDW_UPDATENOW | RDW_ALLCHILDREN);
}


void CMainWndSettingsDlg::OnBnClickedSeparateValueUnitCheck()
{
    // TODO: Add control notification handler code here
    m_data.separate_value_unit_with_space = (((CButton*)GetDlgItem(IDC_SEPARATE_VALUE_UNIT_CHECK))->GetCheck() != 0);
}


void CMainWndSettingsDlg::OnBnClickedUnitByteRadio()
{
    // TODO: Add control notification handler code here
    m_data.unit_byte = true;
    IniUnitCombo();
}


void CMainWndSettingsDlg::OnBnClickedUnitBitRadio()
{
    // TODO: Add control notification handler code here
    m_data.unit_byte = false;
    IniUnitCombo();
}


void CMainWndSettingsDlg::OnBnClickedShowToolTipChk()
{
    // TODO: Add control notification handler code here
    m_data.show_tool_tip = (((CButton*)GetDlgItem(IDC_SHOW_TOOL_TIP_CHK))->GetCheck() != 0);
}


void CMainWndSettingsDlg::OnBnClickedBrowseButton()
{
    // TODO: Add control notification handler code here
    CString szFilter = CCommon::LoadText(IDS_EXE_FILTER);
    CFileDialogEx fileDlg(TRUE, NULL, szFilter);
    if (IDOK == fileDlg.DoModal())
    {
        m_data.double_click_exe = fileDlg.GetPathName();
        SetDlgItemText(IDC_EXE_PATH_EDIT, m_data.double_click_exe.c_str());
    }
}


void CMainWndSettingsDlg::OnBnClickedDisplayTextSettingButton()
{
    UnifiedMetricsDlg::OpenOrFocus(true);
}


void CMainWndSettingsDlg::OnCbnSelchangeMemoryDisplayCombo()
{
    // TODO: Add control notification handler code here
    m_data.memory_display = static_cast<MemoryDisplay>(m_memory_display_combo.GetCurSel());
}


void CMainWndSettingsDlg::OnBnClickedAlwaysOnTopCheck()
{
    // TODO: Add control notification handler code here
    m_data.m_always_on_top = IsDlgButtonChecked(IDC_ALWAYS_ON_TOP_CHECK) != 0;
}


void CMainWndSettingsDlg::OnBnClickedMousePenetrateCheck()
{
    // TODO: Add control notification handler code here
    m_data.m_mouse_penetrate = IsDlgButtonChecked(IDC_MOUSE_PENETRATE_CHECK) != 0;
}


void CMainWndSettingsDlg::OnBnClickedLockWindowPosCheck()
{
    // TODO: Add control notification handler code here
    m_data.m_lock_window_pos = IsDlgButtonChecked(IDC_LOCK_WINDOW_POS_CHECK) != 0;
}


void CMainWndSettingsDlg::OnBnClickedAlowOutOfBorderCheck()
{
    // TODO: Add control notification handler code here
    m_data.m_alow_out_of_border = IsDlgButtonChecked(IDC_ALOW_OUT_OF_BORDER_CHECK) != 0;
}


void CMainWndSettingsDlg::OnBnClickedResotreSkinDefaultButton()
{
    SkinSettingData skin_setting_data;
    CMetricsMonitorDlg* pMainWnd = CMetricsMonitorDlg::Instance();
    if (pMainWnd != nullptr)
    {
        CSkinManager::SkinSettingDataFronSkin(skin_setting_data, pMainWnd->GetCurSkin());
        // Restore the skin's own default colors and specify_each_item_color flag from skin.xml
        m_data.text_colors = skin_setting_data.text_colors;
        m_data.text_value_colors = skin_setting_data.text_value_colors.empty() ? skin_setting_data.text_colors : skin_setting_data.text_value_colors;
        std::set<CommonDisplayItem> all_skin_items;
        pMainWnd->GetCurSkin().GetSkinDisplayItems(all_skin_items);
        COLORREF fallbackClr = m_data.text_colors.empty() ? RGB(255, 255, 255) : m_data.text_colors.begin()->second;
        for (const auto& it : all_skin_items)
        {
            if (m_data.text_colors.find(it) == m_data.text_colors.end())
                m_data.text_colors[it] = fallbackClr;
            if (m_data.text_value_colors.find(it) == m_data.text_value_colors.end())
                m_data.text_value_colors[it] = m_data.text_colors[it];
        }
        m_data.specify_each_item_color = skin_setting_data.specify_each_item_color;
        m_data.font = skin_setting_data.font;

        SetDlgItemText(IDC_FONT_NAME_EDIT, m_data.font.name);
        if (CEdit* pEdit = static_cast<CEdit*>(GetDlgItem(IDC_FONT_NAME_EDIT)))
            pEdit->SetSel(0, 0);
        SetDlgItemText(IDC_FONT_SIZE_EDIT, std::to_wstring(m_data.font.size).c_str());
        CheckDlgButton(IDC_SPECIFY_EACH_ITEM_COLOR_CHECK, m_data.specify_each_item_color);
        DrawStaticColor();
        HWND hCol = CBaseDialog::GetUniqueHandel(_T("MainWndColorDlg"));
        if (hCol != NULL && ::IsWindow(hCol))
        {
            if (auto* pCol = dynamic_cast<CMainWndColorDlg*>(CWnd::FromHandlePermanent(hCol)))
                pCol->ReloadColors(m_data.text_colors, m_data.text_value_colors);
        }
        PostResizeLayout();
    }
}


void CMainWndSettingsDlg::OnEnChangeFontSizeEdit()
{
    int font_size = m_font_size_edit.GetValue();
    if (font_size >= MIN_FONT_SIZE && font_size <= MAX_FONT_SIZE)
        m_data.font.size = font_size;
}

void CMainWndSettingsDlg::RefreshComboTexts()
{
    IniUnitCombo();

    int dc_sel = m_double_click_combo.GetCurSel();
    m_double_click_combo.ResetContent();
    m_double_click_combo.AddString(CCommon::LoadText(IDS_OPEN_CONNECTION_DETIAL));
    m_double_click_combo.AddString(CCommon::LoadText(IDS_OPEN_HISTORICAL_TRAFFIC));
    m_double_click_combo.AddString(CCommon::LoadText(IDS_SHOW_HIDE_MORE_INFO));
    m_double_click_combo.AddString(CCommon::LoadText(IDS_OPEN_OPTION_SETTINGS));
    m_double_click_combo.AddString(CCommon::LoadText(IDS_OPEN_TASK_MANAGER));
    m_double_click_combo.AddString(CCommon::LoadText(IDS_SPECIFIC_APP));
    m_double_click_combo.AddString(CCommon::LoadText(IDS_CHANGE_SKIN));
    m_double_click_combo.AddString(CCommon::LoadText(IDS_NONE));
    m_double_click_combo.SetCurSel(dc_sel >= 0 ? dc_sel : static_cast<int>(m_data.double_click_action));
    int dpi = static_cast<int>(::GetDpiForWindow(m_hWnd));
    if (dpi <= 0) dpi = 96;
    DarkMode::AlignLabelAndCombo(this, IDC_MEMORY_DISPLAY_MODE_STATIC, IDC_MEMORY_DISPLAY_COMBO, dpi, 90);
    DarkMode::AlignLabelAndCombo(this, IDC_DOUBLE_CLICK_ACTION_STATIC, IDC_DOUBLE_CLICK_COMBO, dpi, 100);
    DarkMode::AutoSizeTogglesSafe(this, dpi);

    int mem_sel = m_memory_display_combo.GetCurSel();
    m_memory_display_combo.ResetContent();
    m_memory_display_combo.AddString(CCommon::LoadText(IDS_USAGE_PERCENTAGE));
    m_memory_display_combo.AddString(CCommon::LoadText(IDS_MEMORY_USED));
    m_memory_display_combo.AddString(CCommon::LoadText(IDS_MEMORY_AVAILABLE));
    m_memory_display_combo.SetCurSel(mem_sel >= 0 ? mem_sel : static_cast<int>(m_data.memory_display));

    if (m_toolTip.GetSafeHwnd())
    {
        m_toolTip.UpdateTipText(CCommon::LoadText(IDS_SPEED_SHORT_MODE_TIP), GetDlgItem(IDC_SPEED_SHORT_MODE_CHECK2));
        auto tips = LocalizedExtras::GetUiTips();
        auto updTip = [&](CWnd* pW, const wchar_t* txt) {
            if (pW && ::IsWindow(pW->GetSafeHwnd())) m_toolTip.UpdateTipText(txt, pW);
        };
        updTip(&m_quick_skin_btn, tips.skin);
        {
            auto wx = LocalizedExtras::GetWidgetExtrasTexts();
            updTip(&m_reset_pos_btn, wx.tip_reset_pos);
            updTip(&m_metric_texts_btn, wx.tip_metric_options);
            updTip(&m_toggle_vis_btn, wx.tip_toggle_vis);
            updTip(&m_chk_more_info, wx.tip_more_info);
            updTip(&m_chk_abbreviate, wx.tip_abbreviate);
            updTip(&m_lbl_opacity, wx.tip_opacity);
            updTip(&m_slider_opacity, wx.tip_opacity);
            {
                auto tipTx = LocalizedExtras::GetTooltipOpacityTexts();
                updTip(&m_lbl_tip_opacity, tipTx.tip_widget);
                updTip(&m_slider_tip_opacity, tipTx.tip_widget);
            }
            updTip(&m_lbl_corner, wx.tip_corner);
            updTip(&m_cmb_corner, wx.tip_corner);
            updTip(&m_lbl_margin, wx.tip_margin);
            updTip(&m_cmb_margin, wx.tip_margin);
        }
        updTip(GetDlgItem(IDC_SET_FONT_BUTTON), tips.widget_font);
        updTip(GetDlgItem(IDC_FONT_SIZE_EDIT), tips.widget_font_sz);
        updTip(GetDlgItem(IDC_RESOTRE_SKIN_DEFAULT_BUTTON), tips.widget_reset_skin);
        updTip(GetDlgItem(IDC_SPECIFY_EACH_ITEM_COLOR_CHECK), tips.widget_each_color);
        updTip(GetDlgItem(IDC_ALWAYS_ON_TOP_CHECK), tips.widget_ontop);
        updTip(GetDlgItem(IDC_MOUSE_PENETRATE_CHECK), tips.widget_penetrate);
        updTip(GetDlgItem(IDC_LOCK_WINDOW_POS_CHECK), tips.widget_lock);
        updTip(GetDlgItem(IDC_ALOW_OUT_OF_BORDER_CHECK), tips.widget_outborder);
        updTip(GetDlgItem(IDC_FULLSCREEN_HIDE_CHECK), tips.widget_fullscreen);
    }
    UpdateOtherFunctionsTexts();
    LayoutUnitAndBehaviorControls(this, m_other_funcs_group.GetSafeHwnd());
    ShiftColorAndFontGroupBelow(this, m_other_funcs_group.GetSafeHwnd());
    LayoutOtherFunctionsSection();
    ExtendUnitSettingsDivider(this, m_other_funcs_group.GetSafeHwnd());
}

void CMainWndSettingsDlg::OnBnClickedQuickSkin()
{
    if (CMetricsMonitorDlg* pMain = CMetricsMonitorDlg::Instance())
        pMain->PostMessage(WM_COMMAND, ID_CHANGE_SKIN, 0);
}

void CMainWndSettingsDlg::OnBnClickedResetWidgetPos()
{
    theApp.m_cfg_data.m_widget_corner_margin_mm = 15;
    SyncWidgetExtrasLive();
    if (CMetricsMonitorDlg* pMain = CMetricsMonitorDlg::Instance())
        pMain->ResetWidgetPositionLive();
}

void CMainWndSettingsDlg::OnBnClickedWidgetMetricTexts()
{
    UnifiedMetricsDlg::OpenOrFocus(true);
}

void CMainWndSettingsDlg::SyncWidgetExtrasLive()
{
    if (!::IsWindow(m_hWnd))
        return;
    // Sync all Widget behavior & color flags changed from context/tray menus in real time
    m_data.m_always_on_top = theApp.m_main_wnd_data.m_always_on_top;
    m_data.m_mouse_penetrate = theApp.m_main_wnd_data.m_mouse_penetrate;
    m_data.m_lock_window_pos = theApp.m_main_wnd_data.m_lock_window_pos;
    m_data.m_alow_out_of_border = theApp.m_main_wnd_data.m_alow_out_of_border;
    m_data.specify_each_item_color = theApp.m_main_wnd_data.specify_each_item_color;
    CheckDlgButton(IDC_ALWAYS_ON_TOP_CHECK, m_data.m_always_on_top ? BST_CHECKED : BST_UNCHECKED);
    CheckDlgButton(IDC_MOUSE_PENETRATE_CHECK, m_data.m_mouse_penetrate ? BST_CHECKED : BST_UNCHECKED);
    CheckDlgButton(IDC_LOCK_WINDOW_POS_CHECK, m_data.m_lock_window_pos ? BST_CHECKED : BST_UNCHECKED);
    CheckDlgButton(IDC_ALOW_OUT_OF_BORDER_CHECK, m_data.m_alow_out_of_border ? BST_CHECKED : BST_UNCHECKED);
    CheckDlgButton(IDC_SPECIFY_EACH_ITEM_COLOR_CHECK, m_data.specify_each_item_color ? BST_CHECKED : BST_UNCHECKED);
    DrawStaticColor();

    if (!m_other_funcs_group.GetSafeHwnd())
        return;
    m_updating_widget_extras = true;
    CString nextVis = CString(L" ") + LocalizedExtras::GetDesktopWidgetsToggleText(!theApp.m_cfg_data.m_hide_main_window);
    CString curVis;
    m_toggle_vis_btn.GetWindowTextW(curVis);
    if (curVis != nextVis)
    {
        m_toggle_vis_btn.SetWindowTextW(nextVis);
        LayoutOtherFunctionsSection();
        m_toggle_vis_btn.Invalidate(FALSE);
        m_toggle_vis_btn.UpdateWindow();
    }
    m_chk_more_info.SetCheck(theApp.m_cfg_data.m_show_more_info ? BST_CHECKED : BST_UNCHECKED);
    m_chk_abbreviate.SetCheck(theApp.m_general_data.abbreviate_metric_names ? BST_CHECKED : BST_UNCHECKED);
    int pct = (std::max)(10, (std::min)(100, theApp.m_cfg_data.m_transparency));
    if (m_slider_opacity.GetPos() != pct)
        m_slider_opacity.SetPos(pct);
    wchar_t pctBuf[16]{};
    swprintf_s(pctBuf, L"%d%%", pct);
    CString curPct;
    m_lbl_opacity_val.GetWindowTextW(curPct);
    if (curPct != pctBuf)
        m_lbl_opacity_val.SetWindowTextW(pctBuf);
    int tipPct = (std::max)(10, (std::min)(100, theApp.m_cfg_data.m_widget_tooltip_opacity));
    if (m_slider_tip_opacity.GetPos() != tipPct)
        m_slider_tip_opacity.SetPos(tipPct);
    wchar_t tipPctBuf[16]{};
    swprintf_s(tipPctBuf, L"%d%%", tipPct);
    CString curTipPct;
    m_lbl_tip_opacity_val.GetWindowTextW(curTipPct);
    if (curTipPct != tipPctBuf)
        m_lbl_tip_opacity_val.SetWindowTextW(tipPctBuf);
    int cIdx = (std::max)(0, (std::min)(3, theApp.m_cfg_data.m_widget_default_corner));
    if (m_cmb_corner.GetCurSel() != cIdx)
        m_cmb_corner.SetCurSel(cIdx);
    int mIdx = (std::max)(0, (std::min)(4, (theApp.m_cfg_data.m_widget_corner_margin_mm + 2) / 5 - 1));
    if (m_cmb_margin.GetCurSel() != mIdx)
        m_cmb_margin.SetCurSel(mIdx);
    m_updating_widget_extras = false;
}

void CMainWndSettingsDlg::OnBnClickedToggleWidgetVis()
{
    if (CMetricsMonitorDlg* pMain = CMetricsMonitorDlg::Instance())
    {
        pMain->OnShowMainWnd();
        SyncWidgetExtrasLive();
    }
}

void CMainWndSettingsDlg::OnBnClickedWidgetMoreInfo()
{
    if (m_updating_widget_extras) return;
    if (CMetricsMonitorDlg* pMain = CMetricsMonitorDlg::Instance())
    {
        bool wantMore = (m_chk_more_info.GetCheck() == BST_CHECKED);
        if (theApp.m_cfg_data.m_show_more_info != wantMore)
            pMain->OnShowCpuMemory();
    }
}

void CMainWndSettingsDlg::OnBnClickedWidgetAbbreviate()
{
    if (m_updating_widget_extras) return;
    bool wantAbbrev = (m_chk_abbreviate.GetCheck() == BST_CHECKED);
    theApp.m_general_data.abbreviate_metric_names = wantAbbrev;
    if (CMetricsMonitorDlg* pMain = CMetricsMonitorDlg::Instance())
        pMain->ApplyMetricLabelMode(true);
}

void CMainWndSettingsDlg::OnCbnSelchangeWidgetCorner()
{
    if (m_updating_widget_extras) return;
    int sel = m_cmb_corner.GetCurSel();
    if (sel >= 0 && sel <= 3)
    {
        theApp.m_cfg_data.m_widget_default_corner = sel;
        if (CMetricsMonitorDlg* pMain = CMetricsMonitorDlg::Instance())
            pMain->ResetWidgetPositionLive();
    }
}

void CMainWndSettingsDlg::OnCbnSelchangeWidgetMargin()
{
    if (m_updating_widget_extras) return;
    int sel = m_cmb_margin.GetCurSel();
    if (sel >= 0 && sel <= 4)
    {
        theApp.m_cfg_data.m_widget_corner_margin_mm = (sel + 1) * 5;
        if (CMetricsMonitorDlg* pMain = CMetricsMonitorDlg::Instance())
            pMain->ResetWidgetPositionLive();
    }
}

void CMainWndSettingsDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
    if (pScrollBar && pScrollBar->GetSafeHwnd() == m_slider_opacity.GetSafeHwnd() && !m_updating_widget_extras)
    {
        int pct = (std::max)(10, (std::min)(100, m_slider_opacity.GetPos()));
        wchar_t pctBuf[16]{};
        swprintf_s(pctBuf, L"%d%%", pct);
        m_lbl_opacity_val.SetWindowTextW(pctBuf);
        m_lbl_opacity_val.RedrawWindow(nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW);
        if (CMetricsMonitorDlg* pMain = CMetricsMonitorDlg::Instance())
            pMain->SetOpacityLive(pct, nSBCode != TB_THUMBTRACK);
    }
    else if (pScrollBar && pScrollBar->GetSafeHwnd() == m_slider_tip_opacity.GetSafeHwnd() && !m_updating_widget_extras)
    {
        int tipPct = (std::max)(10, (std::min)(100, m_slider_tip_opacity.GetPos()));
        wchar_t tipPctBuf[16]{};
        swprintf_s(tipPctBuf, L"%d%%", tipPct);
        m_lbl_tip_opacity_val.SetWindowTextW(tipPctBuf);
        m_lbl_tip_opacity_val.RedrawWindow(nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW);
        if (CMetricsMonitorDlg* pMain = CMetricsMonitorDlg::Instance())
            pMain->SetWidgetTooltipOpacityLive(tipPct, nSBCode != TB_THUMBTRACK);
    }
    CTabDlg::OnHScroll(nSBCode, nPos, pScrollBar);
}

void CMainWndSettingsDlg::SyncFromControlsSilent()
{
    int font_size = m_font_size_edit.GetValue();
    if (font_size > 0)
    {
        if (font_size < MIN_FONT_SIZE) font_size = MIN_FONT_SIZE;
        else if (font_size > MAX_FONT_SIZE) font_size = MAX_FONT_SIZE;
        m_data.font.size = font_size;
    }
    CString font_name;
    GetDlgItemText(IDC_FONT_NAME_EDIT, font_name);
    if (!font_name.IsEmpty())
        m_data.font.name = font_name;
}
