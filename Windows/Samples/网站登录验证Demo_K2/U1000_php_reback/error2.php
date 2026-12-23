<?php
session_set_cookie_params(0, '/');
session_start();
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
    case 'local_auth':
        $title = '本地加密锁调用失败';
        $msg   = '本地认证程序返回了错误。';
        break;
    default:
        $title = '认证失败';
        $msg   = '认证失败，请重新登录后再试。';
        break;
}

$auth_error = null;
if ($code === 'local_auth' && isset($_SESSION['auth_error']) && is_array($_SESSION['auth_error'])) {
    $auth_error = $_SESSION['auth_error'];
    unset($_SESSION['auth_error']);
}
$local_code = '';
if ($code === 'local_auth' && isset($_GET['local_code'])) {
    $local_code = substr($_GET['local_code'], 0, 80);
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
<?php if ($auth_error !== null) { ?>
    错误阶段：<?php echo htmlspecialchars($auth_error['stage'], ENT_QUOTES, 'UTF-8'); ?><br>
    错误代码：<?php echo htmlspecialchars($auth_error['code'], ENT_QUOTES, 'UTF-8'); ?><br>
    错误信息：<?php echo htmlspecialchars($auth_error['message'], ENT_QUOTES, 'UTF-8'); ?><br>
<?php } else if ($local_code !== '') { ?>
    错误代码：<?php echo htmlspecialchars($local_code, ENT_QUOTES, 'UTF-8'); ?><br>
<?php } ?>
    <br>
    <a href="index.php">返回登录页</a>
  </body>
</html>
