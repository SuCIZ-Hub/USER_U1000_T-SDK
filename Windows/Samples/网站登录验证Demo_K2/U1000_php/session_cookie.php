<?php
// The local page posts back across sites. HTTPS sessions need SameSite=None.
function u1000_configure_session_cookie()
{
    $https = isset($_SERVER['HTTPS']) && strtolower($_SERVER['HTTPS']) !== 'off';
    if (!$https) {
        session_set_cookie_params(0, '/');
    } elseif (version_compare(PHP_VERSION, '7.3.0', '>=')) {
        session_set_cookie_params(array(
            'lifetime' => 0, 'path' => '/', 'secure' => true,
            'httponly' => true, 'samesite' => 'None'
        ));
    } else {
        // PHP 5 has no SameSite option. The path suffix adds the cookie attribute.
        session_set_cookie_params(0, '/; SameSite=None', '', true, true);
    }
}
