package DLL;

public class Tdog{

	//rnd  -2^31 ~ +2^31
	//key1 0~65535
	//key1 0~65535
	//key1 0~65535
	//key1 0~65535
	
	//·µ»ØÖµ -2^31 ~ +2^31
	public int ShieldPC(int rnd, int key1, int key2, int key3, int key4)
    {	
		int x1 = rnd & 0xffff;
		int x2 = (rnd >> 16) & 0xffff;
		
        int y1 = x1 ^ key2;
        int y11 = x2 ^ key1;
   
		y1 = y1 + y11;
        y1 = y1 % 65536;
		
		if (y1>32767)
		{
			y1 -= 32767;
		}
		
		y1 = y1 ^16;
		y1 = y1 % 65536;
        
		if(y1 > 32767)
		{
			y1 -= 32767;
		}
		
        y1 %= key4;
        y1 = y1 % 65536;
        
        int y;
        y = y1 ^key3;
        if(y>50000)
        {
        	y = y - 50000 - 1;
        }
        y11 = x1 + key1;
        y11 = y11 % 65536;
        
        if(y11 > 32767)
        {
        	y11 -= 32767;
        }
        
        int y22 = y11 % key3;
        y22 = y22 % 65536;
        
        y11 = key4 ^ x2;
        int y2;
        y2 = y22 ^y11;
        
        if(y2 > 50000)
        {
        	y2 = y2 - 50000 -1;
        }
        y ^= y2;
        
        y2 = y2 % 65536;
		
        int ReTurnData;
        ReTurnData = y2;
      
      	ReTurnData = ReTurnData << 16;
      	ReTurnData = ReTurnData ^ y;
      	return ReTurnData ;
    }
	
	public int getRand()
	{
		return (int)(0x7FFFFFFF *(Math.random() * 2 - 1));
	}
    
    public static void main(String[] args){
		Tdog dog = new Tdog();
		Integer rand= dog.getRand();
    	int shieldpc = dog.ShieldPC(rand, 12345, 12345, 12345, 12345);
    	System.out.print(shieldpc);
    }
}