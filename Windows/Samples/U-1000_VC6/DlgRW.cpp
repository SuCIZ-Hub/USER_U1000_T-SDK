// DlgRW.cpp : implementation file
//

#include "stdafx.h"
#include "8K_Demo60.h"
#include "DlgRW.h"

#include "DlgHLP.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgRW dialog
extern  int		g_isChecked;
extern 	DWORD	m_dwSerial;
extern	DWORD	m_dwMini;
extern	CString	m_strPsd;
extern	CString	m_strDisplay;

CDlgRW::CDlgRW(CWnd* pParent /*=NULL*/)
	: CDialog(CDlgRW::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDlgRW)
	m_dwAddr = 1;
	m_iDValue = 123456789;
	m_strValue = _T("abcd");
	//}}AFX_DATA_INIT
}


void CDlgRW::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgRW)
	DDX_Text(pDX, IDC_EDIT_ADDR, m_dwAddr);
	DDV_MinMaxDWord(pDX, m_dwAddr, 1, 2000);
	DDX_Text(pDX, IDC_EDIT_DIGITAL, m_iDValue);
	DDX_Text(pDX, IDC_EDIT_STR, m_strValue);
	DDV_MaxChars(pDX, m_strValue, 4);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgRW, CDialog)
	//{{AFX_MSG_MAP(CDlgRW)
	ON_BN_CLICKED(IDC_BUTTON_RD, OnButtonRd)
	ON_BN_CLICKED(IDC_BUTTON_RSTR, OnButtonRstr)
	ON_BN_CLICKED(IDC_BUTTON_WD, OnButtonWd)
	ON_BN_CLICKED(IDC_BUTTON_WSTR, OnButtonWstr)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgRW message handlers

void CDlgRW::OnButtonRd() 
{
	GetParent()->GetParent()->UpdateData();	UpdateData();

	unsigned long addr = m_dwAddr;
	unsigned long data = 0;
	BOOL ret = FALSE;

	if (g_isChecked == 1)
	{
		CDlgHLP dlg;
		dlg.strFileName = ".//hlp//readnum.txt";
		dlg.DoModal();
		return;
	}

	ret = ReadLock(addr,&data,(LPTSTR)(LPCTSTR)m_strPsd,m_dwSerial,m_dwMini);
	if (ret)
	{
		m_strDisplay.Format("读取地址：%d\r\n读取数据：%d\r\n返回结果：%d\r\n读取成功",addr,data,ret);
	}
	else
	{
		m_strDisplay.Format("读取失败\r\n错误码：0x%0x",LYFGetLastErr());
	}
	GetParent()->GetParent()->UpdateData(false);
	UpdateData(false);
}

void CDlgRW::OnButtonRstr() 
{
	GetParent()->GetParent()->UpdateData();
	UpdateData();

	unsigned char readstring[16] = {0};
	unsigned long addr = m_dwAddr;

	if (g_isChecked == 1)
	{
		CDlgHLP dlg;
		dlg.strFileName = ".//hlp//readstr.txt";
		dlg.DoModal();
		return;
	}

	int ret = ReadLock(addr, readstring, (LPTSTR)(LPCTSTR)m_strPsd, m_dwSerial, m_dwMini);
	if (ret)
	{
		m_strDisplay.Format("读取地址：%d\r\n读取字符：%s\r\n返回结果：%d\r\n读取成功",addr,readstring,ret);
	}
	else
	{
		m_strDisplay.Format("读取失败\r\n错误码：0x%0x", LYFGetLastErr());
		
	}
	//m_strValue = readstring;

	GetParent()->GetParent()->UpdateData(false);
	UpdateData(false);
}

void CDlgRW::OnButtonWd() 
{
	GetParent()->GetParent()->UpdateData();
	UpdateData();

	unsigned long addr;
	unsigned long data;
	BOOL ret = FALSE;
	
	if (g_isChecked == 1)
	{
		CDlgHLP dlg;
		dlg.strFileName = ".//hlp//writenum.txt";
		dlg.DoModal();
		return;
	}

	addr = m_dwAddr;
	data = m_iDValue;

	ret=WriteLock(addr, &data, (LPTSTR)(LPCTSTR)m_strPsd, m_dwSerial, m_dwMini);
	if (ret)
	{
		m_strDisplay.Format("写入地址：%d\r\n写入数据：%d\r\n返回结果：%d\r\n写入成功",addr,data,ret);
	}
	else
	{
		m_strDisplay.Format("写入失败\r\n错误码：0x%0x",LYFGetLastErr());
	}

	GetParent()->GetParent()->UpdateData(false);
	UpdateData(false);
}

void CDlgRW::OnButtonWstr() 
{
	GetParent()->GetParent()->UpdateData();
	UpdateData();

	if (g_isChecked == 1)
	{
		CDlgHLP dlg;
		dlg.strFileName = ".//hlp//writestr.txt";
		dlg.DoModal();
		return;
	}

	unsigned long addr = m_dwAddr;

	int ret = WriteLock(addr,(LPTSTR)(LPCTSTR)this->m_strValue,(LPTSTR)(LPCTSTR)m_strPsd,m_dwSerial,m_dwMini);
	if (ret)
	{
		m_strDisplay.Format("写入地址：%d\r\n写入字符：%s\r\n返回结果：%d\r\n写入成功",addr, m_strValue, ret);
	}
	else
	{
		m_strDisplay.Format("写入失败\r\n错误码：0x%0x", LYFGetLastErr());
	}
	GetParent()->GetParent()->UpdateData(false);
	UpdateData(false);
}
