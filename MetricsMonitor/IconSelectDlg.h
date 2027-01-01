#pragma once
#include "afxwin.h"
#include "PictureStatic.h"
#include "BaseDialog.h"

// CIconSelectDlg dialog

class CIconSelectDlg : public CBaseDialog
{
    DECLARE_DYNAMIC(CIconSelectDlg)

public:
    CIconSelectDlg(int icon_selected, CWnd* pParent = NULL);   // Standard constructor
    virtual ~CIconSelectDlg();

    int GetIconSelected() const;

    // Dialog data
#ifdef AFX_DESIGN_TIME
    enum { IDD = IDD_ICON_SELECT_DIALOG };
#endif

#define PREVIEW_WIDTH theApp.DPI(200)		//Preview image width and height
#define PREVIEW_HEIGHT theApp.DPI(40)

#define ICON_X theApp.DPI(46)		//Icon position in the preview image
#define ICON_Y theApp.DPI(12)

protected:
    CPictureStatic m_preview_pic;
    CComboBox m_icon_select_combo;
    CButton m_hide_icon_chk;

    int m_icon_selected{};
    int m_min_track_w{};
    int m_min_track_h{};

protected:
    virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
    virtual CString GetDialogName() const override;
    virtual bool InitializeControls() override;

    void UpdatePreviewBitmap();
    void DrawPreviewIcon(CDC* pDC);
    void EnsureMinimumSizeForLanguage();
    void LayoutControls();

    DECLARE_MESSAGE_MAP()
public:
    virtual BOOL OnInitDialog();
    virtual void RefreshLanguage() override;
    afx_msg void OnSize(UINT nType, int cx, int cy);
    afx_msg void OnGetMinMaxInfo(MINMAXINFO* lpMMI);
    //afx_msg void OnTimer(UINT_PTR nIDEvent);
    afx_msg void OnCbnSelchangeCombo1();
    afx_msg void OnBnClickedHideIconCheck();
protected:
    afx_msg LRESULT OnControlRepaint(WPARAM wParam, LPARAM lParam);
public:
    virtual void OnOK() override;
};
