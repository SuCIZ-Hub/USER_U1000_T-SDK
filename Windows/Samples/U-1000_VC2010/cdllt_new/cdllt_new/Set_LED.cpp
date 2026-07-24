// Set_LED.cpp : 实现文件
//

#include "stdafx.h"
#include "cdllt_new.h"
#include "Set_LED.h"
#include "afxdialogex.h"


// CSet_LED 对话框

IMPLEMENT_DYNAMIC(CSet_LED, CDialog)

CSet_LED::CSet_LED(CWnd* pParent /*=NULL*/)
	: CDialog(CSet_LED::IDD, pParent)
	, m_strDisplay(_T(""))
	, m_nSerial(0)
	, m_strPwd(_T(""))
	, m_mini(0)
	, m_flag(0)
	, Led_on(0)
	, Led_time(0)
{
	Led_on=0;
	Led_time=0;
}

CSet_LED::~CSet_LED()
{
}

void CSet_LED::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT1, Led_on);
	DDX_Text(pDX, IDC_EDIT2, Led_time);
}


BEGIN_MESSAGE_MAP(CSet_LED, CDialog)
	ON_BN_CLICKED(IDC_CHECK1, &CSet_LED::OnBnClickedCheck1)
	ON_BN_CLICKED(IDC_BUTTON1, &CSet_LED::OnBnClickedButton1)
END_MESSAGE_MAP()


// CSet_LED 消息处理程序


void CSet_LED::OnBnClickedCheck1()
{
	// TODO: 在此添加控件通知处理程序代码
	if(m_flag==1)
	{
		((CButton*)GetDlgItem(IDC_CHECK1))->SetCheck(FALSE);
		m_flag=0;
		return;
	}
	else
	{
		((CButton*)GetDlgItem(IDC_CHECK1))->SetCheck(TRUE);
		m_flag=1;
	}
}


void CSet_LED::OnBnClickedButton1()
{
	// TODO: 在此添加控件通知处理程序代码
	CString str;
	if (isChecked)
	{
		CDlgUTHLP dlg;
		dlg.strFileName = ".//hlp//setled.txt";
		dlg.DoModal();
		return;
	}
	GetDlgItem(IDC_EDIT1)->GetWindowText(str);
	Led_on=atoi(str);
	GetDlgItem(IDC_EDIT2)->GetWindowText(str);
	Led_time=atoi(str);

	if(m_flag==1)
	{
		if(!SetLedTime(Led_on,Led_time,1,m_strPwd,m_nSerial,m_mini))
			m_strDisplay.Format(" 错误编码：0x%0x", LYFGetLastErr());
		else
			m_strDisplay="LED设置成功";
	}
	else
	{
		if(!SetLedTime(Led_on,Led_time,0,"",m_nSerial,m_mini))
			m_strDisplay.Format(" 错误编码：0x%0x", LYFGetLastErr());
		else
			m_strDisplay="LED设置成功";
	}

	UpdateData(FALSE);
	CWnd *p=this->GetSafeOwner();
	p->SendMessage(WM_MY_MESSAGE,0,0);
}
