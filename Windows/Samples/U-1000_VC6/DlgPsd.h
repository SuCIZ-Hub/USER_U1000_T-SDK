#if !defined(AFX_DLGPSD_H__393F0F32_B7C9_4B53_B1D0_4DE95CA06AEE__INCLUDED_)
#define AFX_DLGPSD_H__393F0F32_B7C9_4B53_B1D0_4DE95CA06AEE__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgPsd.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDlgPsd dialog

class CDlgPsd : public CDialog
{
// Construction
public:
	CDlgPsd(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgPsd)
	enum { IDD = IDD_FORMVIEW_PSD };
	CString	m_strOld;
	CString	m_strNewRept;
	CString	m_strNew;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgPsd)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDlgPsd)
	afx_msg void OnButtonSet();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGPSD_H__393F0F32_B7C9_4B53_B1D0_4DE95CA06AEE__INCLUDED_)
