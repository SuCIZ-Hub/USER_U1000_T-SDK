// DlgTest.cpp : implementation file
//

#include "stdafx.h"
#include "8K_Demo60.h"
#include "DlgTest.h"
#include "Error.h"
#include "Lock.h"
#include "DlgHLP.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgTest dialog
extern  int		g_isChecked;
extern 	DWORD	m_dwSerial;
extern	DWORD	m_dwMini;
extern	CString	m_strPsd;
extern	CString	m_strDisplay;
extern	DWORD	m_dwKey1;
extern	DWORD	m_dwKey2;
extern	DWORD	m_dwKey3;
extern	DWORD	m_dwKey4;

CDlgTest::CDlgTest(CWnd* pParent /*=NULL*/)
	: CDialog(CDlgTest::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDlgTest)
	m_dwKey1 = 12345;
	m_dwKey2 = 12345;
	m_dwKey3 = 12345;
	m_dwKey4 = 12345;
	m_dwRand = 0;
	m_strRet = _T("µã²âÊÔ°´Å¥");
	m_dwSPC = 0;
	m_dwLF32 = 0;
	//}}AFX_DATA_INIT
}


void CDlgTest::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgTest)
	DDX_Text(pDX, IDC_EDIT_KEY1, m_dwKey1);
	DDX_Text(pDX, IDC_EDIT_KEY2, m_dwKey2);
	DDX_Text(pDX, IDC_EDIT_KEY3, m_dwKey3);
	DDX_Text(pDX, IDC_EDIT_KEY4, m_dwKey4);
	DDX_Text(pDX, IDC_EDIT_RAND, m_dwRand);
	DDX_Text(pDX, IDC_EDIT_RET, m_strRet);
	DDX_Text(pDX, IDC_EDIT_SPC, m_dwSPC);
	DDX_Text(pDX, IDC_EDIT_LF32, m_dwLF32);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgTest, CDialog)
	//{{AFX_MSG_MAP(CDlgTest)
	ON_BN_CLICKED(IDC_BUTTON_TEST, OnButtonTest)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgTest message handlers

void CDlgTest::OnButtonTest() 
{
	GetParent()->GetParent()->UpdateData();
	UpdateData();

	long	x = 0,
			lock = 0,
			shield = 0;

	
	if (g_isChecked == 1)
	{
		CDlgHLP dlg;
		dlg.strFileName = ".//hlp//test.txt";
		dlg.DoModal();
		return;
	}

	srand(clock());

	m_dwRand = rand() * 65535 + rand() * 32761 + rand() * 256 + rand() * 128;

	if (!Lock32_Function(m_dwRand, &lock, m_dwSerial))
	{
		m_strDisplay.Format("Lock32_FunctionÊ§°Ü!,´íÎóÂë:%08x", LYFGetLastErr());
		this->m_strRet.Format("º¯Êýµ÷ÓÃÊ§°Ü"); 
		GetParent()->GetParent()->UpdateData(false);
		UpdateData(false);
		return;
	}

	m_dwLF32 = lock;

	shield = ShieldPC(m_dwRand, (unsigned short)m_dwKey1, (unsigned short)m_dwKey2, (unsigned short)m_dwKey3, (unsigned short)m_dwKey4);
	m_dwSPC = shield;

	if (lock == shield)
	{
		this->m_strRet = "²âÊÔ³É¹¦";
		m_strDisplay.Format("²âÊÔ¼ÓÃÜ¹·\r\nËæ»úÊý£º%ld\r\nLock32_Function£º%ld\r\nshieldPC£º%ld\r\n¼ÓÃÜ¹·Õý³£",m_dwRand,lock,shield);
	}
	else
	{
		m_strRet = "²âÊÔÊ§°Ü£¡";
		m_strDisplay.Format("²âÊÔ¼ÓÃÜ¹·\r\nËæ»úÊý£º%ld\r\nLock32_Function£º%ld\r\nshieldPC£º%ld\r\nkey²âÊÔÊ§°Ü",m_dwRand,lock,shield);
	}

	GetParent()->GetParent()->UpdateData(false);
	UpdateData(false);
}
