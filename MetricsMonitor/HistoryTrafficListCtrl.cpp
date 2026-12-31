#include "stdafx.h"
#include "DarkModeHelper.h"
#include "HistoryTrafficListCtrl.h"
#include "DrawCommonHelper.h"

IMPLEMENT_DYNAMIC(CHistoryTrafficListCtrl, CListCtrl)

CHistoryTrafficListCtrl::CHistoryTrafficListCtrl()
{
}


CHistoryTrafficListCtrl::~CHistoryTrafficListCtrl()
{
}
void CHistoryTrafficListCtrl::SetDrawItemRangeData(int item, double range, COLORREF color)
{
	if (item < 0) return;
	if (item >= static_cast<int>(m_item_rage_data.size()))
		m_item_rage_data.resize(item + 1);
	m_item_rage_data[item].data_value = range;
	m_item_rage_data[item].color = color;
}

void CHistoryTrafficListCtrl::SetDrawItemRangInLogScale(bool log_scale)
{
	m_use_log_scale = log_scale;
	Invalidate();
}

BEGIN_MESSAGE_MAP(CHistoryTrafficListCtrl, CListCtrl)
	ON_NOTIFY_REFLECT(NM_CUSTOMDRAW, &CHistoryTrafficListCtrl::OnNMCustomdraw)
END_MESSAGE_MAP()


void CHistoryTrafficListCtrl::OnNMCustomdraw(NMHDR *pNMHDR, LRESULT *pResult)
{
	if (m_draw_item_range)
	{
		*pResult = CDRF_DODEFAULT;
		LPNMLVCUSTOMDRAW lplvdr = reinterpret_cast<LPNMLVCUSTOMDRAW>(pNMHDR);
		NMCUSTOMDRAW& nmcd = lplvdr->nmcd;
		switch (lplvdr->nmcd.dwDrawStage)	//Check status   
		{
		case CDDS_PREPAINT:
			*pResult = CDRF_NOTIFYITEMDRAW;
			break;
		case CDDS_ITEMPREPAINT:
			// Never mutate clip region during ITEMPREPAINT (breaks LVS_EX_DOUBLEBUFFER text rendering).
			// Request ITEMPOSTPAINT so Windows draws columns 0..3 cleanly first, then paint the bar in column 4.
			*pResult = CDRF_NOTIFYPOSTPAINT;
			break;
		case CDDS_ITEMPOSTPAINT:
			if ((m_hidden_col_mask & (1 << m_draw_item_range_row)) == 0
				&& nmcd.dwItemSpec >= 0 && nmcd.dwItemSpec < m_item_rage_data.size())
			{
				double range = m_item_rage_data[nmcd.dwItemSpec].data_value;
				CDC* pDC = CDC::FromHandle(nmcd.hdc);
				CRect item_rect{};
				if (GetSubItemRect(static_cast<int>(nmcd.dwItemSpec), m_draw_item_range_row, LVIR_BOUNDS, item_rect)
					&& item_rect.Width() > 0 && item_rect.Height() > 0)
				{
					int saved = pDC->SaveDC();
					pDC->IntersectClipRect(&item_rect);

					const bool isSelected = (GetItemState(static_cast<int>(nmcd.dwItemSpec), LVIS_SELECTED) & LVIS_SELECTED) != 0;
					COLORREF bgClr = isSelected ? RGB(42, 68, 96) : DarkMode::CTRL_BG_COLOR;
					pDC->FillSolidRect(&item_rect, bgClr);

					CRect bar_rect = item_rect;
					if (bar_rect.Width() > 2 * m_margin)
						bar_rect.DeflateRect(m_margin, 0);
					if (bar_rect.Height() > 2 * m_margin)
						bar_rect.DeflateRect(0, m_margin);

					double clampedRange = (std::max)(0.0, (std::min)(1000.0, range));
					int width = 0;
					if (m_use_log_scale)	//Use logarithmic scale (y=ln(x+1))
						width = static_cast<int>(std::log(clampedRange + 1.0) * bar_rect.Width() / std::log(1000.0 + 1.0));
					else					//Use linear scale (y=x)
						width = static_cast<int>(clampedRange * bar_rect.Width() / 1000.0);

					if (width > 0)
					{
						bar_rect.right = (std::min)(bar_rect.right, bar_rect.left + width);
						pDC->FillSolidRect(&bar_rect, m_item_rage_data[nmcd.dwItemSpec].color);
					}

					pDC->RestoreDC(saved);
				}
			}
			*pResult = CDRF_DODEFAULT;
			break;
		}
	}
}
