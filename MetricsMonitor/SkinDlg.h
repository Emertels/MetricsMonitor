#pragma once
#include "afxwin.h"
#include"StaticEx.h"
#include "PictureStatic.h"
#include "CSkinPreviewView.h"
#include "LinkStatic.h"
#include "BaseDialog.h"

// CSkinDlg dialog

class CSkinDlg : public CBaseDialog
{
    DECLARE_DYNAMIC(CSkinDlg)

public:
    CSkinDlg(CWnd* pParent = NULL);   // Standard constructor
    virtual ~CSkinDlg();

    int m_skin_selected;			//Selected skin

// Dialog data
#ifdef AFX_DESIGN_TIME
    enum { IDD = IDD_SKIN_DIALOG };
#endif

    const CSkinFile& GetSkinData() const { return m_skin_data; }
    void SyncCompactCheckbox();
    virtual void RefreshLanguage() override;

protected:
    virtual CString GetDialogName() const override;
    virtual bool InitializeControls() override;
    virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

protected:
    //Control variable
    CListBox m_skin_list_box;   //Select skin list
    CLinkStatic m_skin_course;	//"Skin Creation Tutorial" hyperlink
    CLinkStatic m_skin_download;	//"Download More Skins" hyperlink
    CLinkStatic m_open_skin_dir_lnk;
    CButton m_abbrev_metrics_chk;
    CButton m_skin_sched_chk;
    CStatic m_lbl_sched_dark;
    CComboBox m_cmb_sched_dark;
    CStatic m_lbl_sched_light;
    CComboBox m_cmb_sched_light;
    CSkinPreviewView* m_view;	//Preview area view class
    CStatic m_preview_static;
    CStaticEx m_notify_static;	//static control displaying prompt text

    CSkinFile m_skin_data;		//Skin data

    void ShowPreview();		//Show skin preview
    void ApplyCurrentSkin(bool save_config);
    void EnsureMinimumSizeForLanguage();
    void LayoutSkinControls();
    int m_min_win_w{};
    int m_min_win_h{};
    bool m_dirty_save{ false };
    CRect CalculateViewRect();		//Calculate preview view size based on window size

    DECLARE_MESSAGE_MAP()
public:
    virtual BOOL OnInitDialog();
    afx_msg void OnLbnSelchangeList1();
    afx_msg void OnSize(UINT nType, int cx, int cy);
    afx_msg void OnGetMinMaxInfo(MINMAXINFO* lpMMI);
protected:
    afx_msg LRESULT OnLinkClicked(WPARAM wParam, LPARAM lParam);
public:
    afx_msg void OnBnClickedSkinAutoAdaptButton();
    afx_msg void OnTimer(UINT_PTR nIDEvent);
    afx_msg void OnDestroy();
    virtual void OnOK();
    virtual void OnCancel();
    afx_msg void OnBnClickedSkinAutoAdaptCheck();
    afx_msg void OnBnClickedAbbrevMetricsCheck();
    afx_msg void OnBnClickedSkinScheduleCheck();
    afx_msg void OnCbnSelchangeSkinScheduleTime();
};
