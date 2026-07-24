// DlgPsd.cpp : implementation file
//

#include "stdafx.h"
#include "8K_Demo60.h"
#include "DlgPsd.h"
#include "DlgHLP.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgPsd dialog
extern  int		g_isChecked;
extern 	DWORD	m_dwSerial;
extern	DWORD	m_dwMini;
extern	CString	m_strPsd;
extern	CString	m_strDisplay;

CDlgPsd::CDlgPsd(CWnd* pParent /*=NULL*/)
	: CDialog(CDlgPsd::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDlgPsd)
	m_strOld = _T("");
	m_strNewRept = _T("");
	m_strNew = _T("");
	//}}AFX_DATA_INIT
}


void CDlgPsd::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgPsd)
	DDX_Text(pDX, IDC_EDIT_OLD, m_strOld);
	DDV_MaxChars(pDX, m_strOld, 8);
	DDX_Text(pDX, IDC_EDIT_NEW_REPT, m_strNewRept);
	DDV_MaxChars(pDX, m_strNewRept, 8);
	DDX_Text(pDX, IDC_EDIT_NEW, m_strNew);
	DDV_MaxChars(pDX, m_strNew, 8);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgPsd, CDialog)
	//{{AFX_MSG_MAP(CDlgPsd)
	ON_BN_CLICKED(IDC_BUTTON_SET, OnButtonSet)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgPsd message handlers

void CDlgPsd::OnButtonSet() 
{
	// TODO: Add your control notification handler code here
	int functionCode = 7;
	unsigned long tmp = 0;
	CString errcode;

	if (g_isChecked == 1)
	{
		CDlgHLP dlg;
		dlg.strFileName = ".//hlp//setlock7.txt";
		dlg.DoModal();
		return;
	}

	GetParent()->GetParent()->UpdateData();
	UpdateData();
	if (m_strNew.IsEmpty())
	{
		MessageBox("新密码不能为空，请重新输入新密码！","提示信息",MB_OK);
		return ;
	}
	if (m_strNew.Compare(m_strNewRept))
	{
		MessageBox("新密码与确认新密码输入不一致，请重新输入！","提示信息",MB_OK);
		return ;
	}

	char *passw = (LPTSTR)(LPCTSTR)m_strNew;
	char* authority = (LPTSTR)(LPCTSTR)m_strOld;

	if (MessageBox("重要提示：\n请牢记修改后的新密码，否则将无法使用密码相关功能。\n确定更改新密码？","确认信息",MB_YESNO|MB_ICONWARNING)==IDNO)
	{
		return ;
	}
	BOOL retVal = SetLock(functionCode, &tmp, tmp, passw, authority, m_dwSerial, m_dwMini);
	if( retVal)
	{
		m_strDisplay.Format("更改密码\r\n更改密码成功\r\n新密码为：%s",m_strNew);
	}
	else
	{
		m_strDisplay.Format("更改密码失败!，错误码:%08x", LYFGetLastErr());
	}

	GetParent()->GetParent()->UpdateData(false);
}
