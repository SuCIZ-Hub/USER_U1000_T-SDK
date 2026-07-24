#if !defined(AFX_MODPASS_H__AE451752_F39C_46A5_A88F_8F9938BFFC07__INCLUDED_)
#define AFX_MODPASS_H__AE451752_F39C_46A5_A88F_8F9938BFFC07__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ModPass.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CModPass dialog

class CModPass : public CDialog
{
// Construction
public:
	CString m_strDisplay;
	long m_nSerial;
	long m_nMini;
	CModPass(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CModPass)
	enum { IDD = IDD_DIALOG_ModPass };
	CString	m_newpass;
	CString	m_oldpass;
	CString	m_cofnewpass;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CModPass)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CModPass)
	afx_msg void OnModPass();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MODPASS_H__AE451752_F39C_46A5_A88F_8F9938BFFC07__INCLUDED_)
