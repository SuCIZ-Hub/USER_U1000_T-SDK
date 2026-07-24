// cdllt_new.h : main header file for the CDLLT_NEW application
//

#if !defined(AFX_CDLLT_NEW_H__43D66C89_FFED_4E07_9B7E_7707C6D9A7A8__INCLUDED_)
#define AFX_CDLLT_NEW_H__43D66C89_FFED_4E07_9B7E_7707C6D9A7A8__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"		// main symbols
#include "../inc/Lock.h"
/////////////////////////////////////////////////////////////////////////////
// CCdllt_newApp:
// See cdllt_new.cpp for the implementation of this class
//

class CCdllt_newApp : public CWinApp
{
public:
	CCdllt_newApp();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCdllt_newApp)
	public:
	virtual BOOL InitInstance();
	//}}AFX_VIRTUAL

// Implementation

	//{{AFX_MSG(CCdllt_newApp)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CDLLT_NEW_H__43D66C89_FFED_4E07_9B7E_7707C6D9A7A8__INCLUDED_)
