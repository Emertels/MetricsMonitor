#include "stdafx.h"
#include "BackupDlg.h"
#include "DarkModeHelper.h"
#include "LocalizedExtras.h"
#include "OptionsDlg.h"
#include "SkinManager.h"
#include "MetricsMonitorDlg.h"
#include "WidgetDisplayItemsDlg.h"
#include "UnifiedMetricsDlg.h"
#include "CMFCColorDialogEx.h"
#include "DarkFontDlg.h"
#include "SkinScheduleSettingDlg.h"
#include <algorithm>
#include <ctime>

namespace
{
    constexpr UINT IDC_BK_GRP_SCHED   = 0x7901;
    constexpr UINT IDC_BK_CHK_AUTO    = 0x7902;
    constexpr UINT IDC_BK_LBL_DAYS    = 0x7903;
    constexpr UINT IDC_BK_EDIT_DAYS   = 0x7904;
    constexpr UINT IDC_BK_LBL_TIME    = 0x7905;
    constexpr UINT IDC_BK_EDIT_HOUR   = 0x7906;
    constexpr UINT IDC_BK_LBL_COLON   = 0x7907;
    constexpr UINT IDC_BK_EDIT_MIN    = 0x7908;
    constexpr UINT IDC_BK_LBL_MAX     = 0x7909;
    constexpr UINT IDC_BK_EDIT_MAX    = 0x790A;
    constexpr UINT IDC_BK_GRP_SCOPE   = 0x790B;
    constexpr UINT IDC_BK_CHK_MAIN    = 0x790C;
    constexpr UINT IDC_BK_CHK_TASKBAR = 0x790D;
    constexpr UINT IDC_BK_CHK_GENERAL = 0x790E;
    constexpr UINT IDC_BK_CHK_HISTORY = 0x790F;
    constexpr UINT IDC_BK_LIST        = 0x7910;
    constexpr UINT IDC_BK_LBL_STATUS  = 0x7911;
    constexpr UINT IDC_BK_BTN_CREATE  = 0x7912;
    constexpr UINT IDC_BK_BTN_RESTORE = 0x7913;
    constexpr UINT IDC_BK_BTN_FOLDER  = 0x7914;
    constexpr UINT IDC_BK_BTN_DELETE  = 0x7915;
    constexpr UINT IDC_BK_LBL_SORT    = 0x7916;
    constexpr UINT IDC_BK_CMB_SORT    = 0x7917;
    constexpr UINT IDC_BK_BTN_MANUAL  = 0x7918;
    constexpr UINT_PTR TIMER_BK_WATCH = 0x7950;

    const wchar_t* GetManualBackupBtnLabel()
    {
        std::wstring bcp = LocalizedExtras::CurrentBcp47();
        if (bcp == L"pt-BR" || bcp == L"pt-PT") return L"Selecionar Backup Manual...";
        if (bcp.rfind(L"es", 0) == 0) return L"Seleccionar Copia Manual...";
        if (bcp.rfind(L"fr", 0) == 0) return L"S\u00E9lectionner Sauvegarde...";
        if (bcp.rfind(L"de", 0) == 0) return L"Sicherung ausw\u00E4hlen...";
        if (bcp.rfind(L"it", 0) == 0) return L"Seleziona Backup Manuale...";
        if (bcp.rfind(L"nl", 0) == 0) return L"Handmatige Back-up...";
        if (bcp.rfind(L"ru", 0) == 0) return L"\u0412\u044B\u0431\u0440\u0430\u0442\u044C \u0431\u044D\u043A\u0430\u043F...";
        if (bcp.rfind(L"uk", 0) == 0) return L"\u0412\u0438\u0431\u0440\u0430\u0442\u0438 \u0431\u0435\u043A\u0430\u043F...";
        if (bcp.rfind(L"pl", 0) == 0) return L"Wybierz kopi\u0119 r\u0119cznie...";
        if (bcp.rfind(L"tr", 0) == 0) return L"El ile Yedek Se\u00E7...";
        if (bcp.rfind(L"hu", 0) == 0) return L"K\u00E9zi ment\u00E9s...";
        if (bcp.rfind(L"sl", 0) == 0) return L"Ro\u010Dna varnostna kopija...";
        if (bcp.rfind(L"he", 0) == 0) return L"\u05D1\u05D7\u05E8 \u05D2\u05D9\u05D1\u05D5\u05D9 \u05D9\u05D3\u05E0\u05D9...";
        if (bcp.rfind(L"vi", 0) == 0) return L"Ch\u1ECDn b\u1EA3n sao l\u01B0u...";
        if (bcp == L"zh-CN") return L"\u624B\u52A8\u9009\u62E9\u5907\u4EFD...";
        if (bcp == L"zh-TW") return L"\u624B\u52D5\u9078\u64C7\u5099\u4EFD...";
        if (bcp.rfind(L"ja", 0) == 0) return L"\u624B\u52D5\u3067\u30D0\u30C3\u30AF\u30A2\u30C3\u30D7\u9078\u629E...";
        if (bcp.rfind(L"ko", 0) == 0) return L"\uBC31\uC5C5 \uC218\uB3D9 \uC120\uD0DD...";
        return L"Select Manual Backup...";
    }

    std::wstring FormatSizeKB(ULONGLONG bytes)
    {
        wchar_t buf[64]{};
        double kb = static_cast<double>(bytes) / 1024.0;
        if (kb < 10.0) swprintf_s(buf, L"%.1f KB", kb);
        else swprintf_s(buf, L"%.0f KB", kb);
        return buf;
    }

    int ReadClampedInt(CEdit& edit, int minV, int maxV, int fallback)
    {
        CString s;
        edit.GetWindowTextW(s);
        if (s.IsEmpty()) return fallback;
        int v = _wtoi(s);
        return (std::max)(minV, (std::min)(maxV, v));
    }
}

IMPLEMENT_DYNAMIC(CBackupManagerDlg, CBaseDialog)

CBackupManagerDlg::CBackupManagerDlg(CWnd* pParent)
    : CBaseDialog(static_cast<UINT>(0), pParent)
{
}

CBackupManagerDlg::~CBackupManagerDlg()
{
}

BEGIN_MESSAGE_MAP(CBackupManagerDlg, CBaseDialog)
    ON_WM_SIZE()
    ON_BN_CLICKED(IDC_BK_BTN_CREATE, &CBackupManagerDlg::OnBnClickedCreate)
    ON_BN_CLICKED(IDC_BK_BTN_RESTORE, &CBackupManagerDlg::OnBnClickedRestore)
    ON_BN_CLICKED(IDC_BK_BTN_MANUAL, &CBackupManagerDlg::OnBnClickedManualBackup)
    ON_BN_CLICKED(IDC_BK_BTN_FOLDER, &CBackupManagerDlg::OnBnClickedOpenFolder)
    ON_BN_CLICKED(IDC_BK_BTN_DELETE, &CBackupManagerDlg::OnBnClickedDelete)
    ON_BN_CLICKED(IDC_BK_CHK_AUTO, &CBackupManagerDlg::OnSettingsChanged)
    ON_BN_CLICKED(IDC_BK_CHK_MAIN, &CBackupManagerDlg::OnSettingsChanged)
    ON_BN_CLICKED(IDC_BK_CHK_TASKBAR, &CBackupManagerDlg::OnSettingsChanged)
    ON_BN_CLICKED(IDC_BK_CHK_GENERAL, &CBackupManagerDlg::OnSettingsChanged)
    ON_BN_CLICKED(IDC_BK_CHK_HISTORY, &CBackupManagerDlg::OnSettingsChanged)
    ON_EN_CHANGE(IDC_BK_EDIT_DAYS, &CBackupManagerDlg::OnSettingsChanged)
    ON_EN_CHANGE(IDC_BK_EDIT_HOUR, &CBackupManagerDlg::OnSettingsChanged)
    ON_EN_CHANGE(IDC_BK_EDIT_MIN, &CBackupManagerDlg::OnSettingsChanged)
    ON_EN_CHANGE(IDC_BK_EDIT_MAX, &CBackupManagerDlg::OnSettingsChanged)
    ON_CBN_SELCHANGE(IDC_BK_CMB_SORT, &CBackupManagerDlg::OnCbnSelchangeSort)
    ON_WM_GETMINMAXINFO()
    ON_NOTIFY(NM_CUSTOMDRAW, IDC_BK_LIST, &CBackupManagerDlg::OnListCustomDraw)
    ON_NOTIFY(LVN_ITEMCHANGED, IDC_BK_LIST, &CBackupManagerDlg::OnListItemChanged)
    ON_NOTIFY(NM_DBLCLK, IDC_BK_LIST, &CBackupManagerDlg::OnListDblClk)
    ON_NOTIFY(NM_RCLICK, IDC_BK_LIST, &CBackupManagerDlg::OnListRClick)
    ON_WM_TIMER()
    ON_WM_DESTROY()
END_MESSAGE_MAP()

void CBackupManagerDlg::OpenOrFocus()
{
    HWND existing = CBaseDialog::GetUniqueHandel(_T("BackupManagerDlg"));
    if (existing != NULL && ::IsWindow(existing))
    {
        ::ShowWindow(existing, SW_RESTORE);
        ::SetForegroundWindow(existing);
        return;
    }

    // Build minimal in-memory DLGTEMPLATE so zero .rc changes are needed
    struct DlgBuf
    {
        DLGTEMPLATE tmpl;
        WORD menu;
        WORD wndClass;
        WORD title;
        WORD pointSize;
        WCHAR fontName[16];
    } buf{};
    buf.tmpl.style = DS_SETFONT | DS_CENTER | WS_POPUP | WS_CAPTION | WS_SYSMENU | WS_THICKFRAME | WS_VISIBLE;
    buf.tmpl.dwExtendedStyle = 0;
    buf.tmpl.cdit = 0;
    buf.tmpl.x = 0;
    buf.tmpl.y = 0;
    buf.tmpl.cx = 360;
    buf.tmpl.cy = 278;
    buf.pointSize = 9;
    wcscpy_s(buf.fontName, L"Segoe UI");

    CBackupManagerDlg* pDlg = new CBackupManagerDlg(CWnd::GetDesktopWindow());
    pDlg->SetModeless(true);
    if (pDlg->CreateIndirect(&buf.tmpl, CWnd::GetDesktopWindow()))
        pDlg->ShowWindow(SW_SHOW);
    else
        delete pDlg;
}

BOOL CBackupManagerDlg::OnInitDialog()
{
    CBaseDialog::OnInitDialog();

    auto tx = LocalizedExtras::GetBackupTexts();
    SetWindowTextW(tx.dlg_title);
    SetIcon(DarkMode::CreateMonochromeMenuIcon(8, theApp.DPI(16)), FALSE);

    BuildControls();
    LoadSettingsToUI();
    RefreshBackupList();
    RefreshStatusLabel();

    int dpi = static_cast<int>(::GetDpiForWindow(m_hWnd));
    if (dpi <= 0) dpi = 96;
    auto S = [dpi](int v) { return ::MulDiv(v, dpi, 96); };
    CRect rcWork{};
    ::SystemParametersInfoW(SPI_GETWORKAREA, 0, &rcWork, 0);
    HMONITOR hMon = ::MonitorFromWindow(m_hWnd, MONITOR_DEFAULTTOPRIMARY);
    MONITORINFO mi{ sizeof(mi) };
    if (hMon && ::GetMonitorInfoW(hMon, &mi))
        rcWork = mi.rcWork;
    int w = S(640), h = S(498);
    int x = rcWork.left + (rcWork.Width() - w) / 2;
    int y = rcWork.top + (rcWork.Height() - h) / 2;
    SetWindowPos(nullptr, x, y, w, h, SWP_NOZORDER);
    EnsureMinimumSizeForLanguage();
    LayoutControls();
    DarkMode::ApplyToDialog(m_hWnd);

    std::wstring dir = BackupManager::GetBackupDir();
    m_hDirWatch = ::FindFirstChangeNotificationW(
        dir.c_str(), FALSE,
        FILE_NOTIFY_CHANGE_FILE_NAME | FILE_NOTIFY_CHANGE_SIZE | FILE_NOTIFY_CHANGE_LAST_WRITE);
    if (m_hDirWatch != INVALID_HANDLE_VALUE)
        SetTimer(TIMER_BK_WATCH, 500, nullptr);
    return TRUE;
}

void CBackupManagerDlg::BuildControls()
{
    auto tx = LocalizedExtras::GetBackupTexts();
    CFont* pFont = GetFont();
    CRect z(0, 0, 10, 10);
    DWORD chkStyle = WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_AUTOCHECKBOX;
    DWORD btnStyle = WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON;
    DWORD editStyle = WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_BORDER | ES_NUMBER | ES_CENTER;

    m_grp_schedule.Create(tx.grp_schedule, WS_CHILD | WS_VISIBLE | BS_GROUPBOX, z, this, IDC_BK_GRP_SCHED);
    m_chk_auto.Create(tx.chk_auto, chkStyle, z, this, IDC_BK_CHK_AUTO);
    m_lbl_days.Create(tx.lbl_interval_days, WS_CHILD | WS_VISIBLE | SS_LEFT | SS_CENTERIMAGE, z, this, IDC_BK_LBL_DAYS);
    m_edit_days.Create(editStyle, z, this, IDC_BK_EDIT_DAYS);
    m_lbl_time.Create(tx.lbl_time, WS_CHILD | WS_VISIBLE | SS_LEFT | SS_CENTERIMAGE, z, this, IDC_BK_LBL_TIME);
    m_edit_hour.Create(editStyle, z, this, IDC_BK_EDIT_HOUR);
    m_lbl_colon.Create(L":", WS_CHILD | WS_VISIBLE | SS_CENTER | SS_CENTERIMAGE, z, this, IDC_BK_LBL_COLON);
    m_edit_min.Create(editStyle, z, this, IDC_BK_EDIT_MIN);
    m_lbl_max.Create(tx.lbl_max_count, WS_CHILD | WS_VISIBLE | SS_LEFT | SS_CENTERIMAGE, z, this, IDC_BK_LBL_MAX);
    m_edit_max.Create(editStyle, z, this, IDC_BK_EDIT_MAX);

    auto escapeAmp = [](const wchar_t* s) {
        std::wstring out;
        for (; s && *s; ++s)
            out += (*s == L'&') ? L"&&" : std::wstring(1, *s);
        return out;
    };

    m_grp_scope.Create(tx.grp_scope, WS_CHILD | WS_VISIBLE | BS_GROUPBOX, z, this, IDC_BK_GRP_SCOPE);
    m_chk_main.Create(tx.chk_main, chkStyle, z, this, IDC_BK_CHK_MAIN);
    m_chk_taskbar.Create(tx.chk_taskbar, chkStyle, z, this, IDC_BK_CHK_TASKBAR);
    m_chk_general.Create(escapeAmp(tx.chk_general).c_str(), chkStyle, z, this, IDC_BK_CHK_GENERAL);
    m_chk_history.Create(tx.chk_history, chkStyle, z, this, IDC_BK_CHK_HISTORY);

    m_lbl_sort.Create(tx.lbl_sort, WS_CHILD | WS_VISIBLE | SS_RIGHT | SS_CENTERIMAGE, z, this, IDC_BK_LBL_SORT);
    m_cmb_sort.Create(WS_CHILD | WS_VISIBLE | WS_TABSTOP | CBS_DROPDOWNLIST | WS_VSCROLL, CRect(0, 0, 180, 140), this, IDC_BK_CMB_SORT);
    m_cmb_sort.AddString(tx.sort_newest);
    m_cmb_sort.AddString(tx.sort_oldest);

    m_list.Create(WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_BORDER | LVS_REPORT | LVS_SHOWSELALWAYS, z, this, IDC_BK_LIST);
    m_list.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_LABELTIP | LVS_EX_DOUBLEBUFFER);
    m_list.InsertColumn(0, tx.col_date, LVCFMT_LEFT, theApp.DPI(150));
    m_list.InsertColumn(1, tx.col_scope, LVCFMT_LEFT, theApp.DPI(260));
    m_list.InsertColumn(2, tx.col_size, LVCFMT_RIGHT, theApp.DPI(90));

    m_lbl_status.Create(L"", WS_CHILD | WS_VISIBLE | SS_LEFT | SS_CENTERIMAGE, z, this, IDC_BK_LBL_STATUS);
    m_btn_create.Create(tx.btn_create_now, btnStyle, z, this, IDC_BK_BTN_CREATE);
    m_btn_restore.Create(tx.btn_restore, btnStyle, z, this, IDC_BK_BTN_RESTORE);
    m_btn_manual.Create(GetManualBackupBtnLabel(), btnStyle, z, this, IDC_BK_BTN_MANUAL);
    m_btn_open_folder.Create(tx.btn_open_folder, btnStyle, z, this, IDC_BK_BTN_FOLDER);
    m_btn_delete.Create(tx.btn_delete, btnStyle, z, this, IDC_BK_BTN_DELETE);
    m_btn_close.Create(tx.btn_close, btnStyle, z, this, IDCANCEL);

    CWnd* all[] = {
        &m_grp_schedule, &m_chk_auto, &m_lbl_days, &m_edit_days, &m_lbl_time, &m_edit_hour, &m_lbl_colon, &m_edit_min, &m_lbl_max, &m_edit_max,
        &m_grp_scope, &m_chk_main, &m_chk_taskbar, &m_chk_general, &m_chk_history,
        &m_lbl_sort, &m_cmb_sort, &m_list, &m_lbl_status, &m_btn_create, &m_btn_restore, &m_btn_manual, &m_btn_open_folder, &m_btn_delete, &m_btn_close
    };
    for (CWnd* w : all)
    {
        if (pFont) w->SetFont(pFont);
    }

    m_edit_days.SetLimitText(3);
    m_edit_hour.SetLimitText(2);
    m_edit_min.SetLimitText(2);
    m_edit_max.SetLimitText(2);
}

void CBackupManagerDlg::LayoutControls()
{
    if (!::IsWindow(m_hWnd) || !::IsWindow(m_list.GetSafeHwnd()))
        return;
    CRect rc{};
    GetClientRect(&rc);
    int dpi = static_cast<int>(::GetDpiForWindow(m_hWnd));
    if (dpi <= 0) dpi = 96;
    auto S = [dpi](int v) { return ::MulDiv(v, dpi, 96); };

    int pad = S(12);
    int W = rc.Width() - pad * 2;
    int y = pad;

    // Schedule group
    int schedH = S(84);
    m_grp_schedule.SetWindowPos(nullptr, pad, y, W, schedH, SWP_NOZORDER | SWP_NOACTIVATE);
    m_chk_auto.SetWindowPos(nullptr, pad + S(12), y + S(22), W - S(24), S(20), SWP_NOZORDER | SWP_NOACTIVATE);

    int rowY = y + S(48);
    int editH = S(22);
    int lblH = S(20);
    int x = pad + S(12);

    int wDaysLbl = DarkMode::MeasureControlTextWidth(m_lbl_days.GetSafeHwnd()) + S(6);
    m_lbl_days.SetWindowPos(nullptr, x, rowY + 1, wDaysLbl, lblH, SWP_NOZORDER | SWP_NOACTIVATE);
    x += wDaysLbl + S(4);
    m_edit_days.SetWindowPos(nullptr, x, rowY, S(38), editH, SWP_NOZORDER | SWP_NOACTIVATE);
    x += S(38) + S(14);

    int wTimeLbl = DarkMode::MeasureControlTextWidth(m_lbl_time.GetSafeHwnd()) + S(6);
    m_lbl_time.SetWindowPos(nullptr, x, rowY + 1, wTimeLbl, lblH, SWP_NOZORDER | SWP_NOACTIVATE);
    x += wTimeLbl + S(4);
    m_edit_hour.SetWindowPos(nullptr, x, rowY, S(30), editH, SWP_NOZORDER | SWP_NOACTIVATE);
    x += S(30);
    m_lbl_colon.SetWindowPos(nullptr, x, rowY + 1, S(10), lblH, SWP_NOZORDER | SWP_NOACTIVATE);
    x += S(10);
    m_edit_min.SetWindowPos(nullptr, x, rowY, S(30), editH, SWP_NOZORDER | SWP_NOACTIVATE);
    x += S(30) + S(14);

    int wMaxLbl = DarkMode::MeasureControlTextWidth(m_lbl_max.GetSafeHwnd()) + S(6);
    m_lbl_max.SetWindowPos(nullptr, x, rowY + 1, wMaxLbl, lblH, SWP_NOZORDER | SWP_NOACTIVATE);
    x += wMaxLbl + S(4);
    m_edit_max.SetWindowPos(nullptr, x, rowY, S(38), editH, SWP_NOZORDER | SWP_NOACTIVATE);

    y += schedH + S(10);

    // Scope group (2x2 checkboxes)
    int scopeH = S(76);
    m_grp_scope.SetWindowPos(nullptr, pad, y, W, scopeH, SWP_NOZORDER | SWP_NOACTIVATE);
    int halfW = (W - S(32)) / 2;
    m_chk_main.SetWindowPos(nullptr, pad + S(12), y + S(22), halfW, S(20), SWP_NOZORDER | SWP_NOACTIVATE);
    m_chk_taskbar.SetWindowPos(nullptr, pad + S(20) + halfW, y + S(22), halfW, S(20), SWP_NOZORDER | SWP_NOACTIVATE);
    m_chk_general.SetWindowPos(nullptr, pad + S(12), y + S(46), halfW, S(20), SWP_NOZORDER | SWP_NOACTIVATE);
    m_chk_history.SetWindowPos(nullptr, pad + S(20) + halfW, y + S(46), halfW, S(20), SWP_NOZORDER | SWP_NOACTIVATE);

    y += scopeH + S(8);

    // Sort toolbar row above backup list (dynamically sized for all 21 languages)
    int sortLblW = DarkMode::MeasureControlTextWidth(m_lbl_sort.GetSafeHwnd()) + S(8);
    int maxSortW = S(140);
    if (HDC hdc = ::GetDC(m_cmb_sort.GetSafeHwnd()))
    {
        HFONT hFont = reinterpret_cast<HFONT>(::SendMessageW(m_cmb_sort.GetSafeHwnd(), WM_GETFONT, 0, 0));
        HGDIOBJ oldF = hFont ? ::SelectObject(hdc, hFont) : nullptr;
        for (int i = 0; i < m_cmb_sort.GetCount(); ++i)
        {
            CString item;
            m_cmb_sort.GetLBText(i, item);
            RECT rcM{};
            ::DrawTextW(hdc, item, -1, &rcM, DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX);
            if ((rcM.right - rcM.left) > maxSortW) maxSortW = rcM.right - rcM.left;
        }
        if (oldF) ::SelectObject(hdc, oldF);
        ::ReleaseDC(m_cmb_sort.GetSafeHwnd(), hdc);
    }
    int sortCmbW = (std::max)(S(180), maxSortW + S(38));
    int sortRowH = S(24);
    m_cmb_sort.SetWindowPos(nullptr, rc.right - pad - sortCmbW, y, sortCmbW, S(140), SWP_NOZORDER | SWP_NOACTIVATE);
    m_lbl_sort.SetWindowPos(nullptr, rc.right - pad - sortCmbW - S(6) - sortLblW, y + S(1), sortLblW, S(20), SWP_NOZORDER | SWP_NOACTIVATE);
    y += sortRowH + S(6);

    // Action row + Close footer (extra clearance below list so horizontal scrollbar/bottom never touches status line)
    int btnH = S(26);
    int footerY = rc.bottom - pad - btnH;
    int statusY = footerY - S(26);
    int listH = (std::max)(S(80), statusY - y - S(10));
    m_list.SetWindowPos(nullptr, pad, y, W, listH, SWP_NOZORDER | SWP_NOACTIVATE);
    m_lbl_status.SetWindowPos(nullptr, pad, statusY, W, S(20), SWP_NOZORDER | SWP_NOACTIVATE);

    int bx = pad;
    auto placeBtn = [&](CButton& btn, int minW) {
        int bw = (std::max)(S(minW), DarkMode::MeasureControlTextWidth(btn.GetSafeHwnd()) + S(20));
        btn.SetWindowPos(nullptr, bx, footerY, bw, btnH, SWP_NOZORDER | SWP_NOACTIVATE);
        bx += bw + S(6);
    };
    placeBtn(m_btn_create, 110);
    placeBtn(m_btn_restore, 110);
    placeBtn(m_btn_manual, 130);
    placeBtn(m_btn_open_folder, 82);
    placeBtn(m_btn_delete, 62);

    int closeW = (std::max)(S(72), DarkMode::MeasureControlTextWidth(m_btn_close.GetSafeHwnd()) + S(24));
    m_btn_close.SetWindowPos(nullptr, rc.right - pad - closeW, footerY, closeW, btnH, SWP_NOZORDER | SWP_NOACTIVATE);

    FitListColumns();
}

void CBackupManagerDlg::FitListColumns()
{
    if (!::IsWindow(m_list.GetSafeHwnd()))
        return;
    int dpi = static_cast<int>(::GetDpiForWindow(m_hWnd));
    if (dpi <= 0) dpi = 96;
    auto S = [dpi](int v) { return ::MulDiv(v, dpi, 96); };
    CRect lrc{};
    m_list.GetClientRect(&lrc);
    if (lrc.Width() > 100)
    {
        auto measureTextW = [&](const wchar_t* s, int fallbackPx, int extraPx) {
            int w = fallbackPx;
            if (s && s[0])
            {
                if (HDC hdc = ::GetDC(m_list.GetSafeHwnd()))
                {
                    HFONT hF = reinterpret_cast<HFONT>(::SendMessageW(m_list.GetSafeHwnd(), WM_GETFONT, 0, 0));
                    HGDIOBJ oldF = hF ? ::SelectObject(hdc, hF) : nullptr;
                    RECT rcM{};
                    ::DrawTextW(hdc, s, -1, &rcM, DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX);
                    w = (std::max)(fallbackPx, static_cast<int>(rcM.right - rcM.left) + extraPx);
                    if (oldF) ::SelectObject(hdc, oldF);
                    ::ReleaseDC(m_list.GetSafeHwnd(), hdc);
                }
            }
            return w;
        };
        auto measureCol = [&](int idx, int fallbackPx) {
            wchar_t hdr[128]{};
            LVCOLUMNW lvc{};
            lvc.mask = LVCF_TEXT;
            lvc.pszText = hdr;
            lvc.cchTextMax = 127;
            int w = fallbackPx;
            if (m_list.GetColumn(idx, &lvc) && hdr[0])
                w = measureTextW(hdr, fallbackPx, S(22));
            int rows = m_list.GetItemCount();
            for (int r = 0; r < rows; ++r)
            {
                CString cell = m_list.GetItemText(r, idx);
                w = (std::max)(w, measureTextW(cell.GetString(), fallbackPx, S(18)));
            }
            return w;
        };
        int c0 = measureCol(0, S(142));
        int c2 = measureCol(2, S(74));
        int c1 = (std::max)(S(80), lrc.Width() - c0 - c2 - S(2));
        m_list.SetColumnWidth(0, c0);
        m_list.SetColumnWidth(1, c1);
        m_list.SetColumnWidth(2, c2);
        // Reset horizontal scroll back to origin so Date/Time never clips on the left
        int hPos = ::GetScrollPos(m_list.GetSafeHwnd(), SB_HORZ);
        if (hPos > 0) m_list.Scroll(CSize(-hPos, 0));
    }
}

void CBackupManagerDlg::UpdateActionButtons()
{
    UINT selCnt = ::IsWindow(m_list.GetSafeHwnd()) ? m_list.GetSelectedCount() : 0;
    if (m_btn_restore.GetSafeHwnd()) m_btn_restore.EnableWindow(selCnt == 1);
    if (m_btn_delete.GetSafeHwnd()) m_btn_delete.EnableWindow(selCnt >= 1);
}

BOOL CBackupManagerDlg::PreTranslateMessage(MSG* pMsg)
{
    if (pMsg && pMsg->message == WM_KEYDOWN && ::IsWindow(m_list.GetSafeHwnd()))
    {
        if ((pMsg->wParam == 'A' || pMsg->wParam == 'a') && (::GetKeyState(VK_CONTROL) & 0x8000))
        {
            HWND hFocus = ::GetFocus();
            bool inEdit = false;
            if (hFocus)
            {
                wchar_t cls[32]{};
                ::GetClassNameW(hFocus, cls, _countof(cls));
                inEdit = (_wcsicmp(cls, L"Edit") == 0);
            }
            if (!inEdit)
            {
                m_list.SetItemState(-1, LVIS_SELECTED, LVIS_SELECTED);
                m_list.SetFocus();
                UpdateActionButtons();
                return TRUE;
            }
        }
        else if (pMsg->wParam == VK_DELETE && ::GetFocus() == m_list.GetSafeHwnd())
        {
            OnBnClickedDelete();
            return TRUE;
        }
        else if (pMsg->wParam == VK_F5)
        {
            RefreshBackupListPreservingSelection();
            RefreshStatusLabel();
            return TRUE;
        }
    }
    return CBaseDialog::PreTranslateMessage(pMsg);
}

void CBackupManagerDlg::OnListItemChanged(NMHDR* pNMHDR, LRESULT* pResult)
{
    auto* nm = reinterpret_cast<NMLISTVIEW*>(pNMHDR);
    if (nm && (nm->uChanged & LVIF_STATE))
        UpdateActionButtons();
    *pResult = 0;
}

void CBackupManagerDlg::OnListDblClk(NMHDR* pNMHDR, LRESULT* pResult)
{
    *pResult = 0;
    auto* pNM = reinterpret_cast<NMITEMACTIVATE*>(pNMHDR);
    if (!pNM || pNM->iItem < 0 || pNM->iItem >= static_cast<int>(m_entries.size()))
        return;
    RestoreFromEntry(m_entries[pNM->iItem]);
}

void CBackupManagerDlg::OnListRClick(NMHDR* pNMHDR, LRESULT* pResult)
{
    *pResult = 0;
    auto* pNM = reinterpret_cast<NMITEMACTIVATE*>(pNMHDR);
    if (!pNM || pNM->iItem < 0 || pNM->iItem >= static_cast<int>(m_entries.size()))
        return;

    // Preserve multi-selection when right-clicking an already selected row; otherwise select only the clicked row
    bool alreadySelected = (m_list.GetItemState(pNM->iItem, LVIS_SELECTED) & LVIS_SELECTED) != 0;
    if (!alreadySelected)
    {
        m_list.SetItemState(-1, 0, LVIS_SELECTED | LVIS_FOCUSED);
        m_list.SetItemState(pNM->iItem, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
        UpdateActionButtons();
    }

    UINT selCnt = m_list.GetSelectedCount();
    if (selCnt == 0)
        return;

    auto tx = LocalizedExtras::GetBackupTexts();
    constexpr UINT IDM_BK_RESTORE = 0x7A01;
    constexpr UINT IDM_BK_DELETE = 0x7A02;

    std::wstring delLabel = tx.btn_delete;
    if (selCnt > 1)
        delLabel += L" (" + std::to_wstring(selCnt) + L")";

    CMenu menu;
    if (!menu.CreatePopupMenu())
        return;
    menu.AppendMenuW(MF_STRING | (selCnt == 1 ? MF_ENABLED : MF_GRAYED), IDM_BK_RESTORE, tx.btn_restore);
    menu.AppendMenuW(MF_SEPARATOR);
    menu.AppendMenuW(MF_STRING | MF_ENABLED, IDM_BK_DELETE, delLabel.c_str());

    CPoint pt{};
    ::GetCursorPos(&pt);
    UINT cmd = static_cast<UINT>(menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON | TPM_RETURNCMD, pt.x, pt.y, this));
    if (cmd == IDM_BK_RESTORE)
        OnBnClickedRestore();
    else if (cmd == IDM_BK_DELETE)
        OnBnClickedDelete();
}

void CBackupManagerDlg::RefreshBackupListPreservingSelection()
{
    if (!::IsWindow(m_list.GetSafeHwnd()))
        return;
    std::vector<std::wstring> selFiles;
    POSITION pos = m_list.GetFirstSelectedItemPosition();
    while (pos != nullptr)
    {
        int idx = m_list.GetNextSelectedItem(pos);
        if (idx >= 0 && idx < static_cast<int>(m_entries.size()))
            selFiles.push_back(m_entries[idx].file_name);
    }
    RefreshBackupList();
    if (!selFiles.empty())
    {
        for (size_t i = 0; i < m_entries.size(); ++i)
        {
            if (std::find(selFiles.begin(), selFiles.end(), m_entries[i].file_name) != selFiles.end())
                m_list.SetItemState(static_cast<int>(i), LVIS_SELECTED, LVIS_SELECTED);
        }
        UpdateActionButtons();
    }
}

void CBackupManagerDlg::OnTimer(UINT_PTR nIDEvent)
{
    if (nIDEvent == TIMER_BK_WATCH && m_hDirWatch != INVALID_HANDLE_VALUE)
    {
        if (::WaitForSingleObject(m_hDirWatch, 0) == WAIT_OBJECT_0)
        {
            for (int i = 0; i < 8 && ::WaitForSingleObject(m_hDirWatch, 0) == WAIT_OBJECT_0; ++i)
            {
                if (!::FindNextChangeNotification(m_hDirWatch))
                    break;
            }
            RefreshBackupListPreservingSelection();
            if (::GetTickCount64() >= m_status_hold_until)
                RefreshStatusLabel();
        }
        return;
    }
    CBaseDialog::OnTimer(nIDEvent);
}

void CBackupManagerDlg::OnDestroy()
{
    KillTimer(TIMER_BK_WATCH);
    if (m_hDirWatch != INVALID_HANDLE_VALUE)
    {
        ::FindCloseChangeNotification(m_hDirWatch);
        m_hDirWatch = INVALID_HANDLE_VALUE;
    }
    CBaseDialog::OnDestroy();
}

void CBackupManagerDlg::OnListCustomDraw(NMHDR* pNMHDR, LRESULT* pResult)
{
    auto* cd = reinterpret_cast<NMLVCUSTOMDRAW*>(pNMHDR);
    *pResult = CDRF_DODEFAULT;
    if (cd->nmcd.dwDrawStage == CDDS_PREPAINT)
    {
        *pResult = CDRF_NOTIFYITEMDRAW;
    }
    else if (cd->nmcd.dwDrawStage == CDDS_ITEMPREPAINT)
    {
        int row = static_cast<int>(cd->nmcd.dwItemSpec);
        bool selected = (m_list.GetItemState(row, LVIS_SELECTED) & LVIS_SELECTED) != 0;
        if (selected)
        {
            cd->clrTextBk = RGB(43, 79, 120);
            cd->clrText = RGB(245, 245, 245);
            cd->nmcd.uItemState &= ~CDIS_SELECTED;
            *pResult = CDRF_NEWFONT;
        }
        else
        {
            cd->clrTextBk = DarkMode::CTRL_BG_COLOR;
            cd->clrText = DarkMode::TEXT_COLOR;
            *pResult = CDRF_NEWFONT;
        }
    }
}

void CBackupManagerDlg::LoadSettingsToUI()
{
    m_loading = true;
    const auto& gd = theApp.m_general_data;
    m_chk_auto.SetCheck(gd.backup_auto_enable ? BST_CHECKED : BST_UNCHECKED);
    m_edit_days.SetWindowTextW(std::to_wstring(gd.backup_interval_days).c_str());
    wchar_t hbuf[8]{}, mbuf[8]{};
    swprintf_s(hbuf, L"%02d", gd.backup_time_hour);
    swprintf_s(mbuf, L"%02d", gd.backup_time_min);
    m_edit_hour.SetWindowTextW(hbuf);
    m_edit_min.SetWindowTextW(mbuf);
    m_edit_max.SetWindowTextW(std::to_wstring(gd.backup_max_count).c_str());
    m_chk_main.SetCheck(gd.backup_scope_main ? BST_CHECKED : BST_UNCHECKED);
    m_chk_taskbar.SetCheck(gd.backup_scope_taskbar ? BST_CHECKED : BST_UNCHECKED);
    m_chk_general.SetCheck(gd.backup_scope_general ? BST_CHECKED : BST_UNCHECKED);
    m_chk_history.SetCheck(gd.backup_scope_history ? BST_CHECKED : BST_UNCHECKED);
    if (::IsWindow(m_cmb_sort.GetSafeHwnd()))
        m_cmb_sort.SetCurSel(gd.backup_sort_newest_first ? 0 : 1);
    m_loading = false;
}

void CBackupManagerDlg::SaveSettingsFromUI()
{
    if (m_loading || !::IsWindow(m_chk_auto.GetSafeHwnd()))
        return;
    auto& gd = theApp.m_general_data;
    gd.backup_auto_enable = (m_chk_auto.GetCheck() == BST_CHECKED);
    gd.backup_interval_days = ReadClampedInt(m_edit_days, 1, 365, 7);
    gd.backup_time_hour = ReadClampedInt(m_edit_hour, 0, 23, 12);
    gd.backup_time_min = ReadClampedInt(m_edit_min, 0, 59, 0);
    gd.backup_max_count = ReadClampedInt(m_edit_max, 1, 50, 10);
    if (::IsWindow(m_cmb_sort.GetSafeHwnd()))
    {
        int s = m_cmb_sort.GetCurSel();
        if (s >= 0) gd.backup_sort_newest_first = (s == 0);
    }
    gd.backup_scope_main = (m_chk_main.GetCheck() == BST_CHECKED);
    gd.backup_scope_taskbar = (m_chk_taskbar.GetCheck() == BST_CHECKED);
    gd.backup_scope_general = (m_chk_general.GetCheck() == BST_CHECKED);
    gd.backup_scope_history = (m_chk_history.GetCheck() == BST_CHECKED);
    theApp.SaveConfig();
}

namespace
{
    std::wstring FormatLocalizedDateTime(const SYSTEMTIME& st)
    {
        const std::wstring& bcp47 = theApp.m_str_table.GetLanguageInfo().bcp_47;
        const wchar_t* locale = bcp47.empty() ? LOCALE_NAME_USER_DEFAULT : bcp47.c_str();
        wchar_t dateBuf[64]{}, timeBuf[64]{};
        int dLen = ::GetDateFormatEx(locale, DATE_SHORTDATE, &st, nullptr, dateBuf, 64, nullptr);
        if (dLen <= 0)
            dLen = ::GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, DATE_SHORTDATE, &st, nullptr, dateBuf, 64, nullptr);
        int tLen = ::GetTimeFormatEx(locale, 0, &st, nullptr, timeBuf, 64);
        if (tLen <= 0)
            tLen = ::GetTimeFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &st, nullptr, timeBuf, 64);
        if (dLen > 0 && tLen > 0)
            return std::wstring(dateBuf) + L" " + timeBuf;
        wchar_t fallback[64]{};
        swprintf_s(fallback, L"%04u-%02u-%02u %02u:%02u:%02u", st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond);
        return fallback;
    }

    std::wstring FormatIsoTimestampLocalized(const std::wstring& iso)
    {
        unsigned y = 0, mo = 0, d = 0, h = 0, mi = 0, s = 0;
        if (swscanf_s(iso.c_str(), L"%u-%u-%u %u:%u:%u", &y, &mo, &d, &h, &mi, &s) == 6 &&
            y >= 1601 && mo >= 1 && mo <= 12 && d >= 1 && d <= 31 && h < 24 && mi < 60 && s < 60)
        {
            SYSTEMTIME st{};
            st.wYear = static_cast<WORD>(y);
            st.wMonth = static_cast<WORD>(mo);
            st.wDay = static_cast<WORD>(d);
            st.wHour = static_cast<WORD>(h);
            st.wMinute = static_cast<WORD>(mi);
            st.wSecond = static_cast<WORD>(s);
            return FormatLocalizedDateTime(st);
        }
        return iso;
    }
}

namespace
{
    std::wstring FormatLocalizedScopes(const std::wstring& rawScopes)
    {
        auto tx = LocalizedExtras::GetBackupTexts();
        std::wstring out;
        auto append = [&](const wchar_t* label) {
            if (!out.empty()) out += L", ";
            out += label;
        };
        size_t start = 0;
        while (start <= rawScopes.size())
        {
            size_t comma = rawScopes.find(L',', start);
            std::wstring tok = (comma == std::wstring::npos) ? rawScopes.substr(start) : rawScopes.substr(start, comma - start);
            if (tok == L"main") append(tx.chk_main);
            else if (tok == L"taskbar") append(tx.chk_taskbar);
            else if (tok == L"general") append(tx.scope_general_short);
            else if (tok == L"history") append(tx.chk_history);
            else if (!tok.empty()) append(tok.c_str());
            if (comma == std::wstring::npos) break;
            start = comma + 1;
        }
        return out;
    }
}

void CBackupManagerDlg::RefreshBackupList()
{
    m_entries = BackupManager::ListBackups(theApp.m_general_data.backup_sort_newest_first);
    m_list.SetRedraw(FALSE);
    m_list.DeleteAllItems();
    for (size_t i = 0; i < m_entries.size(); ++i)
    {
        int row = static_cast<int>(i);
        std::wstring dispTime = FormatIsoTimestampLocalized(m_entries[i].timestamp);
        m_list.InsertItem(row, dispTime.c_str());
        m_list.SetItemText(row, 1, FormatLocalizedScopes(m_entries[i].scopes).c_str());
        m_list.SetItemText(row, 2, FormatSizeKB(m_entries[i].size_bytes).c_str());
    }
    m_list.SetRedraw(TRUE);
    FitListColumns();
    UpdateActionButtons();
    m_list.Invalidate(FALSE);
}

void CBackupManagerDlg::RefreshStatusLabel(const wchar_t* customMsg)
{
    auto tx = LocalizedExtras::GetBackupTexts();
    if (customMsg && customMsg[0] != L'\0')
    {
        m_status_hold_until = ::GetTickCount64() + 5000;
        m_lbl_status.SetWindowTextW(customMsg);
        return;
    }
    m_status_hold_until = 0;
    std::wstring txt = tx.lbl_last_backup;
    txt += L" ";
    if (theApp.m_general_data.backup_last_run_unix > 0)
    {
        time_t t = static_cast<time_t>(theApp.m_general_data.backup_last_run_unix);
        tm localTm{};
        localtime_s(&localTm, &t);
        SYSTEMTIME st{};
        st.wYear = static_cast<WORD>(localTm.tm_year + 1900);
        st.wMonth = static_cast<WORD>(localTm.tm_mon + 1);
        st.wDay = static_cast<WORD>(localTm.tm_mday);
        st.wHour = static_cast<WORD>(localTm.tm_hour);
        st.wMinute = static_cast<WORD>(localTm.tm_min);
        st.wSecond = static_cast<WORD>(localTm.tm_sec);
        txt += FormatLocalizedDateTime(st);
    }
    else if (!m_entries.empty())
    {
        const auto& newest = theApp.m_general_data.backup_sort_newest_first ? m_entries.front() : m_entries.back();
        txt += FormatIsoTimestampLocalized(newest.timestamp);
    }
    else
    {
        txt += tx.lbl_never;
    }
    m_lbl_status.SetWindowTextW(txt.c_str());
}

void CBackupManagerDlg::OnSettingsChanged()
{
    SaveSettingsFromUI();
}

void CBackupManagerDlg::OnCbnSelchangeSort()
{
    SaveSettingsFromUI();
    RefreshBackupList();
}

void CBackupManagerDlg::EnsureMinimumSizeForLanguage()
{
    if (!::IsWindow(m_hWnd) || !::IsWindow(m_list.GetSafeHwnd()))
        return;
    int dpi = static_cast<int>(::GetDpiForWindow(m_hWnd));
    if (dpi <= 0) dpi = 96;
    auto S = [dpi](int v) { return ::MulDiv(v, dpi, 96); };

    int pad = S(12);
    int wDaysLbl = DarkMode::MeasureControlTextWidth(m_lbl_days.GetSafeHwnd()) + S(6);
    int wTimeLbl = DarkMode::MeasureControlTextWidth(m_lbl_time.GetSafeHwnd()) + S(6);
    int wMaxLbl = DarkMode::MeasureControlTextWidth(m_lbl_max.GetSafeHwnd()) + S(6);
    int schedRowW = pad * 2 + S(24) + wDaysLbl + S(4) + S(38) + S(14) + wTimeLbl + S(4) + S(30) + S(10) + S(30) + S(14) + wMaxLbl + S(4) + S(38);
    int chkAutoW = pad * 2 + S(24) + S(28) + DarkMode::MeasureControlTextWidth(m_chk_auto.GetSafeHwnd());
    int scopeColLeftW = (std::max)(DarkMode::MeasureControlTextWidth(m_chk_main.GetSafeHwnd()), DarkMode::MeasureControlTextWidth(m_chk_general.GetSafeHwnd())) + S(28);
    int scopeColRightW = (std::max)(DarkMode::MeasureControlTextWidth(m_chk_taskbar.GetSafeHwnd()), DarkMode::MeasureControlTextWidth(m_chk_history.GetSafeHwnd())) + S(28);
    int scopeRowW = pad * 2 + S(32) + (std::max)(scopeColLeftW, scopeColRightW) * 2;

    auto bw = [&](CButton& b, int minW) { return (std::max)(S(minW), DarkMode::MeasureControlTextWidth(b.GetSafeHwnd()) + S(22)); };
    int sortLblW = DarkMode::MeasureControlTextWidth(m_lbl_sort.GetSafeHwnd()) + S(8);
    int sortRowW = pad * 2 + sortLblW + S(8) + S(220);
    int footerW = pad * 2 + bw(m_btn_create, 110) + S(6) + bw(m_btn_restore, 110) + S(6) + bw(m_btn_manual, 130) + S(6) + bw(m_btn_open_folder, 82) + S(6) + bw(m_btn_delete, 62) + S(20) + bw(m_btn_close, 72);

    // Measure full localized Scope string across all 4 scopes so the Scope column never truncates with "..."
    auto tx = LocalizedExtras::GetBackupTexts();
    std::wstring fullScopes = std::wstring(tx.chk_main) + L", " + tx.chk_taskbar + L", " + tx.scope_general_short + L", " + tx.chk_history;
    int col0W = S(156), col1W = S(300), col2W = S(82);
    if (HDC hdc = ::GetDC(m_list.GetSafeHwnd()))
    {
        HFONT hF = reinterpret_cast<HFONT>(::SendMessageW(m_list.GetSafeHwnd(), WM_GETFONT, 0, 0));
        HGDIOBJ oldF = hF ? ::SelectObject(hdc, hF) : nullptr;
        auto mTxt = [&](const wchar_t* s, int padPx) {
            RECT r{};
            ::DrawTextW(hdc, s, -1, &r, DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX);
            return static_cast<int>(r.right - r.left) + padPx;
        };
        col0W = (std::max)(col0W, mTxt(tx.col_date, S(24)));
        col0W = (std::max)(col0W, mTxt(L"30/12/2026 23:59:59", S(24)));
        col1W = (std::max)(col1W, mTxt(fullScopes.c_str(), S(24)));
        col2W = (std::max)(col2W, mTxt(tx.col_size, S(24)));
        if (oldF) ::SelectObject(hdc, oldF);
        ::ReleaseDC(m_list.GetSafeHwnd(), hdc);
    }
    int listNeedW = pad * 2 + col0W + col1W + col2W + S(24);

    int reqClientW = (std::max)({ S(580), schedRowW, chkAutoW, scopeRowW, sortRowW, footerW, listNeedW });
    int reqClientH = S(440);
    RECT rcCalc{ 0, 0, reqClientW, reqClientH };
    ::AdjustWindowRectEx(&rcCalc, GetStyle(), FALSE, GetExStyle());
    int calcW = rcCalc.right - rcCalc.left;
    int calcH = rcCalc.bottom - rcCalc.top;
    HMONITOR hMon = ::MonitorFromWindow(m_hWnd, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{ sizeof(mi) };
    if (hMon && ::GetMonitorInfoW(hMon, &mi))
    {
        int maxW = static_cast<int>((mi.rcWork.right - mi.rcWork.left) * 0.90);
        int maxH = static_cast<int>((mi.rcWork.bottom - mi.rcWork.top) * 0.88);
        if (calcW > maxW) calcW = maxW;
        if (calcH > maxH) calcH = maxH;
    }
    m_min_win_w = calcW;
    m_min_win_h = calcH;

    CRect rcWnd{};
    GetWindowRect(&rcWnd);
    int newW = (std::max)(static_cast<int>(rcWnd.Width()), m_min_win_w);
    int newH = (std::max)(static_cast<int>(rcWnd.Height()), m_min_win_h);
    if (newW != rcWnd.Width() || newH != rcWnd.Height())
        SetWindowPos(nullptr, 0, 0, newW, newH, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
}

void CBackupManagerDlg::OnGetMinMaxInfo(MINMAXINFO* lpMMI)
{
    CBaseDialog::OnGetMinMaxInfo(lpMMI);
    if (lpMMI != nullptr && m_min_win_w > 0 && m_min_win_h > 0)
    {
        lpMMI->ptMinTrackSize.x = (std::max)(lpMMI->ptMinTrackSize.x, static_cast<LONG>(m_min_win_w));
        lpMMI->ptMinTrackSize.y = (std::max)(lpMMI->ptMinTrackSize.y, static_cast<LONG>(m_min_win_h));
    }
}

void CBackupManagerDlg::OnSize(UINT nType, int cx, int cy)
{
    CBaseDialog::OnSize(nType, cx, cy);
    if (nType != SIZE_MINIMIZED)
        LayoutControls();
}

void CBackupManagerDlg::RefreshLanguage()
{
    auto tx = LocalizedExtras::GetBackupTexts();
    SetWindowTextW(tx.dlg_title);
    if (m_grp_schedule.GetSafeHwnd()) m_grp_schedule.SetWindowTextW(tx.grp_schedule);
    if (m_chk_auto.GetSafeHwnd()) m_chk_auto.SetWindowTextW(tx.chk_auto);
    if (m_lbl_days.GetSafeHwnd()) m_lbl_days.SetWindowTextW(tx.lbl_interval_days);
    if (m_lbl_time.GetSafeHwnd()) m_lbl_time.SetWindowTextW(tx.lbl_time);
    if (m_lbl_max.GetSafeHwnd()) m_lbl_max.SetWindowTextW(tx.lbl_max_count);
    if (m_grp_scope.GetSafeHwnd()) m_grp_scope.SetWindowTextW(tx.grp_scope);
    if (m_chk_main.GetSafeHwnd()) m_chk_main.SetWindowTextW(tx.chk_main);
    if (m_chk_taskbar.GetSafeHwnd()) m_chk_taskbar.SetWindowTextW(tx.chk_taskbar);
    if (m_chk_general.GetSafeHwnd())
    {
        std::wstring esc;
        for (const wchar_t* p = tx.chk_general; p && *p; ++p)
            esc += (*p == L'&') ? L"&&" : std::wstring(1, *p);
        m_chk_general.SetWindowTextW(esc.c_str());
    }
    if (m_chk_history.GetSafeHwnd()) m_chk_history.SetWindowTextW(tx.chk_history);
    if (m_lbl_sort.GetSafeHwnd()) m_lbl_sort.SetWindowTextW(tx.lbl_sort);
    if (m_cmb_sort.GetSafeHwnd())
    {
        int sel = m_cmb_sort.GetCurSel();
        m_cmb_sort.ResetContent();
        m_cmb_sort.AddString(tx.sort_newest);
        m_cmb_sort.AddString(tx.sort_oldest);
        m_cmb_sort.SetCurSel(sel >= 0 ? sel : 0);
    }
    if (m_list.GetSafeHwnd())
    {
        LVCOLUMNW col{};
        col.mask = LVCF_TEXT;
        col.pszText = const_cast<LPWSTR>(tx.col_date);  m_list.SetColumn(0, &col);
        col.pszText = const_cast<LPWSTR>(tx.col_scope); m_list.SetColumn(1, &col);
        col.pszText = const_cast<LPWSTR>(tx.col_size);  m_list.SetColumn(2, &col);
    }
    if (m_btn_create.GetSafeHwnd()) m_btn_create.SetWindowTextW(tx.btn_create_now);
    if (m_btn_restore.GetSafeHwnd()) m_btn_restore.SetWindowTextW(tx.btn_restore);
    if (m_btn_manual.GetSafeHwnd()) m_btn_manual.SetWindowTextW(GetManualBackupBtnLabel());
    if (m_btn_open_folder.GetSafeHwnd()) m_btn_open_folder.SetWindowTextW(tx.btn_open_folder);
    if (m_btn_delete.GetSafeHwnd()) m_btn_delete.SetWindowTextW(tx.btn_delete);
    if (m_btn_close.GetSafeHwnd()) m_btn_close.SetWindowTextW(tx.btn_close);
    EnsureMinimumSizeForLanguage();
    LayoutControls();
    RefreshBackupList();
    RefreshStatusLabel();
    Invalidate(TRUE);
}

void CBackupManagerDlg::OnBnClickedCreate()
{
    auto tx = LocalizedExtras::GetBackupTexts();
    SaveSettingsFromUI();
    const auto& gd = theApp.m_general_data;
    if (!gd.backup_scope_main && !gd.backup_scope_taskbar && !gd.backup_scope_general && !gd.backup_scope_history)
    {
        RefreshStatusLabel(tx.msg_no_scope);
        return;
    }
    std::wstring masterPath;
    if (BackupManager::CreateBackup(&masterPath))
    {
        RefreshBackupList();
        size_t sl = masterPath.find_last_of(L"\\/");
        std::wstring fileName = (sl != std::wstring::npos) ? masterPath.substr(sl + 1) : masterPath;
        std::wstring msg = tx.msg_created;
        const std::wstring legacyName = L"backup.env";
        if (msg.size() >= legacyName.size() && msg.compare(msg.size() - legacyName.size(), legacyName.size(), legacyName) == 0)
            msg.replace(msg.size() - legacyName.size(), legacyName.size(), fileName);
        else
            msg += L" (" + fileName + L")";
        RefreshStatusLabel(msg.c_str());
    }
    else
    {
        RefreshStatusLabel(tx.msg_error);
    }
}

void CBackupManagerDlg::OnBnClickedManualBackup()
{
    auto tx = LocalizedExtras::GetBackupTexts();
    CFileDialog dlg(TRUE, _T("zip"), nullptr, OFN_FILEMUSTEXIST | OFN_HIDEREADONLY,
        _T("MetricsMonitor Backup (*.zip;*.env)|*.zip;*.env|ZIP (*.zip)|*.zip|ENV (*.env)|*.env||"), this);
    if (dlg.DoModal() != IDOK)
        return;
    BackupManager::BackupEntry entry;
    entry.full_path = dlg.GetPathName().GetString();
    entry.file_name = dlg.GetFileName().GetString();
    entry.is_zip = BackupManager::EndsWithNoCase(entry.full_path, L".zip");
    RestoreFromEntry(entry);
}

void CBackupManagerDlg::OnBnClickedRestore()
{
    auto tx = LocalizedExtras::GetBackupTexts();
    int sel = m_list.GetNextItem(-1, LVNI_SELECTED);
    if (sel < 0 || sel >= static_cast<int>(m_entries.size()))
    {
        RefreshStatusLabel(tx.msg_select_item);
        return;
    }
    RestoreFromEntry(m_entries[sel]);
}

void CBackupManagerDlg::RestoreFromEntry(const BackupManager::BackupEntry& entry)
{
    auto tx = LocalizedExtras::GetBackupTexts();
    SaveSettingsFromUI();
    const auto& gd = theApp.m_general_data;
    if (!gd.backup_scope_main && !gd.backup_scope_taskbar && !gd.backup_scope_general && !gd.backup_scope_history)
    {
        RefreshStatusLabel(tx.msg_no_scope);
        return;
    }
    int confirmRet = CCommon::MessageBoxDark(m_hWnd, tx.msg_restore_confirm, tx.dlg_title, MB_YESNO | MB_ICONQUESTION);
    if (confirmRet != IDYES || !::IsWindow(m_hWnd))
        return;

    if (BackupManager::RestoreBackup(entry, gd.backup_scope_main, gd.backup_scope_taskbar, gd.backup_scope_general, gd.backup_scope_history))
    {
        CSkinManager::Instance().Reload();
        theApp.m_str_table.Reload();
        CCommon::SetThreadLanguage(theApp.m_str_table.GetLanguageInfo().language_id);
        theApp.ReloadMenusForLanguage();

        for (const wchar_t* dlgName : { L"SetItemOrderDlg", L"DisplayTextSettingDlg_Taskbar", L"DisplayTextSettingDlg_Main", L"TaskbarColorDlg", L"MainWndColorDlg", L"SkinDlg" })
        {
            HWND hDlg = CBaseDialog::GetUniqueHandel(dlgName);
            if (hDlg != NULL && ::IsWindow(hDlg))
                ::PostMessageW(hDlg, WM_CLOSE, 0, 0);
        }
        WidgetDisplayItemsDlg::CloseIfOpen();
        UnifiedMetricsDlg::CloseIfOpen();
        CMFCColorDialogEx::CloseActiveModeless();
        CDarkFontDlg::CloseAll();
        SkinScheduleSettingDlg::CloseIfOpen();

#ifndef WITHOUT_TEMPERATURE
        if (theApp.m_general_data.hardware_monitor_item == 0)
        {
            CSingleLock sync(&theApp.m_minitor_lib_critical, TRUE);
            theApp.m_pMonitor.reset();
        }
        else if (theApp.m_pMonitor != nullptr)
        {
            theApp.UpdateOpenHardwareMonitorEnableState();
        }
        else if (CMetricsMonitorDlg::Instance() != nullptr)
        {
            theApp.InitOpenHardwareLibInThread();
        }
#endif

        if (CMetricsMonitorDlg* pMain = CMetricsMonitorDlg::Instance())
        {
            if (gd.backup_scope_main)
            {
                int idx = CSkinManager::Instance().FindSkinIndex(theApp.m_cfg_data.m_skin_name);
                pMain->ApplySkin(idx, false);
                if (theApp.m_cfg_data.m_position_x != -1 && theApp.m_cfg_data.m_position_y != -1)
                    pMain->SetWindowPos(nullptr, theApp.m_cfg_data.m_position_x, theApp.m_cfg_data.m_position_y, 0, 0, SWP_NOZORDER | SWP_NOSIZE | SWP_NOACTIVATE);
                else
                    pMain->MoveToDefaultCorner();
            }
            if (theApp.m_cfg_data.m_show_task_bar_wnd && !pMain->IsTaskbarWndValid())
                pMain->OpenTaskBarWnd();
            else if (!theApp.m_cfg_data.m_show_task_bar_wnd && pMain->IsTaskbarWndValid())
                pMain->CloseTaskBarWnd();
            if (pMain->GetTaskbarWindow())
            {
                pMain->GetTaskbarWindow()->ApplySettings();
                pMain->GetTaskbarWindow()->WidthChanged();
                pMain->GetTaskbarWindow()->ApplyWindowTransparentColor();
                pMain->GetTaskbarWindow()->Invalidate(FALSE);
                pMain->GetTaskbarWindow()->UpdateWindow();
            }
            pMain->ShowWindow(theApp.m_cfg_data.m_hide_main_window ? SW_HIDE : SW_SHOW);
            if (gd.backup_scope_general)
            {
                pMain->SetNotifyIconVisibleLive(theApp.m_general_data.show_notify_icon);
                pMain->ApplyNotifyIconSelection(theApp.m_cfg_data.m_notify_icon_selected);
            }
            if (gd.backup_scope_history)
                pMain->LoadHistoryTraffic();
            pMain->SetWidgetTooltipOpacityLive(theApp.m_cfg_data.m_widget_tooltip_opacity, false);
            pMain->RefreshLanguageLive();
            pMain->SetTextFont();
            pMain->LoadBackGroundImage();
            pMain->SetItemPosition();
            pMain->CheckWindowPos();
            pMain->Invalidate(FALSE);
        }

        HWND hOpt = CBaseDialog::GetUniqueHandel(_T("OptionsDlg"));
        if (hOpt != NULL && ::IsWindow(hOpt))
        {
            if (COptionsDlg* pOpt = dynamic_cast<COptionsDlg*>(CWnd::FromHandlePermanent(hOpt)))
            {
                pOpt->DisableAutoSaveForReset();
                pOpt->m_tab1_dlg.m_data = theApp.m_main_wnd_data;
                pOpt->m_tab2_dlg.m_data = theApp.m_taskbar_data;
                pOpt->m_tab3_dlg.m_data = theApp.m_general_data;
                pOpt->PostMessage(WM_CLOSE, 0, 0);
            }
        }
        LoadSettingsToUI();
        RefreshBackupList();
        auto txAfter = LocalizedExtras::GetBackupTexts();
        RefreshStatusLabel(txAfter.msg_restored);
    }
    else
    {
        RefreshStatusLabel(tx.msg_error);
    }
}

void CBackupManagerDlg::OnBnClickedOpenFolder()
{
    std::wstring dir = BackupManager::GetBackupDir();
    ::ShellExecuteW(m_hWnd, L"open", dir.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
}

void CBackupManagerDlg::OnBnClickedDelete()
{
    std::vector<int> indices;
    POSITION pos = m_list.GetFirstSelectedItemPosition();
    while (pos != nullptr)
    {
        int idx = m_list.GetNextSelectedItem(pos);
        if (idx >= 0 && idx < static_cast<int>(m_entries.size()))
            indices.push_back(idx);
    }
    if (indices.empty())
        return;

    auto tx = LocalizedExtras::GetBackupTexts();
    std::wstring prompt;
    if (indices.size() == 1)
    {
        prompt = std::wstring(tx.btn_delete) + L": " + FormatIsoTimestampLocalized(m_entries[indices[0]].timestamp) + L"?";
    }
    else
    {
        prompt = std::wstring(tx.btn_delete) + L": " + std::to_wstring(indices.size()) + L" backups?";
    }
    int confirmRet = CCommon::MessageBoxDark(m_hWnd, prompt.c_str(), tx.dlg_title, MB_YESNO | MB_ICONQUESTION);
    if (confirmRet != IDYES || !::IsWindow(m_hWnd))
        return;
    for (int idx : indices)
        BackupManager::DeleteBackup(m_entries[idx]);
    RefreshBackupList();
    RefreshStatusLabel();
}

void CBackupManagerDlg::OnOK()
{
    SaveSettingsFromUI();
    CBaseDialog::OnOK();
}

void CBackupManagerDlg::OnCancel()
{
    SaveSettingsFromUI();
    CBaseDialog::OnCancel();
}
