//#include "stdafx.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


extern "C" {
	// C++ prepends a leading underbar to all function names.  Delphi does not.
	// Using the PASCAL modifier forces C++ to omit the leading underbar.
	unsigned long  shieldPC(unsigned long x);
	unsigned long  shieldPC2(unsigned long x);
}

unsigned long  shieldPC(unsigned long x)
{ 
	//the lock is diffent the key is diffent
	unsigned long key1, key2, key3, key4;

   	//LTP
	key1 = 19023;	
	key2 = 5723;
	key3 = 45623;
	key4 = 56993;

	//USB
	key1 = 48084;		//0xbbd4	
	key2 = 1184;		//0x04a0
	key3 = 28219;		//0x6e3b
	key4 = 30054;		//0x7566

	key1=  56865;
	key2=  30700;
	key3=  61065;
	key4=  18100;

	unsigned long y,y1,y2,x1,x2,y11,y22;
    unsigned long outdata1,outdata2;
	outdata2 = x  & 0xffff0000;
    outdata2 = outdata2 >> 16;
    outdata1 = 0x0ffff & x;
 	x1=outdata1;
	x2=outdata2;
    y1 = x1 ^ key2;
    y11 = x2 ^ key1;
    y1 = y1 + y11;
    if (y1 > 65535) 
    y1 = y1 - 65536;
    y1 = y1 * 16  ; 
    while (y1 > 65535)
    y1 = y1 - 65536;
    y1 = y1 % key4;
    y = y1 * key3;
    while (y > 4294967295)
    y = y - 4294967295-1;
    y11 = x1 + key1;
    if (y11 > 65535)
    y11 = y11 - 65536;
    y22 = y11 % key3;
    y11 = key4 ^ x2;
    y2 = y22 * y11;
    while (y2 > 4294967295)
    y2 = y2 - 4294967295-1; 
    y = y ^ y2;
	return(y);
}

unsigned long  shieldPC2(unsigned long x)
{
	//the lock is diffent the key is diffent
    unsigned long key1 = 0xf342;
	unsigned long key2 = 0x0b85;
	unsigned long key3 = 0x23bc;
	unsigned long key4 = 0x6406;	
	
	unsigned long key[16],right[2],left[2],temp1,temp2;

	key[0] = key1/256;
	key[1] = key1%256;

	key[2] = key2/256;
	key[3] = key2%256;

	key[4] = key3/256;
	key[5] = key3%256;

	key[6] = key4/256;
	key[7] = key4%256;

	int i = 0;
	for ( i=8;i<16;i++)
	{
		key[i] = key[i-2-4*((i-8)/2)];		
	}

	unsigned long div = 256*256*256;
	left[0] = x/div;
	x %= div;
	div /= 256;
	left[1] = x/div;
	x %= div;
	div /= 256;
	right[0] = x/div;
	right[1] = x%div;

	for (i=0;i<4;i++)
	{
		temp1 = ( key[4*i] + right[0] ) & 0x000000ff;
		temp2 = ( key[4*i+1] + right[1] ) & 0x000000ff;

		left[0] ^= temp1;
		left[1] ^= temp2;

		temp1 = ( key[4*i+2] + left[0] ) & 0x000000ff;
		temp2 = ( key[4*i+3] + left[1] ) & 0x000000ff;

		right[0] ^= temp1;
		right[1] ^= temp2;

		if (i != 3)
		{
			temp1 = right[1];
			temp2 = right[0];

			right[1] = left[0];
			right[0] = left[1];

			left[0] = temp1;
			left[1] = temp2;
		}
	}
	
	return left[0]*256*256*256 + left[1]*256*256 + right[0]*256 + right[1];
}

