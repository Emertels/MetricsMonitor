// SkinAutoAdaptSettingDlg.cpp: implementation file
//

#include "stdafx.h"
#include "MetricsMonitor.h"
#include "afxdialogex.h"
#include "SkinAutoAdaptSettingDlg.h"
#include "SkinManager.h"
#include "DarkModeHelper.h"
#include <algorithm>


// CSkinAutoAdaptSettingDlg dialog

IMPLEMENT_DYNAMIC(CSkinAutoAdaptSettingDlg, CBaseDialog)

CSkinAutoAdaptSettingDlg::CSkinAutoAdaptSettingDlg(CWnd* pParent /*=nullptr*/)
	: CBaseDialog(IDD_SKIN_AUTO_ADAPT_DLG, pParent)
{

}

CSkinAutoAdaptSettingDlg::~CSkinAutoAdaptSettingDlg()
{
}

void CSkinAutoAdaptSettingDlg::DoDataExchange(CDataExchange* pDX)
{
    CBaseDialog::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_DARK_MODE_SKIN_COMBO, m_dark_mode_skin_combo);
    DDX_Control(pDX, IDC_LIGHT_MODE_SKIN_COMBO, m_light_mode_skin_combo);
}

CString CSkinAutoAdaptSettingDlg::GetDialogName() const
{
    return _T("SkinAutoAdaptSettingDlg");
}

bool CSkinAutoAdaptSettingDlg::InitializeControls()
{
    // Layout is computed dynamically in ApplyModularLayoutAndCenter() to match any language cleanly
    return true;
}


BEGIN_MESSAGE_MAP(CSkinAutoAdaptSettingDlg, CBaseDialog)
    ON_CBN_SELCHANGE(IDC_DARK_MODE_SKIN_COMBO, &CSkinAutoAdaptSettingDlg::OnChangedLive)
    ON_CBN_SELCHANGE(IDC_LIGHT_MODE_SKIN_COMBO, &CSkinAutoAdaptSettingDlg::OnChangedLive)
END_MESSAGE_MAP()


// CSkinAutoAdaptSettingDlg message handlers


BOOL CSkinAutoAdaptSettingDlg::OnInitDialog()
{
    CBaseDialog::OnInitDialog();

    //Initialize dropdown list
    for (const auto& skin_name : CSkinManager::Instance().GetSkinNames())
    {
        m_dark_mode_skin_combo.AddString(skin_name.c_str());
        m_light_mode_skin_combo.AddString(skin_name.c_str());
    }

    int dark_mode_skin = CSkinManager::Instance().FindSkinIndex(theApp.m_cfg_data.skin_name_dark_mode);
    int light_mode_skin = CSkinManager::Instance().FindSkinIndex(theApp.m_cfg_data.skin_name_light_mode);
    m_dark_mode_skin_combo.SetCurSel(dark_mode_skin);
    m_light_mode_skin_combo.SetCurSel(light_mode_skin);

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

    ApplyModularLayoutAndCenter();

    return TRUE;  // return TRUE unless you set the focus to a control
    // Exception: OCX property pages should return FALSE
}

void CSkinAutoAdaptSettingDlg::ApplyModularLayoutAndCenter()
{
    int dpi = static_cast<int>(::GetDpiForWindow(m_hWnd));
    if (dpi <= 0) dpi = 96;
    auto S = [dpi](int v) { return ::MulDiv(v, dpi, 96); };

    CWnd* pLblDark = GetDlgItem(IDC_DARK_MODE_STATIC);
    CWnd* pLblLight = GetDlgItem(IDC_LIGHT_MODE_STATIC);
    CWnd* pClose = GetDlgItem(IDCANCEL);
    if (!pLblDark || !pLblLight || !pClose)
        return;

    // Measure both labels using the active dialog font
    int lblW1 = DarkMode::MeasureControlTextWidth(pLblDark->GetSafeHwnd());
    int lblW2 = DarkMode::MeasureControlTextWidth(pLblLight->GetSafeHwnd());
    int maxLblW = (std::max)(lblW1, lblW2) + S(10);

    // Measure widest skin name across both comboboxes (+ dropdown arrow & padding)
    HDC hdc = ::GetDC(m_hWnd);
    HFONT hFont = reinterpret_cast<HFONT>(::SendMessageW(m_hWnd, WM_GETFONT, 0, 0));
    HGDIOBJ oldFont = (hdc && hFont) ? ::SelectObject(hdc, hFont) : nullptr;
    int maxItemW = S(120);
    for (const auto& skinName : CSkinManager::Instance().GetSkinNames())
    {
        SIZE sz{};
        if (hdc && !skinName.empty())
            ::GetTextExtentPoint32W(hdc, skinName.c_str(), static_cast<int>(skinName.size()), &sz);
        if (sz.cx > maxItemW) maxItemW = sz.cx;
    }
    CString title;
    GetWindowTextW(title);
    SIZE titleSz{};
    if (hdc && !title.IsEmpty())
        ::GetTextExtentPoint32W(hdc, title, title.GetLength(), &titleSz);
    if (oldFont) ::SelectObject(hdc, oldFont);
    if (hdc) ::ReleaseDC(m_hWnd, hdc);

    int comboW = (std::max)(S(165), maxItemW + S(44));
    int padX = S(16);
    int padY = S(16);
    int gapCol = S(10);
    int rowGap = S(12);
    int comboH = S(24);
    int lblH = S(20);
    int btnH = S(26);
    int btnW = (std::max)(S(82), DarkMode::MeasureControlTextWidth(pClose->GetSafeHwnd()) + S(26));

    int minClientWForTitle = titleSz.cx + S(110);
    int clientW = (std::max)(minClientWForTitle, padX * 2 + maxLblW + gapCol + comboW);

    int y1 = padY;
    int y2 = y1 + comboH + rowGap;
    int yBtn = y2 + comboH + S(16);
    int clientH = yBtn + btnH + padY;

    RECT rcWnd{ 0, 0, clientW, clientH };
    ::AdjustWindowRectEx(&rcWnd, GetStyle(), FALSE, GetExStyle());
    int winW = rcWnd.right - rcWnd.left;
    int winH = rcWnd.bottom - rcWnd.top;

    // Center directly on top of the Change Skin dialog regardless of its position
    HWND hAnchor = (m_anchor_hwnd && ::IsWindow(m_anchor_hwnd)) ? m_anchor_hwnd : nullptr;
    HMONITOR hMon = ::MonitorFromWindow(hAnchor ? hAnchor : m_hWnd, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{ sizeof(mi) };
    ::GetMonitorInfoW(hMon, &mi);
    int posX = mi.rcWork.left + (mi.rcWork.right - mi.rcWork.left - winW) / 2;
    int posY = mi.rcWork.top + (mi.rcWork.bottom - mi.rcWork.top - winH) / 2;
    if (hAnchor)
    {
        RECT rcA{};
        if (::GetWindowRect(hAnchor, &rcA))
        {
            posX = rcA.left + ((rcA.right - rcA.left) - winW) / 2;
            posY = rcA.top + ((rcA.bottom - rcA.top) - winH) / 2;
        }
    }
    if (posX < mi.rcWork.left) posX = mi.rcWork.left;
    if (posY < mi.rcWork.top) posY = mi.rcWork.top;
    if (posX + winW > mi.rcWork.right) posX = mi.rcWork.right - winW;
    if (posY + winH > mi.rcWork.bottom) posY = mi.rcWork.bottom - winH;

    // Resize FIRST so MFC AFX_DIALOG_LAYOUT finishes before placing exact combo widths (prevents right-edge clipping)
    SetWindowPos(&wndTop, posX, posY, winW, winH, SWP_NOACTIVATE);

    CRect rcActual{};
    GetClientRect(&rcActual);
    int actualW = (std::max)(clientW, static_cast<int>(rcActual.Width()));
    comboW = actualW - padX * 2 - maxLblW - gapCol;

    pLblDark->SetWindowPos(nullptr, padX, y1 + (comboH - lblH) / 2, maxLblW, lblH, SWP_NOZORDER | SWP_NOACTIVATE);
    m_dark_mode_skin_combo.SetWindowPos(nullptr, padX + maxLblW + gapCol, y1, comboW, S(200), SWP_NOZORDER | SWP_NOACTIVATE);
    m_dark_mode_skin_combo.SendMessageW(CB_SETDROPPEDWIDTH, static_cast<WPARAM>(comboW), 0);
    pLblLight->SetWindowPos(nullptr, padX, y2 + (comboH - lblH) / 2, maxLblW, lblH, SWP_NOZORDER | SWP_NOACTIVATE);
    m_light_mode_skin_combo.SetWindowPos(nullptr, padX + maxLblW + gapCol, y2, comboW, S(200), SWP_NOZORDER | SWP_NOACTIVATE);
    m_light_mode_skin_combo.SendMessageW(CB_SETDROPPEDWIDTH, static_cast<WPARAM>(comboW), 0);
    pClose->SetWindowPos(nullptr, actualW - padX - btnW, yBtn, btnW, btnH, SWP_NOZORDER | SWP_NOACTIVATE);
}


void CSkinAutoAdaptSettingDlg::RefreshLanguage()
{
    CBaseDialog::RefreshLanguage();
    if (IsModeless())
    {
        if (CWnd* pCancel = GetDlgItem(IDCANCEL))
            pCancel->SetWindowTextW(theApp.m_str_table.LoadText(L"TXT_CLOSE").c_str());
    }
    ApplyModularLayoutAndCenter();
    Invalidate(TRUE);
}

void CSkinAutoAdaptSettingDlg::OnChangedLive()
{
    m_dark_mode_skin = m_dark_mode_skin_combo.GetCurSel();
    m_light_mode_skin = m_light_mode_skin_combo.GetCurSel();
    if (IsModeless() && m_apply_cb)
        m_apply_cb(m_dark_mode_skin, m_light_mode_skin);
}

void CSkinAutoAdaptSettingDlg::OnOK()
{
    m_dark_mode_skin = m_dark_mode_skin_combo.GetCurSel();
    m_light_mode_skin = m_light_mode_skin_combo.GetCurSel();

    CBaseDialog::OnOK();
}
