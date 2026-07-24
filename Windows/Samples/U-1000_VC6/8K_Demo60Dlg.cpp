// 8K_Demo60Dlg.cpp : implementation file
//

#include "StdAfx.h"
#include "8K_Demo60.h"
#include "8K_Demo60Dlg.h"
#include "DlgHLP.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern int g_isChecked;
/////////////////////////////////////////////////////////////////////////////
// CAboutDlg dialog used for App About

DWORD	m_dwSerial;
DWORD	m_dwMini;
CString	m_strPsd;
CString	m_strDisplay;
DWORD	m_dwKey1;
DWORD	m_dwKey2;
DWORD	m_dwKey3;
DWORD	m_dwKey4;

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
// CMy8K_Demo60Dlg dialog

CMy8K_Demo60Dlg::CMy8K_Demo60Dlg(CWnd* pParent /*=NULL*/)
	: CDialog(CMy8K_Demo60Dlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CMy8K_Demo60Dlg)
	m_dwSerial = 0;
	m_dwMini = 0;
	m_strPsd = _T("abcdefgh");
	m_strDisplay = _T("");
	//}}AFX_DATA_INIT
	// Note that LoadIcon does not require a subsequent DestroyIcon in Win32
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CMy8K_Demo60Dlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CMy8K_Demo60Dlg)
	DDX_Control(pDX, IDC_TAB_SUBFRAME, m_SubFrame);
	DDX_Text(pDX, IDC_EDIT_SERIAL, m_dwSerial);
	DDV_MinMaxDWord(pDX, m_dwSerial, 0, 4294967295);
	DDX_Text(pDX, IDC_EDIT_MINI, m_dwMini);
	DDV_MinMaxDWord(pDX, m_dwMini, 0, 100);
	DDX_Text(pDX, IDC_EDIT_PSD, m_strPsd);
	DDV_MaxChars(pDX, m_strPsd, 10);
	DDX_Text(pDX, IDC_EDIT_DISPLAY, m_strDisplay);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CMy8K_Demo60Dlg, CDialog)
	//{{AFX_MSG_MAP(CMy8K_Demo60Dlg)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_NOTIFY(TCN_SELCHANGE, IDC_TAB_SUBFRAME, OnSelchangeTabSubframe)
	ON_BN_CLICKED(IDC_BUTTON_GET_SERIAL, OnButtonGetSerial)
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDC_CHECK1, OnCheck1)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CMy8K_Demo60Dlg message handlers

BOOL CMy8K_Demo60Dlg::OnInitDialog()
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
	
	// TODO: Add extra initialization here

	m_SubFrame.InsertItem(0,"测试加密狗");
	m_SubFrame.InsertItem(1,"读写数据");
	m_SubFrame.InsertItem(2,"设置期限");
	m_SubFrame.InsertItem(3,"更改密码");
	m_SubFrame.InsertItem(4,"时间管理");
	m_SubFrame.InsertItem(5,_T("LED管理"));

	m_DlgPsd.Create(IDD_FORMVIEW_PSD, GetDlgItem(IDC_TAB_SUBFRAME));
	m_DlgRW.Create(IDD_FORMVIEW_RW, GetDlgItem(IDC_TAB_SUBFRAME));
	m_DlgSet.Create(IDD_FORMVIEW_SET, GetDlgItem(IDC_TAB_SUBFRAME));
	m_DlgTest.Create(IDD_FORMVIEW_TEST, GetDlgItem(IDC_TAB_SUBFRAME));
	m_DlgTime.Create(IDD_FORMVIEW_TIME, GetDlgItem(IDC_TAB_SUBFRAME));
	m_dlgSetLed.Create(IDD_DIALOG_SETLED, GetDlgItem(IDC_TAB_SUBFRAME));

	CRect rect;
	m_SubFrame.GetClientRect(&rect);
	//调整子对话框在父窗口中的位置
	rect.top+=20;
	rect.bottom-=10;
	rect.left+=3;
	rect.right-=3;	 
	//设置子对话框尺寸并移动到指定位置
	m_DlgPsd.MoveWindow(&rect);
	m_DlgRW.MoveWindow(&rect);
	m_DlgSet.MoveWindow(&rect);
	m_DlgTest.MoveWindow(&rect);
	m_DlgTime.MoveWindow(&rect);
	m_dlgSetLed.MoveWindow(&rect);
	
	//设置显示和隐藏
	m_DlgPsd.ShowWindow(false);
	m_DlgRW.ShowWindow(false);
	m_DlgSet.ShowWindow(false);
	m_DlgTest.ShowWindow(true);
	m_DlgTime.ShowWindow(false);
	m_dlgSetLed.ShowWindow(false);

	m_SubFrame.SetCurSel(0);

	if (InitiateLock(0))
	{
		m_strDisplay.Format("初始化成功");
	}
	else
	{
		m_strDisplay.Format("初始化失败,错误号：%08x", LYFGetLastErr());
	}
	this->UpdateData(FALSE);

	return TRUE;  // return TRUE  unless you set the focus to a control
}

void CMy8K_Demo60Dlg::OnSysCommand(UINT nID, LPARAM lParam)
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

void CMy8K_Demo60Dlg::OnPaint() 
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
HCURSOR CMy8K_Demo60Dlg::OnQueryDragIcon()
{
	return (HCURSOR) m_hIcon;
}

void CMy8K_Demo60Dlg::OnSelchangeTabSubframe(NMHDR* pNMHDR, LRESULT* pResult) 
{
	int cursel = m_SubFrame.GetCurSel();

	m_DlgTest.UpdateData();		//此处的作用是每次选择面板，都更新Key1234的值
	switch(cursel)
	{
	case 0:
		{
			m_strDisplay = "加密狗测试区，用于通过key值\r\n验证加密狗的合法性";
			m_DlgPsd.ShowWindow(false);
			m_DlgRW.ShowWindow(false);
			m_DlgSet.ShowWindow(false);
			m_DlgTest.ShowWindow(true);
			m_DlgTime.ShowWindow(false);
			m_dlgSetLed.ShowWindow(false);
		}
		break;
	case 1:
		{
			m_strDisplay = "功能：用于加密狗存储区的读写\r\n读写数值或字符串使用同一地址\r\n数值最大为2147483647\r\n字符串为四个字符或则两个汉字";
			m_DlgPsd.ShowWindow(false);
			m_DlgRW.ShowWindow(true);
			m_DlgSet.ShowWindow(false);
			m_DlgTest.ShowWindow(false);
			m_DlgTime.ShowWindow(false);
			m_dlgSetLed.ShowWindow(false);
		}
		break;
	case 2:
		{
			m_strDisplay = "设置加密狗使用期限\r\n查询加密狗剩余期限\r\n解除加密狗期限\r\n测试加密狗使用状况";
			m_DlgPsd.ShowWindow(false);
			m_DlgRW.ShowWindow(false);
			m_DlgSet.ShowWindow(true);
			m_DlgTest.ShowWindow(false);
			m_DlgTime.ShowWindow(false);
			m_dlgSetLed.ShowWindow(false);
		}
		break;
	case 3:
		{
			m_strDisplay = "更改加密狗密码\r\n根据旧的加密狗密码设置新密码";
			m_DlgPsd.ShowWindow(true);
			m_DlgRW.ShowWindow(false);
			m_DlgSet.ShowWindow(false);
			m_DlgTest.ShowWindow(false);
			m_DlgTime.ShowWindow(false);
			m_dlgSetLed.ShowWindow(false);
		}
		break ;
	case 4:
		{
			m_strDisplay = "时间管理\r\n用于读取和设置加密狗时间\r\n";
			m_DlgPsd.ShowWindow(false);
			m_DlgRW.ShowWindow(false);
			m_DlgSet.ShowWindow(false);
			m_DlgTest.ShowWindow(false);
			m_DlgTime.ShowWindow(true);
			m_dlgSetLed.ShowWindow(false);
		}
		break ;
	case 5:
		{
			m_strDisplay="LED管理\r\n用于LED灯的亮灭周期\r\n";
			m_DlgPsd.ShowWindow(false);
			m_DlgRW.ShowWindow(false);
			m_DlgSet.ShowWindow(false);
			m_DlgTest.ShowWindow(false);
			m_DlgTime.ShowWindow(false);
			m_dlgSetLed.ShowWindow(true);
		}
		break ;
	default: break;
	}	
	UpdateData(FALSE);
	*pResult = 0;
}

void CMy8K_Demo60Dlg::OnOK() 
{
	// TODO: Add extra validation here
	
	CDialog::OnOK();
}

void CMy8K_Demo60Dlg::OnButtonGetSerial() 
{
	// TODO: Add your control notification handler code here
	BOOL bRet = FALSE;
	unsigned long SerialNumber;
	unsigned long functionCode = 8;

	UpdateData();

	if (g_isChecked == 1)
	{
		CDlgHLP dlg;
		dlg.strFileName = ".//hlp//setlock8.txt";
		dlg.DoModal();
		return;
	}

	bRet = SetLock(functionCode, &SerialNumber, 0, "", (LPTSTR)(LPCTSTR)m_strPsd, m_dwSerial, m_dwMini);
	if (bRet)
	{
		m_strDisplay.Format("加密狗序列号为：%lu",SerialNumber);
		m_dwSerial = SerialNumber;
	}
	else
	{
		m_strDisplay.Format("获取失败错误号：%08x", LYFGetLastErr());
	}

	/*
	m_nTest.m_sTest = m_display;
	m_nWriteRead.m_sWriteRead = m_display;
	m_nSetLock.m_strDisplay = m_display;
	m_nModPass.m_strDisplay = m_display;
	m_nWRTime.m_strDisplay = m_display;
	*/

	UpdateData(false);
}

void CMy8K_Demo60Dlg::OnDestroy() 
{
	CDialog::OnDestroy();
	TerminateLock(0);
	// TODO: Add your message handler code here	
}

void CMy8K_Demo60Dlg::OnCheck1() 
{
	// TODO: Add your control notification handler code here
	if(IsDlgButtonChecked(IDC_CHECK1))
		g_isChecked = TRUE;
	else
 		g_isChecked = FALSE;
}
