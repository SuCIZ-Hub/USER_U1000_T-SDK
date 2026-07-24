//package cdll8;

/**
@author lzg
@2011-12-20
**/

//package com;
package DLL;

import java.*;

public class Tdog{
	
	private int key;
	public void setKey(int key){ this.key = key;}
	public String getKey(){ return Integer.toString(key);}
	public static int i;

	public static void showvar(String varname, long varvalue)
	{
		i++;
		System.out.print( i + "\t" + varname +":" + varvalue +"\n");
	}

	public static int ShieldPC(int uRandomNum, int uKey1, int uKey2, int uKey3, int uKey4)
	{
		int ReTurnData;

		int y,y1,y2,x1,x2,y11,y22;
		int outdata1,outdata2;
		//outdata2 = //保存X的高16位
		outdata2 = (int)((uRandomNum & 0xffff0000) >> 16);
		outdata1 = (int)(0xffff & uRandomNum); //保存X的低16位
		outdata2=(0x0000FFFF+outdata2+1);
		x1=outdata1;
		x2=outdata2;
		x2=(x2&0x0000ffff);
		
		y1 = (int)(x1 ^ uKey2);
		y11 = (int)(x2 ^ uKey1);
		y11 = (y11&0x0000ffff);

		y1 = y1 + y11;
		y1=(y1&0x0000ffff);
		if (y1 > 32767)
			y1 = y1 - 32767;

		y1 = (int)(y1 ^ 16) ;
		if (y1 > 32767)
			y1 = y1 - 32767;

		y1 = (int)(y1 % uKey4);
		y = (int)(y1 ^ uKey3);
		if (y > 50000)
			y = y - 50000-1;

		y11 = x1 + uKey1;
		y11=(y11&0x0000ffff);
		if (y11 > 32767)
			y11 = y11 - 32767;

		y22 = (int)(y11 % uKey3);
		y11 = (int)(uKey4 ^ x2);
		y2 = y22 ^ y11;

		if (y2 > 50000)
			y2 = y2 - 50000-1;
		y = y ^ y2;
		
		ReTurnData = y2;

		ReTurnData = ReTurnData << 16; //返回的数据为y2和y拼成的长整型数据
		ReTurnData = ReTurnData ^ y;
		return ReTurnData;
	}

	public static void main(String[] args)
	{
		
		int uRandom = 12341234;
		int key1 = 12345;
		int key2 = 12345;
		int key3 = 12345;
		int key4 = 12345;
		i = 0;

		int ret = ShieldPC(uRandom,key1,key2,key3,key4);
		System.out.print(ret);
	}
}