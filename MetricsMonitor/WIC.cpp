#include "stdafx.h"
#include "WIC.h"
#include "MetricsMonitor.h"
#include <algorithm>
#include <cmath>
#include <vector>

CWICFactory CWICFactory::m_instance;

CWICFactory::CWICFactory()
{
#ifndef COMPILE_IN_WIN_XP
    //Initialize m_pWICFactory
    _hrOleInit = ::OleInitialize(NULL);
    CoCreateInstance(CLSID_WICImagingFactory, NULL, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&m_pWICFactory));
    if (m_pWICFactory == nullptr)
        CoCreateInstance(CLSID_WICImagingFactory1, NULL, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&m_pWICFactory));
#endif
}

CWICFactory::~CWICFactory()
{
    if (m_pWICFactory)
    {
        m_pWICFactory->Release();
        m_pWICFactory = NULL;
    }

    if (SUCCEEDED(_hrOleInit))
    {
        OleUninitialize();
    }
}


//////////////////////////////////////////////////////////

typedef DWORD ARGB;
std::map<HICON, HBITMAP> CMenuIcon::m_icon_map;

CMenuIcon::CMenuIcon()
{
}

CMenuIcon::~CMenuIcon()
{
}

HRESULT CMenuIcon::AddIconToMenuItem(HMENU hmenu, int iMenuItem, BOOL fByPosition, HICON hicon)
{
    //Do not add menu icons under Wine because they render incorrectly
    if (theApp.m_win_version.IsWine())
        return 0;

#ifndef COMPILE_IN_WIN_XP
    HBITMAP hbmp{};
    HRESULT hr = GetBitmapByIcon(hicon, hbmp);

    if (SUCCEEDED(hr))
    {
        hr = AddBitmapToMenuItem(hmenu, iMenuItem, fByPosition, hbmp);
    }

    return hr;
#else
    return 0;
#endif // !COMPILE_IN_WIN_XP
}

HRESULT CMenuIcon::AddBitmapToMenuItem(HMENU hmenu, int iItem, BOOL fByPosition, HBITMAP hbmp)
{
    HRESULT hr = E_FAIL;

    // Create a matching rounded light-blue checked-state badge bitmap (#60CDFF pill + crisp dark icon)
    static std::map<HBITMAP, HBITMAP> s_checked_map;
    HBITMAP hChecked = hbmp;
    auto it = s_checked_map.find(hbmp);
    if (it != s_checked_map.end())
    {
        hChecked = it->second;
    }
    else if (hbmp != nullptr)
    {
        BITMAP bm{};
        if (::GetObject(hbmp, sizeof(bm), &bm) == sizeof(bm) && bm.bmWidth > 0 && bm.bmHeight > 0)
        {
            int w = bm.bmWidth;
            int h = bm.bmHeight;
            BITMAPINFO bmi{};
            InitBitmapInfo(&bmi, sizeof(bmi), w, -h, 32);
            void* dstBits = nullptr;
            HDC screenDC = ::GetDC(nullptr);
            HBITMAP hBadge = ::CreateDIBSection(screenDC, &bmi, DIB_RGB_COLORS, &dstBits, nullptr, 0);
            if (hBadge && dstBits)
            {
                std::vector<BYTE> srcBuf(static_cast<size_t>(w) * static_cast<size_t>(h) * 4);
                ::GetDIBits(screenDC, hbmp, 0, h, srcBuf.data(), &bmi, DIB_RGB_COLORS);

                BYTE* dst = static_cast<BYTE*>(dstBits);
                // Rounded light-blue pill background (#3FA9F5 / #60CDFF glow tone)
                const double rad = 3.0;
                for (int y = 0; y < h; ++y)
                {
                    for (int x = 0; x < w; ++x)
                    {
                        double dx = 0.0, dy = 0.0;
                        if (x < rad) dx = rad - (x + 0.5);
                        else if (x > w - 1 - rad) dx = (x + 0.5) - (w - rad);
                        if (y < rad) dy = rad - (y + 0.5);
                        else if (y > h - 1 - rad) dy = (y + 0.5) - (h - rad);
                        double dist = sqrt(dx * dx + dy * dy);
                        double edgeA = (dist <= rad - 0.5) ? 1.0 : (dist >= rad + 0.5 ? 0.0 : (rad + 0.5 - dist));

                        size_t idx = (static_cast<size_t>(y) * static_cast<size_t>(w) + static_cast<size_t>(x)) * 4;
                        double bgA = edgeA;
                        double bgR = 96.0, bgG = 205.0, bgB = 255.0; // #60CDFF

                        double sA = srcBuf[idx + 3] / 255.0;
                        // Dark crisp icon glyph (#14181E) centered on bright blue pill
                        double fgR = 20.0, fgG = 24.0, fgB = 30.0;

                        double outA = sA + bgA * (1.0 - sA);
                        double outR = (fgR * sA + bgR * bgA * (1.0 - sA));
                        double outG = (fgG * sA + bgG * bgA * (1.0 - sA));
                        double outB = (fgB * sA + bgB * bgA * (1.0 - sA));

                        dst[idx + 0] = static_cast<BYTE>((std::min)(255.0, outB));
                        dst[idx + 1] = static_cast<BYTE>((std::min)(255.0, outG));
                        dst[idx + 2] = static_cast<BYTE>((std::min)(255.0, outR));
                        dst[idx + 3] = static_cast<BYTE>((std::min)(255.0, outA * 255.0));
                    }
                }
                s_checked_map[hbmp] = hBadge;
                hChecked = hBadge;
            }
            ::ReleaseDC(nullptr, screenDC);
        }
    }

    MENUITEMINFO mii = { sizeof(mii) };
    mii.fMask = MIIM_CHECKMARKS;
    mii.hbmpChecked = hChecked;
    mii.hbmpUnchecked = hbmp;
    if (SetMenuItemInfo(hmenu, iItem, fByPosition, &mii))
    {
        hr = S_OK;
    }

    return hr;
}

void CMenuIcon::ApplyBlueRadioMarks(HMENU hmenu, UINT first, UINT last, bool byPosition)
{
    if (hmenu == nullptr)
        return;

    static HBITMAP s_blue_radio_bmp = nullptr;
    if (s_blue_radio_bmp == nullptr)
    {
        const int sz = 16;
        BITMAPINFO bmi{};
        InitBitmapInfo(&bmi, sizeof(bmi), sz, -sz, 32);
        void* bits = nullptr;
        HDC screenDC = ::GetDC(nullptr);
        s_blue_radio_bmp = ::CreateDIBSection(screenDC, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
        ::ReleaseDC(nullptr, screenDC);
        if (s_blue_radio_bmp && bits)
        {
            BYTE* dst = static_cast<BYTE*>(bits);
            const double cx = (sz - 1) * 0.5;
            const double cy = (sz - 1) * 0.5;
            const double outerR = 6.2;
            const double dotR = 2.6;
            for (int y = 0; y < sz; ++y)
            {
                for (int x = 0; x < sz; ++x)
                {
                    double d = sqrt((x - cx) * (x - cx) + (y - cy) * (y - cy));
                    double outerA = (d <= outerR - 0.5) ? 1.0 : (d >= outerR + 0.5 ? 0.0 : (outerR + 0.5 - d));
                    double dotA = (d <= dotR - 0.5) ? 1.0 : (d >= dotR + 0.5 ? 0.0 : (dotR + 0.5 - d));
                    // Rounded luminous blue badge (#60CDFF) with crisp dark center dot (#14181E)
                    double r = (96.0 * (1.0 - dotA) + 20.0 * dotA) * outerA;
                    double g = (205.0 * (1.0 - dotA) + 24.0 * dotA) * outerA;
                    double b = (255.0 * (1.0 - dotA) + 30.0 * dotA) * outerA;
                    size_t idx = (static_cast<size_t>(y) * sz + static_cast<size_t>(x)) * 4;
                    dst[idx + 0] = static_cast<BYTE>((std::min)(255.0, b));
                    dst[idx + 1] = static_cast<BYTE>((std::min)(255.0, g));
                    dst[idx + 2] = static_cast<BYTE>((std::min)(255.0, r));
                    dst[idx + 3] = static_cast<BYTE>((std::min)(255.0, outerA * 255.0));
                }
            }
        }
    }
    if (s_blue_radio_bmp == nullptr)
        return;

    int count = ::GetMenuItemCount(hmenu);
    for (UINT idx = first; idx <= last; ++idx)
    {
        if (byPosition && static_cast<int>(idx) >= count)
            break;
        MENUITEMINFO mii{ sizeof(mii) };
        mii.fMask = MIIM_CHECKMARKS;
        mii.hbmpChecked = s_blue_radio_bmp;
        mii.hbmpUnchecked = nullptr;
        ::SetMenuItemInfo(hmenu, idx, byPosition ? TRUE : FALSE, &mii);
    }
}

void CMenuIcon::InitBitmapInfo(BITMAPINFO * pbmi, ULONG cbInfo, LONG cx, LONG cy, WORD bpp)
{
    ZeroMemory(pbmi, cbInfo);
    pbmi->bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    pbmi->bmiHeader.biPlanes = 1;
    pbmi->bmiHeader.biCompression = BI_RGB;

    pbmi->bmiHeader.biWidth = cx;
    pbmi->bmiHeader.biHeight = cy;
    pbmi->bmiHeader.biBitCount = bpp;
}

HRESULT CMenuIcon::Create32BitHBITMAP(HDC hdc, const SIZE * psize, void ** ppvBits, HBITMAP * phBmp)
{
    *phBmp = NULL;

    BITMAPINFO bmi;
    InitBitmapInfo(&bmi, sizeof(bmi), psize->cx, psize->cy, 32);

    HDC hdcUsed = hdc ? hdc : GetDC(NULL);
    if (hdcUsed)
    {
        *phBmp = CreateDIBSection(hdcUsed, &bmi, DIB_RGB_COLORS, ppvBits, NULL, 0);
        if (hdc != hdcUsed)
        {
            ReleaseDC(NULL, hdcUsed);
        }
    }
    return (NULL == *phBmp) ? E_OUTOFMEMORY : S_OK;
}

HRESULT CMenuIcon::GetBitmapByIcon(HICON hicon, HBITMAP& hbmp)
{
    auto iter = m_icon_map.find(hicon);
    if (iter != m_icon_map.end())
    {
        hbmp = iter->second;
        return ERROR_SUCCESS;
    }
    else
    {
        if (CWICFactory::GetWIC() == nullptr)
            return 0;
        hbmp = NULL;

        IWICBitmap* pBitmap;
        HRESULT hr = CWICFactory::GetWIC()->CreateBitmapFromHICON(hicon, &pBitmap);
        if (SUCCEEDED(hr))
        {
            IWICFormatConverter* pConverter;
            hr = CWICFactory::GetWIC()->CreateFormatConverter(&pConverter);
            if (SUCCEEDED(hr))
            {
                hr = pConverter->Initialize(pBitmap, GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone, NULL, 0.0f, WICBitmapPaletteTypeCustom);
                if (SUCCEEDED(hr))
                {
                    UINT cx, cy;
                    hr = pConverter->GetSize(&cx, &cy);
                    if (SUCCEEDED(hr))
                    {
                        const SIZE sizIcon = { (int)cx, -(int)cy };
                        BYTE* pbBuffer;
                        hr = Create32BitHBITMAP(NULL, &sizIcon, reinterpret_cast<void**>(&pbBuffer), &hbmp);
                        if (SUCCEEDED(hr))
                        {
                            const UINT cbStride = cx * sizeof(ARGB);
                            const UINT cbBuffer = cy * cbStride;
                            hr = pConverter->CopyPixels(NULL, cbStride, cbBuffer, pbBuffer);
                        }
                    }
                }

                pConverter->Release();
            }

            pBitmap->Release();
        }
        if (SUCCEEDED(hr))
        {
            m_icon_map[hicon] = hbmp;
        }
        if (FAILED(hr))
        {
            DeleteObject(hbmp);
            hbmp = NULL;
        }
        return hr;
    }
}
