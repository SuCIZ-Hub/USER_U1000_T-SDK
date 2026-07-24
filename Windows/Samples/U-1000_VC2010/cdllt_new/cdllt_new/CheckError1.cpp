// CheckError1.cpp: implementation of the CCheckError class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "cdllt_new.h"
#include "CheckError1.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CCheckError::CCheckError()
{

}

CCheckError::~CCheckError()
{

}

CString CCheckError::Checkerror(int ErrorCode)
{
	CString str;
	switch(ErrorCode)
	{
	case 0:
		str="key值错误";
		break ;
	case 1:
		str="可能原因：次限1密码错误或解除次限1过期，请修改后重试！";
		break ;
	case 2:
		str="可能原因：次限2密码错误或解除次限2过期，请修改后重试！";
		break ;
	case 3: 
		str="可能原因：次限3密码错误或解除次限3过期，请修改后重试！";
		break ;
	case 4:
		str="可能原因：加密狗不存在，请检查加密狗是否与电脑正常连接！";
		break ;
	case 5:
		str="可能原因：未找到加密狗存储区，请检查加密狗类型后重试！";
		break ;
	case 6:
		str="可能原因：加密狗管理密码错误，请修正后重试！";
		break ;
	case 7:
		str="可能原因：操作地址超出范围，正常值（0-15），请检查输入地址是否越界！";
		break ;
	case 8:
		str="可能原因：没有设置次限！";
		break ;
	case 9:
		str="可能原因：加密狗底层写入失败，请稍后重试！";
		break ;
	case 10:
		str="可能原因：加密狗底层读取失败，请稍后重试！";
		break ;
	case 11:
		str="可能原因：加密狗管理密码错误，请修正后重试！";
		break ;
	default :
		break ;
		
	}
	if (ErrorCode>=1000)
	{
		str="可能原因：加密狗key值输入错误，请检查后重试！";
	}
   return str;
}
