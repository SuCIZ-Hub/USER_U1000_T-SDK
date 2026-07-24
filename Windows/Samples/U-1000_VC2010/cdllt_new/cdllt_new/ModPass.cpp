// ModPass.cpp : implementation file
//

#include "stdafx.h"
#include "cdllt_new.h"
#include "ModPass.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CModPass dialog


CModPass::CModPass(CWnd* pParent /*=NULL*/)
	: CDialog(CModPass::IDD, pParent)
{
	//{{AFX_DATA_INIT(CModPass)
	m_newpass = _T("");
	m_oldpass = _T("");
	m_cofnewpass = _T("");
	//}}AFX_DATA_INIT
}


void CModPass::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CModPass)
	DDX_Text(pDX, IDC_NewPass, m_newpass);
	DDX_Text(pDX, IDC_OldPass, m_oldpass);
	DDX_Text(pDX, IDC_EDIT1, m_cofnewpass);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CModPass, CDialog)
	//{{AFX_MSG_MAP(CModPass)
	ON_BN_CLICKED(IDC_ModPass, OnModPass)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CModPass message handlers

void CModPass::OnModPass() 
{
	UpdateData();

	UINT functionCode = 7;
	ULONG tmp = 0;

	CString errcode;

	if (isChecked)
	{
		CDlgUTHLP dlg;
		dlg.strFileName = ".//hlp//setlock7.txt";
		dlg.DoModal();
		return;
	}
	
	m_newpass.Trim();
	if (m_newpass.IsEmpty())
	{
		MessageBox("新密码不能为空，请重新输入新密码！","提示信息",MB_OK);
		return ;
	}
	if (m_newpass != m_cofnewpass)
	{
		MessageBox("新密码与确认新密码输入不一致，请重新输入！","提示信息",MB_OK);
		return ;
	}

	char *passw = (LPTSTR)(LPCTSTR)m_newpass;
	char* authority = (LPTSTR)(LPCTSTR)m_oldpass;

	if (MessageBox("重要提示：\n请牢记修改后的新密码，否则将无法使用密码相关功能。\n确定更改新密码？","确认信息",MB_YESNO|MB_ICONWARNING)==IDNO)
	{
		return ;
	}
	BOOL retVal = SetLock(functionCode, &tmp, tmp, passw, authority, m_nSerial, m_nMini);
	if( retVal)
	{
		m_strDisplay.Format("更改密码\r\n更改密码成功\r\n新密码为：%s",m_newpass);
	}
	else
	{
		errcode.Format("更改密码错误，错误码：0x%0x",LYFGetLastErr());
		m_strDisplay="更改密码\r\n"+errcode;
	}

	UpdateData(false);

	CWnd *p=this->GetSafeOwner();
	p->SendMessage(WM_MY_MESSAGE,0,0);

	return;
}
