<?php
/**
 * 返回来自操作系统安全随机源的字节。
 *
 * PHP 7 及以上版本推荐直接使用：
 *   $ran = random_int(-2147483648, 2147483647);
 *   $authid = bin2hex(random_bytes(16));
 *
 * 当前兼容 PHP 5.2-5.6：PHP 5.3+ 优先使用 OpenSSL；PHP 5.2
 * 仅在 Linux/Unix 且 mcrypt 能读取 /dev/urandom 时可用。Windows 的
 * PHP 5.2 没有上述可靠接口，应升级到至少 PHP 5.3 并启用 OpenSSL。
 * 所有安全随机源都不可用时必须终止认证，不能退回 rand() 或 mt_rand()。
 */
function u1000_secure_random_bytes($length)
{
    $length = intval($length);
    if ($length < 1) {
        return false;
    }

    if (function_exists('random_bytes')) {
        try {
            return random_bytes($length);
        } catch (Exception $e) {
            return false;
        }
    }

    if (function_exists('openssl_random_pseudo_bytes')) {
        $strong = false;
        $bytes = openssl_random_pseudo_bytes($length, $strong);
        if ($bytes !== false && $strong === true && strlen($bytes) === $length) {
            return $bytes;
        }
    }

    if (function_exists('mcrypt_create_iv') && defined('MCRYPT_DEV_URANDOM')) {
        $bytes = @mcrypt_create_iv($length, MCRYPT_DEV_URANDOM);
        if ($bytes !== false && strlen($bytes) === $length) {
            return $bytes;
        }
    }

    return false;
}

/** 生成均匀分布的有符号 32 位挑战值。 */
function u1000_secure_int32()
{
    $bytes = u1000_secure_random_bytes(4);
    if ($bytes === false) {
        return false;
    }

    $parts = unpack('Nvalue', $bytes);
    $value = $parts['value'];
    if ($value > 2147483647) {
        $value -= 4294967296;
    }

    return intval($value);
}
?>
