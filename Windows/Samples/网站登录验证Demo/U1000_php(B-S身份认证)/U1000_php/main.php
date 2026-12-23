<?php
require_once("shil.php");
require_once("db.php");
session_start();

$callback = isset($_GET['callback']) ? $_GET['callback'] : 'callback';
if (!preg_match('/^[A-Za-z0-9_]+$/', $callback)) {
    $callback = 'callback';
}

$username = isset($_REQUEST["username"]) ? addslashes($_REQUEST["username"]) : '';
$password = isset($_REQUEST["password"]) ? addslashes($_REQUEST["password"]) : '';
$ran = isset($_SESSION["ran"]) ? $_SESSION["ran"] : '';
$randLock32 = isset($_REQUEST["randLock32"]) ? intval($_REQUEST["randLock32"]) : 0;

$rs = $db->Execute("select * from user_key where username='".$username."' and password='".$password."'");

$response = array("result" => "error", "code" => -1, "message" => "未知错误");

if ($rows = $rs->getRows(1))
{
    $row = $rows[0];
    $key1 = intval($row[2]);
    $key2 = intval($row[3]);
    $key3 = intval($row[4]);
    $key4 = intval($row[5]);
    $shildpc = shiled($ran, $key1, $key2, $key3, $key4);

    if ($shildpc == $randLock32) {
        $response = array("result" => "check_ok", "code" => 0, "message" => "验证通过");
    } else {
        $response = array("result" => "check_fail", "code" => 1, "message" => "校验失败");
    }
}
else {
    $response = array("result" => "Err_Name or Pwd", "code" => 2, "message" => "用户名或密码错误");
}

// 设置返回类型
//header('Content-Type: application/javascript; charset=utf-8');
$charset = isset($_REQUEST["charset"]) ? strtoupper($_REQUEST["charset"]) : 'UTF-8';
header("Content-Type: application/javascript; charset=$charset");

// JSON 中文处理
// 保证所有字符串转为 UTF-8
foreach ($response as &$v) {
    if (is_string($v) && !mb_detect_encoding($v, 'UTF-8', true)) {
        $v = iconv('GBK', 'UTF-8//IGNORE', $v);
    }
}

if (version_compare(PHP_VERSION, '5.4.0', '>=')) {
    $json = json_encode($response, JSON_UNESCAPED_UNICODE);
} else {
    $json = json_encode($response);

    if (!function_exists('unicode_to_utf8')) {
        function unicode_to_utf8($matches) {
            return iconv('UCS-2BE', 'UTF-8', pack('H4', $matches[1]));
        }
    }

    if (preg_match('/\\\\u([0-9a-f]{4})/i', $json)) {
        $json = preg_replace_callback('/\\\\u([0-9a-f]{4})/i', 'unicode_to_utf8', $json);
    }
}

// 输出 JSONP
//echo $callback . '(' . $json . ');';
echo $response["result"];
exit;

exit;
?>
