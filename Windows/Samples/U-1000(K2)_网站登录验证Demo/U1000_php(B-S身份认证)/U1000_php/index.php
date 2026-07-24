
<!DOCTYPE html>
<html>
  <head>
    <meta http-equiv="Content-Type" content="text/html; charset=gb2312" />

    <title>starting page</title>
	<meta http-equiv="pragma" content="no-cache">
	<meta http-equiv="cache-control" content="no-cache">
	<meta http-equiv="expires" content="0">    
	<meta http-equiv="keywords" content="keyword1,keyword2,keyword3">
	<meta http-equiv="description" content="This is my page">

	<script src="https://code.jquery.com/jquery-3.6.0.min.js"></script>
  <!--  <script src="./jquery/jquery-1.7.1.js" ></script> -->
	<script src="lyfweb.js" ></script>
  </head>
<?php

session_start();
$maxRand = mt_getrandmax();
$sign = rand(0, 1) > 0 ? 1 : -1;
$rand = mt_rand() * $sign;		//随机数范围 -2^31 ~ +2^31
$_SESSION["ran"] = $rand;
?>
<script language="javascript">
var username;
var password;
function sub()
{
	username=document.getElementById("username").value ;
	password=document.getElementById("password").value ;

	Lock32_Function(<?php echo $rand; ?>)
    .then((result) => {
        sendVal(result);  
    })
    .catch((error) => {
        alert("Error in Lock32_Function: " + error.message);
    });
}

function sendVal(lock32)
{
	window.location.href="main.php?randLock32="+lock32+"&username="+username+"&password="+password;
}

</script>

  <body>
	<div id="div_obj"></div>		

    用户名 <input type="text" name="username" id="username">
    密码 <input type="password" name="password" id="password">
    <input type="button" value="登陆" name="button1" onclick="sub()" >
    <a href="reg.php">注册</a>
    </body>
</html>
