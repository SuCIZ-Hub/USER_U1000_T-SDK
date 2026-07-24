<%@LANGUAGE="VBSCRIPT" CODEPAGE="936"%>
<!DOCTYPE html PUBLIC "-//W3C//DTD XHTML 1.0 Transitional//EN" "http://www.w3.org/TR/xhtml1/DTD/xhtml1-transitional.dtd">
<html xmlns="http://www.w3.org/1999/xhtml">
<head>
<meta http-equiv="Content-Type" content="text/html; charset=gb2312" />
<title>无标题文档</title>
<link href="login.css" rel="stylesheet" type="text/css" />
<style type="text/css">
<!--

body {
	background-repeat: no-repeat;
}
#Layer1 {
	position:absolute;
	left:6px;
	top:1px;
	width:1858px;
	height:11933px;
	z-index:1;
}
td img {display: block;}.ss {
	border: 1px solid #FF0000;
	color: #FF0000;
	background-position: bottom;
}

-->
</style>
<%
	'服务器端生成随机数，并且存进会话里
	Dim nRandomNum
	Randomize 
	nRandomNum = &H7FFFFFFF * (Rnd - 0.5) * 2	'随机数 范围 -2^31 ~ +2^31
	nRandomNum = CLng(nRandomNum)
	Session("lockrand") = nRandomNum
%>


<script type='text/javascript'>
var ACTVIEXOBJ = "cdll9x.dog";
var EMBEDOBJ = "application/mozilla-plugin-cdll9x";
var DIVID = "div_obj";
var Demo;
</script>
<script src="./jquery/jquery-1.7.1.js"></script>
<script src="./lyfweb.js" ></script>
<script language="javascript">
	function reg(){
		window.location.href="reg/reg.asp";
	}

var username;
var password;
function sub()
{
	username=document.getElementById("username").value ;
	password=document.getElementById("password").value ;
	Lock32_Function(<%= Session("lockrand") %>,0);
}

function sendVal(lock32)
{
	window.location.href="main.asp?randLock32="+lock32+"&username="+username+"&password="+password;
}
	
</script>

</head>

<body>
	<div id="div_obj"></div>		
<a id="link" href="cdll9x.exe"></a>

<label></label>
<table border="0" cellpadding="0" cellspacing="0" width="1000">
  <!-- fwtable fwsrc="未命名" fwbase="12N9194T-93J.jpg" fwstyle="Dreamweaver" fwdocid = "1670332187" fwnested="0" -->
  <tr>
    <td><img src="spacer.gif" width="484" height="1" border="0" alt="" /></td>
    <td><img src="spacer.gif" width="113" height="1" border="0" alt="" /></td>
    <td><img src="spacer.gif" width="154" height="1" border="0" alt="" /></td>
    <td><img src="spacer.gif" width="77" height="1" border="0" alt="" /></td>
    <td><img src="spacer.gif" width="172" height="1" border="0" alt="" /></td>
    <td><img src="spacer.gif" width="1" height="1" border="0" alt="" /></td>
  </tr>
  <tr>
    <td colspan="5"><img name="n12N9194T93J_r1_c1" src="12N9194T-93J_r1_c1.jpg" width="1000" height="252" border="0" id="n12N9194T93J_r1_c1" alt="" /></td>
    <td><img src="spacer.gif" width="1" height="252" border="0" alt="" /></td>
  </tr>
  <tr>
    <td rowspan="6"><img name="n12N9194T93J_r2_c1" src="12N9194T-93J_r2_c1.jpg" width="484" height="403" border="0" id="n12N9194T93J_r2_c1" alt="" /></td>
    <td colspan="3"><img name="n12N9194T93J_r2_c2" src="12N9194T-93J_r2_c2.jpg" width="344" height="44" border="0" id="n12N9194T93J_r2_c2" alt="" /></td>
    <td rowspan="6"><img name="n12N9194T93J_r2_c5" src="12N9194T-93J_r2_c5.jpg" width="172" height="403" border="0" id="n12N9194T93J_r2_c5" alt="" /></td>
    <td><img src="spacer.gif" width="1" height="44" border="0" alt="" /></td>
  </tr>
  <tr>
    <td rowspan="4"><img name="n12N9194T93J_r3_c2" src="12N9194T-93J_r3_c2.jpg" width="113" height="142" border="0" id="n12N9194T93J_r3_c2" alt="" /></td>
    <td><input type="text" name="username" id="username" style="
	background-repeat: no-repeat;
	background-position: left top;	height: 12px;
	width: 148px;background-position: bottom;" />
        <!--<img name="n12N9194T93J_r3_c3" src="12N9194T-93J_r3_c3.jpg" width="154" height="20" border="0" id="n12N9194T93J_r3_c3" alt="" />--></td>
    <td rowspan="4"><img name="n12N9194T93J_r3_c4" src="12N9194T-93J_r3_c4.jpg" width="77" height="142" border="0" id="n12N9194T93J_r3_c4" alt="" /></td>
    <td><img src="spacer.gif" width="1" height="20" border="0" alt="" /></td>
  </tr>
  <tr>
    <td><img name="n12N9194T93J_r4_c3" src="12N9194T-93J_r4_c3.jpg" width="154" height="12" border="0" id="n12N9194T93J_r4_c3" alt="" /></td>
    <td><img src="spacer.gif" width="1" height="12" border="0" alt="" /></td>
  </tr>
  <tr>
    <td><input type="password" name="password" id="password" style="
	background-repeat: no-repeat;
	background-position: left top;	height: 13px;
	width: 148px;background-position: bottom;" />
        <!--<img name="n12N9194T93J_r5_c3" src="12N9194T-93J_r5_c3.jpg" width="154" height="20" border="0" id="n12N9194T93J_r5_c3" alt="" />--></td>
    <td><img src="spacer.gif" width="1" height="20" border="0" alt="" /></td>
  </tr>
  <tr>
    <td background="12N9194T-93J_r6_c3.jpg"><label>
	<input type="hidden" />
      <input type="submit" name="Submit" value="提交" style="border: 1px solid #FF0000;
	color: #FF0000;" onclick="sub()" />
      <input type="button" name="Submit2" value="注册" style="border: 1px solid #FF0000;
	color: #FF0000;" onclick="reg()" />
    </label></td>
    <td><img src="spacer.gif" width="1" height="90" border="0" alt="" /></td>
  </tr>
  <tr>
    <td colspan="3"><img name="n12N9194T93J_r7_c2" src="12N9194T-93J_r7_c2.jpg" width="344" height="217" border="0" id="n12N9194T93J_r7_c2" alt="" /></td>
    <td><img src="spacer.gif" width="1" height="217" border="0" alt="" /></td>
  </tr>
</table>
</body>
</html>
