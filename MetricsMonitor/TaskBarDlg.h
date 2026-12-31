#pragma once
#include "Common.h"
#include "afxwin.h"
#include "DrawCommon.h"
#include "TaskBarDlgDrawCommon.h"
#include "MetricsMonitor.h"
#include "IniHelper.h"
#include "CommonData.h"
#include "TaskbarItemOrderHelper.h"
#include "SupportedRenderEnums.h"
#include <list>

// CTaskBarDlg dialog
#define TASKBAR_WND_HEIGHT DPI(32)				//Height of the taskbar window
#define WM_TASKBAR_MENU_POPED_UP (WM_USER + 1004)		//Define the message sent when the taskbar window context menu pops up
//#define TASKBAR_GRAPH_MAX_LEN 600      // Max length of stored history data
#define TASKBAR_GRAPH_STEP 5							//Draw a line every few seconds

class CTaskBarDlg : public CDialogEx
{
    DECLARE_DYNAMIC(CTaskBarDlg)

public:
    CTaskBarDlg(CWnd* pParent = NULL);   // Standard constructor
    virtual ~CTaskBarDlg();

    CToolTipCtrl m_tool_tips;

    void ShowInfo(CDC* pDC); 	//Draw info onto the control
    void TryDrawStatusBar(IDrawCommon& drawer, const CRect& rect_bar, int usage_percent); //Draw CPU/memory status bar

    void TryDrawGraph(IDrawCommon& drawer, const CRect& value_rect, CommonDisplayItem item_type);		// Draw CPU/memory dynamic graph

    bool AdjustWindowPos(bool force_adjust = false);	//Set window position in the taskbar (if force_adjust is true, force one adjustment of the taskbar window position)
    void ApplyWindowTransparentColor();

    //bool IsTaskbarChanged();

    void WidthChanged();    //Call this function to notify taskbar window width change to force one taskbar window position adjustment

    //Get rectangle used to check DPI
    const CRect& GetRectForDpiCheck() const;

    UINT GetDPI() const;
    void SetDPI(UINT dpi);
    UINT DPI(UINT pixel) const;
    int DPI(int pixel) const;
    LONG DPI(LONG pixel) const;
    void DPI(CRect& rect) const;

    //The class definition below can be treated as a function definition to avoid distinct static variables across template instantiations.
    // Approximate function declaration
    // template <class HanlderFunc>
    // CheckWindowMonitorDPIAndHandle(CTaskBarDlg& ref_taskbar_window, HanlderFunc handler)
    static class ClassCheckWindowMonitorDPIAndHandle
    {
    public:
        template <class HandlerFunc>
        void operator()(CTaskBarDlg& ref_taskbar_window, HandlerFunc handler)
        {
            bool rtn = theApp.DPIFromRect(ref_taskbar_window.GetRectForDpiCheck(), &dpi_x, &dpi_y);
            //Use only dpi_x as the application DPI
            if (rtn && (dpi_x != buffered_dpi_x || dpi_y != buffered_dpi_y))
            {
                //Update cached data
                buffered_dpi_x = dpi_x;
                buffered_dpi_y = dpi_y;
                //Call user-defined handler
                handler(dpi_x, dpi_y);
            }
        }

    private:
        static UINT buffered_dpi_x, buffered_dpi_y;
        static UINT dpi_x, dpi_y;
    } CheckWindowMonitorDPIAndHandle;

    // Dialog data
#ifdef AFX_DESIGN_TIME
    enum { IDD = IDD_TASK_BAR_DIALOG };
#endif

protected:
    virtual void InitTaskbarWnd() = 0;
    virtual void AdjustTaskbarWndPos(bool force_adjust) = 0;
    virtual void ResetTaskbarPos() = 0;
    virtual void CheckTaskbarOnTopOrBottom() = 0;		//Check whether the taskbar is at the top or bottom of the screen and store the result in m_taskbar_on_top_or_bottom
    virtual HWND GetParentHwnd() = 0;

    virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

    HWND m_hTaskbar;	//Handle to the taskbar window
    CRect m_rcTaskbar;  //Bounding rectangle of the taskbar
    CRect m_rect;		//Bounding rectangle of the current window
    int m_window_width{};   //Store calculated window width
    int m_window_height{};  //Store calculated width and height
    CSupportedRenderEnums m_supported_render_enums{};
    DefaultCLazyConstructableWithInitializer<
        CTaskBarDlgDrawCommonWindowSupport,
        CTaskBarDlgDrawCommonSupport&>
        m_taskbar_draw_common_window_support{[]() -> std::tuple<CTaskBarDlgDrawCommonSupport&>
                                             { return {theApp.m_d2d_taskbar_draw_common_support.Get()}; }}; //Provides D2D1 drawing support
    DefaultCLazyConstructableWithInitializer<
        CD2D1DeviceContextWindowSupport,
        CTaskBarDlgDrawCommonSupport&>
        m_d2d1_device_context_support{[]() -> std::tuple<CTaskBarDlgDrawCommonSupport&>
                                      { return {theApp.m_d2d_taskbar_draw_common_support.Get()}; }};

    //Width of each section of the taskbar
    struct ItemWidth
    {
        int label_width{};      //Label section width
        int value_width{};      //Width of the value portion

        int TotalWidth(int label_value_gap = 0) const  // Total width with uniform gap between label and value
        {
            return (label_width > 0 && value_width > 0)
                ? (label_width + label_value_gap + value_width)
                : (label_width + value_width);
        }

        int MaxWidth() const	//Maximum width
        {
            return max(label_width, value_width);
        }
    };

    struct ItemWidthInfo : public CommonDisplayItem
    {
        ItemWidth item_width;
        int col_label_width{};  // Shared label width for all rows in the same column so values align vertically
        bool is_double_line{};  // Whether an item spans two lines (solo label stacked above centered value)

        ItemWidthInfo()
        {}

        ItemWidthInfo(const CommonDisplayItem& item)
            : CommonDisplayItem(item)
        {}
    };

    std::vector<ItemWidthInfo> m_item_widths;   //Actual displayed width of each section in the taskbar window
    std::map<CommonDisplayItem, CRect> m_item_rects;    //Bounding rectangle of each section in the taskbar window
    CommonDisplayItem m_clicked_item;           //Taskbar item clicked by the mouse

    std::map<CommonDisplayItem, std::list<int>> m_map_history_data;  //Linked list storing historical data for each metric in chronological order, with newer data closer to the head
    std::map<CommonDisplayItem, int> m_history_data_count;            //Count times added to the history data list

    bool m_connot_insert_to_task_bar{ false };	//True if the window cannot be embedded into the taskbar
    bool m_taskbar_on_top_or_bottom{ true };		//True if the taskbar is at the top or bottom of the screen
    int m_error_code{};
    bool m_menu_popuped{ false };               //Indicates whether a popup menu is currently open
    bool m_is_secondary_display{ false };       //Whether to show on secondary monitors
    bool m_is_width_changed{ false };

    UINT m_taskbar_dpi{};//Dedicated DPI for TaskBarDlg

    CFont m_font;			//Font

    CDC* m_pDC{};		//Window DC used to calculate window width

    //Find taskbar window handle
    //is_scendary_display: whether the found taskbar belongs to a secondary monitor
    HWND FindTaskbarHandle(bool& is_scendary_display);
    CString GetMouseTipsInfo();		//Get tooltip

    void AddHisToList(CommonDisplayItem item_type, int current_usage_percent);		//Add the current usage value to the linked list

    int CalculateNetspeedPercent(unsigned __int64 net_speed);     //Calculate network speed as a percentage of the network speed graph max value

    //Determine which display item's region contains a point and save it to m_clicked_item. Returns false if the point is not within any item's region, otherwise true
    bool CheckClickedItem(CPoint point);

    //Draw a display item in the taskbar window
    //  drawer: drawing object
    //  type: type of the item
    //  rect: drawing rectangle
    //  label_width: width of the label area
    //  vertical: if true, display label and value stacked vertically
    void DrawDisplayItem(IDrawCommon& drawer, DisplayItem type, CRect rect, int label_width, bool vertical = false);

    //Draw a plugin item in the taskbar window
   //  drawer: drawing object
   //  item: pointer to plugin display item
   //  rect: drawing rectangle
   //  label_width: width of the label area
   //  vertical: if true, display label and value stacked vertically
    void DrawPluginItem(IDrawCommon& drawer, IPluginItem* item, CRect rect, int label_width, bool vertical = false);

    void MoveWindow(CRect rect);

public:
    static void DisableRenderFeatureIfNecessary(CSupportedRenderEnums& ref_supported_render_enums);
    void SetTextFont();
    void ApplySettings();
    void CalculateWindowSize();		//Calculate size and width of each window part; save window size to m_window_width and m_window_height, part widths to m_item_widths, and part rectangles to m_item_rects

    void SetToolTipsTopMost();			//Set tooltip always on top
    void UpdateToolTips();
    void SetTooltipOpacityLive(int opacityPct, bool save_config = true);
    void SetBackOpacityLive(int opacityPct, bool save_config = true);
    bool IsUsingAlphaRenderer() const { return m_supported_render_enums.GetAutoFitEnum() != DrawCommonHelper::RenderType::DEFAULT; }
    bool IsMenuPopuped() const { return m_menu_popuped; }

    bool GetCannotInsertToTaskBar() const { return m_connot_insert_to_task_bar; }
    int GetErrorCode() const { return m_error_code; }
    bool IsTasksbarOnTopOrBottom() const { return m_taskbar_on_top_or_bottom; }

    static bool IsItemShow(DisplayItem item);
    static bool IsShowCpuMemory();
    static bool IsShowNetSpeed();

    CommonDisplayItem GetClickedItem() const { return m_clicked_item; }

    //Whether to allow the "Position taskbar window near icons instead of taskbar edges" option
    //taskbar_wnd_on_left: whether the taskbar window is on the left side of the taskbar
    static bool IsTaskbarCloseToIconEnable(bool taskbar_wnd_on_left);

    DECLARE_MESSAGE_MAP()

public:
    virtual BOOL OnInitDialog();
    virtual void OnCancel();
    afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
    afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
    afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);
    afx_msg LRESULT OnNcHitTest(CPoint point);
    //afx_msg void OnSetBackgroundColor();
    //afx_msg void OnSetTextColor();
    afx_msg void OnInitMenu(CMenu* pMenu);
    virtual BOOL PreTranslateMessage(MSG* pMsg);
    //afx_msg void OnSetFont();
    afx_msg void OnMouseMove(UINT nFlags, CPoint point);
    afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
    afx_msg void OnTimer(UINT_PTR nIDEvent);
    virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
    afx_msg void OnPaint();
    afx_msg void OnClose();
    afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
protected:
    afx_msg LRESULT OnExitmenuloop(WPARAM wParam, LPARAM lParam);
    afx_msg LRESULT OnTabletQuerysystemgesturestatus(WPARAM wParam, LPARAM lParam);
public:
    afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
};
