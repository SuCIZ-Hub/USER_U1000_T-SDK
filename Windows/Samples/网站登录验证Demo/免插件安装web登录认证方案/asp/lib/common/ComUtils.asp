<%
Function getNetTime ()
    Set XmlHttp = Server.CreateObject ("Msxml2.ServerXMLHTTP")

    XmlHttp.Open "POST", "http://www.baidu.com", False
    XmlHttp.Send ()

    getNetTime = CDate(1 / 3 + CDbl(CDate(Mid (XmlHttp.getResponseHeader("Date"), 5, 21))))
    Set XmlHttp = Nothing
End Function

Function ToUnixTime (strTime, intTimeZone)
    If IsEmpty(strTime) or Not IsDate(strTime) Then strTime = Now
    If IsEmpty(intTimeZone) or Not isNumeric(intTimeZone) Then intTimeZone = 0

    ToUnixTime = DateAdd ("h",-intTimeZone,strTime)
    ToUnixTime = DateDiff ("s","1970-01-01 00:00:00", ToUnixTime)
End Function
%>