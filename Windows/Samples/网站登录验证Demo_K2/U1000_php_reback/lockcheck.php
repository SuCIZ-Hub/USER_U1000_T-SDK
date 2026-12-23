<?php
// U1000 回调终点：本机 auth_reback.html POST 验证结果到这里，再由服务器完成最终判定。
require_once(dirname(__FILE__) . '/shil.php');
// 与 main.php 保持相同 Cookie 配置，确保 authid 对应的 Session 可在回调请求中读取。
require_once(dirname(__FILE__) . '/session_cookie.php');
u1000_configure_session_cookie();
session_start();

// 回调携带敏感验证结果，只接受本机认证页发起的 POST 请求。
if (!isset($_SERVER['REQUEST_METHOD']) || $_SERVER['REQUEST_METHOD'] !== 'POST') {
    header('Location: error2.php?code=method');
    exit;
}
// authid 是 main.php 生成的一次性随机索引；格式和 Session 存在性都必须通过检查。
$authid = isset($_POST['authid']) ? $_POST['authid'] : '';
if (!preg_match('/^[0-9a-f]{32}$/', $authid) || !isset($_SESSION['auth'][$authid])) {
    header('Location: error2.php?code=session');
    exit;
}
// 本机服务会先报告执行状态；失败时不再继续计算挑战响应。
$status = isset($_POST['status']) ? $_POST['status'] : '';
if ($status === 'error') {
    $code = isset($_POST['error_code']) ? substr($_POST['error_code'], 0, 80) : 'LOCAL_AUTH_FAILED';
    $_SESSION['auth_error'] = array(
        'stage' => isset($_POST['error_stage']) ? substr($_POST['error_stage'], 0, 40) : 'local_auth',
        'code' => $code,
        'message' => isset($_POST['error_message']) ? substr($_POST['error_message'], 0, 500) : 'Local authentication failed'
    );
    unset($_SESSION['auth'][$authid]);
    session_write_close();
    header('Location: error2.php?code=local_auth&local_code=' . urlencode($code));
    exit;
}
if ($status !== 'ok') {
    header('Location: error2.php?code=post');
    exit;
}

// dogfun=3 是 SetLimit 的设置/查询流程，返回 time 与 count，不进入 lock32 挑战校验。
$dogfun = isset($_POST['dogfun']) ? intval($_POST['dogfun']) : 0;
if ($dogfun === 3) {
    $funflag = isset($_POST['funflag']) ? trim($_POST['funflag']) : '';
    $time = isset($_POST['time']) ? trim($_POST['time']) : '';
    $count = isset($_POST['count']) ? trim($_POST['count']) : '';
    if (!preg_match('/^[12]$/', $funflag)
        || !preg_match('/^\d{1,10}$/', $time)
        || !preg_match('/^\d{1,10}$/', $count)
        || (strlen($time) === 10 && strcmp($time, '4294967295') > 0)
        || (strlen($count) === 10 && strcmp($count, '4294967295') > 0)) {
        header('Location: error2.php?code=post');
        exit;
    }
    $_SESSION['limit_result'] = array('funflag' => intval($funflag), 'time' => $time, 'count' => $count);
    unset($_SESSION['auth'][$authid]);
    session_write_close();
    header('Location: limitResult.php');
    exit;
}

// 标准认证流程只接受 dogfun=1 的 lock32，且限制为可安全转换的 32 位整数文本。
if ($dogfun !== 1 || !isset($_POST['lock32'])
    || !preg_match('/^-?\d{1,10}$/', trim($_POST['lock32']))) {
    header('Location: error2.php?code=post');
    exit;
}
// lock32 可能超过有符号 32 位整数上限；这里的 intval 需要 64 位 PHP。
$lock32 = intval($_POST['lock32']);
// 取回 main.php 保存的随机挑战和四组密钥；这些值从不交给客户端。
$data = $_SESSION['auth'][$authid];
// 不论最终比对成功与否，挑战上下文均立即失效，防止同一 authid 被重放。
unset($_SESSION['auth'][$authid]);

// 将本机加密锁返回的 lock32 与服务器用相同输入重算的结果作最终比对。
if ($lock32 !== 0 && shiled(intval($data['ran']), intval($data['key1']),
        intval($data['key2']), intval($data['key3']), intval($data['key4'])) == $lock32) {
    // 成功后签发业务页使用的短期通行标记。
    $_SESSION['ok_token'] = md5(uniqid(rand(), true));
    header('Location: ok.php?token=' . urlencode($_SESSION['ok_token']));
} else {
    header('Location: error1.php');
}
exit;
