<%@ page language="java" import="java.util.*,java.lang.*" pageEncoding="UTF-8"%>
<%@ taglib uri="http://java.sun.com/jsp/jstl/core" prefix="c" %>
<%
//如果部署在自定义目录，请确保这里获取到的上下文路径正确
String path = request.getContextPath();
String basePath = request.getScheme() + "://" + request.getServerName() + ":" + request.getServerPort() + path + "/";

Integer rand = (int) (Math.random() * 0x7FFFFFFF);
session.setAttribute("ran", rand);
%>
<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.01 Transitional//EN">
<html lang="zh">
  <head>
    <base href="<%=basePath%>">
    <title>My JSP 'index.jsp' starting page</title>
    <meta charset="UTF-8">
    <meta http-equiv="X-UA-Compatible" content="IE=edge">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <script src="https://code.jquery.com/jquery-3.6.0.min.js"></script>
 <!--  <script src="./jquery/jquery-1.7.1.js" ></script> -->
    <script src="./lyfweb.js"></script> 
  </head>
  <body>
    <div id="div_obj"></div>
    <a id="link" href="cdll9x.exe"></a>
    UserName: <input type="text" name="username" id="username">
    PassWord: <input type="password" name="password" id="password">
    <input type="button" value="Login" name="button1" onclick="sub()">
    <a href="reg.jsp">User Registration</a>
  </body>
  <script type="text/javascript">
    var username;
    var password;
    var SendRand = <%= rand %>;
    function sub() {
      username = document.getElementById("username").value;
      password = document.getElementById("password").value;
/*
    getSn().then((sn) => {
    alert("SN: " + sn);
    }).catch((error) => {
    alert(error.message);
    });
*/
     Lock32_Function(SendRand)
    .then((result) => {
        sendVal(result);  
    })
    .catch((error) => {
        alert("Error in Lock32_Function: " + error.message);
    });
   }

    function sendVal(lock32) {
    window.location.href="main.jsp?randLock32="+lock32+"&username="+username+"&password="+password;
  //  var url = "main.jsp?randLock32=" + encodeURIComponent(lock32) + 
  //        "&username=" + encodeURIComponent(username) + 
  //        "&password=" + encodeURIComponent(password);
  //  window.location.href = url;
    }
  </script>
</html>