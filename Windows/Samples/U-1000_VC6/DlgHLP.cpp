// DlgHLP.cpp : implementation file
//

#include "stdafx.h"
#include "8K_Demo60.h"
#include "DlgHLP.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgHLP dialog


CDlgHLP::CDlgHLP(CWnd* pParent /*=NULL*/)
	: CDialog(CDlgHLP::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDlgHLP)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CDlgHLP::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgHLP)
	DDX_Control(pDX, IDC_EDIT2, m_editCtr);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgHLP, CDialog)
	//{{AFX_MSG_MAP(CDlgHLP)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgHLP message handlers

BOOL CDlgHLP::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	
	CStdioFile file;
	CString str,tmp;

	//打开文件
	if (!file.Open(strFileName, CFile::modeRead))
	{
		::AfxMessageBox(_T("文件打开失败。"));
		return FALSE;
	}
	
	//读文件
	CString strText = _T("");
	while (file.ReadString(strText))
	{
		strText += "\r\n";
		tmp += strText;
	}
	
	m_editCtr.SetWindowText(tmp);
	//关闭文件
	file.Close();

	/*CString pathname;
	CString str,tmp;
	
	long status;
	
	pathname = strFileName;
	if (strFileName.IsEmpty())
	{
		MessageBox("文件不存在");
		return FALSE;
	}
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
	fclose(fp);*/

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
