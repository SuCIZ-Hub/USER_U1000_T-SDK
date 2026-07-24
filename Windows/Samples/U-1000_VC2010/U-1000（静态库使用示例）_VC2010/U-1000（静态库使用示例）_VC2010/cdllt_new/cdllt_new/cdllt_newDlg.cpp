// cdllt_newDlg.cpp : implementation file
//

#include "stdafx.h"
#include "cdllt_new.h"
#include "cdllt_newDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CAboutDlg dialog used for App About

class CAboutDlg : public CDialog
{
public:
	CAboutDlg();
	
	// Dialog Data
	//{{AFX_DATA(CAboutDlg)
	enum { IDD = IDD_ABOUTBOX };
	//}}AFX_DATA
	
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAboutDlg)
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL
	
	// Implementation
protected:
	//{{AFX_MSG(CAboutDlg)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
	//{{AFX_DATA_INIT(CAboutDlg)
	//}}AFX_DATA_INIT
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAboutDlg)
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
//{{AFX_MSG_MAP(CAboutDlg)
// No message handlers
//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCdllt_newDlg dialog

CCdllt_newDlg::CCdllt_newDlg(CWnd* pParent /*=NULL*/)
: CDialog(CCdllt_newDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CCdllt_newDlg)
	m_display = _T("请先输入key值和密码再测试");
	m_pwd = _T("abcdefgh");
	m_mini = 3;
	m_serial = 0;
	//}}AFX_DATA_INIT
	// Note that LoadIcon does not require a subsequent DestroyIcon in Win32
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CCdllt_newDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CCdllt_newDlg)
	DDX_Control(pDX, IDC_TAB1, m_tab);
	DDX_Text(pDX, IDC_EDIT1, m_display);
	DDX_Text(pDX, IDC_EDIT2, m_pwd);
	DDV_MaxChars(pDX, m_pwd, 10);
	DDX_Text(pDX, IDC_EDIT_mini, m_mini);
	DDV_MinMaxLong(pDX, m_mini, 1, 10);
	DDX_Text(pDX, IDC_EDIT_serial, m_serial);
	DDV_MinMaxLong(pDX, m_serial, 0, 2147483647);

	
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CCdllt_newDlg, CDialog)
//{{AFX_MSG_MAP(CCdllt_newDlg)
ON_WM_SYSCOMMAND()
ON_WM_PAINT()
ON_WM_QUERYDRAGICON()
ON_NOTIFY(TCN_SELCHANGE, IDC_TAB1, OnSelchangeTab1)
ON_WM_TIMER()
ON_WM_DESTROY()
	ON_EN_CHANGE(IDC_EDIT2, OnChangeEdit2)
	ON_EN_CHANGE(IDC_EDIT_mini, OnChangeEDITmini)
	ON_EN_CHANGE(IDC_EDIT_serial, OnChangeEDITserial)
	ON_EN_CHANGE(IDC_EXPIRES_EXIT, OnChangeEDITserial)
	ON_BN_CLICKED(IDC_BUTTON2, OnButton2)
	ON_NOTIFY(NM_CLICK, IDC_TAB1, OnClickTab1)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDOK, &CCdllt_newDlg::OnBnClickedOk)

	ON_MESSAGE(WM_MY_MESSAGE,OnMymessage)
	ON_BN_CLICKED(IDC_CHECK1, &CCdllt_newDlg::OnBnClickedCheck1)
	ON_BN_CLICKED(IDC_BTN_ERR, &CCdllt_newDlg::OnBnClickedBtnErr)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCdllt_newDlg message handlers

BOOL CCdllt_newDlg::OnInitDialog()
{
	CDialog::OnInitDialog();
	
	// Add "About..." menu item to system menu.
	
	// IDM_ABOUTBOX must be in the system command range.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);
	
	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != NULL)
	{
		CString strAboutMenu;
		strAboutMenu.LoadString(IDS_ABOUTBOX);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}
	
	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon
	
	DWORD uiRet = 0;
	
	for (int i = 0;i<5;i++)
	{
		uiRet = InitiateLock(0);
		if (0 == uiRet)
		{
			m_display.Format("ERR:0x%x",LYFGetLastErr());
			UpdateData(FALSE);
		}
	}

	InitSet();

	//添加相应的标题
	m_tab.InsertItem(0," 测试加密狗");
	m_tab.InsertItem(1,"读写数据");
	m_tab.InsertItem(2,"设置期限");
	m_tab.InsertItem(3,"更改密码");
	m_tab.InsertItem(4,"时间管理");
	m_tab.InsertItem(5,"LED管理");
	//绑定对应控件，并关联控件
	m_nTest.Create(IDD_DIALOG_Test,GetDlgItem(IDC_TAB1));
	m_nWriteRead.Create(IDD_DIALOG_WriteRead,GetDlgItem(IDC_TAB1));
	m_nModPass.Create(IDD_DIALOG_ModPass,GetDlgItem(IDC_TAB1));
	m_nSetLock.Create(IDD_DIALOG_SetLock,GetDlgItem(IDC_TAB1));
    m_nWRTime.Create(IDD_DIALOG_Time,GetDlgItem(IDC_TAB1));
	m_nSetLED.Create(IDD_DIALOG_LED,GetDlgItem(IDC_TAB1));
	CRect rs;
	m_tab.GetClientRect(&rs);
	//调整子对话框在父窗口中的位置
	rs.top+=20;
	rs.bottom-=10;
	rs.left+=1;
	rs.right-=1;	 
	//设置子对话框尺寸并移动到指定位置
	m_nTest.MoveWindow(&rs);
	m_nWriteRead.MoveWindow(&rs);
	m_nModPass.MoveWindow(&rs);
	m_nSetLock.MoveWindow(&rs);
	m_nWRTime.MoveWindow(&rs);
	m_nSetLED.MoveWindow(&rs);
	

	//设置显示和隐藏
	m_nTest.ShowWindow(true);
	m_nWriteRead.ShowWindow(false);
	m_nModPass.ShowWindow(false);
	m_nSetLock.ShowWindow(false);
	m_nWRTime.ShowWindow(false);
	m_nSetLED.ShowWindow(false);
	//设置默认选择项
	m_tab.SetCurSel(0); 
	// TODO: Add extra initialization here
	//SetTimer(1,1,NULL);
	return TRUE;  // return TRUE  unless you set the focus to a control
}

void CCdllt_newDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialog::OnSysCommand(nID, lParam);
	}
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CCdllt_newDlg::OnPaint() 
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting
		
		SendMessage(WM_ICONERASEBKGND, (WPARAM) dc.GetSafeHdc(), 0);
		
		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;
		
		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialog::OnPaint();
	}
}

// The system calls this to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CCdllt_newDlg::OnQueryDragIcon()
{
	return (HCURSOR) m_hIcon;
}

//DEL CModPass CCdllt_newDlg::m_nModpass()
//DEL {
//DEL 
//DEL }

void CCdllt_newDlg::OnSelchangeTab1(NMHDR* pNMHDR, LRESULT* pResult) 
{
	// TODO: Add your control notification handler code here
	UpdateData();
	
	
	int cursel=m_tab.GetCurSel();
	switch(cursel)
	{
	case 0:
		m_nTest.m_sTest="加密狗测试区，用于通过key值\r\n验证加密狗的合法性";
		m_nTest.ShowWindow(true);
		m_nWriteRead.ShowWindow(false);
		m_nModPass.ShowWindow(false);
		m_nSetLock.ShowWindow(false);
		m_nWRTime.ShowWindow(false);
		m_nSetLED.ShowWindow(false);
		m_display=m_nTest.m_sTest;
		break;
	case 1:
		m_nWriteRead.m_sWriteRead="功能：用于加密狗存储区的读写\r\n读写数值或字符串使用同一地址\r\n数值最大为2147483647\r\n字符串为四个字符或则两个汉字";
		m_nTest.ShowWindow(false);
		m_nWriteRead.ShowWindow(true);
		m_nModPass.ShowWindow(false);
		m_nSetLock.ShowWindow(false);
		m_nWRTime.ShowWindow(false);
		m_nSetLED.ShowWindow(false);
		break;
	case 2:
		m_nSetLock.m_strDisplay="设置加密狗使用期限\r\n查询加密狗剩余期限\r\n解除加密狗期限\r\n测试加密狗使用状况";
		m_nTest.ShowWindow(false);
		m_nWriteRead.ShowWindow(false);
		m_nModPass.ShowWindow(false);
		m_nSetLock.ShowWindow(true);
		m_nWRTime.ShowWindow(false);
		m_nSetLED.ShowWindow(false);
		break;
	case 3:
		m_nModPass.m_strDisplay="更改加密狗密码\r\n根据旧的加密狗密码设置新密码";
		m_nTest.ShowWindow(false);
		m_nWriteRead.ShowWindow(false);
		m_nModPass.ShowWindow(true);
		m_nSetLock.ShowWindow(false);
		m_nWRTime.ShowWindow(false);
		m_nSetLED.ShowWindow(false);
		break ;
	case 4:
		m_nWRTime.m_strDisplay="时间管理\r\n用于读取和设置加密狗时间\r\n";
		m_nTest.ShowWindow(false);
		m_nWriteRead.ShowWindow(false);
		m_nModPass.ShowWindow(false);
		m_nSetLock.ShowWindow(false);
		m_nWRTime.ShowWindow(true);
		m_nSetLED.ShowWindow(false);
		break;
	case 5:
		m_nSetLED.m_strDisplay="LED管理\r\n用于设置LED闪烁时间\r\n";
		m_nTest.ShowWindow(false);
		m_nWriteRead.ShowWindow(false);
		m_nModPass.ShowWindow(false);
		m_nSetLock.ShowWindow(false);
		m_nWRTime.ShowWindow(false);
		m_nSetLED.ShowWindow(true);
		break ;
	default:
		;
	}	

	cursel=m_tab.GetCurSel();
	switch(cursel)
	{
	case 0:
		m_display=m_nTest.m_sTest;
		break;
	case 1:
		m_display=m_nWriteRead.m_sWriteRead;
		break;
	case 2:
		m_nSetLock.m_nkey1=m_nTest.m_key1;
		m_nSetLock.m_nkey2=m_nTest.m_key2;
		m_nSetLock.m_nkey3=m_nTest.m_key3;
		m_nSetLock.m_nkey4=m_nTest.m_key4;
		m_display=m_nSetLock.m_strDisplay;
		break;
	case 3:
		m_display=m_nModPass.m_strDisplay;
		break;
	case 4:
	    m_display=m_nWRTime.m_strDisplay;
		break;
	case 5:
		m_display=m_nSetLED.m_strDisplay;
		break ;
	default:
		;
	}	

	UpdateData(false);
	*pResult = 0;
}

//void CCdllt_newDlg::OnTimer(UINT_PTR nIDEvent) 
//{
	// TODO: Add your message handler code here and/or call default
	//OnSelchangeTab1();
	/*UpdateData();
	int cursel=m_tab.GetCurSel();
	switch(cursel)
	{
	case 0:
		m_display=m_nTest.m_sTest;
		break;
	case 1:
		m_display=m_nWriteRead.m_sWriteRead;
		break;
	case 2:
		m_nSetLock.m_nkey1=m_nTest.m_key1;
		m_nSetLock.m_nkey2=m_nTest.m_key2;
		m_nSetLock.m_nkey3=m_nTest.m_key3;
		m_nSetLock.m_nkey4=m_nTest.m_key4;
		m_display=m_nSetLock.m_strDisplay;
		break;
	case 3:
		m_display=m_nModPass.m_strDisplay;
		break;
	case 4:
	    m_display=m_nWRTime.m_strDisplay;
		break ;
	default:
		;
	}	
	UpdateData(false);
	*/
	//CDialog::OnTimer(nIDEvent);
//}

void CCdllt_newDlg::OnDestroy() 
{
	CDialog::OnDestroy();
	TerminateLock(0);
	//KillTimer(1);
	// TODO: Add your message handler code here
	
}

void CCdllt_newDlg::OnChangeEdit2() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
	InitSet();
	//UpdateData(false);
}

void CCdllt_newDlg::InitSet()
{
	UpdateData();
	m_nWriteRead.m_spwd=m_pwd;
	m_nWriteRead.m_nSerial=m_serial;
	m_nWriteRead.m_nMini=m_mini;
	m_nTest.Serial=m_serial;
	m_nSetLock.m_mini=m_mini;
	m_nSetLock.m_nSerial=m_serial;
	m_nSetLock.m_strPwd=m_pwd;
	m_nModPass.m_nSerial=m_serial;
	m_nModPass.m_nMini=m_mini;
	m_nWRTime.m_nMini=m_mini;
	m_nWRTime.m_nSerial=m_serial;
	m_nWRTime.m_strPass=m_pwd;
	m_nSetLock.m_nkey1=m_nTest.m_key1;
	m_nSetLock.m_nkey2=m_nTest.m_key2;
	m_nSetLock.m_nkey3=m_nTest.m_key3;
	m_nSetLock.m_nkey4=m_nTest.m_key4;
	m_nSetLED.m_mini=m_mini;
	m_nSetLED.m_nSerial=m_serial;
	m_nSetLED.m_strPwd=m_pwd;
}
void CCdllt_newDlg::OnChangeEDITmini() 
{
	InitSet();
	
}

void CCdllt_newDlg::OnChangeEDITserial() 
{
	InitSet();
	
}



void CCdllt_newDlg::OnButton2() 
{
	UpdateData();
	BOOL bRet = FALSE;
	unsigned long SerialNumber;
	int functionCode;

	if (isChecked)
	{
		CDlgUTHLP dlg;
		dlg.strFileName = ".//hlp//setlock8.txt";
		dlg.DoModal();
		return;
	}
	functionCode = 8;

	bRet = SetLock(functionCode, &SerialNumber, 0, "", (LPTSTR)(LPCTSTR)m_pwd, m_serial, m_mini);
	if (bRet)
	{
		m_display.Format("加密狗序列号为：\r\n%lu",SerialNumber);	
	}
	else
	{
		m_display.Format("获取失败\r\n0xERR:%x",LYFGetLastErr());
	}
	m_nTest.m_sTest = m_display;
	m_nWriteRead.m_sWriteRead = m_display;
	m_nSetLock.m_strDisplay = m_display;
	m_nModPass.m_strDisplay = m_display;
	m_nWRTime.m_strDisplay = m_display;
	m_nSetLED.m_strDisplay=m_display;

	UpdateData(false);
}

void CCdllt_newDlg::OnClickTab1(NMHDR* pNMHDR, LRESULT* pResult) 
{
	// TODO: Add your control notification handler code here
	//SetTimer(1,1,NULL);
	*pResult = 0;
}

void CCdllt_newDlg::OnBnClickedOk()
{
	// TODO: 在此添加控件通知处理程序代码
	OnOK();
}
LRESULT CCdllt_newDlg::OnMymessage(WPARAM wParam,LPARAM lParam)
{
	UpdateData();
	int cursel=m_tab.GetCurSel();
	switch(cursel)
	{
	case 0:
		m_display=m_nTest.m_sTest;
		break;
	case 1:
		m_display=m_nWriteRead.m_sWriteRead;
		break;
	case 2:
		m_nSetLock.m_nkey1=m_nTest.m_key1;
		m_nSetLock.m_nkey2=m_nTest.m_key2;
		m_nSetLock.m_nkey3=m_nTest.m_key3;
		m_nSetLock.m_nkey4=m_nTest.m_key4;
		m_display=m_nSetLock.m_strDisplay;
		break;
	case 3:
		m_display=m_nModPass.m_strDisplay;
		break;
	case 4:
	    m_display=m_nWRTime.m_strDisplay;
		break;
	case 5:
		m_display=m_nSetLED.m_strDisplay;
		break ;
	default:
		;
	}	
	UpdateData(false);
	return 0;

}
void CCdllt_newDlg::OnBnClickedCheck1()
{
	// TODO: Add your control notification handler code here

 	if(IsDlgButtonChecked(IDC_CHECK1))
		isChecked = TRUE;
 	else
 		isChecked = FALSE;
}

void CCdllt_newDlg::OnBnClickedBtnErr()
{
	// TODO: Add your control notification handler code here
	CDlgUTHLP dlg;
	dlg.strFileName = ".//hlp//errinfo.txt";
	dlg.DoModal();
	return;
}
