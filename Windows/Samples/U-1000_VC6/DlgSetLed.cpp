// DlgSetLed.cpp : implementation file
//

#include "stdafx.h"
#include "8K_Demo60.h"
#include "DlgSetLed.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgSetLed dialog

extern 	DWORD	m_dwSerial;
extern	DWORD	m_dwMini;
extern	CString	m_strPsd;

CDlgSetLed::CDlgSetLed(CWnd* pParent /*=NULL*/)
	: CDialog(CDlgSetLed::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDlgSetLed)
	m_dwLedOn = 0;
	m_dwLedTime = 0;
	m_bFlag = FALSE;
	//}}AFX_DATA_INIT
}


void CDlgSetLed::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgSetLed)
	DDX_Text(pDX, IDC_EDIT1, m_dwLedOn);
	DDX_Text(pDX, IDC_EDIT3, m_dwLedTime);
	DDX_Check(pDX, IDC_CHECK1, m_bFlag);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgSetLed, CDialog)
	//{{AFX_MSG_MAP(CDlgSetLed)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgSetLed message handlers

void CDlgSetLed::OnOK() 
{
	// TODO: Add extra validation here
	
	UpdateData();
	BOOL bRet = FALSE;
	
	unsigned char flag = 0;

	if (g_isChecked == 1)
	{
		CDlgHLP dlg;
		dlg.strFileName = ".//hlp//setlockled.txt";
		dlg.DoModal();
		return;
	}

	if ( m_bFlag )
	{
		bRet = SetLedTime(m_dwLedOn, m_dwLedTime, 1, m_strPsd, m_dwSerial, m_dwMini);
	}
	else
	{
		bRet = SetLedTime(m_dwLedOn, m_dwLedTime, 0, NULL, m_dwSerial, m_dwMini);
	}

	if ( !bRet )
	{
		m_strDisplay.Format(_T("Error: 0x%08x"), GetLastError());
		return ;
	}
	m_strDisplay.Format(_T("…Ë÷√Led≥…π¶"));

	UpdateData(FALSE);
}
