#if !defined(AFX_TEST_TEST_H__BC1972D7_2F95_4A3E_97BE_D5D2F93D9CAF__INCLUDED_)
#define AFX_TEST_TEST_H__BC1972D7_2F95_4A3E_97BE_D5D2F93D9CAF__INCLUDED_

#include "SetLock.h"	// Added by ClassView
#include "Test_test.h"
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Test_test.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CTest_test dialog

class CTest_test : public CDialog
{
// Construction
public:
	CSetLock m_SetLock;
	void TestDog();
	long m_nMini;
	long m_key1;
	long m_key2;
	long m_key3;
	long m_key4;
	unsigned long Serial;
//	CPub m_nPub;
	CString m_sTest;
	CTest_test(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CTest_test)
	enum { IDD = IDD_DIALOG_Test };
	CString	m_Result;
	CString	m_rand;
	CString	m_shie;
	CString	m_lock32;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTest_test)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CTest_test)
	afx_msg void OnTest();
	virtual BOOL OnInitDialog();
	afx_msg void OnChangekey1();
	afx_msg void OnChangekey2();
	afx_msg void OnChangekey3();
	afx_msg void OnChangekey4();
	afx_msg void OnChangeEdit1();
	afx_msg void OnChangeEdit4();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TEST_TEST_H__BC1972D7_2F95_4A3E_97BE_D5D2F93D9CAF__INCLUDED_)
