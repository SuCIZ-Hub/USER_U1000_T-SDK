<?php
header('Content-Type: text/html; charset=UTF-8');

$code = isset($_GET['code']) ? $_GET['code'] : '';

$title = '认证失败';
$msg   = '认证失败，请重新操作。';

switch ($code) {
    case 'login':
        $title = '登录失败';
        $msg   = '用户不存在或密码错误。';
        break;
    case 'method':
        $title = '访问方式错误';
        $msg   = '请求方式错误，请从登录页面重新进入，不要直接访问校验页面。';
        break;
    case 'session':
        $title = '会话失效';
        $msg   = '登录会话已失效或认证流程已中断，请重新登录后再试。';
        break;
    case 'post':
        $title = '认证数据缺失';
        $msg   = '未收到认证数据，请确认本地认证服务是否正常。';
        break;
    case 'db':
        $title = '数据库连接失败';
        $msg   = '无法连接 Access 数据库。请检查 PHP ODBC 与 Microsoft Access ODBC 驱动配置。';
        break;
    default:
        $title = '认证失败';
        $msg   = '认证失败，请重新登录后再试。';
        break;
}
?>
<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.01 Transitional//EN">
<html>
  <head>
    <title><?php echo $title; ?></title>
    <meta http-equiv="content-type" content="text/html; charset=utf-8" />
    <meta http-equiv="pragma" content="no-cache">
    <meta http-equiv="cache-control" content="no-cache">
    <meta http-equiv="expires" content="0">
  </head>
  <body>
    <h3><?php echo htmlspecialchars($title, ENT_QUOTES, 'UTF-8'); ?></h3>
    <?php echo htmlspecialchars($msg, ENT_QUOTES, 'UTF-8'); ?><br>
    <br>
    <a href="index.php">返回登录页</a>
  </body>
</html>
