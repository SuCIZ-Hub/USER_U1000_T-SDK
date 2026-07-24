#if !defined(AFX_DLGHLP_H__5228681E_BCD0_467E_83F6_F4FC5BFBCA34__INCLUDED_)
#define AFX_DLGHLP_H__5228681E_BCD0_467E_83F6_F4FC5BFBCA34__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgHLP.h : header file
//
#include "resource.h"

/////////////////////////////////////////////////////////////////////////////
// CDlgHLP dialog

class CDlgHLP : public CDialog
{
// Construction
public:
	CString strFileName;
	CDlgHLP(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgHLP)
	enum { IDD = IDD_DIALOG_HLP };
	CEdit	m_editCtr;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgHLP)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDlgHLP)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGHLP_H__5228681E_BCD0_467E_83F6_F4FC5BFBCA34__INCLUDED_)
