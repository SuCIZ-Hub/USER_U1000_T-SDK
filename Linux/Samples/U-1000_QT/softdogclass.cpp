#include "softdogclass.h"
#include <QtDebug>
#include<time.h>
#include <QThread>
#include <QMessageBox>

//通用错误
#define LYF_ERR_GNL_SUCCESS				0x20000000			// 成功
#define	LYF_ERR_GNL_UNKNOW				0x20000001			// 未知错误
#define LYF_ERR_GNL_PARAM				0x20000002			// 参数不正确
#define LYF_ERR_GNL_PSD					0x20000004			// 密码错误
#define LYF_ERR_GNL_CET_THREAD			0x20000005			// 创建线程失败
#define LYF_ERR_GNL_INV_HANDLE			0x20000006			// 无效的句柄
#define LYF_ERR_GNL__TIME				0x20000007			// 时间转换出错
#define LYF_ERR_GNL_NOINIT				0x20000008			// 未初始化
#define LYF_ERR_GNL_HASHCOUNT			0x20000009			// HASH错误超次

///////////////////////////////////////////////////////////////////////////////
//加密锁错误
#define LYF_ERR_DOG_PSD_USR_PSD			0x20000103			// 用户密码或管理密码错误
#define LYF_ERR_DOG_USR_PSD				0x20000104			// 用户密码错误
#define LYF_ERR_DOG_LMT					0x20000105			// 期限密码错误
#define LYF_ERR_DOG_NODOG				0x20000106			// 找不到加密狗
#define LYF_ERR_DOG_PSD					0x20000107			// 管理密码错误
#define LYF_ERR_DOG_AXPSD				0x20000108			// 动态密码错误
#define LYF_ERR_DOG_HW					0x20000109			// 底层硬件操作失败
#define LYF_ERR_DOG_ADDR				0x2000010A			// 地址校验错误

///////////////////////////////////////////////////////////////////////////////
//时钟锁错误
#define LYF_ERR_8K_RESETTIME_ONCE_IN_ONE_DAY		0x20000201			// 每天只能重设一次时间
#define LYF_ERR_8K_RESETTIME_3MIN_ONE_DAY		0x20000202			// 每天允许最大时间误差为3分钟
#define LYF_ERR_8K_HW_SETTIME				0x20000203			// 设置时间出错
#define LYF_ERR_8K_HW_READTIME				0x20000204			// 读取时间出错
#define LYF_ERR_8K_HW_UNKNOW_LMT_TYPE			0x20000205			// 未知的计时计次类型

///////////////////////////////////////////////////////////////////////////////
#define LYF_BUFFER_TOO_SMALL				0x20000301			//GetSn中用到
                                                                                                                                                                  //根据自己使用的加密锁key值替换以下四个key值
#define SOFEDOG_KEY1		29530
#define SOFEDOG_KEY2		27539
#define SOFEDOG_KEY3		3515
#define SOFEDOG_KEY4		10169

#define  nullptr NULL
//////////////////////////////////////////////////////////////////////////////

MyPrototype1 InitiateLock1 = nullptr;
MyPrototype2 Lock32_Function1 = nullptr;
MyPrototype3 TerminateLock1 = nullptr;

SoftDogClass::SoftDogClass()
{
    myLib.setFileName("/home/xinyu/share/U-1000_QT/build-softDogTest-Desktop_Qt_5_10_0_GCC_64bit-Debug/libtdog.so");
    if (myLib.load())              //判断是否正确加载
    {
        ErorrCode = 0;
        InitiateLock1 = (MyPrototype1) myLib.resolve("InitiateLock");
        Lock32_Function1 = (MyPrototype2) myLib.resolve("Lock32_Function");
        TerminateLock1 = (MyPrototype3) myLib.resolve("TerminateLock");
    }
    else{

        qDebug() << "erron infos:"<<myLib.errorString();
        ErorrCode = 1;
        QMessageBox::information(nullptr, "Tpis", "Cannot load cdll8.dll", QMessageBox::Yes);
    }

    if (!InitiateLock1){
        QMessageBox::information(nullptr, "Tpis", "Cannot find InitiateLock", QMessageBox::Yes);
    }
    if (!Lock32_Function1){
        QMessageBox::information(nullptr, "Tpis", "Cannot find Lock32_Function", QMessageBox::Yes);
    }
    if (!TerminateLock1){
        QMessageBox::information(nullptr, "Tpis", "Cannot find TerminateLock", QMessageBox::Yes);
     }
}

bool SoftDogClass::CheckDog()
{
    if (!InitiateLock1){
        ErorrCode = 2;
        return false;
    }
    if (!Lock32_Function1){
        ErorrCode = 3;
        return false;
    }
    if (!TerminateLock1){
        ErorrCode = 4;
        return false;
     }

    if (!InitiateLock1(0)){
        QMessageBox::information(nullptr, "Tpis", "Run InitiateLock(0) Function Error", QMessageBox::Yes);
        return false;
    }
    long	uiRet = 0,x= 0, lock = 0, shield = 0;//
    qsrand(clock());
    //qsrand(system_clock::now());
    x = qrand() * 65535 + qrand() * 32761 + qrand() * 256 + qrand() * 128;//产生随机数
    uiRet = Lock32_Function1(x, &lock, 0);
    shield = ShieldPC(x, SOFEDOG_KEY1, SOFEDOG_KEY2, SOFEDOG_KEY3, SOFEDOG_KEY4);
   // TerminateLock1(0);
    if (lock == shield)
    {
        return true;
    }
    else
    {
        return false;
    }
	
    return true;
}

long SoftDogClass::ShieldPC(long nRandom, unsigned short key1, unsigned short key2, unsigned short key3, unsigned short key4)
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

}

int SoftDogClass::getErorrCode()
{
    return ErorrCode;
}

int SoftDogClass::runTerminateLock()
{
    TerminateLock1(0);
    return 1;
}
