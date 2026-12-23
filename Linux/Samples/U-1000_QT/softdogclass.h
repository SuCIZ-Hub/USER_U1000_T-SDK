#ifndef SOFTDOGCLASS_H
#define SOFTDOGCLASS_H
#include <QLibrary>



//typedef  long (_stdcall *MyPrototype1)(unsigned long _uSerial);
//typedef  long (_stdcall *MyPrototype2)(long _nRandom,long *_puRet,unsigned long _uSerial);
//typedef  long (_stdcall *MyPrototype3)(unsigned long _uSerial);


typedef  long (*MyPrototype1)(unsigned long _uSerial);
typedef  long (*MyPrototype2)(long _nRandom,long *_puRet,unsigned long _uSerial);
typedef  long (*MyPrototype3)(unsigned long _uSerial);

class SoftDogClass
{
public:
    SoftDogClass();
    QLibrary myLib;
   
    bool CheckDog();
    long ShieldPC( long nRandom, unsigned short key1, unsigned short key2, unsigned short key3, unsigned short key4 );
    int getErorrCode();
    int runTerminateLock();

private:
    int ErorrCode;
};

#endif // SOFTDOGCLASS_H
