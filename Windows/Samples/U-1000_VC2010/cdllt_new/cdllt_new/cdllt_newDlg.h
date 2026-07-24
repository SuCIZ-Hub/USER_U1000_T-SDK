// cdllt_newDlg.h : header file
//

#if !defined(AFX_CDLLT_NEWDLG_H__E46056FA_418C_463C_953E_5C3E42CA119B__INCLUDED_)
#define AFX_CDLLT_NEWDLG_H__E46056FA_418C_463C_953E_5C3E42CA119B__INCLUDED_
#include "cdllt_newDlg.h"
#include "ModPass.h"	// Added by ClassView
#include "SetLock.h"	// Added by ClassView
#include "WriteRead.h"	// Added by ClassView
#include "WRTime.h"	// Added by ClassView
#include "Test_test.h"
#include "set_led.h"
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

/////////////////////////////////////////////////////////////////////////////
// CCdllt_newDlg dialog

class CCdllt_newDlg : public CDialog
{
// Construction
public:
	CWRTime m_nWRTime;
	void InitSet();
	CTest_test m_nTest;
	
	CCdllt_newDlg(CWnd* pParent = NULL);	// standard constructor
	
// Dialog Data
	//{{AFX_DATA(CCdllt_newDlg)
	enum { IDD = IDD_CDLLT_NEW_DIALOG };
	CTabCtrl	m_tab;
	CString	m_display;
	CString	m_pwd;
	long	m_mini;
	long	m_serial;
	CButton	m_checked;
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCdllt_newDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	HICON m_hIcon;

	// Generated message map functions
	//{{AFX_MSG(CCdllt_newDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnSelchangeTab1(NMHDR* pNMHDR, LRESULT* pResult);
	//afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnDestroy();
	afx_msg void OnChangeEdit2();
	afx_msg void OnChangeEDITmini();
	afx_msg void OnChangeEDITserial();
	afx_msg void OnButton2();
	afx_msg void OnClickTab1(NMHDR* pNMHDR, LRESULT* pResult);

	afx_msg LRESULT OnMymessage(WPARAM wParam,LPARAM lParam);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
private:
	CWriteRead m_nWriteRead;
	
	CSetLock m_nSetLock;
	CModPass m_nModPass;
	afx_msg void OnBnClickedOk();
public:
	afx_msg void OnEnChangeEdit1();
	afx_msg void OnBnClickedCheck1();
	afx_msg void OnBnClickedBtnErr();
//	DWORD m_dwLimit;
private:
	CSet_LED m_nSetLED;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CDLLT_NEWDLG_H__E46056FA_418C_463C_953E_5C3E42CA119B__INCLUDED_)
