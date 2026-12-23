<?php
require_once ("./lib/db/db.php");
require_once ("./lib/common/ComUtils.php");
require_once ("./lib/encrypt/shil.php");

session_start ();

if (!isset ($_POST['type']))
    $type = "";
else
    $type = $_POST['type'];

if (!empty ($type))
{
    $username = $_POST['username'];
    $password = $_POST['password'];
    $encrypt = $_POST['encrypt'];
    
    $sql = "SELECT key1, key2, key3, key4 FROM user_key WHERE "
        . "username = '" . $username . "' AND "
        . "password = '" . $password . "'";
    $rs = $db->Execute ($sql);

    if ($rows = $rs->getRows ())
    {
    	$row = $rows[0];
        $key1 = $row[0];
        $key2 = $row[1];
        $key3 = $row[2];
        $key4 = $row[3];

        $nettime = intval (getNetTime () / 60);
        if (!empty ($nettime))
            $_SESSION['nettime'] = $nettime;
        else
            $nettime = $_SESSION['nettime'];

        $enc = shiled ($nettime, $key1, $key2, $key3, $key4);
        $encplus = shiled ($nettime+1, $key1, $key2, $key3, $key4);
        $encminus = shiled ($nettime-1, $key1, $key2, $key3, $key4);

        if ($enc == $encrypt || $encplus == $encrypt || $encminus== $encrypt)
            die ("0");
        else
            die ("1");
    }
    else
    {
        die ("2");
    }
}

$db->Disconnect ();
?>
<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.01 Transitional//EN">
<html>
<head>
<meta http-equiv="Content-Type" content="text/html; charset=utf-8"/>
<title>登录 - php</title>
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
    
    $.post ('./login.php', {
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
