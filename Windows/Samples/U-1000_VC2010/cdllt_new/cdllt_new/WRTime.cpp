// WRTime.cpp : implementation file
//

#include "stdafx.h"
#include "cdllt_new.h"
#include "WRTime.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CWRTime dialog


CWRTime::CWRTime(CWnd* pParent /*=NULL*/)
: CDialog(CWRTime::IDD, pParent)
{
	//{{AFX_DATA_INIT(CWRTime)
	m_strTime = _T("");
	//}}AFX_DATA_INIT
}


void CWRTime::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CWRTime)
	DDX_Text(pDX, IDC_EDIT1, m_strTime);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CWRTime, CDialog)
//{{AFX_MSG_MAP(CWRTime)
ON_BN_CLICKED(IDC_ReadTime, OnReadTime)
ON_BN_CLICKED(IDC_ReSetTime, OnReSetTime)
	ON_BN_CLICKED(IDC_BUTTON1, OnButton1)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CWRTime message handlers

void CWRTime::OnReadTime() 
{
	UpdateData(true);
	CString strDisplayInfo, strRTCTime;
	time_t	tLockTime = 0;

	if (isChecked)
	{
		CDlgUTHLP dlg;
		dlg.strFileName = ".//hlp//readtime.txt";
		dlg.DoModal();
		return;
	}

	if (ReadTime(&tLockTime,(LPTSTR)(LPCTSTR)m_strPass, m_nSerial, m_nMini))
	{
		CTime cLockData(tLockTime);
		m_strTime.Format("%d-%d-%d %d:%d:%d",cLockData.GetYear(),cLockData.GetMonth(),cLockData.GetDay(),cLockData.GetHour(),cLockData.GetMinute(),cLockData.GetSecond());
		strDisplayInfo.Format("读取加密狗时间\r\n%d-%d-%d %d:%d:%d",cLockData.GetYear(),cLockData.GetMonth(),cLockData.GetDay(),cLockData.GetHour(),cLockData.GetMinute(),cLockData.GetSecond());
	}
	else
	{
		strDisplayInfo.Format("时间读取错误，错误编码：0x%0x",LYFGetLastErr());
		m_strTime.Format("读取失败，错误码：0x%0x",LYFGetLastErr());
	}

	m_strDisplay = strDisplayInfo;
	

	CWnd *p=this->GetSafeOwner();
	p->SendMessage(WM_MY_MESSAGE,0,0);

	UpdateData(false);
}

void CWRTime::OnReSetTime() 
{
	UpdateData();

	COleDateTime t;
	CString errcode;

	if (isChecked)
	{
		CDlgUTHLP dlg;
		dlg.strFileName = ".//hlp//readtime.txt";
		dlg.DoModal();
		return;
	}

	if (ResetTime((LPTSTR)(LPCTSTR)m_strPass, m_nSerial, m_nMini))
	{
		m_strDisplay="加密狗时间重设成功！";
		m_strTime.Format("加密狗时间重设成功！");
	}
	else
	{
		errcode.Format("设置错误，错误编码：0x%0x",LYFGetLastErr());
		m_strDisplay = errcode;
		m_strTime = errcode;
	}
	UpdateData(false);

	CWnd *p=this->GetSafeOwner();
	p->SendMessage(WM_MY_MESSAGE,0,0);
}

void CWRTime::OnButton1() 
{
	UpdateData();
	m_strTime.Empty();
	UpdateData(false);
	
}
