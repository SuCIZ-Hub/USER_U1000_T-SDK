<%@ page language="java" import="java.util.*,java.sql.*" pageEncoding="gb2312"%>
<%@ page import="org.apache.commons.net.ntp.NTPUDPClient"%>
<jsp:useBean id="Lock" scope="application" class="com.shil" />
<jsp:useBean id="Utils" scope="application" class="com.ComUtils" />
<%
    String type = request.getParameter ("type");

    if (type != null && type.equals ("login")) {
        String username=request.getParameter ("username");
        String password=request.getParameter ("password");
        String encrypt=request.getParameter ("encrypt");

        try{
            Class.forName ("sun.jdbc.odbc.JdbcOdbcDriver");
        }
        catch (Exception e) {
            e.printStackTrace();
        }

        try{
            String url="jdbc:odbc:driver={Microsoft Access Driver (*.mdb)};DBQ=" + request.getRealPath ("./db/key.mdb");
            Connection conn = DriverManager.getConnection (url);
            Statement sta = conn.createStatement ();
            ResultSet resu = sta.executeQuery ("SELECT key1, key2, key3, key4  FROM user_key WHERE username = '" + username + "' AND password = '" + password + "'");
            if (resu.next ()) {
                Integer key1 = Integer.valueOf (resu.getString ("key1"));
                Integer key2 = Integer.valueOf (resu.getString ("key2"));
                Integer key3 = Integer.valueOf (resu.getString ("key3"));
                Integer key4 = Integer.valueOf (resu.getString ("key4"));

                long nettime = Utils.getNetTime () / 60;
                String enc = Lock.shiled ((int)nettime, key1, key2, key3, key4) + "";

                if (enc.equals (encrypt)) {
                    out.println ("0");
                    return;
                }
                else{
                    out.println ("1");
                    return;
                }
            }
            else {
                out.println ("2");
                return;
            }
        }
        catch(Exception e) {
            out.println ("3");
            return;
        }
   }
%>
<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.01 Transitional//EN">
<html>
<head>
<meta http-equiv="Content-Type" content="text/html; charset=gb2312"/>
<title>登录 - jsp</title>
<meta http-equiv="pragma" content="no-cache" />
<meta http-equiv="cache-control" content="no-cache" />
<meta http-equiv="expires" content="0" />
<script type="text/javascript" src="./js/jquery/jquery-1.7.1.js"></script>
<script type="text/javascript">
<!--
function onLogin () {
    if ($('#username').val () == '') {
        alert ('请输入用户名！');
        $('#username').focus ();
        return;
    }
    if ($('#password').val () == '') {
        alert ('请输入密码！');
        $('#password').focus ();
        return;
    }
    if ($('#encrypt').val () == '') {
        alert ('请输入加密狗值！');
        $('#encrypt').focus ();
        return;
    }
    
    $.post ('./login.jsp', {
        type : 'login',
        username : $('#username').val (),
        password : $('#password').val (),
        encrypt : $('#encrypt').val ()
    },
    function (result) {
        result = result.replace (/\r/g, "").replace (/\n/g, "");

            switch (result) {
            case "0":
                alert ("登录成功！");
                break;

            case "1":
                alert ("与加密狗校验失败！");
                break;

            case "2":
                alert ("用户名或者密码错误！");
                break;

            default:
                alert ("未知错误！");
                break;
        }
    });
}
//-->
</script>
</head>

<body>
<center>
    <div style="width: 600px; height: 320px; padding: 16px; border: 1px solid gray;">
        <div style="width: 240px; text-align: left; ">
            <p>用户名：</p>
            <p>
                <input type="text" id="username" name="username" maxlength="128" style="width: 100%;" />
            </p>
            <p>密码：</p>
            <p>
                <input type="password" id="password" name="password" maxlength="128" style="width: 100%;" />
            </p>
            <p>加密狗：</p>
            <p>
                <input type="text" id="encrypt" name="encrypt" maxlength="128" style="width: 100%;" />
            </p>
            <p>
                <input type="button" value=" 登录 " style="width: 75px; height: 25px;" onclick="onLogin();" />
            </p>
        </div>
    </div>
</center>
</body>
</html>
