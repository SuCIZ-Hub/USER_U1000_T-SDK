<?php
// lockcheck.php - 服务器端最终验证页面
// !!! 本文件开头不要有空格或换行，确保 header 能正常工作

require_once("shil.php");

// 必须与 main.php 使用同一套 Cookie 属性，浏览器才能在本机服务 POST 回调时带回认证 Session。
require_once(dirname(__FILE__) . '/session_cookie.php');
u1000_configure_session_cookie();
session_start();

// -----------------------------
// 1. 只允许 POST 方式访问
// -----------------------------
if ($_SERVER['REQUEST_METHOD'] !== 'POST') {
    header("Location: error2.php?code=method");
    exit;
}

// -----------------------------
// 2. 获取本地上报的 lock32
// -----------------------------
if (!isset($_POST['lock32'])) {
    // 根本没有提交 lock32
    header("Location: error2.php?code=post");
    exit;
}

$lock32_raw = trim($_POST['lock32']);

// 如果提交了，但为空，或不是合法整数，也认为认证数据有问题
if ($lock32_raw === '' || !preg_match('/^-?\d+$/', $lock32_raw)) {
    header("Location: error2.php?code=post");
    exit;
}

// lock32 可能超过有符号 32 位整数上限；这里的 intval 需要 64 位 PHP。
$lock32 = intval($lock32_raw);
// 如果lock32=0 直接判定验证失败
if ($lock32 === 0) {
    header("Location: error1.php");
    exit;
}

// -----------------------------
// 3. 检查本次认证会话(authid)是否存在；Session 中是否有本次认证所需的数据
// -----------------------------
// authid 由 main.php 随机生成，只用于定位服务端保存的本次挑战数据，不携带密钥本身。
if (!isset($_POST["authid"])) {
    header("Location: error2.php?code=authid");
    exit;
}
$authid = $_POST["authid"];

if (!isset($_SESSION["auth"][$authid])) {
    header("Location: error2.php?code=session");
    exit;
}

// -----------------------------
// 4. 根据 authid 取出本次认证会话中的 ran 和 key1~4
// -----------------------------
// ran 与 key1~key4 均未经过浏览器 URL 传递，插件结果需在服务器端用它们重新计算验证。
$ran  = intval($_SESSION["auth"][$authid]["ran"]);
$key1 = intval($_SESSION["auth"][$authid]["key1"]);
$key2 = intval($_SESSION["auth"][$authid]["key2"]);
$key3 = intval($_SESSION["auth"][$authid]["key3"]);
$key4 = intval($_SESSION["auth"][$authid]["key4"]);

// 认证数据使用后立即销毁，防止重放认证（一次一用）
unset($_SESSION["auth"][$authid]);

// -----------------------------
// 5. 使用服务器端 shiled 函数计算期望结果
// -----------------------------
$shildpc = shiled($ran, $key1, $key2, $key3, $key4);

// -----------------------------
// 6. 对比本地加密锁算出的 lock32 与服务器端结果
// -----------------------------
if ($shildpc == $lock32)
{
    // 验证成功后创建短期业务通行标记，再转交真正的业务页面。
    $_SESSION["ok_token"] = md5(uniqid(rand(), true));
    header("Location: ok.php?token=" . urlencode($_SESSION["ok_token"]));//跳转真正的业务页面ok.php(用户自定义)
    exit;
} else {
    header("Location: error1.php");
    exit;
}
?>
