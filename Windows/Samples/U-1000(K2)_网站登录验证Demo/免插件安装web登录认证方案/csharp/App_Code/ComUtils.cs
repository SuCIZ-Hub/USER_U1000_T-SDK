using System;
using System.Collections.Generic;
using System.Linq;
using System.Web;
using System.Net.Sockets;
using System.Net;
using System.Text;

/// <summary>
///ComUtils 的摘要说明
/// </summary>
public class ComUtils
{
    public static bool GetInternetTime (out DateTime dt, out string errMsg)
    {
        string url = "time.nist.gov";
        dt = DateTime.MinValue;
        var startDt = DateTime.Now;
        var port = 13;
        var socket = new Socket (AddressFamily.InterNetwork, SocketType.Stream, ProtocolType.Tcp)
        {
            ReceiveTimeout = 2000
        };
        try
        {
            var iphostinfo = Dns.GetHostEntry (url);
            var ip = iphostinfo.AddressList[0];
            var ipe = new IPEndPoint (ip, port);

            var iar = socket.BeginConnect (ipe, null, null);
            if (!iar.AsyncWaitHandle.WaitOne (5000))
            {
                errMsg = "连接超时" + url;
                return false;
            }
            var recvBuffer = new byte[1024];
            var sb = new StringBuilder ();
            var myE = Encoding.UTF8;

            int nBytes;
            while ((nBytes = socket.Receive (recvBuffer, 0, 1024, SocketFlags.None)) > 0)
            {
                sb.Append (myE.GetString (recvBuffer, 0, nBytes));
            }
            var o = sb.ToString ().Split (' ');


            TimeSpan ts = DateTime.Now - startDt;

            var setDt = Convert.ToDateTime (o[1] + " " + o[2]).Subtract (-ts); // 减去中途消耗的时间


            dt = setDt.ToLocalTime ();
            Console.WriteLine (@"服务器：{0}时间：{1}", url, setDt);
            errMsg = "";
            return true;
        }
        catch (Exception ex)
        {

            errMsg = ex.Message;
            return false;
        }
        finally
        {
            socket.Close ();
        }
    }

    public static double ConvertToUnixOfTime (DateTime date)
    {
        DateTime startTime = TimeZone.CurrentTimeZone.ToLocalTime (new System.DateTime (1970, 1, 1, 0, 0, 0, 0));
        long unixTime = (long)System.Math.Round ((date - startTime).TotalMilliseconds, MidpointRounding.AwayFromZero);
        return unixTime / 1000;
    }
}