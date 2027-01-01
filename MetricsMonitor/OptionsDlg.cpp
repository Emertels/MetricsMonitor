// OptionsDlg.cpp : implementation file
//

#include "stdafx.h"
#include "MetricsMonitor.h"
#include "OptionsDlg.h"
#include "DarkModeHelper.h"
#include "LocalizedExtras.h"
#include "DrawCommon.h"
#include "MessageDlg.h"
#include "afxdialogex.h"

namespace
{
    constexpr UINT IDC_ABOUT_TAB_VERSION      = 59901;
    constexpr UINT IDC_ABOUT_TAB_COMPILE      = 59902;
    constexpr UINT IDC_ABOUT_TAB_CURATOR      = 59909;
    constexpr UINT IDC_ABOUT_TAB_THIRD_HEADER = 59903;
    constexpr UINT IDC_ABOUT_TAB_LHM_LINK     = 59904;
    constexpr UINT IDC_ABOUT_TAB_TINY_LINK    = 59905;
    constexpr UINT IDC_ABOUT_TAB_LINKS_HEADER = 59906;
    constexpr UINT IDC_ABOUT_TAB_GITHUB_LINK  = 59907;
    constexpr UINT IDC_ABOUT_TAB_LICENSE_LINK = 59908;
    constexpr UINT IDC_ABOUT_TAB_TIPS_HEADER  = 59910;
    constexpr UINT IDC_ABOUT_TAB_TIPS_BODY    = 59911;

    CString GetCuratorCreditText()
    {
        return LocalizedExtras::GetCuratorCredit(true);
    }

    CString GetQuickTipsHeader()
    {
        return LocalizedExtras::GetQuickTipsHeader();
    }

    CString GetQuickTipsBody()
    {
        return LocalizedExtras::GetQuickTipsBody();
    }

    CString GetAboutTabTitle()
    {
        CString label = theApp.m_str_table.LoadMenuText(L"TXT_ABOUT").c_str();
        label.Remove(L'&');
        label.TrimRight(L".… ");
        if (label.IsEmpty())
            label = L"About";
        return label;
    }

    CString BuildVersionText()
    {
        CString version_info = theApp.m_str_table.LoadText(L"TXT_ABOUT_VERSION").c_str();
        CString str_lite;
#ifdef WITHOUT_TEMPERATURE
        str_lite = CCommon::LoadText(_T(" ("), IDS_WITHOUT_TEMPERATURE, _T(")"));
#endif
        version_info = CCommon::StringFormat(version_info, { str_lite, VERSION });
#ifdef _M_ARM64EC
        version_info += _T(" (Arm64EC)");
#elif _M_X64
        version_info += _T(" (x64)");
#endif
#ifdef _DEBUG
        version_info += _T(" (Debug)");
#endif
        return version_info;
    }

    CString BuildCompileText()
    {
        CString temp_str = theApp.m_str_table.LoadText(L"TXT_ABOUT_COPYRIGHT").c_str();
        CString str_compile_time = CCommon::GetLastCompileTime();
        return CCommon::StringFormat(temp_str, { COPYRITE_YEAR, str_compile_time });
    }
}

IMPLEMENT_DYNAMIC(CAboutTabDlg, CTabDlg)

CAboutTabDlg::CAboutTabDlg(CWnd* pParent)
    : CTabDlg(0, pParent)
{
}

CString CAboutTabDlg::GetDialogName() const
{
    return _T("AboutTabDlg");
}

BOOL CAboutTabDlg::CreateTab(CWnd* pParent)
{
#pragma pack(push, 2)
    struct alignas(4) DlgTpl
    {
        DLGTEMPLATE dt;
        WORD menu;
        WORD wndClass;
        WORD title;
        WORD pointSize;
        WCHAR fontName[9];
    } tpl{};
#pragma pack(pop)
    // Match the other tabs (WS_CHILD | DS_SETFONT | WS_SYSMENU) — avoid DS_CONTROL/WS_EX_CONTROLPARENT
    // which causes user32 focus traversal to spin at 100% CPU when clicking links inside a tab with zero WS_TABSTOP controls.
    tpl.dt.style = WS_CHILD | DS_SETFONT | WS_SYSMENU;
    tpl.dt.dwExtendedStyle = 0;
    tpl.dt.cdit = 0;
    tpl.dt.x = 0;
    tpl.dt.y = 0;
    tpl.dt.cx = 280;
    tpl.dt.cy = 200;
    tpl.pointSize = 9;
    wcscpy_s(tpl.fontName, L"Segoe UI");

    m_pParent = pParent;
    return CreateIndirect(reinterpret_cast<LPCDLGTEMPLATE>(&tpl), pParent);
}

BEGIN_MESSAGE_MAP(CAboutTabDlg, CTabDlg)
    ON_WM_SIZE()
    ON_WM_PAINT()
    ON_WM_ERASEBKGND()
    ON_WM_CTLCOLOR()
    ON_WM_MOUSEMOVE()
    ON_WM_MOUSELEAVE()
    ON_WM_LBUTTONUP()
    ON_WM_SETCURSOR()
    ON_MESSAGE(WM_LINK_CLICKED, &CAboutTabDlg::OnLinkClicked)
    ON_MESSAGE(WM_OPEN_LICENSE_DLG, &CAboutTabDlg::OnOpenLicenseDlg)
END_MESSAGE_MAP()

BOOL CAboutTabDlg::OnInitDialog()
{
    CTabDlg::OnInitDialog();
    ModifyStyleEx(WS_EX_CONTROLPARENT, 0);
    SetRememberDlgSize(false);

    LOGFONTW lf{};
    if (CFont* pBase = GetFont())
        pBase->GetLogFont(&lf);
    else
    {
        lf.lfHeight = -theApp.DPI(12);
        wcscpy_s(lf.lfFaceName, L"Segoe UI");
    }
    lf.lfQuality = CLEARTYPE_QUALITY;
    m_font_normal.CreateFontIndirectW(&lf);
    lf.lfWeight = FW_SEMIBOLD;
    m_font_bold.CreateFontIndirectW(&lf);

    CRect zero(0, 0, 10, 10);
    m_version_static.Create(L"", WS_CHILD | WS_VISIBLE | SS_LEFT | SS_NOPREFIX, zero, this, IDC_ABOUT_TAB_VERSION);
    m_compile_static.Create(L"", WS_CHILD | WS_VISIBLE | SS_LEFT | SS_NOPREFIX, zero, this, IDC_ABOUT_TAB_COMPILE);
    m_curator_static.Create(L"", WS_CHILD | WS_VISIBLE | SS_LEFT | SS_NOPREFIX, zero, this, IDC_ABOUT_TAB_CURATOR);
    m_third_party_header.Create(L"", WS_CHILD | WS_VISIBLE | SS_LEFT | SS_NOPREFIX, zero, this, IDC_ABOUT_TAB_THIRD_HEADER);
    m_links_header.Create(L"", WS_CHILD | SS_LEFT | SS_NOPREFIX, zero, this, IDC_ABOUT_TAB_LINKS_HEADER);
    m_tips_header.Create(L"", WS_CHILD | WS_VISIBLE | SS_LEFT | SS_NOPREFIX, zero, this, IDC_ABOUT_TAB_TIPS_HEADER);
    m_tips_body.Create(L"", WS_CHILD | WS_VISIBLE | SS_LEFT | SS_NOPREFIX, zero, this, IDC_ABOUT_TAB_TIPS_BODY);
    m_lhm_link.Create(L"LibreHardwareMonitor", WS_CHILD | WS_VISIBLE | SS_LEFT | SS_NOTIFY, zero, this, IDC_ABOUT_TAB_LHM_LINK);
    m_tinyxml2_link.Create(L"TinyXML2", WS_CHILD | WS_VISIBLE | SS_LEFT | SS_NOTIFY, zero, this, IDC_ABOUT_TAB_TINY_LINK);
    m_github_link.Create(L"GitHub", WS_CHILD | WS_VISIBLE | SS_LEFT | SS_NOTIFY, zero, this, IDC_ABOUT_TAB_GITHUB_LINK);
    m_license_link.Create(L"", WS_CHILD | WS_VISIBLE | SS_LEFT | SS_NOTIFY, zero, this, IDC_ABOUT_TAB_LICENSE_LINK);

    m_version_static.SetFont(&m_font_bold);
    m_compile_static.SetFont(&m_font_normal);
    m_curator_static.SetFont(&m_font_bold);
    m_third_party_header.SetFont(&m_font_bold);
    m_links_header.SetFont(&m_font_bold);
    m_tips_header.SetFont(&m_font_bold);
    m_tips_body.SetFont(&m_font_normal);
    m_lhm_link.SetFont(&m_font_normal);
    m_tinyxml2_link.SetFont(&m_font_normal);
    m_github_link.SetFont(&m_font_normal);
    m_license_link.SetFont(&m_font_normal);

    m_lhm_link.SetURL(_T("https://github.com/LibreHardwareMonitor/LibreHardwareMonitor"));
    m_tinyxml2_link.SetURL(_T("https://github.com/leethomason/tinyxml2"));
    m_github_link.SetURL(_T("https://github.com/Emertels/MetricsMonitor"));
    m_license_link.SetLinkIsURL(false);

    m_lhm_link.SetBackgroundColor(DarkMode::BG_COLOR);
    m_tinyxml2_link.SetBackgroundColor(DarkMode::BG_COLOR);
    m_github_link.SetBackgroundColor(DarkMode::BG_COLOR);
    m_license_link.SetBackgroundColor(DarkMode::BG_COLOR);

    m_tool_tip.Create(this, TTS_ALWAYSTIP | TTS_NOPREFIX);
    DarkMode::ApplyToTooltip(m_tool_tip.GetSafeHwnd());
    m_tool_tip.AddTool(&m_github_link, CCommon::LoadText(IDS_GOTO_GITHUB, _T("\r\nhttps://github.com/Emertels/MetricsMonitor")));
    m_tool_tip.AddTool(&m_lhm_link, m_lhm_link.GetURL());
    m_tool_tip.AddTool(&m_tinyxml2_link, m_tinyxml2_link.GetURL());
    m_tool_tip.SetDelayTime(300);
    m_tool_tip.SetMaxTipWidth(theApp.DPI(320));

    UpdateTexts();

    CRect rc;
    GetClientRect(&rc);
    LayoutControls(rc.Width(), rc.Height());

    return TRUE;
}

BOOL CAboutTabDlg::PreTranslateMessage(MSG* pMsg)
{
    if (pMsg->message == WM_MOUSEMOVE && m_tool_tip.GetSafeHwnd())
        m_tool_tip.RelayEvent(pMsg);
    return CTabDlg::PreTranslateMessage(pMsg);
}

CRect CAboutTabDlg::CalcBannerRect(int cx) const
{
    return CRect(0, 0, cx, theApp.DPI(86));
}

void CAboutTabDlg::UpdateTexts()
{
    if (!m_version_static.GetSafeHwnd())
        return;
    m_version_static.SetWindowTextW(BuildVersionText());
    m_compile_static.SetWindowTextW(BuildCompileText());
    m_curator_static.SetWindowTextW(GetCuratorCreditText());
    m_third_party_header.SetWindowTextW(theApp.m_str_table.LoadText(L"TXT_ABOUT_THIRD_PARTY_LIB").c_str());
    m_links_header.SetWindowTextW(L"");
    m_links_header.ShowWindow(SW_HIDE);
    m_license_link.SetWindowTextW(theApp.m_str_table.LoadText(L"TXT_ABOUT_LICENSE").c_str());
    m_tips_header.SetWindowTextW(GetQuickTipsHeader());
    m_tips_body.SetWindowTextW(GetQuickTipsBody());
    if (m_tool_tip.GetSafeHwnd())
        m_tool_tip.UpdateTipText(CCommon::LoadText(IDS_GOTO_GITHUB, _T("\r\nhttps://github.com/Emertels/MetricsMonitor")), &m_github_link);
}

void CAboutTabDlg::RefreshLanguage()
{
    UpdateTexts();
    CRect rc;
    GetClientRect(&rc);
    LayoutControls(rc.Width(), rc.Height());
    if (::IsWindowVisible(m_hWnd))
        Invalidate(TRUE);
}

namespace
{
    struct SocialPillDef { const wchar_t* label; const wchar_t* url; };
    constexpr SocialPillDef kSocialPills[4] = {
        { L"GitHub",  L"https://github.com/Emertels" },
        { L"YouTube", L"https://www.youtube.com/@emersonteles2379" },
        { L"Discord", L"https://emertels.github.io/discord" },
        { L"Ko-fi",   L"https://ko-fi.com/emertels" },
    };

    void DrawSocialPillIcon(Gdiplus::Graphics& g, int index, Gdiplus::REAL cx, Gdiplus::REAL cy, Gdiplus::REAL sz)
    {
        Gdiplus::Color accent(255, 96, 205, 255);
        Gdiplus::Pen pen(accent, (std::max)(1.3f, sz * 0.10f));
        pen.SetLineJoin(Gdiplus::LineJoinRound);
        pen.SetStartCap(Gdiplus::LineCapRound);
        pen.SetEndCap(Gdiplus::LineCapRound);
        Gdiplus::SolidBrush fill(accent);
        Gdiplus::SolidBrush hole(Gdiplus::Color(255, 38, 43, 52));
        Gdiplus::REAL r = sz * 0.44f;

        if (index == 0) // GitHub / repository mark (rounded doc/code split)
        {
            Gdiplus::RectF rc(cx - r, cy - r * 0.92f, r * 2.0f, r * 1.84f);
            Gdiplus::GraphicsPath p;
            Gdiplus::REAL rad = r * 0.35f;
            p.AddArc(rc.X, rc.Y, rad * 2, rad * 2, 180, 90);
            p.AddArc(rc.GetRight() - rad * 2, rc.Y, rad * 2, rad * 2, 270, 90);
            p.AddArc(rc.GetRight() - rad * 2, rc.GetBottom() - rad * 2, rad * 2, rad * 2, 0, 90);
            p.AddArc(rc.X, rc.GetBottom() - rad * 2, rad * 2, rad * 2, 90, 90);
            p.CloseFigure();
            g.DrawPath(&pen, &p);
            g.DrawLine(&pen, cx, rc.Y + r * 0.12f, cx, rc.GetBottom() - r * 0.12f);
            g.DrawLine(&pen, rc.X + r * 0.35f, cy - r * 0.25f, cx - r * 0.22f, cy - r * 0.25f);
            g.DrawLine(&pen, rc.X + r * 0.35f, cy + r * 0.22f, cx - r * 0.22f, cy + r * 0.22f);
            g.DrawLine(&pen, cx + r * 0.22f, cy - r * 0.25f, rc.GetRight() - r * 0.35f, cy - r * 0.25f);
            g.DrawLine(&pen, cx + r * 0.22f, cy + r * 0.22f, rc.GetRight() - r * 0.35f, cy + r * 0.22f);
        }
        else if (index == 1) // YouTube play badge
        {
            Gdiplus::RectF rc(cx - r * 1.15f, cy - r * 0.78f, r * 2.30f, r * 1.56f);
            Gdiplus::GraphicsPath p;
            Gdiplus::REAL rad = r * 0.42f;
            p.AddArc(rc.X, rc.Y, rad * 2, rad * 2, 180, 90);
            p.AddArc(rc.GetRight() - rad * 2, rc.Y, rad * 2, rad * 2, 270, 90);
            p.AddArc(rc.GetRight() - rad * 2, rc.GetBottom() - rad * 2, rad * 2, rad * 2, 0, 90);
            p.AddArc(rc.X, rc.GetBottom() - rad * 2, rad * 2, rad * 2, 90, 90);
            p.CloseFigure();
            g.DrawPath(&pen, &p);
            Gdiplus::PointF tri[3] = {
                { cx - r * 0.24f, cy - r * 0.34f },
                { cx - r * 0.24f, cy + r * 0.34f },
                { cx + r * 0.38f, cy }
            };
            g.FillPolygon(&fill, tri, 3);
        }
        else if (index == 2) // Discord mark
        {
            Gdiplus::GraphicsPath p;
            Gdiplus::REAL w = r * 2.25f;
            Gdiplus::REAL h = r * 1.58f;
            Gdiplus::RectF rc(cx - w * 0.5f, cy - h * 0.5f, w, h);
            Gdiplus::REAL rad = r * 0.55f;
            p.AddArc(rc.X, rc.Y, rad * 2, rad * 2, 180, 90);
            p.AddArc(rc.GetRight() - rad * 2, rc.Y, rad * 2, rad * 2, 270, 90);
            p.AddArc(rc.GetRight() - rad * 2, rc.GetBottom() - rad * 2, rad * 2, rad * 2, 0, 90);
            p.AddArc(rc.X, rc.GetBottom() - rad * 2, rad * 2, rad * 2, 90, 90);
            p.CloseFigure();
            g.FillPath(&fill, &p);
            g.FillEllipse(&hole, cx - r * 0.56f, cy - r * 0.16f, r * 0.38f, r * 0.42f);
            g.FillEllipse(&hole, cx + r * 0.18f, cy - r * 0.16f, r * 0.38f, r * 0.42f);
        }
        else // Ko-fi cup mark
        {
            Gdiplus::RectF cup(cx - r * 0.90f, cy - r * 0.58f, r * 1.48f, r * 1.18f);
            g.DrawRectangle(&pen, cup.X, cup.Y, cup.Width, cup.Height);
            g.DrawArc(&pen, cup.GetRight() - r * 0.10f, cup.Y + r * 0.14f, r * 0.56f, r * 0.68f, -90.0f, 180.0f);
            g.DrawLine(&pen, cx - r * 1.00f, cup.GetBottom() + r * 0.24f, cx + r * 0.72f, cup.GetBottom() + r * 0.24f);
            g.FillEllipse(&fill, cx - r * 0.34f, cy - r * 0.18f, r * 0.36f, r * 0.36f);
        }
    }
}

int CAboutTabDlg::HitTestPill(CPoint pt) const
{
    CPoint adj(pt.x, pt.y + m_last_pos);
    for (int i = 0; i < 4; ++i)
    {
        if (m_pill_rects[i].PtInRect(adj))
            return i;
    }
    return -1;
}

int CAboutTabDlg::GetDesiredHeight(int width) const
{
    if (!m_tips_body.GetSafeHwnd())
        return theApp.DPI(440);
    int padX = theApp.DPI(20);
    int contentW = (std::max)(theApp.DPI(200), width - padX * 2);
    int bodyW = (std::max)(theApp.DPI(120), contentW - theApp.DPI(4));
    CString body;
    m_tips_body.GetWindowTextW(body);
    int bodyH = theApp.DPI(150);
    if (HDC hdc = ::GetDC(m_hWnd))
    {
        HGDIOBJ oldF = ::SelectObject(hdc, m_font_normal.GetSafeHandle());
        RECT rcM{ 0, 0, bodyW, 0 };
        ::DrawTextW(hdc, body, -1, &rcM, DT_CALCRECT | DT_WORDBREAK | DT_NOPREFIX);
        bodyH = (rcM.bottom - rcM.top) + theApp.DPI(10);
        if (oldF) ::SelectObject(hdc, oldF);
        ::ReleaseDC(m_hWnd, hdc);
    }
    int lineH = theApp.DPI(20);
    int pillH = theApp.DPI(28);
    int pillGap = theApp.DPI(10);
    int pillRows = 1;
    {
        int simX = padX;
        for (int i = 0; i < 4; ++i)
        {
            int textW = 0;
            if (HDC hdc = ::GetDC(m_hWnd))
            {
                HGDIOBJ oldF = ::SelectObject(hdc, m_font_normal.GetSafeHandle());
                RECT rcM{};
                ::DrawTextW(hdc, kSocialPills[i].label, -1, &rcM, DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX);
                textW = rcM.right - rcM.left;
                if (oldF) ::SelectObject(hdc, oldF);
                ::ReleaseDC(m_hWnd, hdc);
            }
            int pw = textW + theApp.DPI(42);
            if (simX + pw > width - padX && i > 0)
            {
                simX = padX;
                ++pillRows;
            }
            simX += pw + pillGap;
        }
    }
    int pillsBlockH = pillRows * pillH + (pillRows - 1) * theApp.DPI(8);
    int y = CalcBannerRect(width).bottom + theApp.DPI(14);
    y += lineH + theApp.DPI(3) + lineH + theApp.DPI(4) + lineH + theApp.DPI(12) + theApp.DPI(12);
    y += lineH + theApp.DPI(6) + lineH + theApp.DPI(12) + theApp.DPI(12);
    y += lineH + theApp.DPI(5) + bodyH + theApp.DPI(14);
    return y + theApp.DPI(10) + pillsBlockH + theApp.DPI(14);
}

void CAboutTabDlg::LayoutControls(int cx, int cy)
{
    if (!m_version_static.GetSafeHwnd() || cx <= 0)
        return;

    int padX = theApp.DPI(20);
    int contentW = (std::max)(theApp.DPI(120), cx - padX * 2);
    int lineH = theApp.DPI(20);
    int y = CalcBannerRect(cx).bottom + theApp.DPI(14);

    // Block 1: Identity
    m_version_static.SetWindowPos(nullptr, padX, y, contentW, lineH, SWP_NOZORDER | SWP_NOACTIVATE);
    y += lineH + theApp.DPI(3);
    m_compile_static.SetWindowPos(nullptr, padX, y, contentW, lineH, SWP_NOZORDER | SWP_NOACTIVATE);
    y += lineH + theApp.DPI(4);
    m_curator_static.SetWindowPos(nullptr, padX, y, contentW, lineH, SWP_NOZORDER | SWP_NOACTIVATE);
    y += lineH + theApp.DPI(12);
    m_div_y[0] = y;
    y += theApp.DPI(12);

    // Block 2: Third-party libraries + repository/license links in one balanced auto-measured row
    m_third_party_header.SetWindowPos(nullptr, padX, y, contentW, lineH, SWP_NOZORDER | SWP_NOACTIVATE);
    y += lineH + theApp.DPI(6);

    auto measureLink = [&](CLinkStatic& ctrl, int fallback) {
        int w = fallback;
        CString txt;
        ctrl.GetWindowTextW(txt);
        if (!txt.IsEmpty())
        {
            if (HDC hdc = ::GetDC(m_hWnd))
            {
                HGDIOBJ oldF = ::SelectObject(hdc, m_font_normal.GetSafeHandle());
                RECT rcM{};
                ::DrawTextW(hdc, txt, -1, &rcM, DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX);
                w = (rcM.right - rcM.left) + theApp.DPI(6);
                if (oldF) ::SelectObject(hdc, oldF);
                ::ReleaseDC(m_hWnd, hdc);
            }
        }
        return w;
    };

    CLinkStatic* links[4] = { &m_lhm_link, &m_tinyxml2_link, &m_github_link, &m_license_link };
    const int linkFallbacks[4] = { theApp.DPI(140), theApp.DPI(70), theApp.DPI(52), theApp.DPI(64) };
    int linkX = padX;
    int linkGap = theApp.DPI(26);
    for (int i = 0; i < 4; ++i)
    {
        int lw = measureLink(*links[i], linkFallbacks[i]);
        if (linkX + lw > cx - padX && i > 0)
        {
            linkX = padX;
            y += lineH + theApp.DPI(4);
        }
        links[i]->SetWindowPos(nullptr, linkX, y, lw, lineH, SWP_NOZORDER | SWP_NOACTIVATE);
        linkX += lw + linkGap;
    }
    y += lineH + theApp.DPI(12);
    m_div_y[1] = y;
    y += theApp.DPI(12);

    // Block 3: Quick Tips
    m_tips_header.SetWindowPos(nullptr, padX, y, contentW, lineH, SWP_NOZORDER | SWP_NOACTIVATE);
    y += lineH + theApp.DPI(5);

    int bodyW = (std::max)(theApp.DPI(120), contentW - theApp.DPI(4));
    CString body;
    m_tips_body.GetWindowTextW(body);
    int bodyH = theApp.DPI(150);
    int pillWidths[4]{};
    int pillRows = 1;
    int pillH = theApp.DPI(28);
    int pillGap = theApp.DPI(10);
    if (HDC hdc = ::GetDC(m_hWnd))
    {
        HGDIOBJ oldF = ::SelectObject(hdc, m_font_normal.GetSafeHandle());
        RECT rcM{ 0, 0, bodyW, 0 };
        ::DrawTextW(hdc, body, -1, &rcM, DT_CALCRECT | DT_WORDBREAK | DT_NOPREFIX);
        bodyH = (rcM.bottom - rcM.top) + theApp.DPI(10);
        int simX = padX;
        for (int i = 0; i < 4; ++i)
        {
            RECT rcP{};
            ::DrawTextW(hdc, kSocialPills[i].label, -1, &rcP, DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX);
            pillWidths[i] = (rcP.right - rcP.left) + theApp.DPI(42);
            if (simX + pillWidths[i] > cx - padX && i > 0)
            {
                simX = padX;
                ++pillRows;
            }
            simX += pillWidths[i] + pillGap;
        }
        if (oldF) ::SelectObject(hdc, oldF);
        ::ReleaseDC(m_hWnd, hdc);
    }
    else
    {
        for (int i = 0; i < 4; ++i)
            pillWidths[i] = theApp.DPI(86);
    }
    m_tips_body.SetWindowPos(nullptr, padX + theApp.DPI(2), y, bodyW, bodyH, SWP_NOZORDER | SWP_NOACTIVATE);
    int afterTipsY = y + bodyH + theApp.DPI(14);

    // Block 4: Pin social pill buttons to bottom when viewport fits all tips,
    // otherwise place cleanly below the full last tip so ThinScroll reaches everything with zero clipping.
    int pillsBlockH = pillRows * pillH + (pillRows - 1) * theApp.DPI(8);
    int targetPillsY = cy - pillsBlockH - theApp.DPI(14);
    int pillsY = (std::max)(afterTipsY + theApp.DPI(10), targetPillsY);
    m_tips_div_y = pillsY - theApp.DPI(10);
    ShowScrollBar(SB_VERT, FALSE);

    int pillX = padX;
    int curY = pillsY;
    for (int i = 0; i < 4; ++i)
    {
        if (pillX + pillWidths[i] > cx - padX && i > 0)
        {
            pillX = padX;
            curY += pillH + theApp.DPI(8);
        }
        m_pill_rects[i] = CRect(pillX, curY, pillX + pillWidths[i], curY + pillH);
        pillX += pillWidths[i] + pillGap;
    }
    m_total_content_h = curY + pillH + theApp.DPI(14);
}

void CAboutTabDlg::PostResizeLayout()
{
    CRect rc{};
    GetClientRect(&rc);
    if (rc.Width() > 0 && rc.Height() > 0)
        LayoutControls(rc.Width(), rc.Height());
}

void CAboutTabDlg::OnSize(UINT nType, int cx, int cy)
{
    CTabDlg::OnSize(nType, cx, cy);
    if (nType != SIZE_MINIMIZED)
    {
        if (m_last_pos == 0)
            LayoutControls(cx, cy);
        Invalidate(FALSE);
    }
}

void CAboutTabDlg::OnPaint()
{
    CPaintDC dc(this);
    CRect rcClient;
    GetClientRect(&rcClient);
    // Double-buffered paint offset by -m_last_pos so banner/icons/pills never ghost or break even if scrolled
    CDC memDC;
    memDC.CreateCompatibleDC(&dc);
    CBitmap memBmp;
    memBmp.CreateCompatibleBitmap(&dc, (std::max)(1, rcClient.Width()), (std::max)(1, rcClient.Height()));
    CBitmap* oldBmp = memDC.SelectObject(&memBmp);
    memDC.FillSolidRect(&rcClient, DarkMode::BG_COLOR);

    int scrollY = m_last_pos;
    CRect rcPic = CalcBannerRect(rcClient.Width());
    rcPic.OffsetRect(0, -scrollY);
    int dpi = static_cast<int>(::GetDpiForWindow(m_hWnd));
    if (dpi <= 0) dpi = 96;
    DarkMode::PaintDarkAboutBanner(memDC.GetSafeHdc(), rcPic, dpi);

    int padX = theApp.DPI(20);
    int lineW = rcClient.Width() - padX * 2;
    if (lineW > 0)
    {
        if (m_div_y[0] > 0)
            memDC.FillSolidRect(padX, m_div_y[0] - scrollY, lineW, theApp.DPI(1), DarkMode::BORDER_COLOR);
        if (m_div_y[1] > 0)
            memDC.FillSolidRect(padX, m_div_y[1] - scrollY, lineW, theApp.DPI(1), DarkMode::BORDER_COLOR);
        if (m_tips_div_y > 0)
            memDC.FillSolidRect(padX, m_tips_div_y - scrollY, lineW, theApp.DPI(1), DarkMode::BORDER_COLOR);
    }

    // Draw NocturneDock-style dark rounded social pills (GitHub, YouTube, Discord, Ko-fi)
    {
        Gdiplus::Graphics g(memDC.GetSafeHdc());
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        g.SetTextRenderingHint(Gdiplus::TextRenderingHintClearTypeGridFit);
        HFONT hF = static_cast<HFONT>(m_font_normal.GetSafeHandle());
        Gdiplus::REAL rad = static_cast<Gdiplus::REAL>(theApp.DPI(6));
        for (int i = 0; i < 4; ++i)
        {
            CRect rc = m_pill_rects[i];
            if (rc.IsRectEmpty())
                continue;
            rc.OffsetRect(0, -scrollY);
            bool hot = (i == m_hover_pill);
            Gdiplus::RectF rf(static_cast<Gdiplus::REAL>(rc.left) + 0.5f, static_cast<Gdiplus::REAL>(rc.top) + 0.5f,
                static_cast<Gdiplus::REAL>(rc.Width()) - 2.0f, static_cast<Gdiplus::REAL>(rc.Height()) - 2.0f);
            Gdiplus::GraphicsPath p;
            p.AddArc(rf.X, rf.Y, rad * 2, rad * 2, 180, 90);
            p.AddArc(rf.GetRight() - rad * 2, rf.Y, rad * 2, rad * 2, 270, 90);
            p.AddArc(rf.GetRight() - rad * 2, rf.GetBottom() - rad * 2, rad * 2, rad * 2, 0, 90);
            p.AddArc(rf.X, rf.GetBottom() - rad * 2, rad * 2, rad * 2, 90, 90);
            p.CloseFigure();
            Gdiplus::SolidBrush bg(hot ? Gdiplus::Color(255, 44, 58, 76) : Gdiplus::Color(255, 38, 43, 52));
            Gdiplus::Pen border(hot ? Gdiplus::Color(255, 96, 205, 255) : Gdiplus::Color(255, 68, 76, 88), hot ? 1.25f : 1.0f);
            g.FillPath(&bg, &p);
            g.DrawPath(&border, &p);

            Gdiplus::REAL iconSz = static_cast<Gdiplus::REAL>(theApp.DPI(14));
            DrawSocialPillIcon(g, i, rf.X + static_cast<Gdiplus::REAL>(theApp.DPI(18)), rf.Y + rf.Height * 0.5f, iconSz);

            memDC.SetBkMode(TRANSPARENT);
            memDC.SetTextColor(hot ? RGB(255, 255, 255) : DarkMode::TEXT_COLOR);
            HGDIOBJ oldF = hF ? ::SelectObject(memDC.GetSafeHdc(), hF) : nullptr;
            CRect rcTxt = rc;
            rcTxt.left += theApp.DPI(30);
            rcTxt.right -= theApp.DPI(8);
            ::DrawTextW(memDC.GetSafeHdc(), kSocialPills[i].label, -1, &rcTxt, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
            if (oldF) ::SelectObject(memDC.GetSafeHdc(), oldF);
        }
    }
    dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
    memDC.SelectObject(oldBmp);
}

void CAboutTabDlg::OnMouseMove(UINT nFlags, CPoint point)
{
    int hit = HitTestPill(point);
    if (hit != m_hover_pill)
    {
        int prev = m_hover_pill;
        m_hover_pill = hit;
        if (prev >= 0) { CRect r = m_pill_rects[prev]; r.InflateRect(2, 2); InvalidateRect(&r, FALSE); }
        if (hit >= 0)  { CRect r = m_pill_rects[hit];  r.InflateRect(2, 2); InvalidateRect(&r, FALSE); }
        TRACKMOUSEEVENT tme{ sizeof(tme), TME_LEAVE, m_hWnd, 0 };
        ::TrackMouseEvent(&tme);
    }
    CTabDlg::OnMouseMove(nFlags, point);
}

void CAboutTabDlg::OnMouseLeave()
{
    if (m_hover_pill >= 0)
    {
        CRect rc = m_pill_rects[m_hover_pill];
        rc.InflateRect(2, 2);
        m_hover_pill = -1;
        InvalidateRect(&rc, FALSE);
    }
    CTabDlg::OnMouseLeave();
}

void CAboutTabDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
    int hit = HitTestPill(point);
    if (hit >= 0 && hit < 4)
    {
        DarkMode::OpenUrlAsync(kSocialPills[hit].url);
        return;
    }
    CTabDlg::OnLButtonUp(nFlags, point);
}

BOOL CAboutTabDlg::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message)
{
    CPoint pt;
    ::GetCursorPos(&pt);
    ScreenToClient(&pt);
    if (HitTestPill(pt) >= 0)
    {
        ::SetCursor(::LoadCursorW(nullptr, IDC_HAND));
        return TRUE;
    }
    return CTabDlg::OnSetCursor(pWnd, nHitTest, message);
}

BOOL CAboutTabDlg::OnEraseBkgnd(CDC* pDC)
{
    CRect rc;
    GetClientRect(&rc);
    pDC->FillSolidRect(rc, DarkMode::BG_COLOR);
    return TRUE;
}

HBRUSH CAboutTabDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
    HBRUSH hbr = CTabDlg::OnCtlColor(pDC, pWnd, nCtlColor);
    if (pWnd)
    {
        UINT id = pWnd->GetDlgCtrlID();
        if (id == IDC_ABOUT_TAB_THIRD_HEADER || id == IDC_ABOUT_TAB_LINKS_HEADER || id == IDC_ABOUT_TAB_TIPS_HEADER || id == IDC_ABOUT_TAB_CURATOR)
        {
            pDC->SetTextColor(DarkMode::ACCENT_COLOR);
            pDC->SetBkColor(DarkMode::BG_COLOR);
            pDC->SetBkMode(OPAQUE);
            return DarkMode::GetBgBrush();
        }
        if (id == IDC_ABOUT_TAB_VERSION || id == IDC_ABOUT_TAB_COMPILE || id == IDC_ABOUT_TAB_TIPS_BODY)
        {
            pDC->SetTextColor(DarkMode::TEXT_COLOR);
            pDC->SetBkColor(DarkMode::BG_COLOR);
            pDC->SetBkMode(OPAQUE);
            return DarkMode::GetBgBrush();
        }
    }
    return hbr;
}

LRESULT CAboutTabDlg::OnLinkClicked(WPARAM wParam, LPARAM /*lParam*/)
{
    CWnd* pCtrl = reinterpret_cast<CWnd*>(wParam);
    if (pCtrl == &m_license_link)
    {
        // Defer dialog creation out of CLinkStatic::OnLButtonUp SendMessage to avoid modal-loop deadlock
        PostMessage(WM_OPEN_LICENSE_DLG, 0, 0);
    }
    return 0;
}

LRESULT CAboutTabDlg::OnOpenLicenseDlg(WPARAM /*wParam*/, LPARAM /*lParam*/)
{
    DarkMode::OpenLicenseWindow(
        CCommon::LoadText(IDS_LICENSE),
        CCommon::LoadText(IDS_LICENSE_EXPLAIN),
        CCommon::GetTextResource(IDR_LICENSE, 1),
        theApp.m_str_table.LoadText(TXT_OK).c_str());
    return 0;
}

namespace
{
    constexpr UINT_PTR TIMER_AUTO_SAVE = 2001;
    constexpr UINT_PTR TIMER_AUTO_SAVE_HIDE = 2002;
    constexpr UINT IDC_AUTO_SAVE_STATUS = 59990;
    constexpr COLORREF AUTO_SAVE_GREEN = RGB(86, 211, 100); // #56D364

    bool NotifyTipEqual(const GeneralSettingData::NotifyTipSettings& a, const GeneralSettingData::NotifyTipSettings& b)
    {
        return a.enable == b.enable && a.tip_value == b.tip_value;
    }

    bool PublicDataEqual(const PublicSettingData& a, const PublicSettingData& b)
    {
        return a.specify_each_item_color == b.specify_each_item_color
            && a.font == b.font
            && a.disp_str == b.disp_str
            && a.speed_short_mode == b.speed_short_mode
            && a.separate_value_unit_with_space == b.separate_value_unit_with_space
            && a.show_tool_tip == b.show_tool_tip
            && a.memory_display == b.memory_display
            && a.unit_byte == b.unit_byte
            && a.speed_unit == b.speed_unit
            && a.hide_unit == b.hide_unit
            && a.hide_percent == b.hide_percent
            && a.double_click_action == b.double_click_action
            && a.double_click_exe == b.double_click_exe;
    }

    bool MainDataEqual(const MainWndSettingData& a, const MainWndSettingData& b)
    {
        return PublicDataEqual(a, b)
            && a.text_colors == b.text_colors
            && a.swap_up_down == b.swap_up_down
            && a.hide_main_wnd_when_fullscreen == b.hide_main_wnd_when_fullscreen
            && a.m_always_on_top == b.m_always_on_top
            && a.m_lock_window_pos == b.m_lock_window_pos
            && a.m_mouse_penetrate == b.m_mouse_penetrate
            && a.m_alow_out_of_border == b.m_alow_out_of_border;
    }

    bool TaskbarDataEqual(const TaskBarSettingData& a, const TaskBarSettingData& b)
    {
        return PublicDataEqual(a, b)
            && a.back_color == b.back_color
            && a.transparent_color == b.transparent_color
            && a.status_bar_color == b.status_bar_color
            && a.text_colors == b.text_colors
            && a.auto_adapt_light_theme == b.auto_adapt_light_theme
            && a.dark_default_style == b.dark_default_style
            && a.light_default_style == b.light_default_style
            && a.auto_set_background_color == b.auto_set_background_color
            && a.auto_save_taskbar_color_settings_to_preset == b.auto_save_taskbar_color_settings_to_preset
            && a.item_order.GetItemOrderConst() == b.item_order.GetItemOrderConst()
            && a.display_item.ToInt() == b.display_item.ToInt()
            && const_cast<StringSet&>(a.plugin_display_item).data() == const_cast<StringSet&>(b.plugin_display_item).data()
            && a.show_taskbar_wnd_in_secondary_display == b.show_taskbar_wnd_in_secondary_display
            && a.secondary_display_index == b.secondary_display_index
            && a.value_right_align == b.value_right_align
            && a.digits_number == b.digits_number
            && a.horizontal_arrange == b.horizontal_arrange
            && a.show_status_bar == b.show_status_bar
            && a.tbar_wnd_on_left == b.tbar_wnd_on_left
            && a.tbar_wnd_snap == b.tbar_wnd_snap
            && a.cm_graph_type == b.cm_graph_type
            && a.show_graph_dashed_box == b.show_graph_dashed_box
            && a.item_space == b.item_space
            && a.vertical_margin == b.vertical_margin
            && a.window_offset_top == b.window_offset_top
            && a.window_offset_left == b.window_offset_left
            && a.avoid_overlap_with_widgets == b.avoid_overlap_with_widgets
            && a.taskbar_left_space_win11 == b.taskbar_left_space_win11
            && a.taskbar_right_space_win11 == b.taskbar_right_space_win11
            && a.show_netspeed_figure == b.show_netspeed_figure
            && a.netspeed_figure_max_value == b.netspeed_figure_max_value
            && a.netspeed_figure_max_value_unit == b.netspeed_figure_max_value_unit
            && a.graph_color_following_system == b.graph_color_following_system
            && a.disable_d2d == b.disable_d2d
            && a.enable_colorful_emoji == b.enable_colorful_emoji;
    }

    bool GeneralDataEqual(const GeneralSettingData& a, const GeneralSettingData& b)
    {
        return a.check_update_when_start == b.check_update_when_start
            && a.update_source == b.update_source
            && a.auto_run == b.auto_run
            && a.auto_run_by_task_scheduler == b.auto_run_by_task_scheduler
            && a.show_notify_icon == b.show_notify_icon
            && a.traffic_tip_enable == b.traffic_tip_enable
            && a.traffic_tip_value == b.traffic_tip_value
            && a.traffic_tip_unit == b.traffic_tip_unit
            && NotifyTipEqual(a.memory_usage_tip, b.memory_usage_tip)
            && NotifyTipEqual(a.cpu_temp_tip, b.cpu_temp_tip)
            && NotifyTipEqual(a.gpu_temp_tip, b.gpu_temp_tip)
            && NotifyTipEqual(a.hdd_temp_tip, b.hdd_temp_tip)
            && NotifyTipEqual(a.mainboard_temp_tip, b.mainboard_temp_tip)
            && a.language == b.language
            && a.show_all_interface == b.show_all_interface
            && a.cpu_usage_acquire_method == b.cpu_usage_acquire_method
            && a.portable_mode == b.portable_mode
            && a.monitor_time_span == b.monitor_time_span
            && a.hard_disk_name == b.hard_disk_name
            && a.cpu_core_name == b.cpu_core_name
            && a.hardware_monitor_item == b.hardware_monitor_item
            && a.close_button_exits_app == b.close_button_exits_app
            && const_cast<StringSet&>(a.connections_hide).data() == const_cast<StringSet&>(b.connections_hide).data();
    }
}


// COptionsDlg dialog

IMPLEMENT_DYNAMIC(COptionsDlg, CBaseDialog)

COptionsDlg::COptionsDlg(int tab, CWnd* pParent /*=NULL*/)
    : CBaseDialog(IDD_OPTIONS_DIALOG, pParent), m_tab_selected{ tab }
{

}

COptionsDlg::~COptionsDlg()
{
}

CString COptionsDlg::GetDialogName() const
{
    return OPTION_DLG_NAME;
}

void COptionsDlg::DoDataExchange(CDataExchange* pDX)
{
    CBaseDialog::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_TAB1, m_tab);
}


BEGIN_MESSAGE_MAP(COptionsDlg, CBaseDialog)
    ON_WM_SIZE()
    ON_WM_EXITSIZEMOVE()
    ON_WM_CLOSE()
    ON_BN_CLICKED(IDC_APPLY_BUTTON, &COptionsDlg::OnBnClickedApplyButton)
    ON_WM_TIMER()
    ON_WM_DESTROY()
    ON_WM_CTLCOLOR()
    ON_MESSAGE(WM_REFRESH_LANG_LIVE, &COptionsDlg::OnRefreshLangLive)
END_MESSAGE_MAP()


// COptionsDlg message handlers


BOOL COptionsDlg::OnInitDialog()
{
    CBaseDialog::OnInitDialog();

    SetIcon(theApp.GetMenuIcon(IDI_SETTINGS), FALSE);       // Set small icon
    // Enable Minimize & Close buttons so Options minimizes to the taskbar and closes cleanly to the tray
    ModifyStyle(0, WS_MINIMIZEBOX | WS_SYSMENU);
    if (CMenu* pSysMenu = GetSystemMenu(FALSE))
    {
        pSysMenu->EnableMenuItem(SC_CLOSE, MF_BYCOMMAND | MF_ENABLED);
        pSysMenu->EnableMenuItem(SC_MINIMIZE, MF_BYCOMMAND | MF_ENABLED);
    }
    DrawMenuBar();

    // Hide Cancel and Apply buttons (keep in .rc so AFX_DIALOG_LAYOUT never shifts;
    // keep IDCANCEL enabled so Windows never disables the title-bar X button or WM_CLOSE)
    if (CWnd* pCancel = GetDlgItem(IDCANCEL))
    {
        pCancel->ShowWindow(SW_HIDE);
        pCancel->ModifyStyle(WS_TABSTOP, 0);
    }
    if (CWnd* pApply = GetDlgItem(IDC_APPLY_BUTTON))
    {
        pApply->ShowWindow(SW_HIDE);
        pApply->EnableWindow(FALSE);
    }

    // Create green auto-save status label at bottom-left
    m_auto_save_status.Create(
        L"",
        WS_CHILD | SS_LEFT | SS_CENTERIMAGE | SS_ENDELLIPSIS,
        CRect(0, 0, 100, 20),
        this,
        IDC_AUTO_SAVE_STATUS);
    if (CFont* pFont = GetFont())
        m_auto_save_status.SetFont(pFont);

    //Create child dialogs
    m_tab1_dlg.Create(IDD_MAIN_WND_SETTINGS_DIALOG, &m_tab);
    m_tab2_dlg.Create(IDD_TASKBAR_SETTINGS_DIALOG, &m_tab);
    m_tab3_dlg.Create(IDD_GENERAL_SETTINGS_DIALOG, &m_tab);
    m_tab4_dlg.CreateTab(&m_tab);

    //Store child dialogs (General Settings -> Taskbar -> Widget -> About)
    m_tab_vect.push_back(&m_tab3_dlg);
    m_tab_vect.push_back(&m_tab2_dlg);
    m_tab_vect.push_back(&m_tab1_dlg);
    m_tab_vect.push_back(&m_tab4_dlg);

    //Get initial height of child dialog
    for (const auto* pDlg : m_tab_vect)
    {
        CRect rect;
        pDlg->GetWindowRect(rect);
        m_tab_height.push_back(rect.Height());
    }
    if (m_tab_height.size() >= 1)
        m_tab_height[0] = m_tab3_dlg.GetDesiredHeight();
    if (m_tab_height.size() >= 2)
        m_tab_height[1] = m_tab2_dlg.GetDesiredHeight();
    if (m_tab_height.size() >= 3)
        m_tab_height[2] = m_tab1_dlg.GetDesiredHeight();
    if (m_tab_height.size() >= 4)
        m_tab_height[3] = m_tab4_dlg.GetDesiredHeight(m_tab.m_tab_rect.Width());
    m_tab4_dlg.SetScrollEnable(true);

    //Add dialog
    m_tab.AddWindow(&m_tab3_dlg, CCommon::LoadText(IDS_GENERAL_SETTINGS));
    m_tab.AddWindow(&m_tab2_dlg, CCommon::LoadText(IDS_TASKBAR_WINDOW_SETTINGS));
    m_tab.AddWindow(&m_tab1_dlg, CCommon::LoadText(IDS_MAIN_WINDOW_SETTINGS));
    m_tab.AddWindow(&m_tab4_dlg, GetAboutTabTitle());
    m_tab.SetOnTabChanged([this](int idx) {
        if (idx == 3)
        {
            AutoFitAboutTabHeight(true);
        }
        else if (m_about_auto_expanded)
        {
            AutoFitAboutTabHeight(false);
        }
        if (idx >= 0 && idx < 4 && m_tab_dirty[idx])
        {
            m_tab_dirty[idx] = false;
            UpdateTabLayout(static_cast<size_t>(idx));
        }
    });

    //Add an icon for each tab
    CImageList ImageList;
    ImageList.Create(theApp.DPI(16), theApp.DPI(16), ILC_COLOR32 | ILC_MASK, 4, 2);
    ImageList.Add(theApp.GetMenuIcon(IDI_SETTINGS));
    ImageList.Add(theApp.GetMenuIcon(IDI_TASKBAR_WINDOW));
    ImageList.Add(theApp.GetMenuIcon(IDI_MAIN_WINDOW));
    ImageList.Add(theApp.GetMenuIcon(IDI_INFO));
    m_tab.SetImageList(&ImageList);
    ImageList.Detach();

    m_tab.SetItemSize(CSize(theApp.DPI(60), theApp.DPI(24)));
    m_tab.AdjustTabWindowSize();

    //Set scroll info for each child window
    for (size_t i = 0; i < m_tab_vect.size(); i++)
    {
        m_tab_vect[i]->SetScrollbarInfo(m_tab.m_tab_rect.Height(), m_tab_height[i]);
    }

    //Set default selected tab
    if (m_tab_selected < 0 || m_tab_selected >= m_tab.GetItemCount())
        m_tab_selected = 0;
    m_tab.SetCurTab(m_tab_selected);

    EnsureAdequateWindowSize(true);
    if (m_tab_selected == 3)
        AutoFitAboutTabHeight(true);

    CRect rcClient;
    GetClientRect(&rcClient);
    PositionFooterControls(rcClient.Width(), rcClient.Height());

    SnapshotSavedData();
    m_auto_save_ready = true;
    SetTimer(TIMER_AUTO_SAVE, 350, nullptr);

    return TRUE;
}

void COptionsDlg::EnsureAdequateWindowSize(bool force_expand_to_min)
{
    if (!::IsWindow(m_hWnd) || !::IsWindow(m_tab.GetSafeHwnd()))
        return;

    int dpi = static_cast<int>(::GetDpiForWindow(m_hWnd));
    if (dpi <= 0) dpi = theApp.GetDpi();
    if (dpi <= 0) dpi = 96;
    auto S = [dpi](int px) { return ::MulDiv(px, dpi, 96); };

    CRect rcWnd{}, rcClient{};
    GetWindowRect(&rcWnd);
    GetClientRect(&rcClient);
    int frameW = (std::max)(0, rcWnd.Width() - rcClient.Width());
    int frameH = (std::max)(0, rcWnd.Height() - rcClient.Height());

    // Measure full width of all tab headers (so < > scroll arrows never appear)
    int tabsNeedW = 0;
    int tabCount = m_tab.GetItemCount();
    if (HDC hdc = ::GetDC(m_tab.GetSafeHwnd()))
    {
        HFONT hFont = reinterpret_cast<HFONT>(::SendMessageW(m_tab.GetSafeHwnd(), WM_GETFONT, 0, 0));
        HGDIOBJ oldF = hFont ? ::SelectObject(hdc, hFont) : nullptr;
        for (int i = 0; i < tabCount; ++i)
        {
            wchar_t txt[256]{};
            TCITEMW tci{};
            tci.mask = TCIF_TEXT;
            tci.pszText = txt;
            tci.cchTextMax = _countof(txt);
            if (m_tab.GetItem(i, &tci))
            {
                RECT rcM{};
                ::DrawTextW(hdc, txt, -1, &rcM, DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX);
                tabsNeedW += (rcM.right - rcM.left) + S(38);
            }
        }
        if (oldF) ::SelectObject(hdc, oldF);
        ::ReleaseDC(m_tab.GetSafeHwnd(), hdc);
    }
    int tabOuterMinW = tabsNeedW + S(32) + frameW;

    // Measure minimum width needed for General -> Other Options single 5-button row
    int otherOptsMinW = m_tab3_dlg.GetMinOtherOptionsWidth() + S(52) + frameW;

    int minW = (std::max)({ S(840), tabOuterMinW, otherOptsMinW });
    int minH = S(800);

    // Clamp minimum size to 95% of current monitor work area
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    HMONITOR hMon = ::MonitorFromWindow(m_hWnd, MONITOR_DEFAULTTONEAREST);
    if (::GetMonitorInfoW(hMon, &mi))
    {
        int workW = mi.rcWork.right - mi.rcWork.left;
        int workH = mi.rcWork.bottom - mi.rcWork.top;
        if (workW > 0) minW = (std::min)(minW, workW * 95 / 100);
        if (workH > 0) minH = (std::min)(minH, workH * 95 / 100);
    }

    SetMinSize(::MulDiv(minW, 96, dpi), ::MulDiv(minH, 96, dpi));

    if (force_expand_to_min && !IsZoomed() && !IsIconic() && (rcWnd.Width() < minW || rcWnd.Height() < minH))
    {
        int newW = (std::max)(rcWnd.Width(), minW);
        int newH = (std::max)(rcWnd.Height(), minH);
        int newX = rcWnd.left;
        int newY = rcWnd.top;
        if (mi.cbSize == sizeof(mi) && mi.rcWork.right > mi.rcWork.left && mi.rcWork.bottom > mi.rcWork.top)
        {
            if (newX + newW > mi.rcWork.right)
                newX = mi.rcWork.left + (mi.rcWork.right - mi.rcWork.left - newW) / 2;
            if (newY + newH > mi.rcWork.bottom)
                newY = mi.rcWork.top + (mi.rcWork.bottom - mi.rcWork.top - newH) / 2;
            if (newX < mi.rcWork.left) newX = mi.rcWork.left;
            if (newY < mi.rcWork.top) newY = mi.rcWork.top;
        }
        SetWindowPos(nullptr, newX, newY, newW, newH, SWP_NOZORDER | SWP_NOACTIVATE);
        m_window_size.cx = newW;
        m_window_size.cy = newH;
        m_tab.AdjustTabWindowSize();
        CRect rcNewClient{};
        GetClientRect(&rcNewClient);
        PositionFooterControls(rcNewClient.Width(), rcNewClient.Height());
        for (size_t i = 0; i < m_tab_vect.size(); i++)
        {
            UpdateTabLayout(i);
            if (i < 4) m_tab_dirty[i] = false;
        }
    }
}

void COptionsDlg::UpdateTabLayout(size_t i)
{
    if (i >= m_tab_vect.size())
        return;
    if (i == 0 && !m_tab_height.empty())
        m_tab_height[0] = m_tab3_dlg.GetDesiredHeight();
    if (i == 1 && m_tab_height.size() >= 2)
        m_tab_height[1] = m_tab2_dlg.GetDesiredHeight();
    if (i == 2 && m_tab_height.size() >= 3)
        m_tab_height[2] = m_tab1_dlg.GetDesiredHeight();
    if (i == 3 && m_tab_height.size() >= 4)
        m_tab_height[3] = m_tab4_dlg.GetDesiredHeight(m_tab.m_tab_rect.Width());
    m_tab_vect[i]->SetScrollbarInfo(m_tab.m_tab_rect.Height(), m_tab_height[i]);
}

void COptionsDlg::PositionFooterControls(int cx, int cy)
{
    CWnd* pOk = GetDlgItem(IDOK);
    CWnd* pTab = GetDlgItem(IDC_TAB1);
    if (!pOk || !pTab || cx <= 0 || cy <= 0)
        return;

    CRect rcTab = GetControlRect(pTab);
    int btnW = theApp.DPI(86);
    int btnH = theApp.DPI(24);
    int bottomPad = theApp.DPI(6);
    int padR = cx - rcTab.right;
    if (padR < theApp.DPI(10)) padR = theApp.DPI(10);
    int btnX = cx - padR - btnW;
    int btnY = cy - bottomPad - btnH;
    int maxTabBottom = btnY - theApp.DPI(6);
    if (rcTab.bottom > maxTabBottom && maxTabBottom > rcTab.top + theApp.DPI(80))
    {
        pTab->SetWindowPos(nullptr, 0, 0, rcTab.Width(), maxTabBottom - rcTab.top, SWP_NOZORDER | SWP_NOMOVE | SWP_NOACTIVATE);
        rcTab.bottom = maxTabBottom;
    }

    pOk->SetWindowPos(nullptr, btnX, btnY, btnW, btnH, SWP_NOZORDER | SWP_NOACTIVATE);

    if (m_auto_save_status.GetSafeHwnd())
    {
        int statusW = btnX - rcTab.left - theApp.DPI(12);
        if (statusW < 40) statusW = 40;
        m_auto_save_status.SetWindowPos(nullptr, rcTab.left, btnY, statusW, btnH, SWP_NOZORDER | SWP_NOACTIVATE);
    }
}

void COptionsDlg::SnapshotSavedData()
{
    m_last_main_data = m_tab1_dlg.m_data;
    m_last_taskbar_data = m_tab2_dlg.m_data;
    m_last_general_data = m_tab3_dlg.m_data;
}

bool COptionsDlg::HasSettingsChanged() const
{
    return !MainDataEqual(m_tab1_dlg.m_data, m_last_main_data)
        || !TaskbarDataEqual(m_tab2_dlg.m_data, m_last_taskbar_data)
        || !GeneralDataEqual(m_tab3_dlg.m_data, m_last_general_data);
}

void COptionsDlg::DisableAutoSaveForReset()
{
    m_auto_save_ready = false;
    KillTimer(TIMER_AUTO_SAVE);
}

void COptionsDlg::AutoSaveIfChanged(bool force_apply)
{
    if (!m_auto_save_ready || m_in_auto_save)
        return;
    m_in_auto_save = true;

    m_tab1_dlg.SyncFromControlsSilent();
    m_tab2_dlg.SyncFromControlsSilent();
    m_tab3_dlg.SyncFromControlsSilent();

    if (force_apply || HasSettingsChanged())
    {
        m_tab2_dlg.SaveColorSettingToDefaultStyle();
        if (theApp.m_pMainWnd && ::IsWindow(theApp.m_pMainWnd->GetSafeHwnd()))
            ::SendMessage(theApp.m_pMainWnd->GetSafeHwnd(), WM_SETTINGS_APPLIED, (WPARAM)this, 0);
        for (size_t i = 0; i < m_tab_vect.size(); i++)
            m_tab_vect[i]->OnSettingsApplied();
        SnapshotSavedData();
        if (m_auto_save_status.GetSafeHwnd())
        {
            m_auto_save_status.SetWindowTextW(CCommon::LoadText(IDS_AUTO_SAVED_TIP));
            m_auto_save_status.ShowWindow(SW_SHOW);
            m_auto_save_status.Invalidate(TRUE);
            SetTimer(TIMER_AUTO_SAVE_HIDE, 5000, nullptr);
        }
    }

    m_in_auto_save = false;
}

void COptionsDlg::RefreshAllLanguages()
{
    // Update Options window caption, OK button, and green status label without disturbing sibling tabs
    SetWindowTextW(theApp.m_str_table.LoadText(L"TXT_TITLE_OPTION").c_str());
    if (CWnd* pOk = GetDlgItem(IDOK))
    {
        pOk->SetWindowTextW(theApp.m_str_table.LoadText(TXT_OK).c_str());
        pOk->Invalidate(FALSE);
    }
    if (m_auto_save_status.GetSafeHwnd() && m_auto_save_status.IsWindowVisible())
    {
        m_auto_save_status.SetWindowTextW(CCommon::LoadText(IDS_AUTO_SAVED_TIP));
        m_auto_save_status.Invalidate(TRUE);
    }

    // Update tab titles in real time (double-buffered dark tab control = zero flicker)
    const CString tab_labels[4] = {
        CCommon::LoadText(IDS_GENERAL_SETTINGS),
        CCommon::LoadText(IDS_TASKBAR_WINDOW_SETTINGS),
        CCommon::LoadText(IDS_MAIN_WINDOW_SETTINGS),
        GetAboutTabTitle()
    };
    for (int i = 0; i < 4 && i < m_tab.GetItemCount(); ++i)
    {
        TCITEMW tci{};
        tci.mask = TCIF_TEXT;
        tci.pszText = const_cast<LPWSTR>(tab_labels[i].GetString());
        m_tab.SetItem(i, &tci);
    }
    m_tab.Invalidate(FALSE);

    // Refresh combos first, then layout/texts on each tab (only the visible tab repaints!)
    m_tab1_dlg.RefreshComboTexts();
    m_tab2_dlg.RefreshComboTexts();
    m_tab3_dlg.RefreshComboTexts();

    int cur_tab = m_tab.GetCurSel();
    for (int i = 0; i < static_cast<int>(m_tab_vect.size()); ++i)
    {
        CTabDlg* pTab = m_tab_vect[i];
        if (pTab && ::IsWindow(pTab->GetSafeHwnd()))
        {
            pTab->RefreshLanguage();
        }
    }

    // Sync refreshed floating-window and taskbar display labels/font into tab snapshots
    m_tab1_dlg.m_data.disp_str = theApp.m_main_wnd_data.disp_str;
    m_tab1_dlg.m_data.font.name = theApp.m_main_wnd_data.font.name;
    m_tab1_dlg.SetDlgItemText(IDC_FONT_NAME_EDIT, m_tab1_dlg.m_data.font.name);
    m_tab2_dlg.m_data.disp_str = theApp.m_taskbar_data.disp_str;
    EnsureAdequateWindowSize(true);
    if (!m_tab_height.empty() && !m_tab_vect.empty())
    {
        m_tab_height[0] = m_tab3_dlg.GetDesiredHeight();
        m_tab_vect[0]->SetScrollbarInfo(m_tab.m_tab_rect.Height(), m_tab_height[0]);
        if (m_tab_height.size() >= 2 && m_tab_vect.size() >= 2)
        {
            m_tab_height[1] = m_tab2_dlg.GetDesiredHeight();
            m_tab_vect[1]->SetScrollbarInfo(m_tab.m_tab_rect.Height(), m_tab_height[1]);
        }
        if (m_tab_height.size() >= 3 && m_tab_vect.size() >= 3)
        {
            m_tab_height[2] = m_tab1_dlg.GetDesiredHeight();
            m_tab_vect[2]->SetScrollbarInfo(m_tab.m_tab_rect.Height(), m_tab_height[2]);
        }
    }
    SnapshotSavedData();

    // Clean single repaint of the active tab only (already repainted inside TabDlg::RefreshLanguage)
    if (cur_tab >= 0 && cur_tab < static_cast<int>(m_tab_vect.size()))
    {
        CTabDlg* pActive = m_tab_vect[cur_tab];
        if (pActive && ::IsWindow(pActive->GetSafeHwnd()))
            pActive->UpdateWindow();
    }
}

LRESULT COptionsDlg::OnRefreshLangLive(WPARAM, LPARAM)
{
    RefreshAllLanguages();
    return 0;
}

BOOL COptionsDlg::PreTranslateMessage(MSG* pMsg)
{
    if (pMsg->message == WM_KEYDOWN && (pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE)
        && (pMsg->hwnd == m_hWnd || ::IsChild(m_hWnd, pMsg->hwnd)))
    {
        // Let Enter/Esc commit or cancel an open ComboBox dropdown cleanly without closing Options
        auto isDroppedCombo = [](HWND h) -> bool {
            if (!h || !::IsWindow(h)) return false;
            wchar_t cls[32]{};
            ::GetClassNameW(h, cls, 32);
            if (_wcsicmp(cls, L"ComboBox") == 0)
                return ::SendMessageW(h, CB_GETDROPPEDSTATE, 0, 0) != FALSE;
            if (_wcsicmp(cls, L"ComboLBox") == 0)
                return true;
            return false;
        };
        HWND hFocus = ::GetFocus();
        if (isDroppedCombo(pMsg->hwnd) || isDroppedCombo(hFocus))
        {
            ::TranslateMessage(pMsg);
            ::DispatchMessageW(pMsg);
            return TRUE;
        }
        if (pMsg->wParam == VK_RETURN)
        {
            // Only Esc and Alt+F4 close Options; Enter toggles checkboxes/radios or clicks focused non-OK/Cancel buttons.
            if (hFocus)
            {
                wchar_t cls[32]{};
                ::GetClassNameW(hFocus, cls, 32);
                if (_wcsicmp(cls, L"Button") == 0)
                {
                    DWORD btype = static_cast<DWORD>(::GetWindowLongPtrW(hFocus, GWL_STYLE)) & BS_TYPEMASK;
                    int ctrlId = ::GetDlgCtrlID(hFocus);
                    if (btype == BS_CHECKBOX || btype == BS_AUTOCHECKBOX || btype == BS_3STATE || btype == BS_AUTO3STATE
                        || btype == BS_RADIOBUTTON || btype == BS_AUTORADIOBUTTON
                        || ((btype == BS_PUSHBUTTON || btype == BS_DEFPUSHBUTTON) && ctrlId != IDOK && ctrlId != IDCANCEL))
                    {
                        ::SendMessageW(hFocus, BM_CLICK, 0, 0);
                        return TRUE;
                    }
                }
            }
            return TRUE;
        }
    }
    return CBaseDialog::PreTranslateMessage(pMsg);
}

void COptionsDlg::AutoFitAboutTabHeight(bool entering_about)
{
    if (!::IsWindow(m_hWnd) || !::IsWindow(m_tab.GetSafeHwnd()) || IsZoomed() || IsIconic())
        return;

    CRect rcWnd{};
    GetWindowRect(&rcWnd);
    if (rcWnd.Height() <= 0)
        return;

    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    HMONITOR hMon = ::MonitorFromWindow(m_hWnd, MONITOR_DEFAULTTONEAREST);
    bool hasMon = (::GetMonitorInfoW(hMon, &mi) != FALSE);

    if (entering_about)
    {
        int curTabH = m_tab.m_tab_rect.Height();
        int desiredAboutH = m_tab4_dlg.GetDesiredHeight(m_tab.m_tab_rect.Width());
        int neededExtra = desiredAboutH - curTabH + theApp.DPI(4);
        if (neededExtra > 0)
        {
            if (!m_about_auto_expanded)
                m_pre_about_wnd_h = rcWnd.Height();
            int newH = rcWnd.Height() + neededExtra;
            int newY = rcWnd.top;
            if (hasMon && mi.rcWork.bottom > mi.rcWork.top)
            {
                int maxWorkH = mi.rcWork.bottom - mi.rcWork.top - theApp.DPI(8);
                if (maxWorkH > 0 && newH > maxWorkH)
                    newH = maxWorkH;
                if (newY + newH > mi.rcWork.bottom)
                    newY = mi.rcWork.bottom - newH;
                if (newY < mi.rcWork.top)
                    newY = mi.rcWork.top;
            }
            if (newH > rcWnd.Height() || newY != rcWnd.top)
            {
                const int savedCfgH = m_window_size.cy;
                m_about_auto_expanded = true;
                SetWindowPos(nullptr, rcWnd.left, newY, rcWnd.Width(), newH, SWP_NOZORDER | SWP_NOACTIVATE);
                m_window_size.cy = savedCfgH; // Preserve user's saved default height for non-About tabs
                m_tab.AdjustTabWindowSize();
                CRect rcC{};
                GetClientRect(&rcC);
                PositionFooterControls(rcC.Width(), rcC.Height());
                UpdateTabLayout(3);
                m_tab_dirty[3] = false;
            }
        }
    }
    else if (m_about_auto_expanded)
    {
        m_about_auto_expanded = false;
        if (m_pre_about_wnd_h > 0)
        {
            int restoreH = m_pre_about_wnd_h;
            m_pre_about_wnd_h = 0;
            int newY = rcWnd.top;
            if (hasMon && mi.rcWork.bottom > mi.rcWork.top && newY + restoreH > mi.rcWork.bottom)
                newY = (std::max)(mi.rcWork.top, mi.rcWork.bottom - restoreH);
            SetWindowPos(nullptr, rcWnd.left, newY, rcWnd.Width(), restoreH, SWP_NOZORDER | SWP_NOACTIVATE);
            m_window_size.cy = restoreH;
            m_tab.AdjustTabWindowSize();
            CRect rcC{};
            GetClientRect(&rcC);
            PositionFooterControls(rcC.Width(), rcC.Height());
        }
    }
}

void COptionsDlg::OnExitSizeMove()
{
    CBaseDialog::OnExitSizeMove();
    if (!IsZoomed() && !IsIconic())
    {
        // Manual drag-resize overrides any temporary About auto-expand state
        m_about_auto_expanded = false;
        m_pre_about_wnd_h = 0;
        for (size_t i = 0; i < m_tab_vect.size() && i < 4; ++i)
        {
            if (m_tab_dirty[i])
            {
                m_tab_dirty[i] = false;
                m_tab_vect[i]->SetWindowPos(nullptr, m_tab.m_tab_rect.left, m_tab.m_tab_rect.top, m_tab.m_tab_rect.Width(), m_tab.m_tab_rect.Height(), SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOREDRAW);
                UpdateTabLayout(i);
            }
        }
        CRect rect;
        GetWindowRect(&rect);
        if (rect.Width() > 0 && rect.Height() > 0)
        {
            m_window_size.cx = rect.Width();
            m_window_size.cy = rect.Height();
            SaveConfig();
        }
    }
}

void COptionsDlg::OnOK()
{
    AutoSaveIfChanged(false);
    CBaseDialog::OnOK();
}


void COptionsDlg::OnSize(UINT nType, int cx, int cy)
{
    CBaseDialog::OnSize(nType, cx, cy);

    if (nType != SIZE_MINIMIZED)
    {
        PositionFooterControls(cx, cy);
        if (::IsWindow(m_tab.GetSafeHwnd()))
            m_tab.AdjustTabWindowSize();
        int cur = m_tab.GetCurSel();
        for (size_t i = 0; i < m_tab_vect.size(); i++)
        {
            if (static_cast<int>(i) == cur)
            {
                UpdateTabLayout(i);
                if (i < 4) m_tab_dirty[i] = false;
            }
            else if (i < 4)
            {
                m_tab_dirty[i] = true;
            }
        }
    }
}


void COptionsDlg::OnCancel()
{
    // All changes are auto-saved; closing via X/Esc keeps saved settings instantly when unchanged
    AutoSaveIfChanged(false);
    CBaseDialog::OnCancel();
}

void COptionsDlg::OnClose()
{
    // Title-bar X saves any pending changes; either minimizes to system tray (default) or exits the app
    AutoSaveIfChanged(false);
    if (theApp.m_general_data.close_button_exits_app)
    {
        if (theApp.m_pMainWnd && ::IsWindow(theApp.m_pMainWnd->GetSafeHwnd()))
            theApp.m_pMainWnd->PostMessage(WM_CLOSE, 0, 0);
    }
    if (m_is_modeless)
        DestroyWindow();
    else
        CBaseDialog::OnClose();
}


void COptionsDlg::OnBnClickedApplyButton()
{
    AutoSaveIfChanged(true);
}

void COptionsDlg::OnTimer(UINT_PTR nIDEvent)
{
    if (nIDEvent == TIMER_AUTO_SAVE)
    {
        AutoSaveIfChanged(false);
    }
    else if (nIDEvent == TIMER_AUTO_SAVE_HIDE)
    {
        KillTimer(TIMER_AUTO_SAVE_HIDE);
        if (m_auto_save_status.GetSafeHwnd())
        {
            m_auto_save_status.SetWindowTextW(L"");
            m_auto_save_status.ShowWindow(SW_HIDE);
        }
    }
    CBaseDialog::OnTimer(nIDEvent);
}

void COptionsDlg::OnDestroy()
{
    KillTimer(TIMER_AUTO_SAVE);
    KillTimer(TIMER_AUTO_SAVE_HIDE);
    CBaseDialog::OnDestroy();
}

HBRUSH COptionsDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
    if (pWnd && pWnd->GetSafeHwnd() == m_auto_save_status.GetSafeHwnd())
    {
        pDC->SetTextColor(AUTO_SAVE_GREEN);
        pDC->SetBkColor(DarkMode::BG_COLOR);
        pDC->SetBkMode(OPAQUE);
        return DarkMode::GetBgBrush();
    }
    return CBaseDialog::OnCtlColor(pDC, pWnd, nCtlColor);
}
