#if !defined(AFX_WRTIME_H__E155B368_8E05_4779_B3C4_9BCD2CD258CB__INCLUDED_)
#define AFX_WRTIME_H__E155B368_8E05_4779_B3C4_9BCD2CD258CB__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// WRTime.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CWRTime dialog

class CWRTime : public CDialog
{
// Construction
public:
	CString m_strDisplay;
	CString m_strPass;
	long m_nSerial;
	long m_nMini;
	CWRTime(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CWRTime)
	enum { IDD = IDD_DIALOG_Time };
	CString	m_strTime;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CWRTime)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CWRTime)
	afx_msg void OnReadTime();
	afx_msg void OnReSetTime();
	afx_msg void OnButton1();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_WRTIME_H__E155B368_8E05_4779_B3C4_9BCD2CD258CB__INCLUDED_)
