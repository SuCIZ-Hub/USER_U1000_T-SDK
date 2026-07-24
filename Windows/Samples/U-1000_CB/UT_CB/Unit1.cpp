//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "Unit1.h"
#include "time.h"
#include <stdlib.h> 　　
#include <stdio.h>
#include "Unit2.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
#include "Lock.h"
#pragma comment(lib,"cdll8.lib ") 

TForm1 *Form1;
//---------------------------------------------------------------------------
__fastcall TForm1::TForm1(TComponent* Owner)
        : TForm(Owner)
{
}
//---------------------------------------------------------------------------

void __fastcall TForm1::ButtonGetSNClick(TObject *Sender)
{
        unsigned long SerialNumber,Serial,Mini;
        int ret,functioncode;
        char* password;
        AnsiString strPsd;

        if(CheckBox1->Checked)
        {
                strFileName = "..\\hlp\\setlock8.txt";
                Form2 = new TForm2(Application);//动态创建Form2
                Form2->ShowModal();
                return;
        }
        
        InitData();
        SerialNumber = 0;
        functioncode = 8;

        strPsd   = Edit_Psd->Text.c_str();
        password = strPsd.c_str();
        Serial   = Edit_SN->Text.ToInt();
        Mini     = Edit_Mini->Text.ToInt();

        ret = InitiateLock(SerialNumber);//初始化加密锁
        if(0 == ret)
        {
                AnsiString strRet;
                ret = LYFGetLastErr();
                strRet = IntToHex(ret,2);
                Memo_Out->Text = "初始化加密锁失败，错误码：0x"+strRet;
                return;
        }
        functioncode=8;
        ret = SetLock(functioncode, &SerialNumber, 0, "",password , Serial, Mini);//获取加密锁序列号
        if(0 == ret)
        {
                AnsiString strRet;
                ret = LYFGetLastErr();
                strRet = IntToHex(ret,2);
                Memo_Out->Text = "读取序列号失败，错误码：0x"+strRet;
        }
        else
        {       AnsiString strSn;
                strSn = String(SerialNumber);
                Memo_Out->Text = "获取加密锁序列号："+strSn;
        }
}
//---------------------------------------------------------------------------



void __fastcall TForm1::ButtonTestClick(TObject *Sender)
{
        long randnum,randLock32,randShield,Serial;
        int key1,key2,key3,key4,index;
        int ret = 0;
        AnsiString str;
        Serial = 0;

        if(CheckBox1->Checked)
        {
                strFileName = "..\\hlp\\test.txt";
                Form2 = new TForm2(Application);//动态创建Form2
                Form2->ShowModal();
                return;
        }

        InitData();
        //产生随机数
        key1 = StrToInt(Edit_key1->Text);
        key2 = StrToInt(Edit_key2->Text);
        key3 = StrToInt(Edit_key3->Text);
        key4 = StrToInt(Edit_key4->Text);
        Randomize;

        randnum =1073741824 * rand()+107374182 * rand();
        str = "随机数："+IntToStr(randnum);
        Edit_Rand->Text = IntToStr(randnum);
        Serial = Edit_SN->Text.ToInt();

        //加密锁内部函数
        /*ret = InitiateLock(Serial); //初始化加密锁
        if(0 == ret)
        {
                AnsiString strRet;
                ret = LYFGetLastErr();
                strRet = IntToHex(ret,2);
                Memo_Out->Text = "错误码：0x"+strRet;
                return;
        }*/
        ret = Lock32_Function(randnum,&randLock32,Serial);
        if(0 == ret)
        {
                AnsiString strRet;
                ret = LYFGetLastErr();
                strRet = IntToHex(ret,2);
                Memo_Out->Text = "错误码：0x"+strRet;
                return;
        }
        str = "Lock32_Function："+IntToStr(randLock32);
        Edit_Lock32->Text = IntToStr(randLock32);

        //程序函数
        randShield = ShieldPC(randnum,key1,key2,key3,key4);
        str = "shieldpc:"+ IntToStr(randShield);
        Edit_ShieldPc->Text = IntToStr(randShield);

        if (randLock32 == randShield )
        {
                str = "加密锁校验正确！";
                Memo_Out->Text = "测试加密狗\r\n随机数：" + IntToStr(randnum) + "\r\nshieldPC：" + IntToStr(randShield)+ "\r\nLock32_Function：" + IntToStr(randLock32)+ "\r\n加密锁正常";
        }
        else
        {
                str = "Key值错误或加密锁不存在！";
                Memo_Out->Text = str;
        }
        Edit_Ret->Text = str;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button_WriteNClick(TObject *Sender)
{
        unsigned long addr,data;

        if(CheckBox1->Checked)
        {
                strFileName = "..\\hlp\\writenum.txt";
                Form2 = new TForm2(Application);//动态创建Form2
                Form2->ShowModal();
                return;
        }

        InitData();
	addr     = Edit_Addr->Text.ToInt();
	data     = Edit_Num->Text.ToInt();

	ret = WriteLock(addr, &data, password, Serial, Mini);
	if (ret)
	{
		 Memo_Out->Text = "写入地址：" + IntToStr(addr) + "\r\n写入数据：" + IntToStr(data) + "\r\n返回结果：" + IntToHex(ret,1) + "\r\n写入成功";
	}
	else
	{        ret = LYFGetLastErr();
		 Memo_Out->Text = "写入失败\r\n错误码：0x" + IntToHex(ret,2);
	}
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button_WriteSClick(TObject *Sender)
{
        unsigned long addr;
        char* data;
        AnsiString strData;

        if(CheckBox1->Checked)
        {
                strFileName = "..\\hlp\\writestr.txt";
                Form2 = new TForm2(Application);//动态创建Form2
                Form2->ShowModal();
                return;
        }

        InitData();
	addr     = Edit_Addr->Text.ToInt();
	strData  = Edit_Str->Text.c_str();
        data     = strData.c_str();

	ret = WriteLock(addr, data, password, Serial, Mini);

        /*AnsiString writeStr;
        AnsiString readStr;
        char* writeData;
        char* readData;
        writeData = writeStr.c_str();

        writeStr = "a金盾硬件时钟加密锁延续了本系列产品的加密基本要素，高强度算法，AS加密技术、噪声干扰技术、无限码本等等，支持內嵌的加密方式、支持各种开发语言。";
        ret = WriteLockEx(addr,writeData,writeStr.Length(),password,Serial,Mini);
        if(!ret)
        {
                Memo_Out->Text = "写入失败";
        }
        ret = ReadLockEx(addr,readData,writeStr.Length(),password,Serial,Mini);
        if(!ret)
        {
                Memo_Out->Text = "读取失败";
        }*/

	if (ret)
	{
		 Memo_Out->Text = "写入地址：" + IntToStr(addr) + "\r\n写入数据：" + strData + "\r\n返回结果：" + IntToHex(ret,1) + "\r\n写入成功";
	}
	else
	{        ret = LYFGetLastErr();
		 Memo_Out->Text = "写入失败\r\n错误码：0x" + IntToHex(ret,2);
	}
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button_ReadNClick(TObject *Sender)
{
        unsigned long addr,data;
        AnsiString strData;

        if(CheckBox1->Checked)
        {
                strFileName = "..\\hlp\\readnum.txt";
                Form2 = new TForm2(Application);//动态创建Form2
                Form2->ShowModal();
                return;
        }

        InitData();
        addr     = Edit_Addr->Text.ToInt();

	ret = ReadLock(addr,&data,password,Serial,Mini);
	if (ret)
	{
		 Memo_Out->Text = "读取地址：" + IntToStr(addr) + "\r\n读取数据：" + data + "\r\n返回结果：" + IntToHex(ret,1) + "\r\n读取成功";
	}
	else
	{
		 ret = LYFGetLastErr();
		 Memo_Out->Text = "读取失败\r\n错误码：0x" + IntToHex(ret,2);
	}
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button_ReadSClick(TObject *Sender)
{
        unsigned long addr;
        char  data[9];
        AnsiString strData;

        if(CheckBox1->Checked)
        {
                strFileName = "..\\hlp\\readstr.txt";
                Form2 = new TForm2(Application);//动态创建Form2
                Form2->ShowModal();
                return;
        }

        InitData();
        addr     = Edit_Addr->Text.ToInt();

	ret = ReadLock(addr,(LPBYTE)data,password,Serial,Mini);
	if (ret)
	{
		 Memo_Out->Text = "读取地址：" + IntToStr(addr) + "\r\n读取数据：" + data + "\r\n返回结果：" + IntToHex(ret,1) + "\r\n读取成功";
	}
	else
	{
		 ret = LYFGetLastErr();
		 Memo_Out->Text = "读取失败\r\n错误码：0x" + IntToHex(ret,2);
	}
}
//---------------------------------------------------------------------------

void __fastcall TForm1::FormCreate(TObject *Sender)
{
        int ret = 0;
        InitData();
        ret = InitiateLock(0);
        DateTimePicker1->Date = Date();
        DateTimePicker2->DateTime = Time();
        if(!ret)
        {
                ret = LYFGetLastErr();
                Memo_Out->Text = "读取失败\r\n错误码：0x" + IntToHex(ret,2);
        }
        RadioButton2->Checked = True;
}
//---------------------------------------------------------------------------

int __fastcall TForm1::GetRadio(void)
{
	int m_nCounter;

	if(true == RadioButton1->Checked)
        {
		m_nCounter = LIMIT_TYPE_LENGTH;
        }
	else if(true ==RadioButton2->Checked)
        {
		m_nCounter = LIMIT_TYPE_COUNT;
        }
	else if(true ==RadioButton3->Checked)
        {
		m_nCounter = LIMIT_TYPE_QUANTUM;
        }
	else
		m_nCounter = -1;

	return m_nCounter;

}

void __fastcall TForm1::ButtonSetLockClick(TObject *Sender)
{
        unsigned long SerialNumber;
        int m_nCounter;
        time_t LimtTime_t, NowTime_t;
        timeLimit  = Edit_Limit->Text.ToInt();

        if(CheckBox1->Checked)
        {
                strFileName = "..\\hlp\\setlock123.txt";
                Form2 = new TForm2(Application);//动态创建Form2
                Form2->ShowModal();
                return;
        }

        InitData();
	m_nCounter = GetRadio();

	if (m_nCounter == LIMIT_TYPE_COUNT)
	{
		ret = SetLock(m_nCounter, &timeLimit, 0, termpsd, password, Serial, Mini);
	}
	else if(m_nCounter == LIMIT_TYPE_LENGTH)
	{
		ret = SetLock(m_nCounter, &timeLimit, 0, termpsd, password, Serial, Mini);
	}
	else if(m_nCounter == LIMIT_TYPE_QUANTUM)
	{

                unsigned short year,month,day,hour,minute,sec,mcr;

                DecodeDate(DateTimePicker1->Date,year,month,day);
                DecodeTime(DateTimePicker2->Time,hour,minute,sec,mcr);

                time_t rawtime;
                struct tm * target_time;

                time ( &rawtime );

                target_time = localtime ( &rawtime );
                target_time->tm_year = year - 1900;
                target_time->tm_mon  = month - 1;
                target_time->tm_mday = day;
                target_time->tm_hour = hour;
                target_time->tm_min  = minute;
                target_time->tm_sec  = sec;

                LimtTime_t = mktime(target_time);

		ret = ReadTime(&NowTime_t, password, Serial, Mini);
                if(ret)
                {
                        unsigned long tlimt = (unsigned long)LimtTime_t;
			unsigned long tNow = (unsigned long)NowTime_t;
			ret = SetLock(m_nCounter, (unsigned long *)&tNow, tlimt, termpsd, password, 0, 3);
                }
        }
        if (ret == FALSE)
        {
                ret = LYFGetLastErr();
                Memo_Out->Text = "期限设置错误，错误编码：0x" + IntToHex(ret,2);
        }
        else
        {
                if (m_nCounter == LIMIT_TYPE_COUNT)
                {
                        Memo_Out->Text = "设置期限\r\n全部期限密码已成功设置\r\n期限为"+IntToStr(timeLimit)+"次";
                }
                else if (m_nCounter == LIMIT_TYPE_QUANTUM)
                {
                        long t = LimtTime_t - NowTime_t;
                        //t = ((t/60 + 1)<0)?0:(t/60+1));
                        Memo_Out->Text = "设置期限\r\n全部期限密码已成功设置\r\n期限为"+ IntToStr(t)+"分钟";// 加1的原因是剩余小于60秒内算一分钟
                }
                else if (m_nCounter == LIMIT_TYPE_LENGTH)
                {
                        Memo_Out->Text = "设置期限\r\n全部期限密码已成功设置\r\n期限为"+IntToStr(timeLimit)+"分";
                }
        }
}
//---------------------------------------------------------------------------
void __fastcall TForm1::RadioButton3Click(TObject *Sender)
{
        RadioButton1->Checked = false;
        RadioButton2->Checked = false;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::RadioButton2Click(TObject *Sender)
{
        RadioButton1->Checked = false;
        RadioButton3->Checked = false;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::RadioButton1Click(TObject *Sender)
{
        RadioButton2->Checked = false;
        RadioButton3->Checked = false;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button2Click(TObject *Sender)
{
        unsigned long tmp,type;
        char tempchar[20] = {0};
        AnsiString tempStr;

        if(CheckBox1->Checked)
        {
                strFileName = "..\\hlp\\setlock0.txt";
                Form2 = new TForm2(Application);//动态创建Form2
                Form2->ShowModal();
                return;
        }

        if (!SetLock(6, &type, 0, "", password,Serial,Mini))//获取期限类型
	{
		ret = LYFGetLastErr();
                Memo_Out->Text = "错误编码：0x" + IntToHex(ret,2);
		return;
	}
        int m_nCounter = type;

	ret = SetLock(0, &tmp, 0, "", password, Serial, Mini);
        if(((long)tmp)==-1)
		itoa(tmp,tempchar,10);
	else
	        //_itoa(tmp, tempchar, 10);
	        ultoa(tmp,tempchar,10);
        if(ret)
	{

		if(m_nCounter == LIMIT_TYPE_LENGTH)
		{
			tempStr = "在本期限内剩余时间";
			tempStr += tempchar;
			tempStr += "分钟";
		}
		else if(m_nCounter == LIMIT_TYPE_COUNT)
		{
			tempStr = "在本期限内剩余次数为";
			tempStr += tempchar;
			tempStr += "次";
		}
		else if(m_nCounter == LIMIT_TYPE_QUANTUM)
		{
			tempStr = "在本期限内剩时间";
			tempStr += tempchar;
			tempStr += "分";
		}else
			tempStr="没有进行限时限次选择！";
	}
        else
	{
                ret = LYFGetLastErr();
		tempStr = " 错误编码：0x" + IntToStr(ret);
		tempStr = tempStr + tempchar;
	}
	Memo_Out->Text = "查询剩余\r\n" + tempStr+ "\r\n";
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button3Click(TObject *Sender)
{
        AnsiString tempStr;

        unsigned long tmp = 1;

        if(CheckBox1->Checked)
        {
                strFileName = "..\\hlp\\setlock4.txt";
                Form2 = new TForm2(Application);//动态创建Form2
                Form2->ShowModal();
                return;
        }
        unsigned long timess;
        timess=Edit3->Text.ToInt();

	ret = SetLock(4, &tmp, timess, termpsd, password, Serial, Mini);
	if(!ret)
	{
                ret = LYFGetLastErr();
		tempStr = " 错误编码：0x" + IntToHex(ret,2);;
	}
	else
	{
		tempStr="限制解除成功！";
	}

	Memo_Out->Text = "解除期限\r\n"+tempStr+"\r\n\r\n";
}
//---------------------------------------------------------------------------
void __fastcall TForm1::InitData(void)//初始化数值
{
        strPsd     = Edit_Psd->Text.c_str();
        password   = strPsd.c_str();//初始化密码
        strTermPsd = Edit_TermPsd->Text.c_str();
        termpsd    = strTermPsd.c_str();//初始化期限密码
        Serial     = Edit_SN->Text.ToInt();//初始化序列号
        Mini       = Edit_Mini->Text.ToInt();//初始化mini值
        timeLimit  = Edit_Limit->Text.ToInt();//设置的期限
}
void __fastcall TForm1::Button4Click(TObject *Sender)
{
        unsigned long LockData = 0;
        unsigned long type,tmp;
        long randnum,randLock32,randShield;
        int key1,key2,key3,key4,index;
        AnsiString str,tempStr;
        char tempchar[20] = {0};
        char fromLock[50] ;
       // char LockAndPc[100]=" ";
        if(CheckBox1->Checked)
        {
                strFileName = "..\\hlp\\counter.txt";
                Form2 = new TForm2(Application);//动态创建Form2
                Form2->ShowModal();
                return;
        }

        if (CheckBox4->Checked)
	{
		Counter(password,Serial,Mini,1, &LockData);
	}else
	{
		Counter(password,Serial,Mini,0, &LockData);
	}

        //产生随机数
        key1 = StrToInt(Edit_key1->Text);
        key2 = StrToInt(Edit_key2->Text);
        key3 = StrToInt(Edit_key3->Text);
        key4 = StrToInt(Edit_key4->Text);
        Randomize;

        randnum = 1073741824 * rand()+107374182 * rand();
        str = "随机数："+IntToStr(randnum);
        Serial = Edit_SN->Text.ToInt();

        //加密锁内部函数
        //ret = InitiateLock(Serial); 初始化加密锁
        ret = Lock32_Function(randnum,&randLock32,Serial);
        str = "Lock32_Function："+IntToStr(randLock32);

        //程序函数
        randShield = ShieldPC(randnum,key1,key2,key3,key4);
        str = "shieldpc:"+ IntToStr(randShield);

        if (randLock32 == randShield )
        {
                str = "加密锁校验正确！";
        }
        else
	{
                ret = LYFGetLastErr();
		Memo_Out->Text = "错误编码0x"+IntToHex(ret,2);
                return;
	}
        ret = SetLock(6, &type, 0, "", password,Serial,Mini);//获取期限类型
        ret = SetLock(0, &tmp, 0, "", password, Serial, Mini);
        if(((long)tmp)==-1)
		itoa(tmp,tempchar,10);
	else
	        //_itoa(tmp, tempchar, 10);
	        ultoa(tmp,tempchar,10);
        int m_nCounter = type;

        if(m_nCounter == LIMIT_TYPE_LENGTH)
        {
                tempStr = "在本期限内剩余时间";
                tempStr += tempchar;
                tempStr += "分钟";
        }
        else if(m_nCounter == LIMIT_TYPE_COUNT)
        {
                tempStr = "在本期限内剩余次数为";
                tempStr += tempchar;
                tempStr += "次";
        }
        else if(m_nCounter == LIMIT_TYPE_QUANTUM)
        {
                tempStr = "在本期限内剩时间";
                tempStr += tempchar;
                tempStr += "分";
        }else
                tempStr="没有进行限时限次选择！";
         Memo_Out->Text = "测试加密狗\r\n随机数：" + IntToStr(randnum) + "\r\nshieldPC：" + IntToStr(randShield)+ "\r\nLock32_Function：" + IntToStr(randLock32)+ "\r\n加密锁正常\r\n" + tempStr;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::ButtonModPassClick(TObject *Sender)
{
        int functionCode = 7;
	unsigned long tmp = 0;
        EditNewPass->Text.Trim();

        if(CheckBox1->Checked)
        {
                strFileName = "..\\hlp\\setlock7.txt";
                Form2 = new TForm2(Application);//动态创建Form2
                Form2->ShowModal();
                return;
        }

        if(EditNewPass->Text == "")
        {
                MessageBox(NULL,"新密码不能为空，请重新输入密码！","提示信息",MB_OK);
                return;
        }
        if(EditNewPass->Text != EditNewPassR->Text)
        {
                MessageBox(NULL,"新密码与确认新密码输入不一致，请重新输入！","提示信息",MB_OK);
		return ;
        }
        char* newpass;
	char* oldpass;
        AnsiString m_newpass,m_oldpass;

        m_oldpass = EditOldPass->Text.c_str();
        oldpass   = m_oldpass.c_str();
        m_newpass = EditNewPass->Text.c_str();
        newpass   = m_newpass.c_str();

        if (MessageBox(NULL,"重要提示：\n请牢记修改后的新密码，否则将无法使用密码相关功能。\n确定更改新密码？","确认信息",MB_YESNO|MB_ICONWARNING)==IDNO)
	{
		return ;
	}
        ret = SetLock(functionCode, &tmp, tmp, newpass, oldpass, Serial, Mini);
	if(ret)
	{
		Memo_Out->Text = "更改密码\r\n更改密码成功\r\n新密码为"+m_newpass;
	}
	else
	{
                ret = LYFGetLastErr();
		Memo_Out->Text = "更改密码错误，错误码：0x" + IntToHex(ret,2);
	}

}
//---------------------------------------------------------------------------

void __fastcall TForm1::ButtonReadTimeClick(TObject *Sender)
{
        time_t	tLockTime = 0;

        if(CheckBox1->Checked)
        {
                strFileName = "..\\hlp\\readtime.txt";
                Form2 = new TForm2(Application);//动态创建Form2
                Form2->ShowModal();
                return;
        }

        InitData();
        if (ReadTime(&tLockTime, password, Serial, Mini))
	{
                struct tm * tm_Read;
                tm_Read = localtime(&tLockTime);
                AnsiString strDate;
                strDate = IntToStr(tm_Read->tm_year+1900)+"年"+IntToStr(tm_Read->tm_mon+1)+"月"+IntToStr(tm_Read->tm_mday)+"日";
                strDate += IntToStr(tm_Read->tm_hour)+":"+IntToStr(tm_Read->tm_min)+":"+IntToStr(tm_Read->tm_sec);
                
                Edit_Time->Text = strDate;
                Memo_Out->Text = "读取时间成功";
	}
        else
        {
                ret = LYFGetLastErr();
                Memo_Out->Text = "时间读取错误，错误编码：0x"+IntToHex(ret,2);
        }
}
//---------------------------------------------------------------------------

void __fastcall TForm1::ButtonClearClick(TObject *Sender)
{
        Edit_Time->Text = "";
        Memo_Out->Text = "清空显示";
}
//---------------------------------------------------------------------------

void __fastcall TForm1::ButtonReSetTimeClick(TObject *Sender)
{
        if(CheckBox1->Checked)
        {
                strFileName = "..\\hlp\\resettime.txt";
                Form2 = new TForm2(Application);//动态创建Form2
                Form2->ShowModal();
                return;
        }

        InitData();
        
        if (ResetTime(password, Serial, Mini))
	{
		Edit_Time->Text = "加密狗时间重设成功！";
		Memo_Out->Text = "加密狗时间重设成功！";
	}
        else
        {
                ret = LYFGetLastErr();
                Memo_Out->Text = "设置错误，错误编码：0x"+IntToHex(ret,2);
        }
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button1Click(TObject *Sender)
{
        strFileName = "..\\hlp\\errinfo.txt";
        Form2 = new TForm2(Application);//动态创建Form2
        Form2->ShowModal();
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button5Click(TObject *Sender)
{
        unsigned long LedOn,LedTime;
        unsigned long ret = 0;
        AnsiString strPwd = NULL;

        if(CheckBox1->Checked)
        {
                strFileName = "..\\hlp\\setlockled.txt";
                Form2 = new TForm2(Application);//动态创建Form2
                Form2->ShowModal();
                return;
        }

        LedOn = Edit1->Text.ToInt();
        LedTime = Edit2->Text.ToInt();

        if(CheckBox2->Checked)
                ret = SetLedTime(LedOn,LedTime,1,password,Serial,Mini);
        else
                ret = SetLedTime(LedOn,LedTime,0,NULL,Serial,Mini);
        if(ret != 1)
                Memo_Out->Text = "设置Led失败";
        else
                Memo_Out->Text = "设置Led成功";

}
//---------------------------------------------------------------------------

