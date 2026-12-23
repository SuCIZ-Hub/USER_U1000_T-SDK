<?php
// 登录认证入口：账号密码校验 -> 保存一次性挑战上下文 -> 跳转本机 U1000 插件认证页
require_once(dirname(__FILE__) . '/db.php');
require_once(dirname(__FILE__) . '/secure_random.php');
require_once(dirname(__FILE__) . '/session_cookie.php');
u1000_configure_session_cookie();
session_start();

if ($db_connection_error !== '') {
    header('Location: error2.php?code=db');
    exit;
}

// 第一层校验：先用服务端数据库验证网站账号和密码。
$username = isset($_POST['username']) ? $_POST['username'] : '';
$password = isset($_POST['password']) ? $_POST['password'] : '';
$sql = 'select [username],[password],[key1],[key2],[key3],[key4] from [user_key] where [username]='
    . $db->qstr($username) . ' and [password]=' . $db->qstr($password);
$rs = $db->Execute($sql);
if (!$rs || !($rows = $rs->getRows(1))) {
    header('Location: error2.php?code=login');
    exit;
}
$row = $rows[0];

// 第二层校验的挑战数据：随机 ran 由插件参与验证；authid 用于把回调与本次 Session 绑定。
// authid 仅作索引，不携带密钥；真正参与后续校验的 key1~key4 只保存在服务端 Session 中。
$rand = u1000_secure_int32();
$authidBytes = u1000_secure_random_bytes(16);
if ($rand === false || $authidBytes === false) {
    die('A secure random source is required.');
}
$authid = bin2hex($authidBytes);
// lockcheck.php 回调时按 authid 取回这份上下文，核对插件回传的验证结果和本次挑战值。
$_SESSION['auth'][$authid] = array(
    'ran' => $rand,
    'key1' => intval($row[2]),
    'key2' => intval($row[3]),
    'key3' => intval($row[4]),
    'key4' => intval($row[5]),
    'username' => $username,
    'time' => time()
);

// 指定本次要由 U1000 执行的操作
// U1000: 1 = Lock32_Function, 3 = SetLimit. InitiateLock is internal to the local service.
$dogfun = 1;
$dogSn = 0;
$funflag = 2; // Used only with dogfun=3: 1=set, 2=query.
$dynamicPassword = ''; // Supply the U1000 dynamic password when using dogfun=3.
$https = isset($_SERVER['HTTPS']) && strtolower($_SERVER['HTTPS']) !== 'off';
$scheme = $https ? 'https' : 'http';
$host = isset($_SERVER['HTTP_HOST']) ? $_SERVER['HTTP_HOST'] : $_SERVER['SERVER_NAME'];
// 插件完成硬件校验后回调本地址；lockcheck.php 再使用 Session 中的密钥完成服务端复核。（这里Demo程序用的是lockcheck.php，用户根据自己方案部署修改URL地址和页面名称）
$serverUrl = $scheme . '://' . $host . '/U1000_php/lockcheck.php';
//$serverUrl   = 'https://www.suciz.com/U1000_php/lockcheck.php';  //也可以直接写真实URL地址，更保险,避免服务器重定向操作。
// 这里传给终端机认证服务的是挑战标识和操作参数；密钥不会出现在 URL 中。
$query = http_build_query(array(
    'authid' => $authid,
    'ran' => $rand,
    'sn' => $dogSn,
    'dogfun' => $dogfun,
    'funflag' => $funflag,
    'password' => $dynamicPassword,
    'server' => $serverUrl
));
// 写入 Session 后立即释放锁，避免认证页回调 lockcheck.php 时被当前请求阻塞。
session_write_close();
// 调用链：main.php -> 加密锁调用入口auth.html/17681 -> lockcheck.php -> 业务结果页面。
header('Location: http://127.0.0.1:17681/auth.html?' . $query);
exit;
