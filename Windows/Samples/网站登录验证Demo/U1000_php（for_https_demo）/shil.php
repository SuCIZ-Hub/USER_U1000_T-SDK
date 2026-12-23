<?php

	function Dec_to_HexStr($Dec)
	{
		return str_pad(dechex($Dec), 8, "0", STR_PAD_LEFT);
	}
	
	function HighWord($N)
	{
		return hexdec( substr( Dec_to_HexStr($N), 0, 4) );
	}
	
	function LowWord($N)
	{
		return hexdec( substr( Dec_to_HexStr($N), 4, 4) );
	}
	
    function shiled($rnd, $key1, $key2, $key3, $key4)
    {
		$x = $rnd;
		
		$outdata1 = LowWord($rnd);
		$outdata2 = HighWord($rnd);
		
		$x1 = $outdata1;
		$x2 = $outdata2;
		
		$y1 = $x1 ^ $key2;
		$y11 = $x2 ^ $key1;

		$y1 = $y1 + $y11;
		$y1 = $y1 % 65536;

		if ($y1>32767)
		{
			$y1 -= 32767;
		}

		$y1 = $y1 ^16;
		$y1 = $y1 % 65536;

		if ($y1 > 32767)
		{
			$y1 -= 32767;
		}

		$y1 %= $key4;
		$y1 = $y1 % 65536;

		$y = $y1 ^$key3;
		if($y>50000)
		{
			$y = $y - 50000 - 1;
		}
		$y11 = $x1 + $key1;
		$y11 = $y11 % 65536;

		if($y11 > 32767)
		{
			$y11 -= 32767;
		}

		$y22 = $y11 % $key3;
		$y22 = $y22 % 65536;

		$y11 = $key4 ^ $x2;
		$y2 = $y22 ^$y11;

		if($y2>50000)
		{
			$y2 = $y2 - 50000 -1;
		}
		$y ^= $y2;

		$y2 = $y2 % 65536;
		$ReTurnData = $y2;

		$ReTurnData = $ReTurnData << 16;
		$ReTurnData = $ReTurnData ^ $y;
		return $ReTurnData ;
    }
    
?>
