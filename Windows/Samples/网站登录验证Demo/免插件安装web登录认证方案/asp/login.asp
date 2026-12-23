<%@LANGUAGE="VBSCRIPT" CODEPAGE="936"%>
<!-- #include file = "./lib/common/ComUtils.asp" -->
<!-- #include file = "./lib/encrypt/ShieldPC.asp" -->

<%
    types = Request ("type")
    if types = "login" then
        dim connstr, db
        db = "db/key.mdb"
        connstr = "DRIVER={Microsoft Access Driver (*.mdb)};PWD=;DBQ=" & server.mappath(db)
        set conn=server.createobject("ADODB.CONNECTION")
        conn.open connstr

        username=Request ("username")
        password=Request ("password")
        encrypt=Request ("encrypt")

        set rs = conn.execute("SELECT key1, key2, key3, key4 FROM user_key WHERE username = '" + username + "' AND password = '" + password + "'", 1, 1)
        if not rs.eof then
            dim key1,key2,key3,key4

            key1=rs("key1")
            key2=rs("key2")
            key3=rs("key3")
            key4=rs("key4")

            dim nettime
            nettime = CLng (ToUnixTime (getNetTime(), +8) / 60)
            enc = CStr (shieldpc (nettime, key1, key2, key3, key4))
            if enc = encrypt then
                Response.write ("0")
                Response.end ()
            else
                Response.write ("1")
                Response.end ()
            end if
        else
            Response.write ("2")
            Response.end ()
        end if
    end if
%>
<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.01 Transitional//EN">
<html>
<head>
<meta http-equiv="Content-Type" content="text/html; charset=gb2312"/>
<title>登录 - asp</title>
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
    
    $.post ('./login.asp', {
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
