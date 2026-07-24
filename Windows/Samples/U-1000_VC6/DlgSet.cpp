// DlgSet.cpp : implementation file
//

#include "stdafx.h"
#include "8K_Demo60.h"
#include "DlgSet.h"
#include "DlgHLP.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgSet dialog
extern  int		g_isChecked;
extern 	DWORD	m_dwSerial;
extern	DWORD	m_dwMini;
extern	CString	m_strPsd;
extern	CString	m_strDisplay;
extern	DWORD	m_dwKey1;
extern	DWORD	m_dwKey2;
extern	DWORD	m_dwKey3;
extern	DWORD	m_dwKey4;

CDlgSet::CDlgSet(CWnd* pParent /*=NULL*/)
	: CDialog(CDlgSet::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDlgSet)
	m_strConfinePsd = _T("1234");
	m_dwCount = 12345;
	m_dwMinute = 12345;
	m_iRadio = -1;
	m_PickerDate = CTime::GetCurrentTime();
	m_PickerTime = CTime::GetCurrentTime();
	//}}AFX_DATA_INIT
}


void CDlgSet::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgSet)
	DDX_Control(pDX, IDC_CHECK_PUP_WIN, m_ctlPopWnd);
	DDX_Control(pDX, IDC_DATETIMEPICKER_TIME, m_ctlPickerTime);
	DDX_Control(pDX, IDC_DATETIME_PICKER_DATE, m_ctlPickerDate);
	DDX_Text(pDX, IDC_EDIT_CONFINE_PSD, m_strConfinePsd);
	DDX_Text(pDX, IDC_EDIT_COUNT, m_dwCount);
	DDX_Text(pDX, IDC_EDIT_MINUTE, m_dwMinute);
	DDX_Radio(pDX, IDC_RADIO_CONFINE_M, m_iRadio);
	DDX_DateTimeCtrl(pDX, IDC_DATETIME_PICKER_DATE, m_PickerDate);
	DDX_DateTimeCtrl(pDX, IDC_DATETIMEPICKER_TIME, m_PickerTime);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgSet, CDialog)
	//{{AFX_MSG_MAP(CDlgSet)
	ON_BN_CLICKED(IDC_BUTTON_BREAK, OnButtonBreak)
	ON_BN_CLICKED(IDC_BUTTON_QUERY, OnButtonQuery)
	ON_BN_CLICKED(IDC_BUTTON_SET, OnButtonSet)
	ON_BN_CLICKED(IDC_BUTTON_TEST, OnButtonTest)
	ON_BN_CLICKED(IDC_RADIO_CONFINE_COUNT, OnRadioConfineCount)
	ON_BN_CLICKED(IDC_RADIO_CONFINE_M, OnRadioConfineM)
	ON_BN_CLICKED(IDC_RADIO_CONFINE_SECTION, OnRadioConfineSection)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgSet message handlers

void CDlgSet::OnButtonBreak() 
{
	GetParent()->GetParent()->UpdateData();
	UpdateData();

	unsigned long tmp = 1;
	char tempchar[8] = {0};

	if (g_isChecked == 1)
	{
		CDlgHLP dlg;
		dlg.strFileName = ".//hlp//setlock4.txt";
		dlg.DoModal();
		return;
	}

	char * passw =(LPTSTR)(LPCTSTR)m_strConfinePsd;
	CString tempStr;
	GetDlgItemText(IDC_EDIT1,tempStr);
	unsigned long time;
	time=atol(tempStr);
	BOOL retVal = SetLock(4, &tmp, time, passw, (LPTSTR)(LPCTSTR)m_strPsd, m_dwSerial, m_dwMini);
	if(!retVal)
	{
		tempStr.Format(" 错误编码：0x%0x", LYFGetLastErr());
		tempStr =tempStr + tempchar;
	}
	else
	{
		tempStr="限制解除成功！";
	}

	m_strDisplay="解除期限\r\n"+tempStr+"\r\n\r\n";
	GetParent()->GetParent()->UpdateData(false);
	UpdateData(FALSE);
}

void CDlgSet::OnButtonQuery() 
{
	GetParent()->GetParent()->UpdateData();
	unsigned long	tmp;
	unsigned long	type;
	int				retVal = FALSE;
	char			tempchar[8] = {0};
	CString			tempStr;
	unsigned long	m_nCounter = 0;

	if (g_isChecked == 1)
	{
		CDlgHLP dlg;
		dlg.strFileName = ".//hlp//setlock0.txt";
		dlg.DoModal();
		return;
	}

	UpdateData();

	if (!SetLock(6, &type, 0, "", (LPTSTR)(LPCTSTR)m_strPsd,m_dwSerial,m_dwMini))		// 获取期限类型
	{
		m_strDisplay.Format(" 错误编码：%08x", LYFGetLastErr());
		GetParent()->GetParent()->UpdateData(false);
		return;
	}
	m_nCounter = type;

	retVal = SetLock(0, &tmp, 0, "", (LPTSTR)(LPCTSTR)m_strPsd, m_dwSerial, m_dwMini);
	
	_itoa(tmp, tempchar, 10);

	if(retVal)
	{
		
		if(m_nCounter == LIMIT_TYPE_LENGTH)
		{
			tempStr = "在本期限内剩余时间";
			tempStr += tempchar;
			tempStr += "分钟";
		}
		else if(m_nCounter == LIMIT_TYPE_COUNT)
		{
			tempStr = "在本期限内剩余次数为";
			tempStr += tempchar;
			tempStr += "次";
		}
		else if(m_nCounter == LIMIT_TYPE_QUANTUM)
		{
			tempStr = "在本期限内剩时间";
			tempStr += tempchar;
			tempStr += "分";
		}else
			tempStr="没有进行限时限次选择！";
	}
	else
	{
		tempStr.Format(" 错误编码：0x%0x", LYFGetLastErr());
		tempStr = tempStr + tempchar;
	}
	m_strDisplay = "查询剩余\r\n" + tempStr+ "\r\n";
	GetParent()->GetParent()->UpdateData(false);

}

void CDlgSet::OnButtonSet() 
{
	GetParent()->GetParent()->UpdateData();

	CString		tempStr,str;
	CString		errcode;
	char		tempchar[60] = {0};
	time_t		LimtTime_t, TempTime,NowTime_t;
	BOOL		retVal = 0;
	unsigned long timeLimit = 0;

	if (g_isChecked == 1)
	{
		CDlgHLP dlg;
		dlg.strFileName = ".//hlp//setlock123.txt";
		dlg.DoModal();
		return;
	}

	BeginWaitCursor();
	UpdateData();

	if (m_iRadio + 1 == LIMIT_TYPE_COUNT) //类型
	{
		timeLimit = (unsigned long)this->m_dwCount;
		retVal = SetLock(LIMIT_TYPE_COUNT, &timeLimit, 0, (LPTSTR)(LPCTSTR)m_strConfinePsd, (LPTSTR)(LPCTSTR)m_strPsd, m_dwSerial, m_dwMini);
	}
	else if(m_iRadio + 1 == LIMIT_TYPE_LENGTH)
	{
		timeLimit = (unsigned long)this->m_dwMinute;
		retVal = SetLock(LIMIT_TYPE_LENGTH, &timeLimit, 0, (LPTSTR)(LPCTSTR)m_strConfinePsd, (LPTSTR)(LPCTSTR)m_strPsd, m_dwSerial, m_dwMini);
	}
	else if(m_iRadio + 1 == LIMIT_TYPE_QUANTUM)
	{
		CTime LimtTime(m_PickerDate.GetYear(),m_PickerDate.GetMonth(),m_PickerDate.GetDay(),m_PickerTime.GetHour(),m_PickerTime.GetMinute(),m_PickerTime.GetSecond());
		LimtTime_t = (time_t)LimtTime.GetTime();

		retVal = ReadTime(&NowTime_t, (LPTSTR)(LPCTSTR)m_strPsd, m_dwSerial, m_dwMini);
		if (retVal)
		{
			unsigned long tlimt = (unsigned long)LimtTime_t;
			unsigned long tNow = (unsigned long)NowTime_t;
		//	unsigned long tlimt = 1283874103;
		//	unsigned long tNow = 1283787702;
			retVal = SetLock(LIMIT_TYPE_QUANTUM, &tNow, tlimt, (LPTSTR)(LPCTSTR)m_strConfinePsd, (LPTSTR)(LPCTSTR)m_strPsd, m_dwSerial, m_dwMini);
		}
	}
	else
	{
		m_strDisplay.Format("请选定设置期限类型");
		GetParent()->GetParent()->UpdateData(false);
		return;
	}

	if (retVal == FALSE)
	{
		m_strDisplay.Format("期限设置错误，错误编码：%08x\r\n\r\n",LYFGetLastErr());
		GetParent()->GetParent()->UpdateData(false);
		return;
	}

	if (m_iRadio + 1 == LIMIT_TYPE_COUNT)
	{
		m_strDisplay.Format("设置期限\r\n全部期限密码已成功设置\r\n期限为%d次\r\n\r\n",timeLimit);
	}else if (m_iRadio + 1 == LIMIT_TYPE_QUANTUM)
	{
		m_strDisplay.Format("设置期限\r\n全部期限密码已成功设置\r\n期限为%d分钟\r\n\r\n",(LimtTime_t - NowTime_t) / 60 + 1);// 加1的原因是剩余小于60秒内算一分钟
	}
	else if (m_iRadio + 1 == LIMIT_TYPE_LENGTH)
	{
		m_strDisplay.Format("设置期限\r\n全部期限密码已成功设置\r\n期限为%d分钟\r\n\r\n",timeLimit);
	}

	UpdateData(false);
	GetParent()->GetParent()->UpdateData(false);
	EndWaitCursor();

}

void CDlgSet::OnButtonTest() 
{
	GetParent()->GetParent()->UpdateData();
	UpdateData();

	unsigned long LockData = 0;
	BOOL bRet = FALSE;
	long x,y2,y1;  
     CString str;
	char randdata[20],fromLock[50],fromPc[20],LockAndPc[100]=" ";

	if (g_isChecked == 1)
	{
		CDlgHLP dlg;
		dlg.strFileName = ".//hlp//counter.txt";
		dlg.DoModal();
		return;
	}

	if (m_ctlPopWnd.GetCheck())
	{
		bRet = Counter((LPTSTR)(LPCTSTR)m_strPsd,m_dwSerial,m_dwMini,1, &LockData);
	}
	else
	{
		bRet = Counter((LPTSTR)(LPCTSTR)m_strPsd,m_dwSerial,m_dwMini,0, &LockData);
	}
	
	if (!bRet)
	{
		m_strDisplay.Format("测试出错，错误号：%08x", LYFGetLastErr());
		GetParent()->GetParent()->UpdateData(false);
		return;
	}

	srand(clock());
	x=rand() * 60035+rand()*2151+rand()*206+rand()*168; 
	_ultoa(x,randdata,16);

	Lock32_Function(x, &y1, m_dwSerial);
	_ultoa(y1,fromLock,16);

	y2 = ShieldPC(x,(unsigned short)m_dwKey1,(unsigned short)m_dwKey2,(unsigned short)m_dwKey3,(unsigned short)m_dwKey4);
   	_ultoa( y2,fromPc,16);
	if  (y1==y2 )
	{
		char errCode[16] = {0};
		_itoa(LockData, errCode, 10);
		sprintf(fromLock,"加密锁功能正常！%s", errCode);
	}
	else
	{
		sprintf(fromLock, "错误编码0x%08x", LYFGetLastErr());
	}
	m_strDisplay = fromLock;
	GetParent()->GetParent()->UpdateData(false);
	UpdateData(FALSE);
}

BOOL CDlgSet::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	CEdit *pDlgItem = NULL;

	m_ctlPopWnd.SetCheck(0);
	m_ctlPickerTime.EnableWindow(FALSE);
	m_ctlPickerDate.EnableWindow(FALSE);

	pDlgItem = (CEdit *)GetDlgItem(IDC_EDIT_COUNT);
	pDlgItem->EnableWindow(FALSE);
	pDlgItem = (CEdit *)GetDlgItem(IDC_EDIT_MINUTE);
	pDlgItem->EnableWindow(FALSE);

	return TRUE;
	// return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

void CDlgSet::OnRadioConfineCount() 
{
	// TODO: Add your control notification handler code here
	CEdit *pDlgItem = NULL;
	pDlgItem = (CEdit *)GetDlgItem(IDC_EDIT_MINUTE);
	pDlgItem->EnableWindow(TRUE);
	pDlgItem = (CEdit *)GetDlgItem(IDC_EDIT_COUNT);
	pDlgItem->EnableWindow(FALSE);
	m_ctlPickerTime.EnableWindow(FALSE);
	m_ctlPickerDate.EnableWindow(FALSE);
}

void CDlgSet::OnRadioConfineM() 
{
	// TODO: Add your control notification handler code here
	CEdit *pDlgItem = NULL;
	pDlgItem = (CEdit *)GetDlgItem(IDC_EDIT_MINUTE);
	pDlgItem->EnableWindow(FALSE);
	pDlgItem = (CEdit *)GetDlgItem(IDC_EDIT_COUNT);
	pDlgItem->EnableWindow(TRUE);
	m_ctlPickerTime.EnableWindow(FALSE);
	m_ctlPickerDate.EnableWindow(FALSE);
}

void CDlgSet::OnRadioConfineSection() 
{
	// TODO: Add your control notification handler code here
	CEdit *pDlgItem = NULL;
	pDlgItem = (CEdit *)GetDlgItem(IDC_EDIT_COUNT);
	pDlgItem->EnableWindow(FALSE);
	pDlgItem = (CEdit *)GetDlgItem(IDC_EDIT_MINUTE);
	pDlgItem->EnableWindow(FALSE);
	m_ctlPickerTime.EnableWindow(TRUE);
	m_ctlPickerDate.EnableWindow(TRUE);
}
