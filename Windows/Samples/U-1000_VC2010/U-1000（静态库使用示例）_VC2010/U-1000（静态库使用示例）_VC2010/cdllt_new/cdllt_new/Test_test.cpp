// Test_test.cpp : implementation file
//

#include "stdafx.h"
#include "cdllt_new.h"
#include "Test_test.h"
#include "../inc/Lock.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTest_test dialog


CTest_test::CTest_test(CWnd* pParent /*=NULL*/)
	: CDialog(CTest_test::IDD, pParent)
{
	Serial=0;
	//{{AFX_DATA_INIT(CTest_test)
	m_Result = _T("");
	m_key1 =  12345;
	m_key2 =  12345;
	m_key3 =  12345;
	m_key4 = 12345;
	m_rand = _T("");
	m_shie = _T("");
	m_lock32 = _T("");
	//}}AFX_DATA_INIT
}


void CTest_test::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CTest_test)
	DDX_Text(pDX, IDC_EDIT4, m_Result);
	DDX_Text(pDX, IDC_key1, m_key1);
	DDX_Text(pDX, IDC_key2, m_key2);
	DDX_Text(pDX, IDC_key3, m_key3);
	DDX_Text(pDX, IDC_key4, m_key4);
	DDX_Text(pDX, IDC_EDIT1, m_rand);
	DDX_Text(pDX, IDC_EDIT2, m_shie);
	DDX_Text(pDX, IDC_EDIT3, m_lock32);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CTest_test, CDialog)
	//{{AFX_MSG_MAP(CTest_test)
	ON_BN_CLICKED(IDC_Test, OnTest)
	ON_EN_CHANGE(IDC_key1, OnChangekey1)
	ON_EN_CHANGE(IDC_key2, OnChangekey2)
	ON_EN_CHANGE(IDC_key3, OnChangekey3)
	ON_EN_CHANGE(IDC_key4, OnChangekey4)
	ON_EN_CHANGE(IDC_EDIT1, OnChangeEdit1)
	ON_EN_CHANGE(IDC_EDIT4, OnChangeEdit4)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTest_test message handlers

void CTest_test::OnTest() 
{
	if (isChecked)
	{
		CDlgUTHLP dlg;
		dlg.strFileName = ".//hlp//test.txt";
		dlg.DoModal();
		return;
	}

	TestDog();	 

	CWnd *p=this->GetSafeOwner();
	p->SendMessage(WM_MY_MESSAGE,0,0);
	
}

void CTest_test::TestDog()
{
	UpdateData();

	CString str;
	unsigned long	uiRet = 0;
	long x = 0,lock = 0,shield = 0;

	srand(clock());//以系统时间做为随机数种子

	x = rand() * 65535 + rand() * 32761 + rand() * 256 + rand() * 128;//产生随机数
	
	m_rand.Format("%ld",x);

	uiRet = Lock32_Function(x, &lock, Serial);
	if (0 == uiRet)
	{
		m_lock32.Format("0x%x",LYFGetLastErr());
	}
	else
	{
		m_lock32.Format("%ld",lock);
	}


	shield = ShieldPC(x, (unsigned short)m_key1, (unsigned short)m_key2, (unsigned short)m_key3, (unsigned short)m_key4);
	m_shie.Format("%ld",shield);

	if (lock == shield)
	{
		m_Result = "测试成功！";
		str.Format("测试加密狗\r\n随机数：%ld\r\nLock32_Function：%ld\r\nshieldPC：%ld\r\n加密狗正常",x,lock,shield);
	}
	else
	{
		m_Result = "测试失败！";
		str.Format("测试加密狗\r\n随机数：%ld\r\nLock32_Function：%ld\r\nshieldPC：%ld\r\nkey测试失败",x,lock,shield);
	}
	m_sTest = str;
	UpdateData(false);
}



BOOL CTest_test::OnInitDialog()
{
	CDialog::OnInitDialog();
	return TRUE;
}

void CTest_test::OnChangekey1() 
{
	UpdateData();
	m_SetLock.m_nkey1 = m_key1;
	UpdateData(false);
}

void CTest_test::OnChangekey2() 
{
	UpdateData();
	m_SetLock.m_nkey2 = m_key2;
	UpdateData(false);
}

void CTest_test::OnChangekey3() 
{
	UpdateData();
	m_SetLock.m_nkey3 = m_key3;
	UpdateData(false);
}

void CTest_test::OnChangekey4() 
{
	UpdateData();
	m_SetLock.m_nkey4 = m_key4;
	UpdateData(false);
}

void CTest_test::OnChangeEdit1() 
{
}

void CTest_test::OnChangeEdit4() 
{
}
