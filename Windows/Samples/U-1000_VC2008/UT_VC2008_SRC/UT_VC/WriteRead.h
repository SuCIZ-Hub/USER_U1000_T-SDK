#if !defined(AFX_WRITEREAD_H__C2AF0AA7_3492_4CA8_BB78_4D3BC057D9AE__INCLUDED_)
#define AFX_WRITEREAD_H__C2AF0AA7_3492_4CA8_BB78_4D3BC057D9AE__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// WriteRead.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CWriteRead dialog

class CWriteRead : public CDialog
{
// Construction
public:
	long m_nMini;
	long m_nSerial;
//	long m_nSerial;
	CString m_spwd;
	CString m_sWriteRead;
	CWriteRead(CWnd* pParent = NULL);

// Dialog Data
	//{{AFX_DATA(CWriteRead)
	enum { IDD = IDD_DIALOG_WriteRead };
	int		m_addr;
	long	m_data;
	CString	m_strdata;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CWriteRead)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CWriteRead)
	afx_msg void OnWrite();
	afx_msg void OnRead();
	afx_msg void OnWriteS();
	afx_msg void OnReadS();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_WRITEREAD_H__C2AF0AA7_3492_4CA8_BB78_4D3BC057D9AE__INCLUDED_)
