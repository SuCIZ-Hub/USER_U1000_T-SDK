#if !defined(AFX_DLGRW_H__61D55BBC_227A_4A9B_B96D_B00F65846EBB__INCLUDED_)
#define AFX_DLGRW_H__61D55BBC_227A_4A9B_B96D_B00F65846EBB__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgRW.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDlgRW dialog

class CDlgRW : public CDialog
{
// Construction
public:
	CDlgRW(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgRW)
	enum { IDD = IDD_FORMVIEW_RW };
	DWORD	m_dwAddr;
	int		m_iDValue;
	CString	m_strValue;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgRW)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDlgRW)
	afx_msg void OnButtonRd();
	afx_msg void OnButtonRstr();
	afx_msg void OnButtonWd();
	afx_msg void OnButtonWstr();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGRW_H__61D55BBC_227A_4A9B_B96D_B00F65846EBB__INCLUDED_)
