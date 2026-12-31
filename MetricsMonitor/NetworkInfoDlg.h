#pragma once
#include"Common.h"
#include "afxcmn.h"
#include "AdapterCommon.h"
#include "BaseDialog.h"
#include "ListCtrlEx.h"

// CNetworkInfoDlg dialog

class CNetworkInfoDlg : public CBaseDialog
{
    DECLARE_DYNAMIC(CNetworkInfoDlg)

public:
    CNetworkInfoDlg(vector<NetWorkConection>& adapters, MIB_IFROW* pIfRow, int connection_selected, CWnd* pParent = NULL);   // Standard constructor
    virtual ~CNetworkInfoDlg();

    // Dialog data
#ifdef AFX_DESIGN_TIME
    enum { IDD = IDD_NETWORK_INFO_DIALOG };
#endif

    SYSTEMTIME m_start_time;		//Application startup time

protected:

    vector<NetWorkConection>& m_connections;
    MIB_IFROW* m_pIfRow;
    int m_connection_selected;		//Connection currently displayed in the dialog
    int m_current_connection;		//Initially selected connection

    CListCtrlEx m_info_list;
    CMenu m_menu;
    CString m_selected_string;
    CFont m_font_bold;		//Bold version of default font

    CWinThread* m_pGetIPThread;			//Thread for fetching public IP
    bool m_ip_acquired{ false };        //True if the external IP address has been retrieved
    int m_col0_width{ 0 };              // Auto-fitted width for the "Item" column

    //void GetIPAddress(); //Get IP address
    void ShowInfo();
    void GetProgramElapsedTime();
    void AutoFitColumnsAndWindow(bool resizeWindow);
    void FitListColumns();
    MIB_IFROW& GetConnectIfTable(int connection_index);    //Get MIB_IFROW object for the currently selected network connection; connection_index is the index in m_connections
    NetWorkConection GetConnection(int connection_index); //Get NetWorkConection object for the currently selected network connection; connection_index is the index in m_connections

    //Thread function for fetching public IP
    static UINT GetInternetIPThreadFunc(LPVOID lpParam);

    virtual CString GetDialogName() const override;

    virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

    DECLARE_MESSAGE_MAP()

    virtual BOOL OnInitDialog();
public:
    afx_msg void OnCopyText();
    afx_msg void OnNMRClickInfoList1(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnClose();
    afx_msg void OnSize(UINT nType, int cx, int cy);
    afx_msg void OnBnClickedPreviousButton();
    afx_msg void OnBnClickedNextButton();
    virtual BOOL PreTranslateMessage(MSG* pMsg);
    afx_msg void OnTimer(UINT_PTR nIDEvent);
    afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
    afx_msg void OnNMDblclkInfoList1(NMHDR* pNMHDR, LRESULT* pResult);
};
