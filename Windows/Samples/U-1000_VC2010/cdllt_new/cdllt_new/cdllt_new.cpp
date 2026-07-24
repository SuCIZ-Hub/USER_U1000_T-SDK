// cdllt_new.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"
#include "cdllt_new.h"
#include "cdllt_newDlg.h"
#ifndef WIN64
 #include "../inc/SkinPPWTL.h"
#endif
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CCdllt_newApp

BEGIN_MESSAGE_MAP(CCdllt_newApp, CWinApp)
	//{{AFX_MSG_MAP(CCdllt_newApp)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG
	ON_COMMAND(ID_HELP, CWinApp::OnHelp)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCdllt_newApp construction

CCdllt_newApp::CCdllt_newApp()
{
	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
}

/////////////////////////////////////////////////////////////////////////////
// The one and only CCdllt_newApp object

CCdllt_newApp theApp;
int isChecked;
/////////////////////////////////////////////////////////////////////////////
// CCdllt_newApp initialization

BOOL CCdllt_newApp::InitInstance()
{
	AfxEnableControlContainer();
#ifndef WIN64
	skinppLoadSkin(_T("AlphaOS.ssk"));
#endif
	// Standard initialization
	// If you are not using these features and wish to reduce the size
	//  of your final executable, you should remove from the following
	//  the specific initialization routines you do not need.


	CCdllt_newDlg dlg;
	m_pMainWnd = &dlg;
	int nResponse = dlg.DoModal();
	if (nResponse == IDOK)
	{
		// TODO: Place code here to handle when the dialog is
		//  dismissed with OK
	}
	else if (nResponse == IDCANCEL)
	{
		// TODO: Place code here to handle when the dialog is
		//  dismissed with Cancel
	}

	// Since the dialog has been closed, return FALSE so that we exit the
	//  application, rather than start the application's message pump.
	return FALSE;
}
