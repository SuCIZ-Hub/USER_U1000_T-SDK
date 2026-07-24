// DlgSetLed.cpp : implementation file
//

#include "stdafx.h"
#include "cdllt_new.h"
#include "DlgSetLed.h"


// CDlgSetLed dialog

IMPLEMENT_DYNAMIC(CDlgSetLed, CDialog)

CDlgSetLed::CDlgSetLed(CWnd* pParent /*=NULL*/)
	: CDialog(CDlgSetLed::IDD, pParent)
	, m_dwLedOn(0)
	, m_dwLedTime(0)
	, m_bFlag(FALSE)
{

}

CDlgSetLed::~CDlgSetLed()
{
}

void CDlgSetLed::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT1, m_dwLedOn);
	DDX_Text(pDX, IDC_EDIT5, m_dwLedTime);
	DDX_Check(pDX, IDC_CHECK1, m_bFlag);
}


BEGIN_MESSAGE_MAP(CDlgSetLed, CDialog)
	ON_BN_CLICKED(IDOK, &CDlgSetLed::OnBnClickedOk)
END_MESSAGE_MAP()


// CDlgSetLed message handlers

void CDlgSetLed::OnBnClickedOk()
{
	// TODO: Add your control notification handler code here
	UpdateData();
	BOOL bRet = FALSE;
	CStringA szPsdA(m_strPass);
	unsigned char flag = 0;

	if (isChecked)
	{
		CDlgUTHLP dlg;
		dlg.strFileName = ".//hlp//setlockled.txt";
		dlg.DoModal();
		return;
	}

	if ( m_bFlag )
	{
		bRet = SetLedTime(m_dwLedOn, m_dwLedTime, 1, szPsdA, m_nSerial, m_nMini);
	}else
	{
		bRet = SetLedTime(m_dwLedOn, m_dwLedTime, 0, NULL, m_nSerial, m_nMini);
	}

	if ( !bRet )
	{
		m_strDisplay.Format(_T("Error: 0x%08x"), GetLastError());
		AfxGetMainWnd()->SendMessage(WM_MY_MESSAGE, 0, 0);
		return ;
	}
	m_strDisplay.Format(_T("ÉèÖÃLed³É¹¦"));


	AfxGetMainWnd()->SendMessage(WM_MY_MESSAGE, 0, 0);

	UpdateData(FALSE);
}
