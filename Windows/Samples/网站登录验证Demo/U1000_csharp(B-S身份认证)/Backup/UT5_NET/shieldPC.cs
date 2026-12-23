using System;
using System.Web;

namespace ut5_net
{
    public class Tdog
    {
        //java 版的 random是int类型的(范围是-2147483647.5 ～ +2147483647.5)，也许应该改成random,但范围是0～4294967295;
        public static Int32 shieldPC(Int32 uRandomNum, UInt16 uKey1, UInt16 uKey2, UInt16 uKey3, UInt16 uKey4)
        {
            Int32 ReturnData;
            int y, y1, y2, x1, x2, y11, y22;
            int outdata1, outdata2;

            outdata2 = Convert.ToInt32((uRandomNum & 0xffff0000) >> 16);
            outdata1 = Convert.ToInt32(uRandomNum & 0x0000ffff);

            x1 = outdata1;
            x2 = outdata2;

            y1 = (x1 ^ uKey2);
            y11 = (x2 ^ uKey1);
            y1 &= 0xffff;
            y11 &= 0xffff;

            y1 = (y1 + y11);
            y1 &= 0xffff;
            if (y1 > 32767)
            {
                y1 = (y1 - 32767);
                y1 &= 0xffff;
            }

            y1 = (y1 ^ 16);
            y1 &= 0xffff;
            if (y1 > 32767)
            {
                y1 = (y1 - 32767);
                y1 &= 0xffff;
            }

            y1 = (y1 % uKey4);
            y1 &= 0xffff;
            y = (y1 ^ uKey3);
            y &= 0xffff;
            if (y > 50000)
            {
                y = (y - 50000 - 1);
                y &= 0xffff;
            }

            y11 = (x1 + uKey1);
            y11 &= 0xffff;
            if (y11 > 32767)
            {
                y11 = (y11 - 32767);
                y11 &= 0xffff;
            }

            y22 = (y11 % uKey3);
            y22 &= 0xffff;
            y11 = (x2 ^ uKey4);
            y11 &= 0xffff;
            y2 = (y22 ^ y11);
            y2 &= 0xffff;

            if (y2 > 50000)
            {
                y2 = (y2 - 50000 - 1);
                y2 &= 0xffff;
            }
            y = (y ^ y2);
            y &= 0xffff;


            ReturnData = y2;


            ReturnData = ReturnData << 16;
            ReturnData = ReturnData ^ y;

            return ReturnData;
        }

        public static long getRandom()
        {
            Random rd = new Random();
            int nMax = Convert.ToInt32(0x7FFFFFFF);
            long n = rd.Next(nMax);
            HttpContext.Current.Session["lockrand"] = n;
            return n;
        }
    }
}