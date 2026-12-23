<?php
    require_once(dirname(__FILE__).'/adodb5/adodb.inc.php');

    $db_file = dirname(__FILE__).'/key.mdb';
    if (!file_exists($db_file)) {
        die('Database file not found: '.htmlspecialchars($db_file, ENT_QUOTES));
    }

    /* Access must update the MDB and create its lock file in this directory. */
    if (!is_writable($db_file) || !is_writable(dirname($db_file))) {
        die('Database is not writable. Please grant the Apache/PHP account Modify permission on key.mdb and its directory.');
    }

	$db = ADONewConnection('access');

    $dsn = "Driver={Microsoft Access Driver (*.mdb)};Dbq=".$db_file.";Uid=;Pwd=;";

	if (!$db->Connect($dsn)) {
        die('Database connection failed: '.htmlspecialchars($db->ErrorMsg(), ENT_QUOTES));
    }
	/*
    $rs = $db->Execute('select * from user_key');

    print "<pre>";
    print_r($rs->GetRows());
    print "</pre>";
*/
?>

