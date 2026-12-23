<%@ Page Language="C#" AutoEventWireup="true" CodeFile="login.aspx.cs" Inherits="login" %>

<!DOCTYPE html PUBLIC "-//W3C//DTD XHTML 1.0 Transitional//EN" "http://www.w3.org/TR/xhtml1/DTD/xhtml1-transitional.dtd">

<html xmlns="http://www.w3.org/1999/xhtml">
<head runat="server">
<meta http-equiv="Content-Type" content="text/html; charset=utf-8" />
<title>登录 - C#</title>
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
    
    $.post ('./login.aspx', {
        type : 'login',
        username : $('#username').val (),
        password : $('#password').val (),
        encrypt : $('#encrypt').val ()
    },
    function (result) {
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
