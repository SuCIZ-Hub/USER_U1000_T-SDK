// CheckError1.h: interface for the CCheckError class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_CHECKERROR1_H__1DC96744_3C7B_49F1_BE22_B0BB00DBD1DF__INCLUDED_)
#define AFX_CHECKERROR1_H__1DC96744_3C7B_49F1_BE22_B0BB00DBD1DF__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CCheckError  
{
public:
	CString Checkerror(int ErrorCode);
	CCheckError();
	virtual ~CCheckError();

};

#endif // !defined(AFX_CHECKERROR1_H__1DC96744_3C7B_49F1_BE22_B0BB00DBD1DF__INCLUDED_)
