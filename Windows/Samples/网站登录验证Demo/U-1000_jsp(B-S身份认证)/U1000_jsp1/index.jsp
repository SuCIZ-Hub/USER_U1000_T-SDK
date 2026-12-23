<%@ page language="java" import="java.util.*,java.lang.*" pageEncoding="gb2312"%>
<%
String path = request.getContextPath();
String basePath = request.getScheme()+"://"+request.getServerName()+":"+request.getServerPort()+path+"/";
%>

<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.01 Transitional//EN">
<html>
  <head>
    <base href="<%=basePath%>">
    
    <title>My JSP 'index.jsp' starting page</title>
	<meta http-equiv="pragma" content="no-cache">
	<meta http-equiv="cache-control" content="no-cache">
	<meta http-equiv="expires" content="0">    
	<meta http-equiv="keywords" content="keyword1,keyword2,keyword3">
	<meta http-equiv="description" content="This is my page">
	<!--
	<link rel="stylesheet" type="text/css" href="styles.css">
	-->
  </head>
  <%
	Integer rand= (int)( 0x7FFFFFFF *(Math.random() * 2 - 1));
  	session.setAttribute("ran",rand);
   %>
   
   
<script type='text/javascript'>
var ACTVIEXOBJ = "cdll9x.dog";
var EMBEDOBJ = "application/mozilla-plugin-cdll9x";
var DIVID = "div_obj";
var Demo;
</script>
<script src="./jquery/jquery-1.7.1.js" ></script>
<script src="./lyfweb.js" ></script>
<script language="javascript">

var username;
var password;
function sub()
{
	username=document.getElementById("username").value ;
	password=document.getElementById("password").value ;
	Lock32_Function(<%=rand.toString()%>,0);
};

function sendVal(lock32)
{
	window.location.href="main.jsp?randLock32="+lock32+"&username="+username+"&password="+password;
};
</script>
  <body>
	<div id="div_obj"></div>		
  <a id="link" href="cdll9x.exe"></a>
    ÓÃ»§Ãû <input type="text" name="username" id="username">
    ÃÜÂë <input type="password" name="password" id="password">
    <input type="button" value="µÇÂ½" name="button1" onclick="sub()" >
    <a href="reg.jsp">×¢²á</a>
    </body>
</html>
