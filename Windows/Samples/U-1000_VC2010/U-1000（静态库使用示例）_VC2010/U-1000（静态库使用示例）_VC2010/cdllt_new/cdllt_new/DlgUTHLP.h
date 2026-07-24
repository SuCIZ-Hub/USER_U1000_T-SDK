#pragma once

#include "resource.h"
#include "afxwin.h"

// CDlgHLP dialog

class CDlgUTHLP : public CDialog
{
	DECLARE_DYNAMIC(CDlgUTHLP)

public:
	CDlgUTHLP(CWnd* pParent = NULL);   // standard constructor
	virtual ~CDlgUTHLP();

// Dialog Data
	enum { IDD = IDD_DIALOG_HLP };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	CEdit m_editCtr;
	CString strFileName;
	virtual BOOL OnInitDialog();
};
