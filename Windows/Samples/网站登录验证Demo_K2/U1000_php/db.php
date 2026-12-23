<?php
    require_once(dirname(__FILE__) . '/adodb5/adodb.inc.php');

    /*
     * This demo uses the Windows Access ODBC driver.  Do not rely on the
     * PHP process working directory here: IIS may use a different one.
     */
    $databaseFile = dirname(__FILE__) . DIRECTORY_SEPARATOR . 'key.mdb';
    $db_connection_error = '';
    $db = ADONewConnection('access');

    if (!is_file($databaseFile)) {
        $db_connection_error = '找不到数据库文件 key.mdb。';
    } else {
        $dsn = "Driver={Microsoft Access Driver (*.mdb)};Dbq=" . $databaseFile . ";Uid=;Pwd=;";
        if (!$db->Connect($dsn)) {
            $db_connection_error = '无法连接 Access 数据库：' . $db->ErrorMsg()
                . '。请确认 PHP 已启用 ODBC，并安装了与 PHP 位数一致的 Microsoft Access ODBC 驱动。';
        }
    }
?>
