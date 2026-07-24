// DlgHLP.cpp : implementation file
//

#include "stdafx.h"
#include "cdllt_new.h"
#include "DlgUTHLP.h"


// CDlgHLP dialog

IMPLEMENT_DYNAMIC(CDlgUTHLP, CDialog)

CDlgUTHLP::CDlgUTHLP(CWnd* pParent /*=NULL*/)
	: CDialog(CDlgUTHLP::IDD, pParent)
	, strFileName(_T(""))
{

}

CDlgUTHLP::~CDlgUTHLP()
{
}

void CDlgUTHLP::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT1, m_editCtr);
}


BEGIN_MESSAGE_MAP(CDlgUTHLP, CDialog)
END_MESSAGE_MAP()


// CDlgHLP message handlers

BOOL CDlgUTHLP::OnInitDialog()
{
	CDialog::OnInitDialog();

	// TODO:  Add extra initialization here
	CString pathname;
	CString str,tmp;

	long status;

	pathname = strFileName;
	FILE* fp;
	TCHAR buf;
	fp = fopen(pathname,"r+");
	status = fread(&buf,sizeof(char),1,fp);
	tmp.Format(_T("%c"),buf);
	str += tmp;
	while(status>0)
	{
		status = fread(&buf,sizeof(char),1,fp);
		if(buf == 0x0a)
			str += "\r\n";
		tmp.Format(_T("%c"),buf);
		if(status>0)
			str += tmp;
	}
	m_editCtr.SetWindowText(str);
	fclose(fp);

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}
