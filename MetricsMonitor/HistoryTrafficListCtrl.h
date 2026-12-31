#pragma once
#include "afxcmn.h"
#include "DrawCommon.h"
class CHistoryTrafficListCtrl :
	public CListCtrl
{
DECLARE_DYNAMIC(CHistoryTrafficListCtrl)
public:
	CHistoryTrafficListCtrl();
	~CHistoryTrafficListCtrl();

	void EnableDrawItemRange(bool draw = true) { m_draw_item_range = draw; }	//Set whether to draw a rectangle representing numeric magnitude in a column cell
	void SetDrawItemRangeRow(int row) { m_draw_item_range_row = row; }			//Set the column to draw rectangles representing numeric magnitude; note this column must be the rightmost column, otherwise all columns to its right will not be displayed
	void SetDrawItemRangeData(int item, double range, COLORREF color);			//Set data size (range 1~1000) and color of an item in a row
	void SetDrawItemRangMargin(int margin) { m_margin = margin; }			//Set margin between drawn rectangle edge and cell border; larger values make the rectangle thinner, but cannot exceed half the list row height
	void SetDrawItemRangInLogScale(bool log_scale);				//Set whether to use a logarithmic scale when drawing rectangles representing numeric magnitude; otherwise use linear scale
	void SetHiddenColumnMask(int mask) { m_hidden_col_mask = mask & 0x1F; }

protected:
	struct ItemData
	{
		double data_value;		//Value represented by the rectangle to draw, range 0~1000
		COLORREF color;		//Color of the rectangle to draw
	};
	bool m_draw_item_range{ false };		//Whether to draw a rectangle representing value magnitude in a column cell
	int m_draw_item_range_row{};		//Column that requires drawing rectangles representing numeric magnitude
	int m_margin{};
	int m_hidden_col_mask{ 0 };
	vector<ItemData> m_item_rage_data;	//Represents the data size and drawing color for each item
	bool m_use_log_scale{ false };		//If true, draw rectangles using a logarithmic scale; otherwise use a linear scale

	DECLARE_MESSAGE_MAP()
	afx_msg void OnNMCustomdraw(NMHDR *pNMHDR, LRESULT *pResult);
};

