#define In
#define Out 
#include <time.h>
#include "lyf_error.h"

typedef int                 BOOL;

#ifndef LIMIT_TYPE_COUNT
#define LIMIT_TYPE_COUNT				1			// 期限类型为计次
#endif
#ifndef LIMIT_TYPE_LENGTH
#define LIMIT_TYPE_LENGTH				2			// 期限类型时间长度
#endif
#ifndef LIMIT_TYPE_QUANTUM
#define LIMIT_TYPE_QUANTUM				3			// 期限类型为时间段
#endif

#ifdef __cplusplus
extern "C"{
#endif


///////////////////////////////////////////////////////////////////////////////
int SetLedTime(unsigned short usLedOn, unsigned short usLedTime, unsigned char flag, const char* password, unsigned long ulSerial, unsigned long ulMini);
int SetLimit(unsigned char *receiveBuf, const char *password, unsigned long function, unsigned long serial);


///////////////////////////////////////////////////////////////////////////////
int GetSn(unsigned long* pSn,unsigned long* pulCount);
/**
***功能说明
***		此函数用于获得机器上的加密锁的序列号，可在InitiateLock之前使用
***参数说明
***		pSn:指向获取序列号的unsigned long 数组
***		pulCount:pSn数组的大小
***		当 pSn == NULL时，如果函数成功，pulCount返回存放序列号时，pSn数组需要的大小
***		当 pSn != NULL时，如果函数失败，且返回LYF_BUFFER_TOO_SMALL，表示pSn过小，pulCount返回需要的数组大小
***				 如果函数成功，pSn获得机器上存在的加密锁序列号的数组
***返回值
***		返回值非0表示函数成功，否则函数失败，参考错误列表，LYFGetLastError()返回错误号

*/
int InitiateLock(unsigned long uSerial);
/*
*** 功能说明：
***		此函数是时钟锁的初始化函数，调用任何其他函数前请务必先调用此函数进行初始化工作。
***
*** 参数说明：
***		uSerial	：时钟锁的序列号，标示一个特定的时钟锁；如果为0，则表示连接到本机的第一个类似时钟锁的设备。
***
*** 返回值：
***		返回0
*/


///////////////////////////////////////////////////////////////////////////////
int TerminateLock(unsigned long uSerial);
/*
*** 功能说明：
***		此函数对是时钟锁不再使用时调用的终止函数，对结束加密锁使用进行必要的操作。
***		这个函数调用后，任何其他的函数将不能正常使用，除非再次调用InitiateLock()函数。
***
*** 参数说明：
***		uSerial	：时钟锁的序列号，标示一个特定的时钟锁；如果为0，则表示连接到本机的第一个类似时钟锁的设备。
***
*** 返回值：
***		返回0
*/


///////////////////////////////////////////////////////////////////////////////
static long ShieldPC(	In long uRandomNum,
				In unsigned short int uKey1,
				In unsigned short int uKey2,
				In unsigned short int uKey3,
				In unsigned short int uKey4);
/*
*** 功能说明：
***		此函数根据输入的参数返回一个无符号的32位整数。与Lock32_Function()
***		的返回值相比较，如果两个返回值相等则说明时钟锁能够正常工作。
***
*** 参数说明：
***		uRandomNum	：32位随机数。
***		uKey1		：16位的Key值，需要与加密锁的对应值相等 0-65535
***		uKey2		：16位的Key值，需要与加密锁的对应值相等 0-65535
***		uKey3		：16位的Key值，需要与加密锁的对应值相等 0-65535
***		uKey4		：16位的Key值，需要与加密锁的对应值相等 0-65535
***
*** 返回值：
***		该函数返回一个32位无符号整形值。
*/


//////////////////////////////////////////////////////////////////////////////
int Lock32_Function(In long uRandomNum, 
					Out long *puRet, 
					In unsigned long uSerial);
/*
*** 功能说明：此函数根据输入的参数，通过时钟锁的运算，返回一个无符号的32位整数。
*** 与ShieldPC()的返回值相比较，如果两个返回值相等则说明时钟锁能够正常工作。
***
*** 参数说明：
*** uRandomNum	：	随机数,32位无符号整数。
*** uSerial		：	时钟锁的序列号，标示一个特定的时钟锁；如果为0，则表示连接到本机的第一个类似时钟锁的设备。
*** 
*** 返回值：
*** 该函数返回一个32位无符号整形值。
*/


//////////////////////////////////////////////////////////////////////////////
int ReadTime(Out time_t *ptTime,
					 In char *pszPsd,
					 In unsigned long uSerial,
					 In unsigned long uMini);
/*
*** 功能说明：此函数取得时钟锁的当前时间。
***
*** 参数说明：
*** ptTime	：该参数以time_t的形式表示；其值是从UTC时间1970年1月1日00:00:00到当前时刻的秒数。
*** pszPsd	：管理密码或动态密码，当其值为动态密码时，uMini是与之对应的一个值。
*** uSerial	：时钟锁的序列号，标示一个特定的时钟锁；如果为0，则表示连接到本机的第一个类似时钟锁的设备。
*** uMini	：动态密码的Mini值，如果pszPsd是管理密码，该值可为任意值。
***
*** 返回值：
*** 该函数的返回值为0。
*/


//////////////////////////////////////////////////////////////////////////////
int ResetTime(In char* pszPsd,
					  In unsigned long uSerial,
					  In unsigned long uMini);
/*
*** 功能说明：此函数如果成功完成，将把时钟锁的当前时间设置为本机当前时间。只有动态密码才有权限重新设置时间。
***
*** 参数说明：
*** pszPsd	：动态密码，uMini是与之对应的一个值。
*** uSerial	：时钟锁的序列号，标示一个特定的时钟锁；如果为0，则表示连接到本机的第一个类似时钟锁的设备。
*** uMini	：动态密码的Mini值。
***
*** 返回值：
*** 该函数的返回值如果为0
*/


//////////////////////////////////////////////////////////////////////////////
int WriteLock(In unsigned long uAddr,
					  In void *Buffer,
					  In char *pszPsd,
					  In unsigned long uSerial,
					  In unsigned long uMini);
/*
*** 功能说明：向时钟锁的存储器中写入数据，该函数只写入从缓冲区指针指向地址开始的4字节数据。
***
*** 参数说明：
*** uAddr	：要写入的起始地址，必须为从1开始到
*** Buffer	：要写入的缓冲区指针。
*** pszPsd	：管理密码或动态密码，当其值为动态密码时，uMini是与之对应的一个值。
*** uSerial	：时钟锁的序列号，标示一个特定的时钟锁；如果为0，则表示连接到本机的第一个类似时钟锁的设备。
*** uMini	：动态密码的Mini值，如果pszPsd是管理密码，该值可为任意值。
***
*** 返回值：
*** 该函数的返回值如果为0。
*/


//////////////////////////////////////////////////////////////////////////////
int WriteLockEx(In unsigned long uAddr,
                                                In void *Buffer,
                                                In unsigned long iBufLen,
                                                In char *pszPsd,
                                                In unsigned long uSerial,
                                                In unsigned long uMini);
/*
*** 功能说明：向时钟锁的存储器中写入数据，该函数只写入从缓冲区指针指向地址开始的4字节数据。
***
*** 参数说明：
*** uAddr       ：要写入的起始地址，必须为从1开始到1792
*** Buffer      ：要写入的缓冲区指针。
*** iBufLen     ：写入缓冲去的长度。
*** pszPsd      ：管理密码或动态密码，当其值为动态密码时，uMini是与之对应的一个值。
*** uSerial     ：时钟锁的序列号，标示一个特定的时钟锁；如果为0，则表示连接到本机的第一个类似时钟锁的设备。
*** uMini       ：动态密码的Mini值，如果pszPsd是管理密码，该值可为任意值。
***
*** 返回值：
*** 该函数的返回值如果为非0则函数成功执行，如果为0，则参考错误号列表。LYFGetLastError()返回错误号。
*/

//////////////////////////////////////////////////////////////////////////////
int ReadLock(In unsigned long uAddr,
					 In void *pBuffer,
					 In char *pszPsd,
					 In unsigned long uSerial,
					 In unsigned long uMini);
/*
*** 功能说明：从时钟锁的存储器中读出数据，该函数读取从指定地址开始的4字节数据。
***
*** 参数说明：
*** uAddr	：要读取的起始地址，必须为从1开始到
*** Buffer	：要读取的缓冲区指针。
*** pszPsd	：管理密码或动态密码，当其值为动态密码时，uMini是与之对应的一个值。
*** uSerial	：时钟锁的序列号，标示一个特定的时钟锁；如果为0，则表示连接到本机的第一个类似时钟锁的设备。
*** uMini	：动态密码的Mini值，如果pszPsd是管理密码，该值可为任意值。
***
*** 返回值：
*** 该函数的返回值如果为0。
*/

//////////////////////////////////////////////////////////////////////////////
int ReadLockEx(In unsigned long uAddr,
                                         In void *pBuffer,
                                         In unsigned long iReadLen,
                                         In char *pszPsd,
                                         In unsigned long uSerial,
                                         In unsigned long uMini);
/*
*** 功能说明：从时钟锁的存储器中读出数据，该函数读取从指定地址开始的4字节数据。
***
*** 参数说明：
*** uAddr       ：要读取的起始地址，必须为从1开始到1792
*** Buffer      ：要读取的缓冲区指针。
*** iReadLen：读取的数据长度
*** pszPsd      ：管理密码或动态密码，当其值为动态密码时，uMini是与之对应的一个值。
*** uSerial     ：时钟锁的序列号，标示一个特定的时钟锁；如果为0，则表示连接到本机的第一个类似时钟锁的设备。
*** uMini       ：动态密码的Mini值，如果pszPsd是管理密码，该值可为任意值。
***
*** 返回值：
*** 该函数的返回值如果为非0则函数成功执行，如果为0，则参考错误号列表。LYFGetLastError()返回错误号。
*/

//////////////////////////////////////////////////////////////////////////////
int Counter(In char *pszPsd,
					In unsigned long uSerial,
					In unsigned long uMini,
					In unsigned long uSign,
					Out unsigned long *uCount);
/*
*** 功能说明：获取时钟锁还要多少次到期。
***
*** 参数说明：
*** pszPsd	：管理密码或动态密码，当其值为动态密码时，uMini是与之对应的一个值。
*** uSerial	：时钟锁的序列号，标示一个特定的时钟锁；如果为0，则表示连接到本机的第一个类似时钟锁的设备。
*** uMini	：动态密码的Mini值，如果pszPsd是管理密码，该值可为任意值。
*** uSign	：到期时是否弹出窗口提示，1为弹出，0为不弹。
***               linux下只忽略此参数，不弹出提示。
***	uCount	：出参，用来获取时钟锁还有多少次到期。
***
*** 返回值：
*** 该函数的返回值如果为0。
*/

//////////////////////////////////////////////////////////////////////////////
int SetLock(In unsigned long uFunction,
					In Out unsigned long *puParam,
					In unsigned long uParam,
					In char *pszParam,
					In char *pszPsd,
					In unsigned long uSerial,
					In unsigned long uMini);
/*
*** 功能说明：该函数的功能是设置时钟锁。
***
*** 参数说明：
*** uFun	：功能号
*** puParam	：与功能号对应的参数
*** uParam	：与功能号对应的32位整数
*** pszParam：与功能号对应的参数
*** pszPsd	：管理密码或动态密码，当其值为动态密码时，uMini是与之对应的一个值。
*** uSerial	：时钟锁的序列号，标示一个特定的时钟锁；如果为0，则表示连接到本机的第一个类似时钟锁的设备。
*** uMini	：动态密码的Mini值，如果pszPsd是管理密码，该值可为任意值。

***----------------------------------------------------------------------------
*** 功能号:uFunction = 0 时：函数返回时钟锁剩余的使用次数/时间
*** uFun	：= 0
*** puParam	：返回剩余次数/分钟
*** uParam	：忽略
*** pszParam：忽略
*** pszPsd	：管理密码或动态密码，当其值为动态密码时，uMini是与之对应的一个值。
*** uSerial	：时钟锁的序列号，标示一个特定的时钟锁；如果为0，则表示连接到本机的第一个类似时钟锁的设备。
*** uMini	：动态密码的Mini值；如果pszPsd是管理密码，该值忽略。
***----------------------------------------------------------------------------

***----------------------------------------------------------------------------
*** 功能号:uFunction = 1 时：设置时钟锁期限，类型为计次
*** uFun	：= 1
*** puParam	：要设置期限的次数
*** uParam	：忽略
*** pszParam：期限密码
*** pszPsd	：管理密码或动态密码，当其值为动态密码时，uMini是与之对应的一个值。
*** uSerial	：时钟锁的序列号，标示一个特定的时钟锁；如果为0，则表示连接到本机的第一个类似时钟锁的设备。
*** uMini	：动态密码的Mini值；如果pszPsd是管理密码，该值忽略。
***----------------------------------------------------------------------------

***----------------------------------------------------------------------------
*** 功能号:uFunction = 2 时：设置时钟锁期限，类型为计时类型，时钟锁可以有效使用时间为特定的分钟数
*** uFun	：= 2
*** puParam	：要设置期限的分钟数
*** uParam	：忽略
*** pszParam：期限密码
*** pszPsd	：管理密码或动态密码，当其值为动态密码时，uMini是与之对应的一个值。
*** uSerial	：时钟锁的序列号，标示一个特定的时钟锁；如果为0，则表示连接到本机的第一个类似时钟锁的设备。
*** uMini	：动态密码的Mini值；如果pszPsd是管理密码，该值忽略。
***----------------------------------------------------------------------------

***----------------------------------------------------------------------------
*** 功能号:uFunction = 3 时：设置时钟锁期限，类型为计时类型，时钟锁可以有效使用至固定的某个时间
*** uFun	：= 3
*** puParam	：要设置期限的起始时间
*** uParam	：要设置期限的结束时间
*** pszParam：期限密码
*** pszPsd	：管理密码或动态密码，当其值为动态密码时，uMini是与之对应的一个值。
*** uSerial	：时钟锁的序列号，标示一个特定的时钟锁；如果为0，则表示连接到本机的第一个类似时钟锁的设备。
*** uMini	：动态密码的Mini值；如果pszPsd是管理密码，该值忽略。
***----------------------------------------------------------------------------

***----------------------------------------------------------------------------
*** 功能号:uFunction = 4 时：永久解除时间限制，或重新重置时钟锁期限
*** uFun	：= 4
*** puParam	：忽略
*** uParam	：忽略
*** pszParam：期限密码。注，当期限密码正确传入时，将永久解除时间限制。如要重置时间限制，请忽略此参数。
*** pszPsd	：管理密码或动态密码，当其值为动态密码时，uMini是与之对应的一个值。
*** uSerial	：时钟锁的序列号，标示一个特定的时钟锁；如果为0，则表示连接到本机的第一个类似时钟锁的设备。
*** uMini	：动态密码的Mini值；如果pszPsd是管理密码，该值忽略。
***----------------------------------------------------------------------------

***----------------------------------------------------------------------------
*** 功能号:uFunction = 5 时：设置限制类型
*** uFun	：= 5
*** puParam	：指向的值为LIMIT_TYPE_COUNT表示计次。LIMIT_TYPE_LENGTH表示计时。LIMIT_TYPE_QUANTUM标示特定时间段。
*** uParam	：忽略
*** pszParam：忽略
*** pszPsd	：管理密码或动态密码，当其值为动态密码时，uMini是与之对应的一个值。
*** uSerial	：时钟锁的序列号，标示一个特定的时钟锁；如果为0，则表示连接到本机的第一个类似时钟锁的设备。
*** uMini	：动态密码的Mini值；如果pszPsd是管理密码，该值忽略。
***----------------------------------------------------------------------------

***----------------------------------------------------------------------------
*** 功能号:uFunction = 6 时：获取限制类型
*** uFun	：= 6
*** puParam	：返回时钟锁当前期限类型 与设置时的该值对应，如果不在这3个当中，标示时钟锁还未设置期限。
*** uParam	：忽略
*** pszParam：忽略
*** pszPsd	：管理密码或动态密码，当其值为动态密码时，uMini是与之对应的一个值。
*** uSerial	：时钟锁的序列号，标示一个特定的时钟锁；如果为0，则表示连接到本机的第一个类似时钟锁的设备。
*** uMini	：动态密码的Mini值；如果pszPsd是管理密码，该值忽略。
***----------------------------------------------------------------------------

***----------------------------------------------------------------------------
*** 功能号:uFunction = 7 时：设置管理密码
*** uFun	：= 7
*** puParam	：忽略
*** uParam	：忽略
*** pszParam：指向要设置的密码字符串的指针，密码长度最长为8个英文字母、数字、特殊符号、等字符。
*** pszPsd	：管理密码或动态密码，当其值为动态密码时，uMini是与之对应的一个值。
*** uSerial	：时钟锁的序列号，标示一个特定的时钟锁；如果为0，则表示连接到本机的第一个类似时钟锁的设备。
*** uMini	：动态密码的Mini值；如果pszPsd是管理密码，该值忽略。
***----------------------------------------------------------------------------

***----------------------------------------------------------------------------
*** 功能号:uFunction = 8 时：获取时钟锁的序列号
*** uFun	：= 8
*** puParam	：返回时钟锁的序列号
*** uParam	：忽略
*** pszParam：忽略
*** pszPsd	：管理密码或动态密码，当其值为动态密码时，uMini是与之对应的一个值。
*** uSerial	：时钟锁的序列号，标示一个特定的时钟锁；如果为0，则表示连接到本机的第一个类似时钟锁的设备。
*** uMini	：动态密码的Mini值；如果pszPsd是管理密码，该值忽略。
***----------------------------------------------------------------------------

*** 返回值：
*** 该函数的返回值如果为非0则函数成功执行，如果为0，则参考错误号列表。LYFGetLastError()返回错误号。

注意：调用此函数使用其不同功能时，忽略的参数不能传入0，NULL等值,其他任意值都可以。
*/
///////////////////////////////////////////////////////////////////////////////
unsigned long LYFGetLastErr();
/*
*** 功能说明：该函数的功能是返回当前线程最后一次错误的错误号，与windows的GetLastError()函数返回的值兼容
***                       函数返回的错误号可在错误列表中查找，如果不在错误表中，则在windows API的错误列表中查找。
***
*** 返回值：
*** 该函数的返回值是函数的错误号。
*/
///////////////////////////////////////////////////////////////////////////////


#ifndef _SHIELDPC_H
#define _SHIELDPC_H

/*
*** 功能说明：
***		此函数根据输入的参数返回一个无符号的32位整数。与Lock32_Function()
***		的返回值相比较，如果两个返回值相等则说明时钟锁能够正常工作。
***
*** 参数说明：
***		nRandom	：32位随机数。
***		key1		：16位的Key值，需要与加密锁的对应值相等 0-65535
***		key2		：16位的Key值，需要与加密锁的对应值相等 0-65535
***		key3		：16位的Key值，需要与加密锁的对应值相等 0-65535
***		key4		：16位的Key值，需要与加密锁的对应值相等 0-65535
***
*** 返回值：
***		该函数返回一个32位无符号整形值。
*/
static long ShieldPC( long nRandom, unsigned short key1, unsigned short key2, unsigned short key3, unsigned short key4 )
{
	long ReTurnData;

	unsigned short int y,y1,y2,x1,x2,y11,y22;
	unsigned short int outdata1,outdata2;
	//outdata2 = //保存X的高16位
	outdata2 = (unsigned short int)((nRandom & 0xffff0000) >> 16);
	outdata1 = (unsigned short int)(0xffff & nRandom); //保存X的低16位
	x1=outdata1;
	x2=outdata2;
	y1 = (unsigned short int)(x1 ^ key2);
	y11 = (unsigned short int)(x2 ^ key1);

	y1 = y1 + y11;
	if (y1 > 32767)
		y1 = y1 - 32767;

	y1 = (unsigned short int)(y1 ^ 16) ;
	if (y1 > 32767)
		y1 = y1 - 32767;

	y1 = (unsigned short int)(y1 % key4);
	y = (unsigned short int)(y1 ^ key3);
	if (y > 50000)
		y = y - 50000-1;

	y11 = x1 + key1;
	if (y11 > 32767)
		y11 = y11 - 32767;

	y22 = (unsigned short int)(y11 % key3);
	y11 = (unsigned short int)(key4 ^ x2);
	y2 = y22 ^ y11;

	if (y2 > 50000)
		y2 = y2 - 50000-1;
	y = y ^ y2;

	ReTurnData = y2;

	ReTurnData = ReTurnData << 16; //返回的数据为y2和y拼成的长整型数据
	ReTurnData = ReTurnData ^ y;
	return(ReTurnData);
};

#ifndef _TK_DATA_BLOB
#define _TK_DATA_BLOB
	typedef struct _DATA_BLOB {
		ULONG   cbData;
		BYTE    *pbData;
	} TK_DATA_BLOB,*PTK_DATA_BLOB,
		TK_PIN_BLOB, *PTK_PIN_BLOB,
		TK_KEY_BLOB, *PTK_KEY_BLOB,
		TK_CIPHER_BLOB,*PTK_CIPHER_BLOB,
		TK_PLAIN_BLOB,*PTK_PLAIN_BLOB,
		TK_PUBLIC_BLOB,*PTK_PUBLIC_BLOB;
#endif


BOOL  UdogGetRandom(BYTE* pbRandBuf, int nLen,const char* password,ULONG ulSn,ULONG uMini);
BOOL  UdogTea_Arithmetic(BYTE* pPlaintext,BYTE * pCryptotext,BYTE * pbKey,BYTE dwPlaintextLen,BYTE Type, const char* password,ULONG ulSn,ULONG uMini);
BOOL  UdogDES_Arithmetic(BYTE* pPlaintext,BYTE * pCryptotext,BYTE * pbKey,BYTE * pbIV,BYTE dwPlaintextLen,BYTE Type, const char* password,ULONG ulSn,ULONG uMini);
BOOL  UdogSM1_Arithmetic(BYTE* pPlaintext,BYTE * pCryptotext,BYTE * pbKey,BYTE * pbIV,BYTE dwPlaintextLen,BYTE Type, const char* password,ULONG ulSn,ULONG uMini);
BOOL  UdogSSF33_Arithmetic(BYTE* pPlaintext,BYTE * pCryptotext,BYTE * pbKey,BYTE * pbIV,BYTE dwPlaintextLen,BYTE Type, const char* password,ULONG ulSn,ULONG uMini);
BOOL  UdogSM4_Arithmetic(BYTE* pPlaintext,BYTE * pCryptotext,BYTE * pbKey,BYTE * pbIV,BYTE dwPlaintextLen,BYTE Type, const char* password,ULONG ulSn,ULONG uMini);	
BOOL  UdogRSAGenerateKey(BYTE Type,PTK_PUBLIC_BLOB pPublicBlob,const char* password,ULONG ulSn,ULONG uMini);
BOOL  UdogRSAEncrypt(BYTE Type,PTK_PLAIN_BLOB pPlainBlob,PTK_CIPHER_BLOB pCipherBlob,const char* password,ULONG ulSn,ULONG uMini);
BOOL  UdogRSADecrypt(BYTE Type,PTK_CIPHER_BLOB pCipherBlob,PTK_PLAIN_BLOB pPlainBlob,const char* password,ULONG ulSn,ULONG uMini);
BOOL  UdogRSASign(BYTE Type,PTK_PLAIN_BLOB pSignBlob,PTK_CIPHER_BLOB pCipherBlob,const char* password,ULONG ulSn,ULONG uMini);
BOOL  UdogRSAVerify(BYTE Type,PTK_CIPHER_BLOB pVerifyBlob,PTK_CIPHER_BLOB pPlainBlob,const char* password,ULONG ulSn,ULONG uMini);
BOOL  UdogRSAImportParam(BYTE dwImportMode,PTK_DATA_BLOB pImportData,const char* password,ULONG ulSn,ULONG uMini);
BOOL  UdogRSAExportN(BYTE dwExportMode,PTK_PUBLIC_BLOB	pPublicBlob,const char* password,ULONG ulSn,ULONG uMini);
BOOL  UdogSM2GenerateKey(PTK_PUBLIC_BLOB pPublicBlob,const char* password,ULONG ulSn,ULONG uMini);
BOOL  UdogSM2Encrypt(PTK_PLAIN_BLOB pPlainBlob,PTK_CIPHER_BLOB pCipherBlob,const char* password,ULONG ulSn,ULONG uMini);
BOOL  UdogSM2Decrypt(PTK_CIPHER_BLOB pCipherBlob,PTK_PLAIN_BLOB pPlainBlob,const char* password,ULONG ulSn,ULONG uMini);
BOOL  UdogSM2Sign(PTK_PLAIN_BLOB pSignBlob,PTK_CIPHER_BLOB pCipherBlob,const char* password,ULONG ulSn,ULONG uMini);
BOOL  UdogSM2Verify(PTK_PLAIN_BLOB pSignBlob,PTK_CIPHER_BLOB pCipherBlob,const char* password,ULONG ulSn,ULONG uMini);
BOOL  UdogSM2ImportKey(BYTE dwImportMode,PTK_DATA_BLOB pImportData,const char* password,ULONG ulSn,ULONG uMini);
BOOL  UdogSM2ExportKey(BYTE dwExportMode,PTK_PUBLIC_BLOB pPublicBlob,const char* password,ULONG ulSn,ULONG uMini);
BOOL  UdogSM3HashData(PTK_DATA_BLOB pHashData,PTK_DATA_BLOB pHashResultBlob,const char* password,ULONG ulSn,ULONG uMini);
BOOL  UdogManageKey(BYTE bKeyMode,BYTE * pKeyData,BYTE * pbIV,const char* password,ULONG ulSn,ULONG uMini);
#ifdef __cplusplus
}
#endif

#endif
