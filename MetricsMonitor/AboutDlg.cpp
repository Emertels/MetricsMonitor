#include "stdafx.h"
#include "MetricsMonitor.h"
#include "AboutDlg.h"
#include "DarkModeHelper.h"
#include "LocalizedExtras.h"
#include "MessageDlg.h"
#include "DrawCommon.h"

namespace
{
    struct AboutSocialPill { const wchar_t* label; const wchar_t* url; };
    constexpr AboutSocialPill kAboutSocialPills[4] = {
        { L"GitHub",  L"https://github.com/Emertels" },
        { L"YouTube", L"https://www.youtube.com/@emersonteles2379" },
        { L"Discord", L"https://emertels.github.io/discord" },
        { L"Ko-fi",   L"https://ko-fi.com/emertels" },
    };

    void DrawAboutPillIcon(Gdiplus::Graphics& g, int index, Gdiplus::REAL cx, Gdiplus::REAL cy, Gdiplus::REAL sz)
    {
        Gdiplus::Color accent(255, 96, 205, 255);
        Gdiplus::Pen pen(accent, (std::max)(1.3f, sz * 0.10f));
        pen.SetLineJoin(Gdiplus::LineJoinRound);
        pen.SetStartCap(Gdiplus::LineCapRound);
        pen.SetEndCap(Gdiplus::LineCapRound);
        Gdiplus::SolidBrush fill(accent);
        Gdiplus::SolidBrush hole(Gdiplus::Color(255, 38, 43, 52));
        Gdiplus::REAL r = sz * 0.44f;

        if (index == 0)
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
        else if (index == 1)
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
        else if (index == 2)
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
        else
        {
            Gdiplus::RectF cup(cx - r * 0.90f, cy - r * 0.58f, r * 1.48f, r * 1.18f);
            g.DrawRectangle(&pen, cup.X, cup.Y, cup.Width, cup.Height);
            g.DrawArc(&pen, cup.GetRight() - r * 0.10f, cup.Y + r * 0.14f, r * 0.56f, r * 0.68f, -90.0f, 180.0f);
            g.DrawLine(&pen, cx - r * 1.00f, cup.GetBottom() + r * 0.24f, cx + r * 0.72f, cup.GetBottom() + r * 0.24f);
            g.FillEllipse(&fill, cx - r * 0.34f, cy - r * 0.18f, r * 0.36f, r * 0.36f);
        }
    }
}

BEGIN_MESSAGE_MAP(CAboutDlg, CBaseDialog)
    //ON_STN_CLICKED(IDC_STATIC_DONATE, &CAboutDlg::OnStnClickedStaticDonate)
    ON_MESSAGE(WM_LINK_CLICKED, &CAboutDlg::OnLinkClicked)
    ON_WM_PAINT()
    ON_WM_ERASEBKGND()
    ON_WM_CTLCOLOR()
    ON_WM_MOUSEMOVE()
    ON_WM_MOUSELEAVE()
    ON_WM_LBUTTONUP()
    ON_WM_SETCURSOR()
END_MESSAGE_MAP()

CAboutDlg::CAboutDlg() : CBaseDialog(IDD_ABOUTBOX)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
    CBaseDialog::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_STATIC_ACKNOWLEDGEMENT, m_acknowledgement);
    DDX_Control(pDX, IDC_STATIC_GITHUB, m_github);
    DDX_Control(pDX, IDC_TRANSLATOR_STATIC, m_translator_static);
    DDX_Control(pDX, IDC_STATIC_LICENSE, m_license);
    DDX_Control(pDX, IDC_OPENHARDWAREMONITOR_LINK, m_openhardwaremonitor_link);
    DDX_Control(pDX, IDC_TINYXML2_LINK, m_tinyxml2_link);
}

CString CAboutDlg::GetDonateList()
{
    return CCommon::GetTextResource(IDR_ACKNOWLEDGEMENT_TEXT, 2);
}

CString CAboutDlg::GetDialogName() const
{
    return _T("AboutDlg");
}

bool CAboutDlg::InitializeControls()
{
    RepositionTextBasedControls({
        { CtrlTextInfo::L4, IDC_STATIC_GITHUB },
        { CtrlTextInfo::L4, IDC_STATIC_LICENSE }
        });
    return true;
}

CRect CAboutDlg::CalculatePicRect()
{
    CRect rect;
    GetClientRect(rect);
    CRect rc_pic = rect;
    ::GetWindowRect(GetDlgItem(IDC_STATIC_VERSION)->GetSafeHwnd(), rect);
    ScreenToClient(rect);
    rc_pic.bottom = rect.top - theApp.DPI(6);
    if (rc_pic.Height() <= 0)
        rc_pic.bottom = rc_pic.top + theApp.DPI(50);
    return rc_pic;
}

BOOL CAboutDlg::OnInitDialog()
{
    CBaseDialog::OnInitDialog();

    // TODO:  Add extra initialization here
    SetRememberDlgSize(false);

    m_github.SetURL(_T("https://github.com/Emertels/MetricsMonitor"));
    m_acknowledgement.SetLinkIsURL(false);
    m_license.SetLinkIsURL(false);

    m_openhardwaremonitor_link.SetURL(_T("https://github.com/LibreHardwareMonitor/LibreHardwareMonitor"));
    m_tinyxml2_link.SetURL(_T("https://github.com/leethomason/tinyxml2"));
    m_openhardwaremonitor_link.SetBackgroundColor(DarkMode::BG_COLOR);
    m_tinyxml2_link.SetBackgroundColor(DarkMode::BG_COLOR);
    m_acknowledgement.SetBackgroundColor(DarkMode::BG_COLOR);
    m_github.SetBackgroundColor(DarkMode::BG_COLOR);
    m_license.SetBackgroundColor(DarkMode::BG_COLOR);

    //Set version info
    CString version_info;
    GetDlgItemText(IDC_STATIC_VERSION, version_info);
    CString str_lite;
#ifdef WITHOUT_TEMPERATURE
    str_lite = CCommon::LoadText(_T(" ("), IDS_WITHOUT_TEMPERATURE, _T(")"));
#endif
    version_info = CCommon::StringFormat(version_info, { str_lite, VERSION });

#ifdef COMPILE_FOR_WINXP
    version_info += _T(" (For WinXP)");
#endif // COMPILE_FOR_WINXP

#ifdef _M_ARM64EC
    version_info += _T(" (Arm64EC)");
#elif _M_X64
    version_info += _T(" (x64)");
#endif

#ifdef _DEBUG
    version_info += _T(" (Debug)");
#endif

    SetDlgItemText(IDC_STATIC_VERSION, version_info);

    //Set last compile date
    CString temp_str;
    GetDlgItemText(IDC_STATIC_COPYRIGHT, temp_str);
    CString str_compile_time = CCommon::GetLastCompileTime();
    temp_str = CCommon::StringFormat(temp_str, { COPYRITE_YEAR, str_compile_time });
    SetDlgItemText(IDC_STATIC_COPYRIGHT, temp_str);

    m_tool_tip.Create(this, TTS_ALWAYSTIP | TTS_NOPREFIX);
    DarkMode::ApplyToTooltip(m_tool_tip.GetSafeHwnd());
    m_tool_tip.AddTool(&m_github, CCommon::LoadText(IDS_GOTO_GITHUB, _T("\r\nhttps://github.com/Emertels/MetricsMonitor")));
    m_tool_tip.AddTool(&m_openhardwaremonitor_link, m_openhardwaremonitor_link.GetURL());
    m_tool_tip.AddTool(&m_tinyxml2_link, m_tinyxml2_link.GetURL());

    m_tool_tip.SetDelayTime(300);   //Set delay
    m_tool_tip.SetMaxTipWidth(theApp.DPI(320));

    // Show curator credit highlight in place of translator static (same clean position right under compile date)
    CString curator = LocalizedExtras::GetCuratorCredit(false);
    m_translator_static.SetWindowTextW(curator);
    m_translator_static.SetTextColor(DarkMode::ACCENT_COLOR);
    m_translator_static.SetBackgroundColor(DarkMode::BG_COLOR);
    m_translator_static.SetLinkIsURL(false);
    m_translator_static.EnableWindow(FALSE);
    m_acknowledgement.ShowWindow(SW_HIDE);
    m_acknowledgement.EnableWindow(FALSE);

    // Move curator credit smoothly right under compile date and keep third-party links tidy
    CRect rc_compile, rc_trans;
    if (CWnd* pCompile = GetDlgItem(IDC_STATIC_COPYRIGHT))
    {
        pCompile->GetWindowRect(&rc_compile);
        ScreenToClient(&rc_compile);
        m_translator_static.GetWindowRect(&rc_trans);
        ScreenToClient(&rc_trans);
        int targetY = rc_compile.bottom + theApp.DPI(2);
        if (rc_trans.top > targetY)
            m_translator_static.SetWindowPos(nullptr, rc_trans.left, targetY, rc_trans.Width(), rc_trans.Height(), SWP_NOZORDER | SWP_NOACTIVATE);
    }

    //Load image
    m_about_pic.LoadBitmap(IDB_ABOUT_BACKGROUND_HD);

    // Add divider lines + unified social pills (GitHub, YouTube, Discord, Ko-fi) below third-party libs
    LayoutExtraFooter();

    return TRUE;  // return TRUE unless you set the focus to a control
                  // Exception: OCX property pages should return FALSE
}

BOOL CAboutDlg::PreTranslateMessage(MSG* pMsg)
{
    // TODO: Add specialized code here and/or call the base class
    if (pMsg->message == WM_MOUSEMOVE)
        m_tool_tip.RelayEvent(pMsg);

    return CBaseDialog::PreTranslateMessage(pMsg);
}

//void CAboutDlg::OnStnClickedStaticDonate()
//{
//  CDonateDlg donateDlg;
//  donateDlg.DoModal();
//}

afx_msg LRESULT CAboutDlg::OnLinkClicked(WPARAM wParam, LPARAM lParam)
{
    CWnd* pCtrl = (CWnd*)wParam;
    if (pCtrl == &m_acknowledgement)
    {
        CString strContent = GetDonateList();
        //strContent += _T("\r\n");
        //strContent += CCommon::LoadText(IDS_ACKNOWLEDGEMENT_EXPLAIN);
        CMessageDlg dlg(this);
        dlg.SetDialogName(_T("AcknowledgeDlg"));
        dlg.SetWindowTitle(CCommon::LoadText(IDS_TITLE_ACKNOWLEDGEMENT));
        //dlg.SetInfoText(CCommon::LoadText(IDS_THANKS_DONORS));
        dlg.SetMessageText(strContent);
        dlg.DoModal();
    }
    else if (pCtrl == &m_license)
    {
        DarkMode::OpenLicenseWindow(
            CCommon::LoadText(IDS_LICENSE),
            CCommon::LoadText(IDS_LICENSE_EXPLAIN),
            CCommon::GetTextResource(IDR_LICENSE, 1),
            theApp.m_str_table.LoadText(TXT_OK).c_str());
    }

    return 0;
}

int CAboutDlg::HitTestPill(CPoint pt) const
{
    for (int i = 0; i < 4; ++i)
    {
        if (m_pill_rects[i].PtInRect(pt))
            return i;
    }
    return -1;
}

void CAboutDlg::LayoutExtraFooter()
{
    CRect rcClient{}, rcLhm{}, rcTiny{}, rcOk{};
    GetClientRect(&rcClient);
    m_openhardwaremonitor_link.GetWindowRect(&rcLhm); ScreenToClient(&rcLhm);
    m_tinyxml2_link.GetWindowRect(&rcTiny); ScreenToClient(&rcTiny);
    CWnd* pOk = GetDlgItem(IDOK);
    if (!pOk)
        return;
    pOk->GetWindowRect(&rcOk); ScreenToClient(&rcOk);

    int dpi = static_cast<int>(::GetDpiForWindow(m_hWnd));
    if (dpi <= 0) dpi = 96;
    auto S = [dpi](int v) { return ::MulDiv(v, dpi, 96); };

    int padX = (std::max)(static_cast<int>(rcLhm.left), S(14));
    HFONT hF = static_cast<HFONT>(GetFont() ? GetFont()->GetSafeHandle() : nullptr);

    // Measure 4 social pills (same order as Sobre tab: GitHub, YouTube, Discord, Ko-fi)
    int pillH = S(28);
    int pillGap = S(8);
    int pillWidths[4]{};
    int totalPillsW = pillGap * 3;
    if (HDC hdc = ::GetDC(m_hWnd))
    {
        HGDIOBJ oldF = hF ? ::SelectObject(hdc, hF) : nullptr;
        for (int i = 0; i < 4; ++i)
        {
            RECT rcM{};
            ::DrawTextW(hdc, kAboutSocialPills[i].label, -1, &rcM, DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX);
            pillWidths[i] = (rcM.right - rcM.left) + S(40);
            totalPillsW += pillWidths[i];
        }
        if (oldF) ::SelectObject(hdc, oldF);
        ::ReleaseDC(m_hWnd, hdc);
    }

    int targetClientW = (std::max)(rcClient.Width(), totalPillsW + padX * 2);

    // Divider 1 right below LibreHardwareMonitor / TinyXML2
    int thirdBottom = (std::max)(static_cast<int>(rcLhm.bottom), static_cast<int>(rcTiny.bottom));
    m_div1_y = thirdBottom + S(12);

    // GitHub & License cleanly side-by-side below divider 1
    int linksY = m_div1_y + S(11);
    int linkH = S(20);
    m_github.SetWindowPos(nullptr, padX, linksY, S(86), linkH, SWP_NOZORDER | SWP_NOACTIVATE);
    m_license.SetWindowPos(nullptr, padX + S(104), linksY, S(130), linkH, SWP_NOZORDER | SWP_NOACTIVATE);

    // Divider 2 below GitHub / License
    m_div2_y = linksY + linkH + S(10);

    // Pill row below divider 2
    int pillsY = m_div2_y + S(12);
    int px = padX;
    for (int i = 0; i < 4; ++i)
    {
        m_pill_rects[i] = CRect(px, pillsY, px + pillWidths[i], pillsY + pillH);
        px += pillWidths[i] + pillGap;
    }

    // Hide OK button and end window cleanly right below the social pills (normal X close button only)
    pOk->ShowWindow(SW_HIDE);
    pOk->EnableWindow(FALSE);
    int targetClientH = pillsY + pillH + S(16);

    // Resize outer window symmetrically to exact client size
    CRect rcWin{};
    GetWindowRect(&rcWin);
    int ncW = rcWin.Width() - rcClient.Width();
    int ncH = rcWin.Height() - rcClient.Height();
    SetWindowPos(nullptr, 0, 0, targetClientW + ncW, targetClientH + ncH, SWP_NOZORDER | SWP_NOMOVE | SWP_NOACTIVATE);
}

void CAboutDlg::OnPaint()
{
    CPaintDC dc(this);
    CRect rc_pic = CalculatePicRect();
    int dpi = static_cast<int>(::GetDpiForWindow(m_hWnd));
    if (dpi <= 0) dpi = 96;
    DarkMode::PaintDarkAboutBanner(dc.GetSafeHdc(), rc_pic, dpi);

    CRect rcClient{};
    GetClientRect(&rcClient);
    int padX = ::MulDiv(14, dpi, 96);
    if (m_pill_rects[0].left > 0) padX = m_pill_rects[0].left;
    int lineW = rcClient.Width() - padX * 2;
    if (lineW > 0)
    {
        if (m_div1_y > 0)
            dc.FillSolidRect(padX, m_div1_y, lineW, ::MulDiv(1, dpi, 96), DarkMode::BORDER_COLOR);
        if (m_div2_y > 0)
            dc.FillSolidRect(padX, m_div2_y, lineW, ::MulDiv(1, dpi, 96), DarkMode::BORDER_COLOR);
    }

    // Draw dark rounded social pill buttons matching Sobre tab
    Gdiplus::Graphics g(dc.GetSafeHdc());
    g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
    g.SetTextRenderingHint(Gdiplus::TextRenderingHintClearTypeGridFit);
    HFONT hF = static_cast<HFONT>(GetFont() ? GetFont()->GetSafeHandle() : nullptr);
    Gdiplus::REAL rad = static_cast<Gdiplus::REAL>(::MulDiv(6, dpi, 96));
    for (int i = 0; i < 4; ++i)
    {
        const CRect& rc = m_pill_rects[i];
        if (rc.IsRectEmpty())
            continue;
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

        Gdiplus::REAL iconSz = static_cast<Gdiplus::REAL>(::MulDiv(14, dpi, 96));
        DrawAboutPillIcon(g, i, rf.X + static_cast<Gdiplus::REAL>(::MulDiv(18, dpi, 96)), rf.Y + rf.Height * 0.5f, iconSz);

        dc.SetBkMode(TRANSPARENT);
        dc.SetTextColor(hot ? RGB(255, 255, 255) : DarkMode::TEXT_COLOR);
        HGDIOBJ oldF = hF ? ::SelectObject(dc.GetSafeHdc(), hF) : nullptr;
        CRect rcTxt = rc;
        rcTxt.left += ::MulDiv(30, dpi, 96);
        rcTxt.right -= ::MulDiv(6, dpi, 96);
        ::DrawTextW(dc.GetSafeHdc(), kAboutSocialPills[i].label, -1, &rcTxt, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
        if (oldF) ::SelectObject(dc.GetSafeHdc(), oldF);
    }
}

void CAboutDlg::OnMouseMove(UINT nFlags, CPoint point)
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
    CBaseDialog::OnMouseMove(nFlags, point);
}

void CAboutDlg::OnMouseLeave()
{
    if (m_hover_pill >= 0)
    {
        CRect rc = m_pill_rects[m_hover_pill];
        rc.InflateRect(2, 2);
        m_hover_pill = -1;
        InvalidateRect(&rc, FALSE);
    }
    CBaseDialog::OnMouseLeave();
}

void CAboutDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
    int hit = HitTestPill(point);
    if (hit >= 0)
    {
        DarkMode::OpenUrlAsync(kAboutSocialPills[hit].url);
        return;
    }
    CBaseDialog::OnLButtonUp(nFlags, point);
}

BOOL CAboutDlg::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message)
{
    CPoint pt;
    if (::GetCursorPos(&pt))
    {
        ScreenToClient(&pt);
        if (HitTestPill(pt) >= 0)
        {
            ::SetCursor(::LoadCursorW(nullptr, IDC_HAND));
            return TRUE;
        }
    }
    return CBaseDialog::OnSetCursor(pWnd, nHitTest, message);
}


BOOL CAboutDlg::OnEraseBkgnd(CDC* pDC)
{
    CRect draw_rect;
    GetClientRect(draw_rect);
    pDC->FillSolidRect(draw_rect, DarkMode::BG_COLOR);
    return TRUE;
}


HBRUSH CAboutDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
    HBRUSH hbr = CBaseDialog::OnCtlColor(pDC, pWnd, nCtlColor);

    // TODO:  Modify any characteristics of the DC here
    //Remove the gray background of the static control
    UINT ctrl_id = pWnd->GetDlgCtrlID();
    if (ctrl_id == IDC_STATIC_VERSION || ctrl_id == IDC_STATIC_COPYRIGHT || ctrl_id == IDC_STATIC)
    {
        pDC->SetTextColor(DarkMode::TEXT_COLOR);
        pDC->SetBkColor(DarkMode::BG_COLOR);
        pDC->SetBkMode(OPAQUE);
        return DarkMode::GetBgBrush();
    }

    // TODO:  Return a different brush if the default one is not desired
    return hbr;
}
