#pragma once
#include "stdafx.h"
#include "CommonData.h"
#include "DarkModeHelper.h"
#include "LocalizedExtras.h"
#include <algorithm>
#include <functional>
#include <map>
#include <set>
#include <string>
#include <vector>

// Standalone native Win32 dark modeless font picker (zero modal blocking, zero white patches,
// live real-time preview on Widget or Taskbar Metrics, strict per-target size limits).
class CDarkFontDlg
{
public:
    using ApplyCallback = std::function<void(const FontInfo&)>;

    static void OpenOrFocus(const std::wstring& key, const FontInfo& initial, int minSize, int maxSize,
        const std::wstring& titleSuffix, ApplyCallback onApply)
    {
        auto& map = Instances();
        auto it = map.find(key);
        if (it != map.end() && it->second && it->second->hWnd && ::IsWindow(it->second->hWnd))
        {
            ::ShowWindow(it->second->hWnd, SW_RESTORE);
            ::SetForegroundWindow(it->second->hWnd);
            return;
        }

        static const wchar_t* kCls = L"MetricsMonitorDarkFontDlg";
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

        auto* st = new State();
        st->key = key;
        st->titleSuffix = titleSuffix;
        st->font = initial;
        st->minSize = minSize;
        st->maxSize = maxSize;
        if (st->font.size < minSize) st->font.size = minSize;
        if (st->font.size > maxSize) st->font.size = maxSize;
        st->onApply = std::move(onApply);

        int dpi = 96;
        if (HDC hdc = ::GetDC(nullptr))
        {
            dpi = ::GetDeviceCaps(hdc, LOGPIXELSX);
            ::ReleaseDC(nullptr, hdc);
        }
        if (dpi <= 0) dpi = 96;
        auto S = [dpi](int v) { return ::MulDiv(v, dpi, 96); };

        int clientW = S(560);
        int clientH = S(420);
        DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_THICKFRAME | WS_CLIPCHILDREN;
        RECT rcWin{ 0, 0, clientW, clientH };
        ::AdjustWindowRectEx(&rcWin, style, FALSE, 0);
        int winW = rcWin.right - rcWin.left;
        int winH = rcWin.bottom - rcWin.top;

        POINT ptCursor{};
        ::GetCursorPos(&ptCursor);
        HMONITOR hMon = ::MonitorFromPoint(ptCursor, MONITOR_DEFAULTTOPRIMARY);
        MONITORINFO mi{ sizeof(mi) };
        int posX = 160, posY = 120;
        if (hMon && ::GetMonitorInfoW(hMon, &mi))
        {
            posX = mi.rcWork.left + (mi.rcWork.right - mi.rcWork.left - winW) / 2;
            posY = mi.rcWork.top + (mi.rcWork.bottom - mi.rcWork.top - winH) / 2;
        }

        auto tx = GetTexts();
        std::wstring fullTitle = tx.title;
        if (!titleSuffix.empty())
            fullTitle += L" \"" + titleSuffix + L"\"";

        st->hWnd = ::CreateWindowExW(0, kCls, fullTitle.c_str(), style,
            posX, posY, winW, winH, nullptr, nullptr, ::GetModuleHandleW(nullptr), st);
        if (!st->hWnd)
        {
            delete st;
            return;
        }

        map[key] = st;
        DarkMode::AllowDarkModeForWnd(st->hWnd);
        DarkMode::ApplyDarkTitleBar(st->hWnd);
        bool isDesktop = (key.find(L"Taskbar") == std::wstring::npos);
        if (HICON hIcon = theApp.GetMenuIcon(isDesktop ? IDI_MAIN_WINDOW : IDI_TASKBAR_WINDOW))
        {
            ::SendMessageW(st->hWnd, WM_SETICON, ICON_SMALL, reinterpret_cast<LPARAM>(hIcon));
            ::SendMessageW(st->hWnd, WM_SETICON, ICON_BIG, reinterpret_cast<LPARAM>(hIcon));
        }
        ::SetWindowTheme(st->hWnd, L"DarkMode_Explorer", nullptr);
        ::ShowWindow(st->hWnd, SW_SHOW);
        ::UpdateWindow(st->hWnd);
    }

    static void RefreshAllIfOpen()
    {
        auto tx = GetTexts();
        for (auto& kv : Instances())
        {
            State* st = kv.second;
            if (!st || !st->hWnd || !::IsWindow(st->hWnd))
                continue;
            std::wstring fullTitle = tx.title;
            if (!st->titleSuffix.empty())
                fullTitle += L" \"" + st->titleSuffix + L"\"";
            ::SetWindowTextW(st->hWnd, fullTitle.c_str());

            wchar_t sizeTitle[64]{};
            swprintf_s(sizeTitle, L"%s (%d\u2013%d)", tx.lbl_size, st->minSize, st->maxSize);
            if (st->hLblFont)    ::SetWindowTextW(st->hLblFont, tx.lbl_font);
            if (st->hLblStyle)   ::SetWindowTextW(st->hLblStyle, tx.lbl_style);
            if (st->hLblSize)    ::SetWindowTextW(st->hLblSize, sizeTitle);
            if (st->hLblEffects) ::SetWindowTextW(st->hLblEffects, tx.grp_effects);
            if (st->hChkUnder)   ::SetWindowTextW(st->hChkUnder, tx.chk_underline);
            if (st->hChkStrike)  ::SetWindowTextW(st->hChkStrike, tx.chk_strikeout);
            if (st->hLblPreview) ::SetWindowTextW(st->hLblPreview, tx.grp_preview);
            if (st->hBtnClose)   ::SetWindowTextW(st->hBtnClose, tx.btn_close);

            if (st->hListStyle)
            {
                st->syncing = true;
                int sel = (st->font.bold ? 2 : 0) + (st->font.italic ? 1 : 0);
                ::SendMessageW(st->hListStyle, LB_RESETCONTENT, 0, 0);
                ::SendMessageW(st->hListStyle, LB_ADDSTRING, 0, reinterpret_cast<LPARAM>(tx.style_reg));
                ::SendMessageW(st->hListStyle, LB_ADDSTRING, 0, reinterpret_cast<LPARAM>(tx.style_italic));
                ::SendMessageW(st->hListStyle, LB_ADDSTRING, 0, reinterpret_cast<LPARAM>(tx.style_bold));
                ::SendMessageW(st->hListStyle, LB_ADDSTRING, 0, reinterpret_cast<LPARAM>(tx.style_bi));
                ::SendMessageW(st->hListStyle, LB_SETCURSEL, sel, 0);
                st->syncing = false;
            }

            // Auto-widen window cleanly when long languages require more horizontal space
            int dpi = static_cast<int>(::GetDpiForWindow(st->hWnd));
            if (dpi <= 0) dpi = 96;
            auto S = [dpi](int v) { return ::MulDiv(v, dpi, 96); };
            int wUnder = st->hChkUnder ? DarkMode::MeasureControlTextWidth(st->hChkUnder) + S(32) : 0;
            int wStrike = st->hChkStrike ? DarkMode::MeasureControlTextWidth(st->hChkStrike) + S(32) : 0;
            int wCol2 = (std::max)({ S(156), wUnder, wStrike });
            int wLblSize = st->hLblSize ? DarkMode::MeasureControlTextWidth(st->hLblSize) + S(12) : S(84);
            int minClientW = (std::max)(S(560), S(32 + 28) + S(230) + wCol2 + (std::max)(S(96), wLblSize));
            DWORD style = static_cast<DWORD>(::GetWindowLongPtrW(st->hWnd, GWL_STYLE));
            RECT rcC{};
            ::GetClientRect(st->hWnd, &rcC);
            int curH = (std::max)(static_cast<int>(rcC.bottom - rcC.top), S(420));
            RECT rcMinW{ 0, 0, minClientW, S(380) };
            ::AdjustWindowRectEx(&rcMinW, style, FALSE, 0);
            st->minWinW = rcMinW.right - rcMinW.left;
            if (rcC.right - rcC.left < minClientW)
            {
                RECT rcW{ 0, 0, minClientW, curH };
                ::AdjustWindowRectEx(&rcW, style, FALSE, 0);
                ::SetWindowPos(st->hWnd, nullptr, 0, 0, rcW.right - rcW.left, rcW.bottom - rcW.top, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
            }
            Layout(st);
            UpdatePreview(st);
        }
    }

    static void CloseAll()
    {
        std::vector<HWND> toClose;
        for (auto& kv : Instances())
        {
            if (kv.second && kv.second->hWnd && ::IsWindow(kv.second->hWnd))
                toClose.push_back(kv.second->hWnd);
        }
        for (HWND h : toClose)
            ::DestroyWindow(h);
    }

private:
    enum : UINT
    {
        IDC_DF_LBL_FONT    = 0x7A01,
        IDC_DF_EDIT_SEARCH = 0x7A02,
        IDC_DF_LIST_FONT   = 0x7A03,
        IDC_DF_LBL_STYLE   = 0x7A04,
        IDC_DF_LIST_STYLE  = 0x7A05,
        IDC_DF_LBL_SIZE    = 0x7A06,
        IDC_DF_EDIT_SIZE   = 0x7A07,
        IDC_DF_LIST_SIZE   = 0x7A08,
        IDC_DF_LBL_EFFECTS = 0x7A09,
        IDC_DF_CHK_UNDER   = 0x7A0A,
        IDC_DF_CHK_STRIKE  = 0x7A0B,
        IDC_DF_LBL_PREVIEW = 0x7A0C,
        IDC_DF_PREVIEW_BOX = 0x7A0D,
        IDC_DF_BTN_CLOSE   = 0x7A0E,
    };

    struct Texts
    {
        const wchar_t* title;
        const wchar_t* lbl_font;
        const wchar_t* lbl_style;
        const wchar_t* lbl_size;
        const wchar_t* grp_effects;
        const wchar_t* chk_underline;
        const wchar_t* chk_strikeout;
        const wchar_t* grp_preview;
        const wchar_t* style_reg;
        const wchar_t* style_italic;
        const wchar_t* style_bold;
        const wchar_t* style_bi;
        const wchar_t* btn_close;
    };

    static Texts GetTexts()
    {
        const std::wstring bcp = LocalizedExtras::CurrentBcp47();
        if (bcp == L"pt-BR" || bcp == L"pt-PT" || bcp.rfind(L"pt", 0) == 0) return {
            L"Escolher Fonte", L"Fonte:", L"Estilo da fonte:", L"Tamanho:", L"Efeitos",
            L"Sublinhado", L"Riscado", L"Pr\u00E9via",
            L"Regular", L"It\u00E1lico", L"Negrito", L"Negrito e it\u00E1lico",
            L"Fechar"
        };
        if (bcp.rfind(L"es", 0) == 0) return {
            L"Elegir Fuente", L"Fuente:", L"Estilo de fuente:", L"Tama\u00F1o:", L"Efectos",
            L"Subrayado", L"Tachado", L"Vista previa",
            L"Normal", L"Cursiva", L"Negrita", L"Negrita cursiva",
            L"Cerrar"
        };
        if (bcp.rfind(L"fr", 0) == 0) return {
            L"Choisir la Police", L"Police :", L"Style :", L"Taille :", L"Effets",
            L"Soulign\u00E9", L"Barr\u00E9", L"Aper\u00E7u",
            L"Normal", L"Italique", L"Gras", L"Gras italique",
            L"Fermer"
        };
        if (bcp.rfind(L"de", 0) == 0) return {
            L"Schriftart w\u00E4hlen", L"Schriftart:", L"Schriftschnitt:", L"Gr\u00F6\u00DFe:", L"Effekte",
            L"Unterstrichen", L"Durchgestrichen", L"Vorschau",
            L"Standard", L"Kursiv", L"Fett", L"Fett kursiv",
            L"Schlie\u00DFen"
        };
        if (bcp.rfind(L"it", 0) == 0) return {
            L"Scegli Carattere", L"Carattere:", L"Stile:", L"Dimensione:", L"Effetti",
            L"Sottolineato", L"Barrato", L"Anteprima",
            L"Normale", L"Corsivo", L"Grassetto", L"Grassetto corsivo",
            L"Chiudi"
        };
        if (bcp.rfind(L"nl", 0) == 0) return {
            L"Lettertype kiezen", L"Lettertype:", L"Stijl:", L"Grootte:", L"Effecten",
            L"Onderstrepen", L"Doorhalen", L"Voorbeeld",
            L"Normaal", L"Cursief", L"Vet", L"Vet cursief",
            L"Sluiten"
        };
        if (bcp.rfind(L"ru", 0) == 0) return {
            L"\u0412\u044B\u0431\u043E\u0440 \u0448\u0440\u0438\u0444\u0442\u0430", L"\u0428\u0440\u0438\u0444\u0442:", L"\u041D\u0430\u0447\u0435\u0440\u0442\u0430\u043D\u0438\u0435:", L"\u0420\u0430\u0437\u043C\u0435\u0440:", L"\u042D\u0444\u0444\u0435\u043A\u0442\u044B",
            L"\u041F\u043E\u0434\u0447\u0451\u0440\u043A\u043D\u0443\u0442\u044B\u0439", L"\u0417\u0430\u0447\u0451\u0440\u043A\u043D\u0443\u0442\u044B\u0439", L"\u041E\u0431\u0440\u0430\u0437\u0435\u0446",
            L"\u041E\u0431\u044B\u0447\u043D\u044B\u0439", L"\u041A\u0443\u0440\u0441\u0438\u0432", L"\u041F\u043E\u043B\u0443\u0436\u0438\u0440\u043D\u044B\u0439", L"\u041F\u043E\u043B\u0443\u0436\u0438\u0440\u043D\u044B\u0439 \u043A\u0443\u0440\u0441\u0438\u0432",
            L"\u0417\u0430\u043A\u0440\u044B\u0442\u044C"
        };
        if (bcp.rfind(L"uk", 0) == 0) return {
            L"\u0412\u0438\u0431\u0456\u0440 \u0448\u0440\u0438\u0444\u0442\u0443", L"\u0428\u0440\u0438\u0444\u0442:", L"\u041D\u0430\u043A\u0440\u0435\u0441\u043B\u0435\u043D\u043D\u044F:", L"\u0420\u043E\u0437\u043C\u0456\u0440:", L"\u0415\u0444\u0435\u043A\u0442\u0438",
            L"\u041F\u0456\u0434\u043A\u0440\u0435\u0441\u043B\u0435\u043D\u0438\u0439", L"\u0417\u0430\u043A\u0440\u0435\u0441\u043B\u0435\u043D\u0438\u0439", L"\u0417\u0440\u0430\u0437\u043E\u043A",
            L"\u0417\u0432\u0438\u0447\u0430\u0439\u043D\u0438\u0439", L"\u041A\u0443\u0440\u0441\u0438\u0432", L"\u0416\u0438\u0440\u043D\u0438\u0439", L"\u0416\u0438\u0440\u043D\u0438\u0439 \u043A\u0443\u0440\u0441\u0438\u0432",
            L"\u0417\u0430\u043A\u0440\u0438\u0442\u0438"
        };
        if (bcp.rfind(L"pl", 0) == 0) return {
            L"Wybierz czcionk\u0119", L"Czcionka:", L"Styl:", L"Rozmiar:", L"Efekty",
            L"Podkre\u015Blenie", L"Przekre\u015Blenie", L"Podgl\u0105d",
            L"Normalna", L"Kursywa", L"Pogrubiona", L"Pogrubiona kursywa",
            L"Zamknij"
        };
        if (bcp.rfind(L"tr", 0) == 0) return {
            L"Yaz\u0131 Tipi Se\u00E7", L"Yaz\u0131 tipi:", L"Stil:", L"Boyut:", L"Efektler",
            L"Alt\u0131 \u00E7izili", L"\u00DCst\u00FC \u00E7izili", L"\u00D6nizleme",
            L"Normal", L"\u0130talik", L"Kal\u0131n", L"Kal\u0131n italik",
            L"Kapat"
        };
        if (bcp.rfind(L"hu", 0) == 0) return {
            L"Bet\u0171t\u00EDpus v\u00E1laszt\u00E1sa", L"Bet\u0171t\u00EDpus:", L"St\u00EDlus:", L"M\u00E9ret:", L"Hat\u00E1sok",
            L"Al\u00E1h\u00FAzott", L"\u00C1th\u00FAzott", L"El\u0151n\u00E9zet",
            L"Norm\u00E1l", L"D\u0151lt", L"F\u00E9lk\u00F6v\u00E9r", L"F\u00E9lk\u00F6v\u00E9r d\u0151lt",
            L"Bez\u00E1r\u00E1s"
        };
        if (bcp.rfind(L"sl", 0) == 0) return {
            L"Izberi pisavo", L"Pisava:", L"Slog:", L"Velikost:", L"U\u010Dinki",
            L"Pod\u010Drtano", L"Pre\u010Drtano", L"Predogled",
            L"Navadna", L"Le\u017Ee\u010Da", L"Krepka", L"Krepka le\u017Ee\u010Da",
            L"Zapri"
        };
        if (bcp.rfind(L"he", 0) == 0) return {
            L"\u05D1\u05D7\u05E8 \u05D2\u05D5\u05E4\u05DF", L"\u05D2\u05D5\u05E4\u05DF:", L"\u05E1\u05D2\u05E0\u05D5\u05DF:", L"\u05D2\u05D5\u05D3\u05DC:", L"\u05D0\u05E4\u05E7\u05D8\u05D9\u05DD",
            L"\u05E7\u05D5 \u05EA\u05D7\u05EA\u05D5\u05DF", L"\u05E7\u05D5 \u05D7\u05D5\u05E6\u05D4", L"\u05EA\u05E6\u05D5\u05D2\u05D4 \u05DE\u05E7\u05D3\u05D9\u05DE\u05D4",
            L"\u05E8\u05D2\u05D9\u05DC", L"\u05E0\u05D8\u05D5\u05D9", L"\u05DE\u05D5\u05D3\u05D2\u05E9", L"\u05DE\u05D5\u05D3\u05D2\u05E9 \u05E0\u05D8\u05D5\u05D9",
            L"\u05E1\u05D2\u05D5\u05E8"
        };
        if (bcp.rfind(L"vi", 0) == 0) return {
            L"Ch\u1ECDn ph\u00F4ng ch\u1EEF", L"Ph\u00F4ng ch\u1EEF:", L"Ki\u1EC3u:", L"C\u1EE1 ch\u1EEF:", L"Hi\u1EC7u \u1EE9ng",
            L"G\u1EA1ch ch\u00E2n", L"G\u1EA1ch ngang", L"Xem tr\u01B0\u1EDBc",
            L"Th\u01B0\u1EDDng", L"Nghi\u00EAng", L"\u0110\u1EADm", L"\u0110\u1EADm nghi\u00EAng",
            L"\u0110\u00F3ng"
        };
        if (bcp.rfind(L"ja", 0) == 0) return {
            L"\u30D5\u30A9\u30F3\u30C8\u306E\u9078\u629E", L"\u30D5\u30A9\u30F3\u30C8:", L"\u30B9\u30BF\u30A4\u30EB:", L"\u30B5\u30A4\u30BA:", L"\u52B9\u679C",
            L"\u4E0B\u7DDA", L"\u53D6\u308A\u6D88\u3057\u7DDA", L"\u30D7\u30EC\u30D3\u30E5\u30FC",
            L"\u6A19\u6E96", L"\u659C\u4F53", L"\u592A\u5B57", L"\u592A\u5B57 \u659C\u4F53",
            L"\u9589\u3058\u308B"
        };
        if (bcp.rfind(L"ko", 0) == 0) return {
            L"\uAE00\uAF34 \uC120\uD0DD", L"\uAE00\uAF34:", L"\uC2A4\uD0C0\uC77C:", L"\uD06C\uAE30:", L"\uD6A8\uACFC",
            L"\uBC11\uC904", L"\uCDE8\uC18C\uC120", L"\uBBF8\uB9AC \uBCF4\uAE30",
            L"\uBCF4\uD1B5", L"\uAE30\uC6B8\uC784\uAF34", L"\uAD75\uAC8C", L"\uAD75\uC740 \uAE30\uC6B8\uC784\uAF34",
            L"\uB2EB\uAE30"
        };
        if (bcp.rfind(L"zh-TW", 0) == 0 || bcp.rfind(L"zh-HK", 0) == 0 || bcp.rfind(L"zh-Hant", 0) == 0) return {
            L"\u9078\u64C7\u5B57\u578B", L"\u5B57\u578B\uFF1A", L"\u6A23\u5F0F\uFF1A", L"\u5927\u5C0F\uFF1A", L"\u6548\u679C",
            L"\u5E95\u7DDA", L"\u522A\u9664\u7DDA", L"\u9810\u89BD",
            L"\u6A19\u6E96", L"\u659C\u9AD4", L"\u7C97\u9AD4", L"\u7C97\u659C\u9AD4",
            L"\u95DC\u9589"
        };
        if (bcp.rfind(L"zh", 0) == 0) return {
            L"\u9009\u62E9\u5B57\u4F53", L"\u5B57\u4F53\uFF1A", L"\u5B57\u5F62\uFF1A", L"\u5927\u5C0F\uFF1A", L"\u6548\u679C",
            L"\u4E0B\u5212\u7EBF", L"\u5220\u9664\u7EBF", L"\u9884\u89C8",
            L"\u5E38\u89C4", L"\u503E\u659C", L"\u52A0\u7C97", L"\u7C97\u659C\u4F53",
            L"\u5173\u95ED"
        };
        return {
            L"Choose Font", L"Font:", L"Font style:", L"Size:", L"Effects",
            L"Underline", L"Strikeout", L"Preview",
            L"Regular", L"Italic", L"Bold", L"Bold Italic",
            L"Close"
        };
    }

    struct State
    {
        std::wstring key;
        std::wstring titleSuffix;
        int minWinW{ 480 };
        HWND hWnd{ nullptr };
        HWND hLblFont{ nullptr };
        HWND hEditSearch{ nullptr };
        HWND hListFont{ nullptr };
        HWND hLblStyle{ nullptr };
        HWND hListStyle{ nullptr };
        HWND hLblSize{ nullptr };
        HWND hEditSize{ nullptr };
        HWND hListSize{ nullptr };
        HWND hLblEffects{ nullptr };
        HWND hChkUnder{ nullptr };
        HWND hChkStrike{ nullptr };
        HWND hLblPreview{ nullptr };
        HWND hPreviewBox{ nullptr };
        HWND hBtnClose{ nullptr };
        HFONT hUiFont{ nullptr };
        HFONT hPreviewFont{ nullptr };
        FontInfo font;
        int minSize{ 5 };
        int maxSize{ 50 };
        bool syncing{ false };
        std::vector<std::wstring> allFonts;
        ApplyCallback onApply;
        RECT rcEffLine{};
        RECT rcPrevLine{};
    };

    static std::map<std::wstring, State*>& Instances()
    {
        static std::map<std::wstring, State*> s_map;
        return s_map;
    }

    static int CALLBACK EnumFontProc(const LOGFONTW* lpelfe, const TEXTMETRICW*, DWORD fontType, LPARAM lParam)
    {
        if (!lpelfe || !lpelfe->lfFaceName[0] || lpelfe->lfFaceName[0] == L'@' || fontType == 0)
            return 1;
        reinterpret_cast<std::set<std::wstring>*>(lParam)->insert(lpelfe->lfFaceName);
        return 1;
    }

    static void EmitApply(State* st)
    {
        if (st && st->onApply)
            st->onApply(st->font);
    }

    static void UpdatePreview(State* st)
    {
        if (!st || !st->hPreviewBox || !::IsWindow(st->hPreviewBox))
            return;
        if (st->hPreviewFont)
        {
            ::DeleteObject(st->hPreviewFont);
            st->hPreviewFont = nullptr;
        }
        int dpi = static_cast<int>(::GetDpiForWindow(st->hWnd));
        if (dpi <= 0) dpi = 96;
        int drawPt = (std::max)(st->minSize, (std::min)(st->font.size, 32));
        LOGFONTW lf{};
        lf.lfHeight = -::MulDiv(drawPt, dpi, 72);
        lf.lfWeight = st->font.bold ? FW_BOLD : FW_NORMAL;
        lf.lfItalic = st->font.italic ? TRUE : FALSE;
        lf.lfUnderline = st->font.underline ? TRUE : FALSE;
        lf.lfStrikeOut = st->font.strike_out ? TRUE : FALSE;
        lf.lfCharSet = DEFAULT_CHARSET;
        lf.lfQuality = CLEARTYPE_QUALITY;
        wcsncpy_s(lf.lfFaceName, st->font.name.GetString(), _TRUNCATE);
        st->hPreviewFont = ::CreateFontIndirectW(&lf);
        ::InvalidateRect(st->hPreviewBox, nullptr, FALSE);
        ::UpdateWindow(st->hPreviewBox);
    }

    static void PopulateFonts(State* st, const std::wstring& filter)
    {
        ::SendMessageW(st->hListFont, WM_SETREDRAW, FALSE, 0);
        ::SendMessageW(st->hListFont, LB_RESETCONTENT, 0, 0);
        CString lowFilter = filter.c_str();
        lowFilter.MakeLower();
        int selIdx = -1;
        for (const auto& name : st->allFonts)
        {
            if (!lowFilter.IsEmpty())
            {
                CString lowName = name.c_str();
                lowName.MakeLower();
                if (lowName.Find(lowFilter) < 0)
                    continue;
            }
            int idx = static_cast<int>(::SendMessageW(st->hListFont, LB_ADDSTRING, 0, reinterpret_cast<LPARAM>(name.c_str())));
            if (st->font.name.CompareNoCase(name.c_str()) == 0)
                selIdx = idx;
        }
        if (selIdx >= 0)
        {
            ::SendMessageW(st->hListFont, LB_SETCURSEL, selIdx, 0);
            ::SendMessageW(st->hListFont, LB_SETTOPINDEX, (std::max)(0, selIdx - 3), 0);
        }
        ::SendMessageW(st->hListFont, WM_SETREDRAW, TRUE, 0);
        ::InvalidateRect(st->hListFont, nullptr, TRUE);
    }

    static void PopulateSizes(State* st)
    {
        static const int kPresets[] = { 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 18, 20, 22, 24, 26, 28, 32, 36, 40, 44, 48, 50 };
        ::SendMessageW(st->hListSize, LB_RESETCONTENT, 0, 0);
        int selIdx = -1;
        for (int sz : kPresets)
        {
            if (sz < st->minSize || sz > st->maxSize)
                continue;
            wchar_t buf[16]{};
            swprintf_s(buf, L"%d", sz);
            int idx = static_cast<int>(::SendMessageW(st->hListSize, LB_ADDSTRING, 0, reinterpret_cast<LPARAM>(buf)));
            if (sz == st->font.size)
                selIdx = idx;
        }
        if (selIdx >= 0)
            ::SendMessageW(st->hListSize, LB_SETCURSEL, selIdx, 0);
    }

    static void Layout(State* st)
    {
        if (!st || !st->hWnd || !::IsWindow(st->hWnd))
            return;
        RECT rc{};
        ::GetClientRect(st->hWnd, &rc);
        int dpi = static_cast<int>(::GetDpiForWindow(st->hWnd));
        if (dpi <= 0) dpi = 96;
        auto S = [dpi](int v) { return ::MulDiv(v, dpi, 96); };

        int pad = S(16);
        int gap = S(14);
        int lblH = S(18);
        int editH = S(24);
        int btnH = S(28);
        int footerY = rc.bottom - pad - btnH;
        int prevH = S(78);
        int prevTitleY = footerY - S(12) - prevH - S(22);
        int listBottom = prevTitleY - S(14);

        int availW = (std::max)(S(360), static_cast<int>(rc.right) - pad * 2 - gap * 2);
        int col1W = availW * 46 / 100;
        int col2W = availW * 32 / 100;
        int col3W = availW - col1W - col2W;
        int x1 = pad;
        int x2 = x1 + col1W + gap;
        int x3 = x2 + col2W + gap;
        int y = pad;

        int listY = y + lblH + S(4) + editH + S(5);
        int listH = (std::max)(S(120), listBottom - listY);

        ::SetWindowPos(st->hLblFont, nullptr, x1, y, col1W, lblH, SWP_NOZORDER | SWP_NOACTIVATE);
        ::SetWindowPos(st->hLblStyle, nullptr, x2, y, col2W, lblH, SWP_NOZORDER | SWP_NOACTIVATE);
        ::SetWindowPos(st->hLblSize, nullptr, x3, y, col3W, lblH, SWP_NOZORDER | SWP_NOACTIVATE);

        int editY = y + lblH + S(4);
        ::SetWindowPos(st->hEditSearch, nullptr, x1, editY, col1W, editH, SWP_NOZORDER | SWP_NOACTIVATE);
        ::SetWindowPos(st->hEditSize, nullptr, x3, editY, col3W, editH, SWP_NOZORDER | SWP_NOACTIVATE);

        ::SetWindowPos(st->hListFont, nullptr, x1, listY, col1W, listH, SWP_NOZORDER | SWP_NOACTIVATE);
        ::SetWindowPos(st->hListSize, nullptr, x3, listY, col3W, listH, SWP_NOZORDER | SWP_NOACTIVATE);

        int styleH = (std::min)(S(102), listH - S(72));
        ::SetWindowPos(st->hListStyle, nullptr, x2, editY, col2W, editY + styleH > listBottom - S(64) ? S(88) : (styleH + editH + S(5)), SWP_NOZORDER | SWP_NOACTIVATE);
        RECT rcStyle{};
        ::GetWindowRect(st->hListStyle, &rcStyle);
        ::MapWindowPoints(nullptr, st->hWnd, reinterpret_cast<LPPOINT>(&rcStyle), 2);

        int effY = rcStyle.bottom + S(12);
        int effLblW = DarkMode::MeasureControlTextWidth(st->hLblEffects) + S(4);
        ::SetWindowPos(st->hLblEffects, nullptr, x2, effY, effLblW, lblH, SWP_NOZORDER | SWP_NOACTIVATE);
        st->rcEffLine = { x2 + effLblW + S(8), effY + lblH / 2, x2 + col2W, effY + lblH / 2 + 1 };
        ::SetWindowPos(st->hChkUnder, nullptr, x2 + S(4), effY + lblH + S(6), col2W - S(6), S(20), SWP_NOZORDER | SWP_NOACTIVATE);
        ::SetWindowPos(st->hChkStrike, nullptr, x2 + S(4), effY + lblH + S(30), col2W - S(6), S(20), SWP_NOZORDER | SWP_NOACTIVATE);

        int prevLblW = DarkMode::MeasureControlTextWidth(st->hLblPreview) + S(4);
        ::SetWindowPos(st->hLblPreview, nullptr, pad, prevTitleY, prevLblW, lblH, SWP_NOZORDER | SWP_NOACTIVATE);
        st->rcPrevLine = { pad + prevLblW + S(8), prevTitleY + lblH / 2, rc.right - pad, prevTitleY + lblH / 2 + 1 };
        ::SetWindowPos(st->hPreviewBox, nullptr, pad, prevTitleY + lblH + S(6), rc.right - pad * 2, prevH, SWP_NOZORDER | SWP_NOACTIVATE);

        int clsW = (std::max)(S(96), DarkMode::MeasureControlTextWidth(st->hBtnClose) + S(28));
        ::SetWindowPos(st->hBtnClose, nullptr, rc.right - pad - clsW, footerY, clsW, btnH, SWP_NOZORDER | SWP_NOACTIVATE);
        ::InvalidateRect(st->hWnd, nullptr, TRUE);
    }

    static LRESULT CALLBACK PreviewProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam, UINT_PTR uId, DWORD_PTR dwRef)
    {
        auto* st = reinterpret_cast<State*>(dwRef);
        if (msg == WM_ERASEBKGND)
            return 1;
        if (msg == WM_PAINT && st)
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

                HBRUSH bgBr = ::CreateSolidBrush(RGB(24, 24, 24));
                ::FillRect(memDC, &rc, bgBr);
                ::DeleteObject(bgBr);

                HBRUSH bdrBr = ::CreateSolidBrush(DarkMode::BORDER_COLOR);
                ::FrameRect(memDC, &rc, bdrBr);
                ::DeleteObject(bdrBr);

                HGDIOBJ oldF = st->hPreviewFont ? ::SelectObject(memDC, st->hPreviewFont) : nullptr;
                ::SetBkMode(memDC, TRANSPARENT);
                ::SetTextColor(memDC, RGB(245, 245, 245));
                RECT rcText = rc;
                ::InflateRect(&rcText, -8, -4);
                ::DrawTextW(memDC, L"AaBbYyZz   0123   CPU 42%   58 \u00B0C", -1, &rcText,
                    DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
                if (oldF) ::SelectObject(memDC, oldF);

                ::BitBlt(hdc, 0, 0, w, h, memDC, 0, 0, SRCCOPY);
                ::SelectObject(memDC, oldBmp);
                ::DeleteObject(memBmp);
                ::DeleteDC(memDC);
            }
            ::EndPaint(hWnd, &ps);
            return 0;
        }
        if (msg == WM_NCDESTROY)
            ::RemoveWindowSubclass(hWnd, PreviewProc, uId);
        return ::DefSubclassProc(hWnd, msg, wParam, lParam);
    }

    static LRESULT CALLBACK BorderListSubclassProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam, UINT_PTR uId, DWORD_PTR)
    {
        LRESULT res = ::DefSubclassProc(hWnd, msg, wParam, lParam);
        if (msg == WM_NCPAINT)
        {
            if (HDC hdc = ::GetWindowDC(hWnd))
            {
                RECT rc{};
                ::GetWindowRect(hWnd, &rc);
                ::OffsetRect(&rc, -rc.left, -rc.top);
                HBRUSH br = ::CreateSolidBrush(DarkMode::BORDER_COLOR);
                ::FrameRect(hdc, &rc, br);
                ::DeleteObject(br);
                ::ReleaseDC(hWnd, hdc);
            }
        }
        else if (msg == WM_NCDESTROY)
        {
            ::RemoveWindowSubclass(hWnd, BorderListSubclassProc, uId);
        }
        return res;
    }

    static LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
    {
        State* st = reinterpret_cast<State*>(::GetWindowLongPtrW(hWnd, GWLP_USERDATA));
        switch (msg)
        {
        case WM_CREATE:
        {
            auto* cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
            st = reinterpret_cast<State*>(cs->lpCreateParams);
            st->hWnd = hWnd;
            ::SetWindowLongPtrW(hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(st));

            int dpi = static_cast<int>(::GetDpiForWindow(hWnd));
            if (dpi <= 0) dpi = 96;
            auto S = [dpi](int v) { return ::MulDiv(v, dpi, 96); };
            st->hUiFont = ::CreateFontW(-S(12), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                DEFAULT_PITCH | FF_SWISS, L"Segoe UI");

            auto tx = GetTexts();
            HINSTANCE hInst = ::GetModuleHandleW(nullptr);
            wchar_t sizeTitle[64]{};
            swprintf_s(sizeTitle, L"%s (%d\u2013%d)", tx.lbl_size, st->minSize, st->maxSize);

            st->hLblFont    = ::CreateWindowExW(0, L"STATIC", tx.lbl_font, WS_CHILD | WS_VISIBLE | SS_LEFT, 0, 0, 10, 10, hWnd, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(IDC_DF_LBL_FONT)), hInst, nullptr);
            st->hLblStyle   = ::CreateWindowExW(0, L"STATIC", tx.lbl_style, WS_CHILD | WS_VISIBLE | SS_LEFT, 0, 0, 10, 10, hWnd, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(IDC_DF_LBL_STYLE)), hInst, nullptr);
            st->hLblSize    = ::CreateWindowExW(0, L"STATIC", sizeTitle, WS_CHILD | WS_VISIBLE | SS_LEFT, 0, 0, 10, 10, hWnd, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(IDC_DF_LBL_SIZE)), hInst, nullptr);
            st->hEditSearch = ::CreateWindowExW(0, L"EDIT", L"", WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_BORDER | ES_AUTOHSCROLL, 0, 0, 10, 10, hWnd, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(IDC_DF_EDIT_SEARCH)), hInst, nullptr);
            st->hEditSize   = ::CreateWindowExW(0, L"EDIT", L"", WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_BORDER | ES_NUMBER | ES_CENTER, 0, 0, 10, 10, hWnd, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(IDC_DF_EDIT_SIZE)), hInst, nullptr);
            st->hListFont   = ::CreateWindowExW(0, L"LISTBOX", L"", WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_BORDER | WS_VSCROLL | LBS_NOTIFY | LBS_NOINTEGRALHEIGHT | LBS_HASSTRINGS, 0, 0, 10, 10, hWnd, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(IDC_DF_LIST_FONT)), hInst, nullptr);
            st->hListStyle  = ::CreateWindowExW(0, L"LISTBOX", L"", WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_BORDER | LBS_NOTIFY | LBS_NOINTEGRALHEIGHT | LBS_HASSTRINGS, 0, 0, 10, 10, hWnd, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(IDC_DF_LIST_STYLE)), hInst, nullptr);
            st->hListSize   = ::CreateWindowExW(0, L"LISTBOX", L"", WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_BORDER | WS_VSCROLL | LBS_NOTIFY | LBS_NOINTEGRALHEIGHT | LBS_HASSTRINGS, 0, 0, 10, 10, hWnd, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(IDC_DF_LIST_SIZE)), hInst, nullptr);
            st->hLblEffects = ::CreateWindowExW(0, L"STATIC", tx.grp_effects, WS_CHILD | WS_VISIBLE | SS_LEFT, 0, 0, 10, 10, hWnd, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(IDC_DF_LBL_EFFECTS)), hInst, nullptr);
            st->hChkUnder   = ::CreateWindowExW(0, L"BUTTON", tx.chk_underline, WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_AUTOCHECKBOX, 0, 0, 10, 10, hWnd, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(IDC_DF_CHK_UNDER)), hInst, nullptr);
            st->hChkStrike  = ::CreateWindowExW(0, L"BUTTON", tx.chk_strikeout, WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_AUTOCHECKBOX, 0, 0, 10, 10, hWnd, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(IDC_DF_CHK_STRIKE)), hInst, nullptr);
            st->hLblPreview = ::CreateWindowExW(0, L"STATIC", tx.grp_preview, WS_CHILD | WS_VISIBLE | SS_LEFT, 0, 0, 10, 10, hWnd, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(IDC_DF_LBL_PREVIEW)), hInst, nullptr);
            st->hPreviewBox = ::CreateWindowExW(0, L"STATIC", L"", WS_CHILD | WS_VISIBLE, 0, 0, 10, 10, hWnd, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(IDC_DF_PREVIEW_BOX)), hInst, nullptr);
            st->hBtnClose   = ::CreateWindowExW(0, L"BUTTON", tx.btn_close, WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_DEFPUSHBUTTON, 0, 0, 96, 28, hWnd, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(IDC_DF_BTN_CLOSE)), hInst, nullptr);

            HWND allCtrls[] = {
                st->hLblFont, st->hLblStyle, st->hLblSize, st->hEditSearch, st->hEditSize,
                st->hListFont, st->hListStyle, st->hListSize, st->hLblEffects, st->hChkUnder, st->hChkStrike,
                st->hLblPreview, st->hBtnClose
            };
            for (HWND hc : allCtrls)
            {
                if (st->hUiFont)
                    ::SendMessageW(hc, WM_SETFONT, reinterpret_cast<WPARAM>(st->hUiFont), FALSE);
            }
            DarkMode::ApplyToControl(st->hChkUnder);
            DarkMode::ApplyToControl(st->hChkStrike);
            DarkMode::ApplyToControl(st->hBtnClose);
            ::SetWindowTheme(st->hListFont, L"DarkMode_Explorer", nullptr);
            ::SetWindowTheme(st->hListSize, L"DarkMode_Explorer", nullptr);
            ::SetWindowTheme(st->hListStyle, L"DarkMode_Explorer", nullptr);
            ::SetWindowSubclass(st->hEditSearch, BorderListSubclassProc, 1, 0);
            ::SetWindowSubclass(st->hEditSize, BorderListSubclassProc, 1, 0);
            ::SetWindowSubclass(st->hListFont, BorderListSubclassProc, 1, 0);
            ::SetWindowSubclass(st->hListStyle, BorderListSubclassProc, 1, 0);
            ::SetWindowSubclass(st->hListSize, BorderListSubclassProc, 1, 0);
            ::SetWindowSubclass(st->hPreviewBox, PreviewProc, 2, reinterpret_cast<DWORD_PTR>(st));

            std::set<std::wstring> fontSet;
            if (HDC hdc = ::GetDC(hWnd))
            {
                LOGFONTW lfEnum{};
                lfEnum.lfCharSet = DEFAULT_CHARSET;
                ::EnumFontFamiliesExW(hdc, &lfEnum, EnumFontProc, reinterpret_cast<LPARAM>(&fontSet), 0);
                ::ReleaseDC(hWnd, hdc);
            }
            st->allFonts.assign(fontSet.begin(), fontSet.end());

            st->syncing = true;
            ::SetWindowTextW(st->hEditSearch, st->font.name.GetString());
            PopulateFonts(st, L"");
            ::SendMessageW(st->hListStyle, LB_ADDSTRING, 0, reinterpret_cast<LPARAM>(tx.style_reg));
            ::SendMessageW(st->hListStyle, LB_ADDSTRING, 0, reinterpret_cast<LPARAM>(tx.style_italic));
            ::SendMessageW(st->hListStyle, LB_ADDSTRING, 0, reinterpret_cast<LPARAM>(tx.style_bold));
            ::SendMessageW(st->hListStyle, LB_ADDSTRING, 0, reinterpret_cast<LPARAM>(tx.style_bi));
            ::SendMessageW(st->hListStyle, LB_SETCURSEL, (st->font.bold ? 2 : 0) + (st->font.italic ? 1 : 0), 0);

            ::SendMessageW(st->hEditSize, EM_SETLIMITTEXT, 2, 0);
            ::SetWindowTextW(st->hEditSize, std::to_wstring(st->font.size).c_str());
            PopulateSizes(st);
            ::SendMessageW(st->hChkUnder, BM_SETCHECK, st->font.underline ? BST_CHECKED : BST_UNCHECKED, 0);
            ::SendMessageW(st->hChkStrike, BM_SETCHECK, st->font.strike_out ? BST_CHECKED : BST_UNCHECKED, 0);
            st->syncing = false;

            // Auto-widen initial window cleanly for long languages
            {
                int wUnder = st->hChkUnder ? DarkMode::MeasureControlTextWidth(st->hChkUnder) + S(32) : 0;
                int wStrike = st->hChkStrike ? DarkMode::MeasureControlTextWidth(st->hChkStrike) + S(32) : 0;
                int wCol2 = (std::max)({ S(156), wUnder, wStrike });
                int wLblSize = st->hLblSize ? DarkMode::MeasureControlTextWidth(st->hLblSize) + S(12) : S(84);
                int minClientW = (std::max)(S(560), S(32 + 28) + S(230) + wCol2 + (std::max)(S(96), wLblSize));
                DWORD style = static_cast<DWORD>(::GetWindowLongPtrW(hWnd, GWL_STYLE));
                RECT rcMinW{ 0, 0, minClientW, S(380) };
                ::AdjustWindowRectEx(&rcMinW, style, FALSE, 0);
                st->minWinW = rcMinW.right - rcMinW.left;
                RECT rcC{};
                ::GetClientRect(hWnd, &rcC);
                if (rcC.right - rcC.left < minClientW)
                {
                    RECT rcW{ 0, 0, minClientW, (std::max)(static_cast<int>(rcC.bottom - rcC.top), S(420)) };
                    ::AdjustWindowRectEx(&rcW, style, FALSE, 0);
                    ::SetWindowPos(hWnd, nullptr, 0, 0, rcW.right - rcW.left, rcW.bottom - rcW.top, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
                }
            }
            Layout(st);
            UpdatePreview(st);
            return 0;
        }
        case WM_ERASEBKGND:
        {
            HDC hdc = reinterpret_cast<HDC>(wParam);
            RECT rc{};
            ::GetClientRect(hWnd, &rc);
            ::FillRect(hdc, &rc, DarkMode::GetBgBrush());
            return 1;
        }
        case WM_PAINT:
        {
            PAINTSTRUCT ps{};
            HDC hdc = ::BeginPaint(hWnd, &ps);
            RECT rc{};
            ::GetClientRect(hWnd, &rc);
            ::FillRect(hdc, &rc, DarkMode::GetBgBrush());
            if (st)
            {
                HBRUSH lineBr = ::CreateSolidBrush(DarkMode::BORDER_COLOR);
                if (st->rcEffLine.right > st->rcEffLine.left)
                    ::FillRect(hdc, &st->rcEffLine, lineBr);
                if (st->rcPrevLine.right > st->rcPrevLine.left)
                    ::FillRect(hdc, &st->rcPrevLine, lineBr);
                ::DeleteObject(lineBr);
            }
            ::EndPaint(hWnd, &ps);
            return 0;
        }
        case WM_CTLCOLORLISTBOX:
        case WM_CTLCOLOREDIT:
        {
            HDC hdc = reinterpret_cast<HDC>(wParam);
            ::SetTextColor(hdc, DarkMode::TEXT_COLOR);
            ::SetBkColor(hdc, DarkMode::CTRL_BG_COLOR);
            return reinterpret_cast<LRESULT>(DarkMode::GetCtrlBrush());
        }
        case WM_CTLCOLORSTATIC:
        {
            HDC hdc = reinterpret_cast<HDC>(wParam);
            HWND hCtrl = reinterpret_cast<HWND>(lParam);
            if (st && (hCtrl == st->hLblEffects || hCtrl == st->hLblPreview))
                ::SetTextColor(hdc, DarkMode::ACCENT_COLOR);
            else
                ::SetTextColor(hdc, DarkMode::TEXT_COLOR);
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
        case WM_COMMAND:
            if (st && !st->syncing)
            {
                UINT id = LOWORD(wParam);
                UINT code = HIWORD(wParam);
                if (id == IDC_DF_BTN_CLOSE || id == IDCANCEL)
                {
                    ::DestroyWindow(hWnd);
                    return 0;
                }
                if (id == IDC_DF_EDIT_SEARCH && code == EN_CHANGE)
                {
                    wchar_t buf[128]{};
                    ::GetWindowTextW(st->hEditSearch, buf, _countof(buf));
                    st->syncing = true;
                    PopulateFonts(st, buf);
                    st->syncing = false;
                    return 0;
                }
                if (id == IDC_DF_LIST_FONT && code == LBN_SELCHANGE)
                {
                    int sel = static_cast<int>(::SendMessageW(st->hListFont, LB_GETCURSEL, 0, 0));
                    if (sel >= 0)
                    {
                        wchar_t buf[128]{};
                        ::SendMessageW(st->hListFont, LB_GETTEXT, sel, reinterpret_cast<LPARAM>(buf));
                        st->font.name = buf;
                        st->syncing = true;
                        ::SetWindowTextW(st->hEditSearch, buf);
                        st->syncing = false;
                        UpdatePreview(st);
                        EmitApply(st);
                    }
                    return 0;
                }
                if (id == IDC_DF_LIST_STYLE && code == LBN_SELCHANGE)
                {
                    int sel = static_cast<int>(::SendMessageW(st->hListStyle, LB_GETCURSEL, 0, 0));
                    if (sel >= 0)
                    {
                        st->font.bold = (sel == 2 || sel == 3);
                        st->font.italic = (sel == 1 || sel == 3);
                        UpdatePreview(st);
                        EmitApply(st);
                    }
                    return 0;
                }
                if (id == IDC_DF_LIST_SIZE && code == LBN_SELCHANGE)
                {
                    int sel = static_cast<int>(::SendMessageW(st->hListSize, LB_GETCURSEL, 0, 0));
                    if (sel >= 0)
                    {
                        wchar_t buf[16]{};
                        ::SendMessageW(st->hListSize, LB_GETTEXT, sel, reinterpret_cast<LPARAM>(buf));
                        int sz = _wtoi(buf);
                        if (sz >= st->minSize && sz <= st->maxSize)
                        {
                            st->font.size = sz;
                            st->syncing = true;
                            ::SetWindowTextW(st->hEditSize, buf);
                            st->syncing = false;
                            UpdatePreview(st);
                            EmitApply(st);
                        }
                    }
                    return 0;
                }
                if (id == IDC_DF_EDIT_SIZE && code == EN_CHANGE)
                {
                    wchar_t buf[16]{};
                    ::GetWindowTextW(st->hEditSize, buf, _countof(buf));
                    int sz = _wtoi(buf);
                    if (sz >= st->minSize && sz <= st->maxSize)
                    {
                        st->font.size = sz;
                        st->syncing = true;
                        PopulateSizes(st);
                        st->syncing = false;
                        UpdatePreview(st);
                        EmitApply(st);
                    }
                    return 0;
                }
                if ((id == IDC_DF_CHK_UNDER || id == IDC_DF_CHK_STRIKE) && code == BN_CLICKED)
                {
                    st->font.underline = (::SendMessageW(st->hChkUnder, BM_GETCHECK, 0, 0) == BST_CHECKED);
                    st->font.strike_out = (::SendMessageW(st->hChkStrike, BM_GETCHECK, 0, 0) == BST_CHECKED);
                    UpdatePreview(st);
                    EmitApply(st);
                    return 0;
                }
            }
            break;
        case WM_SIZE:
            if (wParam != SIZE_MINIMIZED && st)
                Layout(st);
            return 0;
        case WM_GETMINMAXINFO:
        {
            int dpi = static_cast<int>(::GetDpiForWindow(hWnd));
            if (dpi <= 0) dpi = 96;
            auto* mmi = reinterpret_cast<MINMAXINFO*>(lParam);
            mmi->ptMinTrackSize.x = (std::max)(::MulDiv(480, dpi, 96), st ? st->minWinW : 0);
            mmi->ptMinTrackSize.y = ::MulDiv(380, dpi, 96);
            return 0;
        }
        case WM_KEYDOWN:
            if (wParam == VK_ESCAPE)
            {
                ::DestroyWindow(hWnd);
                return 0;
            }
            break;
        case WM_CLOSE:
            ::DestroyWindow(hWnd);
            return 0;
        case WM_DESTROY:
            if (st)
            {
                if (st->hUiFont) ::DeleteObject(st->hUiFont);
                if (st->hPreviewFont) ::DeleteObject(st->hPreviewFont);
                Instances().erase(st->key);
                delete st;
            }
            return 0;
        }
        return ::DefWindowProcW(hWnd, msg, wParam, lParam);
    }
};
