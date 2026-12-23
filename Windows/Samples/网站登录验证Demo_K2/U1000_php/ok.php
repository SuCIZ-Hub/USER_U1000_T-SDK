<?php
session_set_cookie_params(0, '/');
session_start();

if (
    !isset($_GET["token"]) ||
    !isset($_SESSION["ok_token"]) ||
    $_GET["token"] !== $_SESSION["ok_token"]
) {
    die("Access Denied");
}

// 使用后立即失效
unset($_SESSION["ok_token"]);
?>

<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.01 Transitional//EN">
<html>
  <head>
    
  <title>starting page</title>
  <meta http-equiv="content-type" content="text/html; charset=utf-8" />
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
    正确<br>
  </body>
</html>
