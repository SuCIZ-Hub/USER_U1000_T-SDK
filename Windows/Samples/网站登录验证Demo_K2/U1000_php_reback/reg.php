<?php
require_once(dirname(__FILE__)."/db.php");

$register_error = '';
$username = isset($_POST["username"]) ? trim($_POST["username"]) : '';
if ($username !== '')
{
	$password = isset($_POST["password"]) ? $_POST["password"] : '';
	$key1 = isset($_POST["key1"]) ? intval($_POST["key1"]) : 0;
	$key2 = isset($_POST["key2"]) ? intval($_POST["key2"]) : 0;
	$key3 = isset($_POST["key3"]) ? intval($_POST["key3"]) : 0;
	$key4 = isset($_POST["key4"]) ? intval($_POST["key4"]) : 0;

	// 使用 ADOdb 的字符串转义，兼容 Access 中的单引号。
	$username_sql = $db->qstr($username);
	$password_sql = $db->qstr($password);

	// 检查用户是否已注册。
	$rs = $db->Execute("select [username] from [user_key] where [username]=".$username_sql);
	if ($rs === false) {
		$register_error = '检查用户名失败：'.$db->ErrorMsg();
	} else if (!$rs->EOF) {
		$register_error = '用户名已存在，请重新注册';
	} else {
		$sql = "insert into [user_key] ([username],[password],[key1],[key2],[key3],[key4]) values (".
			$username_sql.",".$password_sql.",".$key1.",".$key2.",".$key3.",".$key4.")";
		$rs = $db->Execute($sql);
		if ($rs !== false) {
			header("Location: index.php");
			exit;
		} else {
			$register_error = '注册数据写入失败：'.$db->ErrorMsg();
		}
	}
}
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

<?php if ($register_error !== '') { ?>
  <h3 style="color:#F00"><?php echo htmlspecialchars($register_error, ENT_QUOTES); ?></h3>
<?php } ?>
  <form id="form_reg" method="post" action="reg.php">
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
