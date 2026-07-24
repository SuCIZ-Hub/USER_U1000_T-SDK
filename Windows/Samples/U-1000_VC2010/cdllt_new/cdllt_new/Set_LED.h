#pragma once


// CSet_LED 对话框

class CSet_LED : public CDialog
{
	DECLARE_DYNAMIC(CSet_LED)

public:
	CSet_LED(CWnd* pParent = NULL);   // 标准构造函数
	virtual ~CSet_LED();

// 对话框数据
	enum { IDD = IDD_DIALOG_LED };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	CString m_strDisplay;
	long m_nSerial;
	CString m_strPwd;
	long m_mini;
	int m_flag;
	afx_msg void OnBnClickedCheck1();
	afx_msg void OnBnClickedButton1();
	int Led_on;
	int Led_time;
};
