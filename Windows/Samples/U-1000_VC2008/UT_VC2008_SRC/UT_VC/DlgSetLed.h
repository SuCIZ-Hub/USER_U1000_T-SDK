#pragma once


// CDlgSetLed dialog

class CDlgSetLed : public CDialog
{
	DECLARE_DYNAMIC(CDlgSetLed)

public:
	CDlgSetLed(CWnd* pParent = NULL);   // standard constructor
	virtual ~CDlgSetLed();

	CString m_strPass;
	long m_nSerial;
	long m_nMini;
	CString m_strDisplay;

// Dialog Data
	enum { IDD = IDD_DIALOG_SETLED };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	DWORD m_dwLedOn;
	DWORD m_dwLedTime;
	BOOL m_bFlag;
	afx_msg void OnBnClickedOk();
};
