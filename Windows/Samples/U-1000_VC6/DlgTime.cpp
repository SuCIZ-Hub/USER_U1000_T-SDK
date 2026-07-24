// DlgTime.cpp : implementation file
//

#include "stdafx.h"
#include "8K_Demo60.h"
#include "DlgTime.h"

#include "DlgHLP.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgTime dialog
extern  int		g_isChecked;
extern 	DWORD	m_dwSerial;
extern	DWORD	m_dwMini;
extern	CString	m_strPsd;
extern	CString	m_strDisplay;

CDlgTime::CDlgTime(CWnd* pParent /*=NULL*/)
	: CDialog(CDlgTime::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDlgTime)
	m_strTime = _T("");
	//}}AFX_DATA_INIT
}


void CDlgTime::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgTime)
	DDX_Text(pDX, IDC_EDIT_TIME, m_strTime);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgTime, CDialog)
	//{{AFX_MSG_MAP(CDlgTime)
	ON_BN_CLICKED(IDC_BUTTON_CLEAN, OnButtonClean)
	ON_BN_CLICKED(IDC_BUTTON_READ, OnButtonRead)
	ON_BN_CLICKED(IDC_BUTTON_RESET, OnButtonReset)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgTime message handlers

void CDlgTime::OnButtonClean() 
{
	// TODO: Add your control notification handler code here
	UpdateData();
	m_strTime.Empty();
	m_strDisplay.Format("已经清空!");
	GetParent()->GetParent()->UpdateData(false);
	UpdateData(false);
}

void CDlgTime::OnButtonRead() 
{
	GetParent()->GetParent()->UpdateData();
	UpdateData();
	CString strRTCTime;
	time_t	TempTime,tLockTime = 0;

	if (g_isChecked == 1)
	{
		CDlgHLP dlg;
		dlg.strFileName = ".//hlp//readtime.txt";
		dlg.DoModal();
		return;
	}

	if (ReadTime(&tLockTime,(LPTSTR)(LPCTSTR)m_strPsd, m_dwSerial, m_dwMini))
	{
		CTime cLockData(tLockTime);
		m_strTime.Format("%d-%d-%d %d:%d:%d",cLockData.GetYear(),cLockData.GetMonth(),cLockData.GetDay(),cLockData.GetHour(),cLockData.GetMinute(),cLockData.GetSecond());
		m_strDisplay.Format("读取加密狗时间\r\n%d-%d-%d %d:%d:%d",cLockData.GetYear(),cLockData.GetMonth(),cLockData.GetDay(),cLockData.GetHour(),cLockData.GetMinute(),cLockData.GetSecond());
	}
	else
	{
		m_strTime.Format("时间读取错误!");
		m_strDisplay.Format("读取失败，错误码：0x%08x",LYFGetLastErr());
	}
	GetParent()->GetParent()->UpdateData(false);
	UpdateData(false);
}

void CDlgTime::OnButtonReset() 
{
	GetParent()->GetParent()->UpdateData();
	UpdateData();

	COleDateTime t;
	CString errcode;

	if (g_isChecked == 1)
	{
		CDlgHLP dlg;
		dlg.strFileName = ".//hlp//resettime.txt";
		dlg.DoModal();
		return;
	}

	if (ResetTime((LPTSTR)(LPCTSTR)m_strPsd, m_dwSerial, m_dwMini))
	{
		m_strDisplay="加密狗时间重设成功！";
		m_strTime.Format("加密狗时间重设成功！");
	}
	else
	{
		m_strDisplay.Format("设置错误，错误编码：%08x",LYFGetLastErr());
		m_strTime = ("重设时间错误!");
	}
	GetParent()->GetParent()->UpdateData(false);
	UpdateData(false);
}
