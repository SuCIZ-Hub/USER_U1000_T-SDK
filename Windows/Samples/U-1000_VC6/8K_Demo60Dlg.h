// 8K_Demo60Dlg.h : header file
//

#if !defined(AFX_8K_DEMO60DLG_H__60452910_8596_4EA3_AEE9_F21C31289DF8__INCLUDED_)
#define AFX_8K_DEMO60DLG_H__60452910_8596_4EA3_AEE9_F21C31289DF8__INCLUDED_

#include "DlgPsd.h"
#include "DlgRW.h"
#include "DlgSet.h"
#include "DlgTest.h"
#include "DlgTime.h"
#include "DlgSetLed.h"

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

/////////////////////////////////////////////////////////////////////////////
// CMy8K_Demo60Dlg dialog

class CMy8K_Demo60Dlg : public CDialog
{
// Construction
public:
	CMy8K_Demo60Dlg(CWnd* pParent = NULL);	// standard constructor

// Dialog Data
	//{{AFX_DATA(CMy8K_Demo60Dlg)
	enum { IDD = IDD_MY8K_DEMO60_DIALOG };
	CTabCtrl	m_SubFrame;
	CDlgPsd		m_DlgPsd;
	CDlgRW		m_DlgRW;
	CDlgSet		m_DlgSet;
	CDlgTest	m_DlgTest;
	CDlgTime	m_DlgTime;
	CDlgSetLed m_dlgSetLed;

	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMy8K_Demo60Dlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	HICON m_hIcon;

	// Generated message map functions
	//{{AFX_MSG(CMy8K_Demo60Dlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnSelchangeTabSubframe(NMHDR* pNMHDR, LRESULT* pResult);
	virtual void OnOK();
	afx_msg void OnButtonGetSerial();
	afx_msg void OnDestroy();
	afx_msg void OnCheck1();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_8K_DEMO60DLG_H__60452910_8596_4EA3_AEE9_F21C31289DF8__INCLUDED_)
