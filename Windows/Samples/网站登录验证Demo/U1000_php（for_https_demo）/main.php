<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.01 Transitional//EN">
<html>
  <head>
    <title>starting page</title>
	<meta http-equiv="pragma" content="no-cache">
	<meta http-equiv="content-type" content="text/html; charset=gb2312" />
	<meta http-equiv="cache-control" content="no-cache">
	<meta http-equiv="expires" content="0">    
	<meta http-equiv="keywords" content="keyword1,keyword2,keyword3">
	<meta http-equiv="description" content="This is my page">
  </head>
  
<?php
require_once("shil.php");
require_once("db.php");
session_start();

$key1 = 0;
$key2 = 0;
$key3 = 0;
$key4 = 0;
	
$username = addslashes($_REQUEST["username"]);
$password = addslashes($_REQUEST["password"]);

$ran = @($_SESSION["ran"]);
$randLock32 = intval($_REQUEST["randLock32"]);
$rs = $db->Execute("select * from user_key where username='".$username."' and password='".$password."'");

if ($rows = $rs->getRows(1))
{
	$row = $rows[0];
	$key1 = intval($row[2]);
	$key2 = intval($row[3]);
	$key3 = intval($row[4]);
	$key4 = intval($row[5]);
	
	$shildpc = shiled($ran, $key1, $key2, $key3, $key4);

	if ($shildpc == $randLock32)
	{
		header("Location: ok.php");
	}
	else
	{
		header("Location: error1.php");
	}
}
else
{
	header("Location: error2.php");
}
  	
?>
  <body> 
    <br>
  </body>
</html>
