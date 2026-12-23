<?php
session_set_cookie_params(0, '/');
session_start();

if (!isset($_SESSION['limit_result']) || !is_array($_SESSION['limit_result'])) {
    header("Location: error2.php?code=session");
    exit;
}

$result = $_SESSION['limit_result'];
unset($_SESSION['limit_result']);
session_write_close();

$funflag = isset($result['funflag']) ? intval($result['funflag']) : 0;
$time = isset($result['time']) ? $result['time'] : '0';
$count = isset($result['count']) ? $result['count'] : '0';
$operation = ($funflag === 1) ? '设置限制' : '查询限制';
$countText = ($count === '4294967295' || $count === '-1') ? '无限次' : $count;

// SetLimit 查询返回的 time 与官方 Demo 的定义一致：
// 普通值是从 1970-01-01 00:00:00 UTC 起累计的分钟数；
// 0 表示剩余时长为 0，0xFFFFFFFF 表示无限时。
$timeText = '';
if ($time === '4294967295') {
    $timeText = '无限时';
} elseif ($time === '0') {
    $timeText = '剩余时长：0分钟';
} else {
    // 分开累加天和分钟，兼容 32 位 PHP，避免分钟转 Unix 秒数时溢出。
    $minutes = (float)$time;
    $date = new DateTime('1970-01-01 00:00:00', new DateTimeZone('UTC'));
    $date->modify('+' . sprintf('%.0f', floor($minutes / 1440)) . ' days');
    $date->modify('+' . sprintf('%.0f', fmod($minutes, 1440)) . ' minutes');
    $date->setTimezone(new DateTimeZone('Asia/Shanghai'));
    $timeText = '到期时间：' . $date->format('Y-m-d H:i:s') . '（北京时间）';
}
?>
<!DOCTYPE HTML>
<html>
<head>
    <meta charset="UTF-8">
    <title>加密锁限制操作结果</title>
    <meta http-equiv="pragma" content="no-cache">
    <meta http-equiv="cache-control" content="no-cache">
    <meta http-equiv="expires" content="0">
</head>
<body>
<?php if ($funflag === 1) { ?>
    <h3>设置成功</h3>
<?php } else { ?>
    <h3>加密锁限制操作成功</h3>
    操作：<?php echo htmlspecialchars($operation, ENT_QUOTES, 'UTF-8'); ?><br>
    时限：<?php echo htmlspecialchars($timeText, ENT_QUOTES, 'UTF-8'); ?><br>
    剩余次数：<?php echo htmlspecialchars($countText, ENT_QUOTES, 'UTF-8'); ?><br>
<?php } ?>
    <br>
    <a href="index.php">返回登录页</a>
</body>
</html>
