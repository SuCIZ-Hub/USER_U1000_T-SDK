#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdint.h>
#include "string.h"
#include "lock.h"
#include "lyf_error.h"

void Getm_nSerial(void);
void Initialdog(void);
void Terminatedog(void);
void Testdog(void);
void Setlock(void);
void getResiduals(void);
void setLimit(void);
void cancelLimit(void);
void testLimit(void);
void WriteRead(void);
void ModPass(void);
void TestTime(void);
void SetPsd(void);
void SetLed(void);
void TestSetLimit(void);

int getsn0(void);
void getsn1(void);
char pwd[10]={0};
char m_strPsd[60]="abcdefgh";
char termpwd[8]={0};
unsigned long ucount = 0;
unsigned long m_nSerial = 0;
unsigned long int m_mini = 3;
unsigned short int key1 =12345;
unsigned short int key2 =12345;
unsigned short int key3 =12345;
unsigned short int key4 =12345;
char s[128];
int ret=0;
const int g_addr_end = 1279;
const int g_addr_begin = 1;

int main(){
	int i=0;
	unsigned long pUret;
	printf("SN:\n"	);
	if (getsn0())
	{
		 return 0;
	}
	while(1)
	{
		printf("***********************\n");
		printf("初始化狗：0\n");
		printf("设置密码：1\n");
		printf("获得序列号:2\n");
		printf("测试加密狗:3\n");
		printf("测试读写:4\n");
		printf("设置期限:5\n");
		printf("修改密码:6\n");
		printf("测试时间:7\n");
		printf("设置LED:8\n");
		printf("结束使用狗:9\n");
		printf("SetLimit read/write:10\n");
		printf("退出:q\n");
		printf("***********************\n");
		memset(s,0,128);
		scanf("%s",s);
		if(strcmp(s,"0")==0)
		{
			Initialdog();
		}
		else if(strcmp(s,"1")==0)
		{
			SetPsd();  // 基本不用测试
		}
		else if(strcmp(s,"2")==0)
		{
//			Getm_nSerial();
                      getsn0();
		}
		else if(strcmp(s,"3")==0)
		{
			Testdog();
		}
		else if(strcmp(s,"4")==0)
		{
			WriteRead();
		}
		else if(strcmp(s,"5")==0)
		{
			Setlock();
		}
		else if(strcmp(s,"6")==0)
		{
			ModPass();
		}
		else if(strcmp(s,"7")==0)
		{
			TestTime();
		}
		else if(strcmp(s,"8")==0)
		{
			SetLed();
		}
		else if(strcmp(s,"9")==0)
		{
			Terminatedog();  
		}
		else if(strcmp(s,"10")==0)
		{
			TestSetLimit();
		}
		else if(strcmp(s,"q")==0)
		{
			break; 
		}else{
			;
		}
	}
}

void TestSetLimit(void)
{
	char option[8] = {0};
	unsigned char receiveBuf[28] = {0};
	printf("查询/设置：1=查询限时限次, 2=设置限时限次, q=返回: ");
	if (scanf("%7s", option) != 1 || strcmp(option, "q") == 0) return;

	if (strcmp(option, "1") == 0) {
		int result = SetLimit(receiveBuf, "", 2, m_nSerial);
		printf("查询结果=%d", result);
		if (result) {
			uint32_t minutes = 0;
			uint32_t count = 0;
			memcpy(&minutes, receiveBuf, sizeof(minutes));
			memcpy(&count, receiveBuf + 4, sizeof(count));
			printf("\nExpiry: ");
			if (minutes == UINT32_MAX) {
				printf("无限时 time\n");
			} else if (minutes == 0) {
				printf("时间到期\n");
			} else {
				uint64_t seconds = (uint64_t)minutes * 60;
				time_t expiry = (time_t)seconds;
				struct tm *local = (uint64_t)expiry == seconds ? localtime(&expiry) : NULL;
				char date[32] = {0};
				if (local != NULL && strftime(date, sizeof(date), "%Y-%m-%d %H:%M:%S", local) != 0)
					printf("%s (有效时长, raw=%u minutes)\n", date, minutes);
				else
					printf("cannot convert (raw=%u minutes)\n", minutes);
			}
			if (count == UINT32_MAX)
				printf("限次: 无限次\n");
			else
				printf("剩余次数: %u\n", count);
		} else {
			printf(" error=0x%08lx", LYFGetLastErr());
		}
		printf("\n");
	} else if (strcmp(option, "2") == 0) {
		char password[33] = {0};
		printf("输入动态密码：");
		if (scanf("%32s", password) != 1) return;
		if (strlen(password) != 32) {
			printf("Invalid length; no write performed.\n");
			return;
		}
		for (size_t i = 0; i < 32; ++i) {
			if (!isxdigit((unsigned char)password[i])) {
				printf("Invalid hex input; no write performed.\n");
				return;
			}
		}
		int result = SetLimit(NULL, password, 1, m_nSerial);
		if (result)
			printf("设置成功\n");
		else
			printf("设置失败, error=0x%08lx\n", LYFGetLastErr());
	} else {
		printf("选项错误.\n");
	}
}

int getsn0(void)
{
	unsigned long ulCount = 10;
	unsigned long* pSn = NULL;
	
	int nRet = 0;
/*
	nRet = GetSn(NULL,&ulCount); // nRet == 0 时失败  ulcount个数 第一遍获取ulcount的个数
	if( 0 == nRet )
	{
		printf("GetSn error: 0x%08lx\n", LYFGetLastErr());
		return 1;
	}
*/
	// printf("ulCount = %d \n", ulCount);
	
	pSn = (unsigned long*)calloc(ulCount, sizeof(unsigned long));
	if (pSn == NULL) return 1;
	
	nRet = GetSn(pSn,&ulCount);
	if ( 0 == nRet )	// nRet == 0时失败
	{
		printf("GetSn error: 0x%08lx\n", LYFGetLastErr());
		if(pSn )
		{
			free(pSn);
			pSn = NULL;
		}
		return 1;
	}
	int i = 0;	
	for( i = 0; i < ulCount; i++ )
	{
		printf("sn[%d] = %lu\n", i, pSn[i]);
	}
	if (ulCount > 0)
	{
		m_nSerial = pSn[0];
		printf("use sn = %lu\n", m_nSerial);
	}
	
end:
	if(pSn)
	{
		free(pSn);
		pSn = NULL;
	}

	return 0;
}

void SetLed(void)
{
		while(1){
			printf("******测试加密狗******\n");
			printf("SetLed：1\n");
			printf("返回：q\n"); 
			printf("退出：exit\n");
			printf("******测试加密狗******\n");
			memset(s,0,128);
			scanf("%s",s);
			
			if(strcmp(s, "1")==0)
			{
				printf("输入LedOn:\n");
				unsigned long ulLedOn;
				scanf("%lu", &ulLedOn);
				printf("输入LedTime:\n");
				unsigned long ulLedTime;
				scanf("%lu", &ulLedTime);
				unsigned long ulFlag;
				printf("输入flag:\n");
				scanf("%lu", &ulFlag);
				
				unsigned char bFlag = !(!ulFlag); //ulFlag > 0时，flag 设置为1;
        ret = SetLedTime(ulLedOn, ulLedTime, bFlag, m_strPsd, m_nSerial, m_mini);
        if( ret == 0)
        {
          printf("设置Led失败：%lu\n", LYFGetLastErr());
        }else
        {
          printf("设置Led成功.\n");
        }
			}
			else if(strcmp(s, "q")==0)
			{
				break;
			}
			else if(strcmp(s, "exit")==0)
			{
				exit(1);				
			}else
			{
				printf("unexpected input\n");
			}
		}
}
void SetPsd(void)
{
	printf("输入密码:");
	memset(m_strPsd,0,60);
	scanf("%s",m_strPsd);
	printf("输入mini值:");
	scanf("%ld",&m_mini);
	printf("输入序列号:");
	scanf("%lu",&m_nSerial);
	printf("输入Key1:");
	scanf("%hu",&key1);
	printf("输入Key2:");
	scanf("%hu",&key2);
	printf("输入Key3:");
	scanf("%hu",&key3);
	printf("输入Key4:");
	scanf("%hu",&key4);
}

void Getm_nSerial(void)
{
	ret = SetLock(8,&m_nSerial,0,"",m_strPsd,m_nSerial,m_mini);
	if(ret == 0)
		printf(" 获得序列号失败：%lx\n",LYFGetLastErr());
	else 
		printf(" 加密狗的序列号为：%lu\n",m_nSerial);
}
void Initialdog(void)
{
	if(InitiateLock(m_nSerial)!=1){
		printf("no dog inline\n");
		//return -1;
	}
	else
        {
		printf("get dog\n");
        }
}

void Terminatedog(void)
{
	if(TerminateLock(m_nSerial))
	{
		printf("teminate dog\n");
	}else
		printf("teminate wrong\n");
}
void Testdog(void)
{
	srand((unsigned)time(NULL));
	long lock32=0;		
	long shield=0;
	while(1){
		printf("******测试加密狗******\n");
		printf("测试加密狗：1\n");
		printf("返回：q\n"); 
		printf("退出：exit\n");
		printf("******测试加密狗******\n");
		memset(s,0,128);
		scanf("%s",s);
//		strcpy(s, "1");
		if(strcmp(s,"1")==0){
			long X = RAND_MAX * (1.0 * rand() / RAND_MAX * 2 - 1) ;
			lock32 = 0;
			if (!Lock32_Function(X, &lock32, m_nSerial)) {
				printf("Lock32_Function error: 0x%08lx\n", LYFGetLastErr());
				continue;
			}
			shield = ShieldPC(X,key1,key2,key3,key4);
			if(shield == lock32 )
			{
	 			printf("测试成功！\n");
				printf("测试加密狗：\n");
				printf("随机数：%ld\n",X);
				printf("Lock32_Funciton:%ld\n",lock32);
				printf("ShieldPC:	%ld\n",shield);
			}else{
				printf("测试失败!\n");
				printf("测试加密狗：\n");
				printf("随机数：%lu\n",X);
				printf("Lock32_Funciton:%ld\n",lock32);
				printf("ShieldPC:	%ld\n",shield);
			}
		}else if(strcmp(s,"q")==0){
			break;
		}else if(strcmp(s,"exit")==0){
			exit(1);
		}else {
			;
		}
	}
}

void WriteRead(void)
{

	int  addr = 0;
	char str[4]={0};
	unsigned long data = 0;
	while(1)
	{
		printf("写入字符：1\n");
		printf("写入句子：2\n");
		printf("写入数值：3\n");
		printf("读取字符：4\n");
		printf("读取句子：5\n");
		printf("读取数值：6\n");
		printf("返回：q\n");
		printf("退出：exit\n");
		memset(s,0,128);
		scanf("%s",s);
		if( strcmp(s,"1")==0)
		{
			printf("输入要写入的字符，最大4字节:\n");
			scanf("%4s",str);
			fflush(stdin);
			printf("您输入的字符为； %s\n",str);
	
			printf("输入地址(%d_%d):\n", g_addr_begin, g_addr_end);
			scanf("%d",&addr);
			fflush(stdin);
			ret = WriteLock(addr,str,m_strPsd,m_nSerial,m_mini);
			if(ret == 0)
				printf("writelock error:%08lx\n",LYFGetLastErr());
			else
				printf("writelock success: date-> %s;addr-> %d \n",str,addr);

		}else if(strcmp(s,"4")==0)
		{
			printf("输入地址(%d-%d):\n", g_addr_begin, g_addr_end);
			scanf("%d",&addr);

			ret = ReadLock(addr,str,m_strPsd,m_nSerial,m_mini);
			if(ret == 0)
				printf("Readlock error:%08lx\n",LYFGetLastErr());
			else
				printf("Readlock success: date-> %s;addr-> %d \n",str,addr);
		}
		else if( strcmp(s,"2")==0)
		{
			memset(s,0,128);
			printf("请输入字符串(<128):\n");
			scanf("%128s",s);
			fflush(stdin);
			printf("输入地址:\n");
			scanf("%d",&addr);
			fflush(stdin);
			int length = strlen(s);
			ret =  WriteLockEx(addr,s,length,m_strPsd,m_nSerial,m_mini);
			if(ret ==0){
				printf(" 写入字符串失败:%lx\n",LYFGetLastErr());
			}
			else {
				printf(" 写入成功!\n");
				printf(" 写入的字符串是:\n %s\n",s);
		}
		}
		else if(strcmp(s,"5")==0)
		{
			memset(s,0,128);
			printf("输入地址:\n");
			scanf("%d",&addr);
			unsigned long length = 128;
			printf("输入长度:\n");
			scanf("%lu",&length);
			ret = ReadLockEx(addr,s,length,m_strPsd,m_nSerial,m_mini);
			if(ret ==0)
				printf("读取字符串失败:%lx\n",LYFGetLastErr());
			else 
				printf ("读取字符串成功\n获得字符串:%s\n",s);
		}
		else if( strcmp(s,"3")==0)
		{
			printf("输入一个数值:\n");
			scanf("%lu",&data);
			fflush(stdin);
			printf("输入的数值是:%lu\n",data);
			printf("输入地址:\n");
			scanf("%d",&addr);
			ret = WriteLock(addr,&data,m_strPsd,m_nSerial,m_mini);
			if(ret == 0)
				printf("写地址失败:%lx\n",LYFGetLastErr());
			else 
				printf("写地址成功:%lu\n",data);
		}	
		else if(strcmp(s,"6")==0)
		{
			memset(s,0,128);
			//char str2[128]={0};
			printf("输入地址:\n");
			scanf("%d",&addr);
			data = 0;
			ret = ReadLock(addr,&data,m_strPsd,m_nSerial,m_mini);
			if(ret == 0)
				printf("读地址失败:%lx\n",LYFGetLastErr());
			else
				printf("读地址成功:%d\n",data);

		}
		else if(strcmp(s,"q")==0)
		{
			break; 
		}
		else if(strcmp(s,"exit")==0)
		{
			exit(1);
		}else
		   printf("wrong command!\n");
	}
}
void getResiduals(void)
{
	unsigned long type;
	unsigned long residual;
	printf("查询剩余：\n");
	ret = SetLock(6,&type,0,"",m_strPsd,m_nSerial,m_mini);
	if(ret == 0)
	{
		printf("获得类型失败:%lx\n",LYFGetLastErr());
	}
	else 
		printf("限时限次类型为:%lu\n",type);
	ret = SetLock(0,&residual,0,"",m_strPsd,m_nSerial,m_mini);
	if(ret == 0)
	{
		printf("获得剩余失败:%lx\n",LYFGetLastErr());
	}
	else {
		if(type==2){
			printf(" 在本期限内剩余 %lu 分钟\n",residual);
		}else
		if(type == 1){
			printf(" 在本期限内剩余 %lu 次数\n",residual);
		}else
		if(type == 3){
			printf(" 在本期限内剩余时间%lu分\n",residual);
		}else{
			printf(" 没有进行限时限次设置\n");
		}
	}
}

void setLimit(void)
{
	unsigned long type;
	unsigned long residual;
	printf("设置期限:y/n?");
	//char s[128];
	scanf("%s",s);
	fflush(stdin);
	if(strcmp(s,"Y")== 0|| strcmp(s,"y")==0 ){
		printf("输入限时限次类型(限区间->3,限时->2,限次->1):\n");
		scanf("%lu",&type);
		fflush(stdin);
		if(type == 1)
		{
			printf("输入限制次数:\n");
			scanf("%ld",&residual);
			printf("输入期限密码：\n");
			memset(termpwd,0,8);
			scanf("%s",termpwd);
			printf("设置期限:\n");
			printf("要设置的类型为限次，次数为%lu\n",residual);
			ret = SetLock(1,&residual,0,termpwd,m_strPsd,m_nSerial,m_mini);
			if(ret == 0)
			{
				printf("设置期限失败: %lx\n",LYFGetLastErr());
			}else{
				printf("设置期限成功!\n");
			}
		}else if(type==2)
		{
			printf("输入限时分钟数:\n");
			scanf("%ld",&residual);
			memset(termpwd,0,8);
			printf("输入期限密码：\n");
			scanf("%s",termpwd);
			printf("设置期限:\n");
			printf("要设置的类型为限时，分钟为%lu\n",residual);
			ret = SetLock(2,&residual,0,termpwd,m_strPsd,m_nSerial,m_mini);
			if(ret == 0)
			{
				printf("设置期限失败:%lx\n",LYFGetLastErr());
			}
			else{
				printf("设置期限成功!\n");
			}
		}else if(type == 3)
		{
			struct tm tmT;
			time_t tLocktime;
			int tm_year,tm_mon,tm_mday,tm_hour,tm_min,tm_sec; 
			memset(termpwd,0,8);
			printf("输入期限密码：\n");
			scanf("%s",termpwd);
			printf("输入到期日期(yyyy-mm-day:hh-min-sec):\n");
			scanf("%d-%d-%d:%d-%d-%d",&tm_year,
						  &tm_mon,
						  &tmT.tm_mday,
						  &tmT.tm_hour,
						  &tmT.tm_min,
						  &tmT.tm_sec);
			tmT.tm_year =tm_year-1900;
			tmT.tm_mon  =tm_mon -1;
			printf("设置到期时间为: %d-%d-%d %d:%d:%d\n", tmT.tm_year + 1900, tmT.tm_mon + 1, tmT.tm_mday, tmT.tm_hour, tmT.tm_min, tmT.tm_sec);
			time_t timeT=mktime(&tmT);
			//printf("timeT=%d\n",timeT);
			ReadTime(&tLocktime,m_strPsd, m_nSerial,m_mini);
			//printf("tLocktime=%d\n",tLocktime);
			ret = SetLock(3,(unsigned long *)&tLocktime,timeT,termpwd,m_strPsd,m_nSerial,m_mini);
			if(ret == 0)
			{
				printf("设置期限失败:%lx\n",LYFGetLastErr());
			}else
				printf("设置期限成功!\n");
		}
	}else
		printf(" s = %s\n",s);

}

void cancelLimit(void)
{
	printf("取消期限：y/n？");
	memset(s,0,128);
	scanf("%s",s);
	fflush(stdin);
	if(!strcmp(s,"y") || !strcmp(s,"Y")){
		memset(termpwd,0,8);
		memset(s,0,128);
		printf("输入期限密码:\n");
		//scanf("%8s",termpwd);
		scanf("%s",s);
		fflush(stdin);
		if(strlen(s)>8)
			memcpy(termpwd,s,8);
		else
			memcpy(termpwd,s,strlen(s));
		printf("输入的期限密码是:%s\n",termpwd);
		unsigned long tmp = 1;
		ret = SetLock(4,&tmp,tmp,termpwd,m_strPsd,m_nSerial,m_mini);
		if(ret == 0)
		{
			printf("设置期限失败:%lx\n",LYFGetLastErr());
		}else
			printf("设置期限成功！\n");
	}
}

void testLimit(void)
{
	printf("测试期限?y/n:");
	memset(s,0,128);
	scanf("%s",s);
	fflush(stdin);
	if(!strcmp(s,"y") || !strcmp(s,"Y")){
		ret = Counter(m_strPsd,m_nSerial,m_mini,0,&ucount);  
		if(ret == 0)
		{
			printf("Counter error=%lx\n",ucount);
		}else
		{
			printf("Counter success! \n");
		}
		
		//long X = rand();
		long X = RAND_MAX * (1.0 * rand() / RAND_MAX * 2 - 1) ;
		printf("X = %ld\n",X);
		long y1 ;
		ret = Lock32_Function(X,&y1,m_nSerial);
		if(ret == 0)
		{
			printf("Lock32Function error:%lx\n",LYFGetLastErr());
		}
		else
		{
			printf("y1 = Lock32_function(X) =  %ld\n",y1);
		}
		long y2 = ShieldPC(X,key1,key2,key3,key4);
		printf("y2 = SheildPC(x) = %ld\n",y2);
		if(y1 == y2)
			printf("加密狗功能正常！\n");
		else
			printf("错误编码%08lx\n",LYFGetLastErr());

	}
}
void Setlock(void)
{
	unsigned long type;
	unsigned long residual;

	while(1){
		printf("*****设置期限*****\n");
		printf("查询剩余：1\n");
		printf("解除期限：2\n");
		printf("设置期限：3\n");
		printf("测试期限：4\n");
		printf("返回：q\n");
		printf("退出：exit\n");
		printf("*****设置期限*****\n");
		memset(s,0,128);
		scanf("%s",s);
		fflush(stdin);
		if(strcmp(s,"1")==0)
		{
			getResiduals();
		}else if(strcmp(s,"2")==0){
			cancelLimit();
		}else if(strcmp(s,"3")==0){
			setLimit();
		}else if(strcmp(s,"4")==0){
			testLimit();
		}else if(strcmp(s,"q")==0){
			break;
		}else if(strcmp(s,"exit")==0){
			exit(1);
		}else{
			;
		}
	}

}

void ModPass(void)
{
	printf("修改密码:y/n?");
	memset(s,0,128);
	scanf("%s",s);
	fflush(stdin);
	if(!strcmp(s,"y") || !strcmp(s,"Y")){
		printf("输入旧密码:\n");
		memset(m_strPsd,0,60);
		scanf("%s",m_strPsd);
	//	fflush(stdin);
		printf("输入新密码:\n");
		char newpwd1[60] = {0};
		scanf("%s",newpwd1);
	//	fflush(stdin);
		printf("确认新密码:\n");
		char newpwd2[60] = {0};
		scanf("%s",newpwd2);
	//	fflush(stdin);
		if( strlen(newpwd1) == 0 )
		{
			printf("请设置新密码!\n");
		}else if( strcmp(newpwd1,newpwd2)!=0)
		{
			printf("输入新密码不一致！\n");
		}else
		{  
			memset(s,0,128);
			getchar();
			printf("确定修改密码？y/n\n");
			scanf("%s",s);
			if(!strcmp(s,"y") || !strcmp(s,"Y")){
				printf("请牢记修改后的密码！，否则无法使用相关功能！\n");
				unsigned long tmp = 0;
				ret = SetLock(7,&tmp,tmp,newpwd1,m_strPsd,m_nSerial,m_mini);
				if(ret == 0)
				{
					printf("修改密码失败！错误号为%08lx\n",LYFGetLastErr());
				}else{
					printf("修改密码成功！新密码为%s\n",newpwd1);
				}
			}else
				printf("取消修改密码。\n");
		}
		
	}
}

void TestTime(void)
{
	while(1)
	{
		printf("*****测试时间*****\n");
		printf("查看时间:1\n");
		printf("重设时间:2\n");
		printf("返回:q\n");
		printf("退出:exit\n");
		
		memset(s,0,128);
		scanf("%s",s);
		if(strcmp(s,"1")==0)
		{
			time_t tLocktime;
			ret = ReadTime(&tLocktime,m_strPsd,m_nSerial,m_mini);
			if(ret == 0)
				printf("读取时间失败：%lx\n",LYFGetLastErr());
			else{
				struct tm *t;
				t = localtime(&tLocktime);
				printf("当前时间：%d-%d-%d %d:%d:%d\n", t->tm_year + 1900, t->tm_mon + 1, t->tm_mday, t->tm_hour, t->tm_min, t->tm_sec);	
			}
		}else if(strcmp(s,"2")==0)
		{
			memset(s,0,128);
			printf("重设时间:y/n?");
			scanf("%s",s);
			if( !strcmp(s,"y") || !strcmp(s,"Y"))
			{
				printf("输入动态密码:\n");
				memset(s,0,128);
				memset(m_strPsd,0,60);
				scanf("%s",m_strPsd);
				printf("输入mini值:\n");
				//fflush(stdin);
				//fflush(stdin);
				scanf("%lu",&m_mini);
				printf("m_mini = %lu\n",m_mini);
				if(0<m_mini<=10)
				{
					ret = ResetTime(m_strPsd,m_nSerial,m_mini);
					if(ret == 0)
						printf("重设时间失败:%08lx\n",LYFGetLastErr());
					else
						printf("重设时间成功!\n"); 
				}
				else
					printf("mini值输入错误（1－10）。\n");
			}

		}else if(strcmp(s,"q")==0)
		{
			break;
		}else if(strcmp(s,"exit")==0)
		{
			exit(1);
		}else 
			printf("命令错误\n");
	}	
}
