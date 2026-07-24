#if !defined(AFX_DLGSETLED_H__BD359E10_F11C_4861_BF82_385BAAA249A6__INCLUDED_)
#define AFX_DLGSETLED_H__BD359E10_F11C_4861_BF82_385BAAA249A6__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgSetLed.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDlgSetLed dialog

class CDlgSetLed : public CDialog
{
// Construction
public:
	CDlgSetLed(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgSetLed)
	enum { IDD = IDD_DIALOG_SETLED };
	DWORD	m_dwLedOn;
	DWORD	m_dwLedTime;
	BOOL	m_bFlag;
	//}}AFX_DATA

	CString m_strPass;
	long m_nSerial;
	long m_nMini;
	CString m_strDisplay;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgSetLed)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDlgSetLed)
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGSETLED_H__BD359E10_F11C_4861_BF82_385BAAA249A6__INCLUDED_)
