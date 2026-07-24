#if !defined(AFX_DLGTIME_H__0866237C_1896_4EC9_B049_19F6F2B560F1__INCLUDED_)
#define AFX_DLGTIME_H__0866237C_1896_4EC9_B049_19F6F2B560F1__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgTime.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDlgTime dialog

class CDlgTime : public CDialog
{
// Construction
public:
	CDlgTime(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgTime)
	enum { IDD = IDD_FORMVIEW_TIME };
	CString	m_strTime;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgTime)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDlgTime)
	afx_msg void OnButtonClean();
	afx_msg void OnButtonRead();
	afx_msg void OnButtonReset();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGTIME_H__0866237C_1896_4EC9_B049_19F6F2B560F1__INCLUDED_)
