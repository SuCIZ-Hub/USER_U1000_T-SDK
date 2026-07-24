// SetLock.cpp : implementation file
//

#include "stdafx.h"
#include "cdllt_new.h"
#include "SetLock.h"
#include "Test_test.h"
#include "../inc/lyfdef.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define DIS_STR "首先选择时间使用方式（限时限次或最终期限功能）\r\n然后在对应输入框中输入要设置的期限值\r\n点击“设置期限”完成设置\r\n点击“查询剩余”按钮查询当前剩余的期限\r\n点击“测试期限”查看加密期限是否到期。（注：若\r\n到期用户可选择弹窗提示或不弹窗提示\r\n点击“解除期限”解除相应限制。解除期限依赖于期\r\n限密码或动态密码，期限密码将一次性永久解除使用\r\n限制，而用动态密码解除，则加密锁在解除上一期限\r\n的同时会循环设置好下一轮使用期限，动态密码需要\r\n结合Mini值使用动态密码的获取及使用请参考相关文\r\n档说明\r\n成功给出成功提示，失败给出错误码\r\n"

/////////////////////////////////////////////////////////////////////////////

CSetLock::CSetLock(CWnd* pParent /*=NULL*/)
	: CDialog(CSetLock::IDD, pParent)
{
	//{{AFX_DATA_INIT(CSetLock)
	m_SetMin = 12345;
	m_termpwd = _T("1234");
	m_Date = 0;
	m_Time = 0;
	m_mini = 3;
	m_info = _T(DIS_STR);
	//	m_nCounter = 1;

	//}}AFX_DATA_INIT
	m_dwLimit = 0;
}


void CSetLock::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSetLock)
	DDX_Text(pDX, IDC_EDIT_SetMin, m_SetMin);
	//DDV_MinMaxLong(pDX, m_SetMin, 0, LONG_MAX);
	DDX_Text(pDX, IDC_EDIT_QXM, m_termpwd);
	DDX_DateTimeCtrl(pDX, IDC_DATETIMEPICKER3, m_Date);
	DDX_DateTimeCtrl(pDX, IDC_DATETIMEPICKER4, m_Time);
//	DDX_Text(pDX, IDC_EDIT1, m_mini);
//	DDV_MinMaxLong(pDX, m_mini, 1, 10);
	DDX_Text(pDX, IDC_EDIT2, m_info);
	//}}AFX_DATA_MAP
	DDX_Text(pDX, IDC_EXPIRES_EXIT, m_dwLimit);
	//DDV_MinMaxLong(pDX, m_dwLimit, 0, 2147483647);
}


BEGIN_MESSAGE_MAP(CSetLock, CDialog)
	//{{AFX_MSG_MAP(CSetLock)
	ON_BN_CLICKED(IDC_RADIO4,  OnRadio4)
	ON_BN_CLICKED(IDC_RADIO5,  OnRadio5)
	ON_BN_CLICKED(IDC_RADIO6,  OnRadio6)
	ON_BN_CLICKED(IDC_SetLock, OnSetLock)
	ON_BN_CLICKED(IDC_BUTTON2, OnButton2)
	ON_BN_CLICKED(IDC_BUTTON3, OnButton3)
	ON_BN_CLICKED(IDC_BUTTON4, OnButton4)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSetLock message handlers



void CSetLock::OnRadio4() 
{
	GetDlgItem(IDC_EDIT_SetMin)->EnableWindow(TRUE);
	GetDlgItem(IDC_DATETIMEPICKER3)->EnableWindow(FALSE);
	GetDlgItem(IDC_DATETIMEPICKER4)->EnableWindow(FALSE);
		
	//m_nCounter = LIMIT_TYPE_LENGTH;
}

void CSetLock::OnRadio5() 
{
	GetDlgItem(IDC_EDIT_SetMin)->EnableWindow(TRUE);
	GetDlgItem(IDC_DATETIMEPICKER3)->EnableWindow(FALSE);
	GetDlgItem(IDC_DATETIMEPICKER4)->EnableWindow(FALSE);
	//m_nCounter = LIMIT_TYPE_COUNT;
}

void CSetLock::OnRadio6() 
{
	GetDlgItem(IDC_EDIT_SetMin)->EnableWindow(FALSE);
	GetDlgItem(IDC_DATETIMEPICKER3)->EnableWindow(TRUE);
	GetDlgItem(IDC_DATETIMEPICKER4)->EnableWindow(TRUE);
	//m_nCounter = LIMIT_TYPE_QUANTUM;
}

void CSetLock::readonly()
{
}


void CSetLock::OnSetLock() 
{
	CString tempStr,str;
	CString errcode;
	char tempchar[60];
	time_t LimtTime_t, NowTime_t;
	int retVal;

	if (isChecked)
	{
		CDlgUTHLP dlg;
		dlg.strFileName = ".//hlp//setlock123.txt";
		dlg.DoModal();
		return;
	}

	memset(tempchar,0,60);
	BeginWaitCursor();
	UpdateData();
	if(m_SetMin<0)
		m_SetMin=0;
	unsigned long timeLimit = //(unsigned long)
		m_SetMin;

	int m_nCounter;

	m_nCounter = getRadio();

	if (m_nCounter == LIMIT_TYPE_COUNT) //类型
	{
		retVal = SetLock(m_nCounter, &timeLimit, 0, (LPTSTR)(LPCTSTR)m_termpwd, (LPTSTR)(LPCTSTR)m_strPwd, m_nSerial, m_mini);
	}
	else if(m_nCounter == LIMIT_TYPE_LENGTH)
	{
		retVal = SetLock(m_nCounter, &timeLimit, 0, (LPTSTR)(LPCTSTR)m_termpwd, (LPTSTR)(LPCTSTR)m_strPwd, m_nSerial, m_mini);
	}
	else if(m_nCounter == LIMIT_TYPE_QUANTUM)
	{
		CTime LimtTime(m_Date.GetYear(),m_Date.GetMonth(),m_Date.GetDay(),m_Time.GetHour(),m_Time.GetMinute(),m_Time.GetSecond());
		LimtTime_t = (time_t)LimtTime.GetTime();

		retVal = ReadTime(&NowTime_t, (LPTSTR)(LPCTSTR)m_strPwd, m_nSerial, m_mini);
		if (retVal)
		{
			retVal = SetLock(m_nCounter, (unsigned long *)&NowTime_t, LimtTime_t, (LPTSTR)(LPCTSTR)m_termpwd, (LPTSTR)(LPCTSTR)m_strPwd, m_nSerial, m_mini);
		}
	}
	else
	{
		MessageBox("请选定设置期限类型");
		return;
	}

	if (retVal == FALSE)
	{
		errcode.Format("期限设置错误，错误编码：0x%0x\r\n\r\n",LYFGetLastErr());
		m_strDisplay = "设置期限\r\n\r\n" + errcode;
	}else{

		if (m_nCounter == LIMIT_TYPE_COUNT)
		{
			m_strDisplay.Format("设置期限\r\n全部期限密码已成功设置\r\n期限为%lu次\r\n\r\n",timeLimit);
		}else if (m_nCounter == LIMIT_TYPE_QUANTUM)
		{
			long t = LimtTime_t - NowTime_t;
			m_strDisplay.Format("设置期限\r\n全部期限密码已成功设置\r\n期限为%lu分钟\r\n\r\n",((t / 60 + 1) < 0 ) ? 0 :(t / 60 + 1 ) );// 加1的原因是剩余小于60秒内算一分钟
		}
		else if (m_nCounter == LIMIT_TYPE_LENGTH)
		{
			m_strDisplay.Format("设置期限\r\n全部期限密码已成功设置\r\n期限为%lu分钟\r\n\r\n",timeLimit);
		}
	}
	 UpdateData(false);
	 EndWaitCursor();

 	CWnd *p=this->GetSafeOwner();
	p->SendMessage(WM_MY_MESSAGE,0,0);

}

BOOL CSetLock::OnInitDialog() 
{
//	CString str;
//	str.Format("sizeof(long)=%d,sizeof(time_t)=%d",sizeof(long),sizeof(time_t));
//	MessageBox(str);
	CDialog::OnInitDialog();
	
	CTime tt = CTime::GetCurrentTime();;
	m_Date=tt;
	m_Time=tt;

	((CButton *)GetDlgItem(IDC_RADIO5))->SetCheck(BST_CHECKED);

	UpdateData(false);
	return TRUE;
}
//查询剩余
void CSetLock::OnButton2() 
{
	UpdateData();

	unsigned long tmp;
	unsigned long type;
	int retVal = FALSE;
	char tempchar[20] = {0};
	CString tempStr;

	if (isChecked)
	{
		CDlgUTHLP dlg;
		dlg.strFileName = ".//hlp//setlock0.txt";
		dlg.DoModal();
		return;
	}

	if (!SetLock(6, &type, 0, "", (LPTSTR)(LPCTSTR)m_strPwd,m_nSerial,m_mini))		// 获取期限类型
	{
		tempStr.Format(" 错误编码：0x%0x", LYFGetLastErr());
		m_strDisplay = "查询剩余\r\n" + tempStr+ "\r\n";

		UpdateData(false);

		CWnd *p=this->GetSafeOwner();
		p->SendMessage(WM_MY_MESSAGE,0,0);

		return;
	}
	int m_nCounter = type;

	retVal = SetLock(0, &tmp, 0, "", (LPTSTR)(LPCTSTR)m_strPwd, m_nSerial, m_mini);
	
	if(((long)tmp)==-1)
		_itoa(tmp,tempchar,10);
	else
	//_itoa(tmp, tempchar, 10);
	_ultoa(tmp,tempchar,10);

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

	UpdateData(false);

	CWnd *p=this->GetSafeOwner();
	p->SendMessage(WM_MY_MESSAGE,0,0);

}

void CSetLock::OnButton3() 
{
	UpdateData();
	unsigned long tmp = 1;
	char tempchar[8] = {0};

	char * passw =(LPTSTR)(LPCTSTR)m_termpwd;
	CString tempStr;

	if (isChecked)
	{
		CDlgUTHLP dlg;
		dlg.strFileName = ".//hlp//setlock4.txt";
		dlg.DoModal();
		return;
	}

	BOOL retVal = SetLock(4, &tmp, m_dwLimit, passw, (LPTSTR)(LPCTSTR)m_strPwd, m_nSerial, m_mini);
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
	UpdateData(FALSE);

	CWnd *p=this->GetSafeOwner();
	p->SendMessage(WM_MY_MESSAGE,0,0);

}

void CSetLock::OnButton4() 
{
	UpdateData();

	unsigned long LockData = 0;
	long x,y2,y1;  
    CString str;

	if (isChecked)
	{
		CDlgUTHLP dlg;
		dlg.strFileName = ".//hlp//counter.txt";
		dlg.DoModal();
		return;
	}

	char randdata[20],fromLock[50],fromPc[20],LockAndPc[100]=" ";
	if (((CButton *)GetDlgItem(IDC_CHECK1))->GetCheck())
	{
		Counter((LPTSTR)(LPCTSTR)m_strPwd,m_nSerial,m_mini,1, &LockData);
	}else
	{
		Counter((LPTSTR)(LPCTSTR)m_strPwd,m_nSerial,m_mini,0, &LockData);
	}

	srand(clock());
	x=rand() * 65535 + rand() * 32761 + rand() * 256 + rand() * 128; 
	_ultoa(x,randdata,16);

	Lock32_Function(x, &y1, m_nSerial);
	_ultoa(y1,fromLock,16);

	y2 = ShieldPC(x,(unsigned short)m_nkey1,(unsigned short)m_nkey2,(unsigned short)m_nkey3,(unsigned short)m_nkey4);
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

	if (((CButton *)GetDlgItem(IDC_RADIO4))->GetCheck() ||((CButton *)GetDlgItem(IDC_RADIO5))->GetCheck() )
	{
		str.Format("随机数：%ld\r\nLock32_Function：%ld\r\nshieldPC：%ld\r\n%s",x,y1,y2,fromLock);
	    m_strDisplay="测试限时\\限次\r\n"+str+"\r\n\r\n";
	}
	else if (((CButton *)GetDlgItem(IDC_RADIO6))->GetCheck())
	{
		str.Format("随机数：%ld\r\nLock32_Function：%ld\r\nshieldPC：%ld\r\n%s",x,y1,y2,fromLock);
		m_strDisplay="测试最终期限\r\n"+str+"\r\n\r\n";
	}
	else
	{
		m_strDisplay = "没选择测试项！\r\n请选择限时 限次或最终期限";
	}

	UpdateData(FALSE);

	CWnd *p=this->GetSafeOwner();
	p->SendMessage(WM_MY_MESSAGE,0,0);

}



int CSetLock::getRadio(void)
{
	int m_nCounter;
	int id = GetCheckedRadioButton(IDC_RADIO4,IDC_RADIO6);
	if(id == IDC_RADIO4)
		m_nCounter = LIMIT_TYPE_LENGTH;
	else if(id == IDC_RADIO5)
		m_nCounter = LIMIT_TYPE_COUNT;
	else if(id == IDC_RADIO6)
		m_nCounter = LIMIT_TYPE_QUANTUM;
	else
		m_nCounter = -1;

	return m_nCounter;
}

