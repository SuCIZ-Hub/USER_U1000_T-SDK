#if !defined(AFX_DLGSET_H__8963AF88_04BA_44DE_9476_52445397B5D2__INCLUDED_)
#define AFX_DLGSET_H__8963AF88_04BA_44DE_9476_52445397B5D2__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgSet.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDlgSet dialog

#define LIMIT_TYPE_COUNT				1			// 期限类型为计次
#define LIMIT_TYPE_LENGTH				2			// 期限类型时间长度
#define LIMIT_TYPE_QUANTUM				3			// 期限类型为时间段

class CDlgSet : public CDialog
{
// Construction
public:
	CDlgSet(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgSet)
	enum { IDD = IDD_FORMVIEW_SET };
	CButton	m_ctlPopWnd;
	CDateTimeCtrl	m_ctlPickerTime;
	CDateTimeCtrl	m_ctlPickerDate;
	CString	m_strConfinePsd;
	DWORD	m_dwCount;
	DWORD	m_dwMinute;
	int		m_iRadio;
	CTime	m_PickerDate;
	CTime	m_PickerTime;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgSet)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDlgSet)
	afx_msg void OnButtonBreak();
	afx_msg void OnButtonQuery();
	afx_msg void OnButtonSet();
	afx_msg void OnButtonTest();
	virtual BOOL OnInitDialog();
	afx_msg void OnRadioConfineCount();
	afx_msg void OnRadioConfineM();
	afx_msg void OnRadioConfineSection();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGSET_H__8963AF88_04BA_44DE_9476_52445397B5D2__INCLUDED_)
