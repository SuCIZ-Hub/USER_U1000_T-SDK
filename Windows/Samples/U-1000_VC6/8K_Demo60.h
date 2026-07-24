// 8K_Demo60.h : main header file for the 8K_DEMO60 application
//

#if !defined(AFX_8K_DEMO60_H__52C7E9B2_EB74_4446_85FD_A9A7AC20C5AC__INCLUDED_)
#define AFX_8K_DEMO60_H__52C7E9B2_EB74_4446_85FD_A9A7AC20C5AC__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"		// main symbols

/////////////////////////////////////////////////////////////////////////////
// CMy8K_Demo60App:
// See 8K_Demo60.cpp for the implementation of this class
//

class CMy8K_Demo60App : public CWinApp
{
public:
	CMy8K_Demo60App();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMy8K_Demo60App)
	public:
	virtual BOOL InitInstance();
	//}}AFX_VIRTUAL

// Implementation

	//{{AFX_MSG(CMy8K_Demo60App)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_8K_DEMO60_H__52C7E9B2_EB74_4446_85FD_A9A7AC20C5AC__INCLUDED_)
