// WriteRead.cpp : implementation file
//

#include "stdafx.h"
#include "cdllt_new.h"
#include "WriteRead.h"
#include "cdllt_newDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CWriteRead dialog


CWriteRead::CWriteRead(CWnd* pParent /*=NULL*/)
	: CDialog(CWriteRead::IDD, pParent)
{
	//{{AFX_DATA_INIT(CWriteRead)
	m_addr = 1;
	m_data = 123456789;
	m_strdata = _T("abcd");
	//}}AFX_DATA_INIT
}


void CWriteRead::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CWriteRead)
	DDX_Text(pDX, IDC_addr, m_addr);
	DDV_MinMaxInt(pDX, m_addr, 0, 2005);
	DDX_Text(pDX, IDC_data, m_data);
	DDV_MinMaxLong(pDX, m_data, 0, 2147483647);
	DDX_Text(pDX, IDC_StrData, m_strdata);
	DDV_MaxChars(pDX, m_strdata, 4);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CWriteRead, CDialog)
	//{{AFX_MSG_MAP(CWriteRead)
	ON_BN_CLICKED(IDC_Write, OnWrite)
	ON_BN_CLICKED(IDC_Read, OnRead)
	ON_BN_CLICKED(IDC_WriteS, OnWriteS)
	ON_BN_CLICKED(IDC_ReadS, OnReadS)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()
/////////////////////////////////////////////////////////////////////////////

void CWriteRead::OnWrite() 
{
	UpdateData();
	unsigned long addr;
	unsigned long data;
	BOOL ret = FALSE;
	CString strDisplayInfo;
	
	if (isChecked)
	{
		CDlgUTHLP dlg;
		dlg.strFileName = ".//hlp//writenum.txt";
		dlg.DoModal();
		return;
	}

	addr=m_addr;
	data=m_data;
	ret=WriteLock(addr, &data, (LPTSTR)(LPCTSTR)m_spwd, m_nSerial, m_nMini);
	if (ret)
	{
		strDisplayInfo.Format("写入地址：%d\r\n写入数据：%d\r\n返回结果：%d\r\n写入成功",addr,data,ret);
	}
	else
	{
		strDisplayInfo.Format("写入失败\r\n错误码：0x%0x",LYFGetLastErr());
	}
	m_sWriteRead = strDisplayInfo;
	UpdateData(false);
	
	
	CWnd *p=this->GetSafeOwner();
	p->SendMessage(WM_MY_MESSAGE,0,0);

}

void CWriteRead::OnRead() 
{
	UpdateData();
	unsigned long addr = m_addr;
	unsigned long data = 0;
	BOOL ret = FALSE;
	CString strDisplayInfo;

	if (isChecked)
	{
		CDlgUTHLP dlg;
		dlg.strFileName = ".//hlp//readnum.txt";
		dlg.DoModal();
		return;
	}

	ret = ReadLock(addr,&data,(LPTSTR)(LPCTSTR)m_spwd,m_nSerial,m_nMini);
	if (ret)
	{
		strDisplayInfo.Format("读取地址：%d\r\n读取数据：%d\r\n返回结果：%d\r\n读取成功",addr,data,ret);
	}
	else
	{
		strDisplayInfo.Format("读取失败\r\n错误码：0x%0x",LYFGetLastErr());
	}
	m_sWriteRead = strDisplayInfo;
	UpdateData(false);


	CWnd *p=this->GetSafeOwner();
	p->SendMessage(WM_MY_MESSAGE,0,0);

}

void CWriteRead::OnWriteS() 
{
	UpdateData();

	unsigned long addr = m_addr;
	CString strDisplayInfo;

	CString str;
	str.Format("abcd");

	if (isChecked)
	{
		CDlgUTHLP dlg;
		dlg.strFileName = ".//hlp//writestr.txt";
		dlg.DoModal();
		return;
	}
//#define _TEST
#ifdef _TEST
	DWORD before,end,before1,end1;
	before=::GetTickCount();
	before1=before;
	int ret = WriteLock(addr,(LPTSTR)(LPCTSTR)str,(LPTSTR)(LPCTSTR)m_spwd,m_nSerial,m_nMini);
	end = ::GetTickCount();
	unsigned long temp = end - before;
	CString str1;
	str1.Format("\r\n(1)在单个地址写入\"%s\"所用的时间为 %d",str,temp);

	before=::GetTickCount();
	ret = ReadLock(addr,(LPTSTR)(LPCTSTR)str,(LPTSTR)(LPCTSTR)m_spwd,m_nSerial,m_nMini);
	end = ::GetTickCount();
	temp = end - before;
	CString str2;
	str2.Format("\r\n(2)在单个地址读出\"%s\"所用的时间为 %d",str,temp);
	str1+=str2;
	
	str=_T("abcd");
	before=::GetTickCount();
	int i;
	for(i=0;i<10;i++)
		if(!WriteLock(addr+i,(LPTSTR)(LPCTSTR)str,(LPTSTR)(LPCTSTR)m_spwd,m_nSerial,m_nMini))
			break;
	end=::GetTickCount();
	temp = end - before;
	str2.Format("\r\n(3)写入%d个连续%s:\r\n所用时间是time %d,\r\n单个字符串长度%d,\r\n起始地址为%d,最终地址最后为%d,\r\n平均每个地址所用时间为%d",i,str,temp,str.GetLength()*addr,addr,addr+i,temp/i);
	str1+=str2;

	before=::GetTickCount();
	for(i=0;i<10;i++)
		if(!ReadLock(addr+i,(LPTSTR)(LPCTSTR)str,(LPTSTR)(LPCTSTR)m_spwd,m_nSerial,m_nMini))
			break;
	end=::GetTickCount();
	temp = end - before;
	str2.Format("\r\n(4)读出%d个连续%s:\r\n所用时间是time %d,\r\n单个字符串长度%d,\r\n起始地址为%d,最终地址最后为%d,\r\n平均每个地址所用时间为%d",i,str,temp,str.GetLength()*addr,addr,addr+i,temp/i);
	str1+=str2;

	str=_T("abcd");
	before=::GetTickCount();
	for(i=0;i<100;i++)
		if(!WriteLock(addr+i,(LPTSTR)(LPCTSTR)str,(LPTSTR)(LPCTSTR)m_spwd,m_nSerial,m_nMini))
			break;
	end=::GetTickCount();
	temp = end - before;
	str2.Format("\r\n(5)写入%d个连续%s:\r\n所用时间是time %d,\r\n单个字符串长度%d,\r\n起始地址为%d,最终地址最后为%d,\r\n平均每个地址所用时间为%d",i,str,temp,str.GetLength()*addr,addr,addr+i,temp/i);
	str1+=str2;

	before=::GetTickCount();
	for(i=0;i<100;i++)
		if(!ReadLock(addr+i,(LPTSTR)(LPCTSTR)str,(LPTSTR)(LPCTSTR)m_spwd,m_nSerial,m_nMini))
			break;
	end=::GetTickCount();
	temp = end - before;
	str2.Format("\r\n(6)读取%d个连续%s:\r\n所用时间是time %d,\r\n单个字符串长度%d,\r\n起始地址为%d,最终地址最后为%d,\r\n平均每个地址所用时间为%d",i,str,temp,str.GetLength()*addr,addr,addr+i,temp/i);
	str1+=str2;

	str=_T("a金盾硬件时钟加密锁延续了本系列产品的加密基本要素，高强度算法，AS加密技术、噪声干扰技术、无限码本等等，支持內嵌的加密方式、支持各种开发语言。它不同于市面上一般的号称带时间控制的加密锁，硬件时钟加密锁自身配置电池有源时钟，建立独立的时钟系统，彻底解决了时钟不准，时间被篡改、作弊等变相盗版问题，这是软时钟的固疾，硬件时钟狗不再依赖系统时间，给客户提供更加安全、灵活的加密方案，提供软件租赁、限时使用、累积时长、分期付款等多种软件分发方式，客户可以灵活制定自己的软件销售策略，给您提供精准的软件控制，让软件销售更加人性化和可控制。同时，硬件时钟加密狗具备动态密码功能，金融级安全机制，支持远程的控制、升级，一次一密，安全可靠。可实现一台计算机上多狗级联访问，通过序列号进行区分。");
	before=::GetTickCount();
	ret = WriteLockEx(addr,(LPTSTR)(LPCTSTR)str,str.GetLength(),(LPTSTR)(LPCTSTR)m_spwd,m_nSerial,m_nMini);
	end = ::GetTickCount();
	temp = end - before;
	str2.Format("\r\n写入字符串为：\r\n%s\r\n所用时间为：%d,\r\n写入字符长度%d",str,temp,str.GetLength());
	str1+=str2;

	
	int length = str.GetLength();
	char *p=NULL;
	p=new char[length+1];
	memset(p,0,length);
	p[length]='\0';
	before=::GetTickCount();
	ret = ReadLockEx(addr,p,length,(LPTSTR)(LPCTSTR)m_spwd,m_nSerial,m_nMini);
	end = ::GetTickCount();
	temp = end - before;
	end1=end;
	DWORD temp1=end1-before1;
	str=_T(p);
	str2.Format("\r\n读取的字符串为：\r\n%s\r\n所用时间为 %d,读出字符长度为%d,\r\n共用时间%d",p,temp,str.GetLength(),temp1);
	
	delete []p;
	str1+=str2;
	
/*
	str=_T("a");
	before=::GetTickCount();
	ret = WriteLock(addr,(LPTSTR)(LPCTSTR)str,(LPTSTR)(LPCTSTR)m_spwd,m_nSerial,m_nMini);
	end = ::GetTickCount();
	temp = end - before;
	str2.Format("\r\n 写入%s的时间是\r\ntime %d,写入长度 %d",str,temp,str.GetLength());
	str1+=str2;


	before=::GetTickCount();
	for(addr=1;addr<50;addr++)
		if(ReadLock(addr,(LPTSTR)(LPCTSTR)str,(LPTSTR)(LPCTSTR)m_spwd,m_nSerial,m_nMini))
		{
			if(str.Compare(_T("abcd"))!=0)
			break;
		}else{
			break;
		}
	end=::GetTickCount();
	temp = end - before;
	str2.Format("\r\n读出%s的时间是\r\ntime%d,读出长度%d,\r\naddr最后为%d,平均每个地址的读出时间为%f",str,temp,str.GetLength()*addr,addr,temp/addr);
	str+=str2;
*/
	MessageBox(str1);
	strDisplayInfo+=str1;
#else



	int ret = WriteLock(addr,(LPTSTR)(LPCTSTR)m_strdata,(LPTSTR)(LPCTSTR)m_spwd,m_nSerial,m_nMini);
	if (ret)
	{
		strDisplayInfo.Format("写入地址：%d\r\n写入字符：%s\r\n返回结果：%d\r\n写入成功",addr, m_strdata, ret);
	}
	else
	{
		strDisplayInfo.Format("写入失败\r\n错误码：0x%0x", LYFGetLastErr());
	}
#endif

	m_sWriteRead = strDisplayInfo;
	UpdateData(false);


	CWnd *pm=this->GetSafeOwner();
	pm->SendMessage(WM_MY_MESSAGE,0,0);

}

void CWriteRead::OnReadS() 
{
	UpdateData();

	unsigned char readstring[16] = {0};
	unsigned long addr = m_addr;
	CString strDisplayInfo;

	if (isChecked)
	{
		CDlgUTHLP dlg;
		dlg.strFileName = ".//hlp//readstr.txt";
		dlg.DoModal();
		return;
	}

	int ret = ReadLock(addr, readstring, (LPTSTR)(LPCTSTR)m_spwd, m_nSerial, m_nMini);
	if (ret)
	{
		strDisplayInfo.Format("读取地址：%d\r\n读取字符：%s\r\n返回结果：%d\r\n读取成功",addr,readstring,ret);
	}
	else
	{
		strDisplayInfo.Format("读取失败\r\n错误码：0x%0x", LYFGetLastErr());
		
	}
	m_sWriteRead = strDisplayInfo;
	UpdateData(false);


	CWnd *p=this->GetSafeOwner();
	p->SendMessage(WM_MY_MESSAGE,0,0);

}
