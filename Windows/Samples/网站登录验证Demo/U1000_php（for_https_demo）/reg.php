<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.01 Transitional//EN">
<html>
  <head>
    
    <title>starting page</title>
	<meta http-equiv="content-type" content="text/html; charset=gb2312" />
	<meta http-equiv="pragma" content="no-cache">
	<meta http-equiv="cache-control" content="no-cache">
	<meta http-equiv="expires" content="0">    
	<meta http-equiv="keywords" content="keyword1,keyword2,keyword3">
	<meta http-equiv="description" content="This is my page">
	<!--
	<link rel="stylesheet" type="text/css" href="styles.css">
	-->

    </head>
  <body> 
  
<?php
require_once("db.php");

$username = addslashes(@$_REQUEST["username"]);
if (!empty($username))
{
	$password = addslashes($_REQUEST["password"]);
	$key1 = intval($_REQUEST["key1"]);
	$key2 = intval($_REQUEST["key2"]);
	$key3 = intval($_REQUEST["key3"]);
	$key4 = intval($_REQUEST["key4"]);

	//检查用户是否已注册
	$rs = $db->Execute("select * from user_key where username='".$username."'");
	if ($rows = $rs->getRows(1)){
		printf("<h3 style='color:#F00'>用户名已存在，请重新注册</h3>");
	}else{
		$rs = $db->Execute("insert into user_key values('".$username."','".$password."',".$key1.",".$key2.",".$key3.",".$key4.")");
		if ($rs){
			header("Location: index.php");
		}else
		{
		}
	}
}
?>
  <form id="form_reg" method="post">
	username<input type="text" name="username" id="username" />
	password<input type="text" name="password" id="password" />
	key1<input type="text" name="key1" id="key1" />
	key2<input type="text" name="key2" id="key2" />
	key3<input type="text" name="key3" id="key3" />
	key4<input type="text" name="key4" id="key4" />
	<input type="submit" value="注册"/>	
  </form>
  </body>
</html>
