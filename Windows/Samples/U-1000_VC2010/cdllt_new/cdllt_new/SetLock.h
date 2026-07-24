#if !defined(AFX_SETLOCK_H__74E9E82C_42B4_4BC2_8141_FFF2F95FE603__INCLUDED_)
#define AFX_SETLOCK_H__74E9E82C_42B4_4BC2_8141_FFF2F95FE603__INCLUDED_


#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// SetLock.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CSetLock dialog

class CSetLock : public CDialog
{
// Construction
public:
	void readonly();

	CString m_strDisplay;
	long m_nkey1;
	long m_nkey2;
	long m_nkey3;
	long m_nkey4;
	CString m_strPwd;
	long m_nSerial;

	CString m_sSetLock;
	CSetLock(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CSetLock)
	enum { IDD = IDD_DIALOG_SetLock };
	long	m_SetMin;
	CString	m_termpwd;
	CTime	m_Date;
	CTime	m_Time;
	long	m_mini;
	CString	m_info;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSetLock)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CSetLock)
	afx_msg void OnRadio4();
	afx_msg void OnRadio5();
	afx_msg void OnRadio6();
	afx_msg void OnSetLock();
	virtual BOOL OnInitDialog();
	afx_msg void OnButton2();
	afx_msg void OnButton3();
	afx_msg void OnButton4();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()


	int getRadio(void);
private:
	//int m_nCounter;

public:
	DWORD m_dwLimit;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SETLOCK_H__74E9E82C_42B4_4BC2_8141_FFF2F95FE603__INCLUDED_)
