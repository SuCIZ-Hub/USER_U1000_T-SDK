<?php
    include('adodb5/adodb.inc.php');
	
	$db = ADONewConnection('access');
	
    $dsn = "Driver={Microsoft Access Driver (*.mdb)};Dbq=".realpath("key.mdb").";Uid=;Pwd=;";
	
	$db->Connect($dsn);
	/*
    $rs = $db->Execute('select * from user_key');

    print "<pre>";
    print_r($rs->GetRows());
    print "</pre>";
*/
?>

