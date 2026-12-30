#include "stdafx.h"
#include "DarkModeHelper.h"
#include "ColorSettingListCtrl.h"
#include "DrawCommonHelper.h"

IMPLEMENT_DYNAMIC(CColorSettingListCtrl, CListCtrl)

CColorSettingListCtrl::CColorSettingListCtrl()
{
}


CColorSettingListCtrl::~CColorSettingListCtrl()
{
}

void CColorSettingListCtrl::SetItemColor(int row, int col, COLORREF color)
{
    m_colors[row][col] = color;
}


COLORREF CColorSettingListCtrl::GetItemColor(int row, int col)
{
    return m_colors[row][col];
}

void CColorSettingListCtrl::SetFlashRow(int row, bool on)
{
    int prev = m_flash_row;
    m_flash_row = on ? row : -1;
    m_flash_on = on;
    if (::IsWindow(m_hWnd))
    {
        if (prev >= 0 && prev < GetItemCount())
            RedrawItems(prev, prev);
        if (row >= 0 && row < GetItemCount())
            RedrawItems(row, row);
        UpdateWindow();
    }
}

BEGIN_MESSAGE_MAP(CColorSettingListCtrl, CListCtrl)
	ON_NOTIFY_REFLECT(NM_CUSTOMDRAW, &CColorSettingListCtrl::OnNMCustomdraw)
    ON_WM_SETCURSOR()
END_MESSAGE_MAP()

BOOL CColorSettingListCtrl::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message)
{
    CPoint pt;
    if (::GetCursorPos(&pt))
    {
        ScreenToClient(&pt);
        LVHITTESTINFO hit{};
        hit.pt = pt;
        SubItemHitTest(&hit);
        if (hit.iItem >= 0 && hit.iItem < GetItemCount())
        {
            auto itRow = m_colors.find(hit.iItem);
            if (itRow != m_colors.end() && itRow->second.count(hit.iSubItem) > 0)
            {
                ::SetCursor(::LoadCursorW(nullptr, IDC_HAND));
                return TRUE;
            }
        }
    }
    return CListCtrl::OnSetCursor(pWnd, nHitTest, message);
}


void CColorSettingListCtrl::OnNMCustomdraw(NMHDR *pNMHDR, LRESULT *pResult)
{
	*pResult = CDRF_DODEFAULT;
	LPNMLVCUSTOMDRAW lplvdr = reinterpret_cast<LPNMLVCUSTOMDRAW>(pNMHDR);
	NMCUSTOMDRAW& nmcd = lplvdr->nmcd;
	switch (lplvdr->nmcd.dwDrawStage)	//Check status   
	{
	case CDDS_PREPAINT:
		*pResult = CDRF_NOTIFYITEMDRAW;
		break;
	case CDDS_ITEMPREPAINT:			//If color needs to be changed before drawing ITEM
		if (nmcd.dwItemSpec >= 0 && nmcd.dwItemSpec < GetItemCount())
		{
			//double range = m_item_rage_data[nmcd.dwItemSpec].data_value;
			//CDC* pDC = CDC::FromHandle(nmcd.hdc); //Get drawing DC
			//CRect item_rect, draw_rect;
			//GetSubItemRect(nmcd.dwItemSpec,m_draw_item_range_row, LVIR_BOUNDS, item_rect); //Get bounding rect of the cell to draw
			//CDrawCommon::SetDrawRect(pDC, item_rect); //Set drawing area to current column
			//draw_rect = item_rect;
			//if (draw_rect.Height() > 2 * m_margin)
			//{
			//	draw_rect.top += m_margin;
			//	draw_rect.bottom -= m_margin;
			//}
			//int width;
			//if (m_use_log_scale) //Use logarithmic scale (y=ln(x+1))
			//{
			//	range = std::log(range + 1);
			//	width = static_cast<int>(range*draw_rect.Width() / std::log(1000 + 1));
			//}
			//else //Use linear scale (y=x)
			//{
			//	width = static_cast<int>(range*draw_rect.Width() / 1000);
			//}
			//draw_rect.right = draw_rect.left + width;
			//pDC->FillSolidRect(draw_rect, m_item_rage_data[nmcd.dwItemSpec].color);

			//// After drawing the current column, set the draw region to the left area to prevent overwriting the current column
			//CRect rect1{ item_rect };
			//rect1.left = 0;
			//rect1.right = item_rect.left;
			//CDrawCommon::SetDrawRect(pDC, rect1);

            CDC* pDC = CDC::FromHandle(nmcd.hdc);		//Get drawing DC
            int row = static_cast<int>(nmcd.dwItemSpec);
            bool isSelected = ((GetItemState(row, LVIS_SELECTED) & LVIS_SELECTED) != 0);
            bool isFlashing = (m_flash_on && row == m_flash_row);
            COLORREF rowBg = isFlashing ? RGB(34, 92, 130) : (isSelected ? RGB(58, 70, 84) : DarkMode::CTRL_BG_COLOR);
            COLORREF outlineClr = isFlashing ? RGB(96, 205, 255) : RGB(192, 192, 192);
            CRect item_rect;
            auto& col_color_map = m_colors[nmcd.dwItemSpec];
            for (auto iter = col_color_map.begin(); iter != col_color_map.end(); ++iter)
            {
                GetSubItemRect(nmcd.dwItemSpec, iter->first, LVIR_BOUNDS, item_rect);	//Get rectangle of drawing cell
                //Set drawing clip region
                CDrawCommon::SetDrawRect(pDC, item_rect);
                //Draw using double buffering
                CDrawDoubleBuffer draw_double_buffer(pDC, item_rect);
                //Fill background
                item_rect.MoveToXY(0, 0);
                draw_double_buffer.GetMemDC()->FillSolidRect(item_rect, rowBg);
                //Draw color rectangle
                item_rect.DeflateRect(m_margin, m_margin);
                draw_double_buffer.GetMemDC()->FillSolidRect(item_rect, iter->second);
                //Draw rectangle border (glows bright #60CDFF when flashed from Metrics/Texts dialogs)
                CDrawCommon drawer;
                drawer.Create(draw_double_buffer.GetMemDC(), this);
                drawer.DrawRectOutLine(item_rect, outlineClr);
                if (isFlashing)
                {
                    CRect innerGlow = item_rect;
                    innerGlow.DeflateRect(1, 1);
                    drawer.DrawRectOutLine(innerGlow, outlineClr);
                }
            }
            if (isFlashing || isSelected)
                lplvdr->clrTextBk = rowBg;
            //After drawing the current column, set the drawing region to the first column area to prevent overwriting the color column
            CRect rect1{};
            GetSubItemRect(nmcd.dwItemSpec, 1, LVIR_BOUNDS, rect1);	//Get rectangle of cell in column 1
            rect1.right = rect1.left;
            rect1.left = 0;
            CDrawCommon::SetDrawRect(pDC, rect1);

		}
		*pResult = ((m_flash_on && static_cast<int>(nmcd.dwItemSpec) == m_flash_row) ? CDRF_NEWFONT : CDRF_DODEFAULT) | CDRF_NOTIFYPOSTPAINT;
		break;
	case CDDS_ITEMPOSTPAINT:
		if (nmcd.dwItemSpec >= 0 && static_cast<int>(nmcd.dwItemSpec) < GetItemCount())
		{
			int row = static_cast<int>(nmcd.dwItemSpec);
			bool isActive = m_active_cb ? m_active_cb(row) : false;
			bool isSelected = ((GetItemState(row, LVIS_SELECTED) & LVIS_SELECTED) != 0);
			bool isFlashing = (m_flash_on && row == m_flash_row);
			COLORREF rowBg = isFlashing ? RGB(34, 92, 130) : (isSelected ? RGB(58, 70, 84) : DarkMode::CTRL_BG_COLOR);

			CRect rcCol0{}, rcCol1{}, rcLabel{};
			GetSubItemRect(row, 0, LVIR_BOUNDS, rcCol0);
			if (GetSubItemRect(row, 1, LVIR_BOUNDS, rcCol1))
				rcCol0.right = rcCol1.left;
			GetSubItemRect(row, 0, LVIR_LABEL, rcLabel);

			int dpi = static_cast<int>(::GetDpiForWindow(m_hWnd));
			if (dpi <= 0) dpi = 96;
			auto S = [dpi](int px) { return ::MulDiv(px, dpi, 96); };

			::SelectClipRgn(nmcd.hdc, nullptr);
			HRGN rgn = ::CreateRectRgnIndirect(&rcCol0);
			::SelectClipRgn(nmcd.hdc, rgn);

			HBRUSH brBg = ::CreateSolidBrush(rowBg);
			::FillRect(nmcd.hdc, &rcCol0, brBg);
			::DeleteObject(brBg);

			CString itemText = GetItemText(row, 0);
			int textLeft = (std::max)(static_cast<int>(rcCol0.left) + S(6), static_cast<int>(rcLabel.left));
			int dotReserve = isActive ? (S(6) + S(10)) : 0;
			RECT rcText{ textLeft, rcCol0.top, rcCol0.right - S(4) - dotReserve, rcCol0.bottom };
			HFONT hFont = reinterpret_cast<HFONT>(::SendMessageW(m_hWnd, WM_GETFONT, 0, 0));
			HGDIOBJ oldFont = hFont ? ::SelectObject(nmcd.hdc, hFont) : nullptr;
			::SetBkMode(nmcd.hdc, TRANSPARENT);
			::SetTextColor(nmcd.hdc, isFlashing ? RGB(255, 255, 255) : DarkMode::TEXT_COLOR);
			::DrawTextW(nmcd.hdc, itemText, -1, &rcText, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
			if (oldFont) ::SelectObject(nmcd.hdc, oldFont);

			if (isActive)
				DarkMode::DrawActiveDot(nmcd.hdc, textLeft, rcCol0.top, rcCol0.bottom, itemText, hFont, rcCol0.right - S(2), m_hWnd);

			::SelectClipRgn(nmcd.hdc, nullptr);
			::DeleteObject(rgn);

			if (isFlashing)
			{
				CRect rcRow{};
				GetItemRect(row, &rcRow, LVIR_BOUNDS);
				HBRUSH brFrame = ::CreateSolidBrush(RGB(96, 205, 255));
				::FrameRect(nmcd.hdc, &rcRow, brFrame);
				::DeleteObject(brFrame);
			}
		}
		*pResult = CDRF_DODEFAULT;
		break;
	}
}
