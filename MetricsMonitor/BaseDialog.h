#pragma once
#include <functional>

// CBaseDialog dialog
//Used to remember dialog size
//and set the initial window size to the minimum size

class CBaseDialog : public CDialog
{
    DECLARE_DYNAMIC(CBaseDialog)

public:
    CBaseDialog(UINT nIDTemplate, CWnd* pParent = NULL);   // Standard constructor
    virtual ~CBaseDialog();

    // Copied from CDialogEx with the same functionality (adds handling for slider and hyperlink controls)
    void SetBackgroundColor(COLORREF color, BOOL bRepaint = TRUE);

    // Dialog data
    //#ifdef AFX_DESIGN_TIME
    //	enum { IDD = IDD_BASEDIALOG };
    //#endif

    void SetMinSize(int cx, int cy);		//Set minimum window size; if unset, use the initial window size as the minimum size
    void SetModeless(bool modeless) { m_is_modeless = modeless; }
    bool IsModeless() const { return m_is_modeless; }
    static HWND GetUniqueHandel(LPCTSTR dlg_name);          //Get unique handle of the specified window
    static const std::map<CString, HWND>& AllUniqueHandels();   //Get handles of all windows
    static bool IsAllDialogClosed();
    virtual void RefreshLanguage();

private:
    void LoadConfig();
    void SaveConfig() const;
    void IterateControls(CWnd* pParent, std::function<void(CWnd*)> func);
    // Reapply layout manager parameters so the current control size/position becomes the baseline
    void ReLoadLayoutResource();
    void AutoFitToLocalizedText();

private:
    UINT m_nDialogID;                                   // Member variable used to store the resource ID
    CSize m_min_size{};     //Minimum window size (stored at 96dpi)
    CSize m_window_size{ -1, -1 };
    CBrush m_brBkgr;
    CDC* m_pDC = nullptr;                               // Valid during InitializeControls, used to measure text length
    static std::map<CString, HWND> m_unique_hwnd;       //Unique window handle for each base class
    bool m_remember_dlg_size{ true };                   //Whether to remember window size (remembered when this flag is true and GetDialogName returns a non-empty string)
    CFont m_dlg_font;
    int m_dpi;              //Window's own DPI

protected:
    CString m_caption_key;
    std::map<HWND, CString> m_ctrl_text_keys;
    CRect m_orig_client_rect{};
    std::map<HWND, CRect> m_orig_ctrl_rects;
    bool m_orig_layout_saved{ false };
    bool m_defer_refresh_redraw{ false };
    bool m_is_modeless{ false };
    virtual void PostNcDestroy() override;
    virtual void OnOK() override;
    virtual void OnCancel() override;

    int DPI(int pixel) const;

    // Only usable during InitializeControls; measures control text length
    CRect GetTextExtent(const CString& text);

    struct CtrlTextInfo
    {
        // Enum used here as a type-checked int
        // The exact value of Col is meaningless; it only indicates relative column order and which controls share a column. There is no hard limit, and more can be added if needed
        enum Col { L4 = -4, L3 = -3, L2 = -2, L1 = -1, C0 = 0, R1 = 1, R2 = 2, R3 = 3, R4 = 4, UN_USE = 100 };
        // Remaining width of the control after excluding text.
        // W0 is recommended for Static text controls; W32 is recommended for buttons since they may have icons
        enum Width { W_50 = -50, W0 = 0, W16 = 16, W24 = 24, W32 = 32, W40 = 40, W60 = 60, W64 = 64, W96 = 96, W128 = 128, W256 = 256 };

        Col col_index{ UN_USE };    // Indicates control position, increasing left to right; < 0 docks left, > 0 docks right, = 0 uses remaining space
        UINT id{ 0 };               // Control ID
        Width ext_width{ W0 };      // Control width must be at least "text width + ext_width" (applies DPI conversion theApp.DPI(ext_width) internally)
    };
    // Only usable during InitializeControls; rearranges controls based on text length without vertical adjustments or changing control spacing
    // Only increases control width, so set a smaller width in the resource and use this method to adjust it properly
    // Prioritize ensuring the remaining middle width (or the control at col_index 0) is at least center_min_width
    // When space is insufficient, other controls' text will not fit completely (redesign the window in that case; only suitable when text cannot be too long)
    void RepositionTextBasedControls(const vector<CtrlTextInfo>& items, CtrlTextInfo::Width center_min_width = CtrlTextInfo::W16);
    
    // Called by CBaseDialog::OnInitDialog before restoring window size from config
    // Derived class performs partial control initialization, such as setting control text and calling RepositionTextBasedControls
    // Returning true reapplies layout manager parameters, setting the current size/position as the base for dynamic layout
    // Initialization related to actual window size (such as table column widths) should be performed in the derived class's OnInitDialog
    virtual bool InitializeControls() { return false; };

    virtual CString GetDialogName() const { return CString(); }
    void EnableDlgCtrl(UINT id, bool enable);
    void SetButtonIcon(UINT id, HICON hIcon);
    void SetRememberDlgSize(bool enable) { m_remember_dlg_size = enable; }
    CRect GetControlRect(CWnd* pCtrl);
    CRect GetControlRect(UINT id);

    //Iterate over all child controls
    void IterateControls(std::function<void(CWnd*)> func);

    virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

    DECLARE_MESSAGE_MAP()
public:
    virtual BOOL OnInitDialog();
    virtual BOOL PreTranslateMessage(MSG* pMsg) override;
    afx_msg void OnDestroy();
    afx_msg void OnGetMinMaxInfo(MINMAXINFO* lpMMI);
    afx_msg void OnSize(UINT nType, int cx, int cy);
    virtual INT_PTR DoModal();
    afx_msg BOOL OnEraseBkgnd(CDC* pDC);
    afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
};
