<%
	'参数范围是&H0000-&HFFFF的LONG类型, 返回其左移16位结果的16进制表示的字符串，所以返回范围是00000000-FFFF0000,返回字符串，不带&H 
	'即(long( N << 16))
	Function hexN_ShiftLeft16(ByVal N)
		Dim hexN
		hexN = Hex(N)
		
		'0填充至8字节，即得到 dataRand的16进制格式
		hexN_ShiftLeft16 = hexN & "0000"
		hexN_ShiftLeft16 = CLng("&H" & hexN_ShiftLeft16)
	End Function
	
	'参数是LONG类型，返回其16进制表示的字符串,返回范围是00000000-FFFFFFFF,返回字符串，不带&H
	Function hexN(ByVal N)
		hexN = Hex(N)
		
		'0填充至8字节，即得到 dataRand的16进制格式
		hexN = Replace(Space(8 - Len( hexN )) & hexN, " ", "0")
	End Function

	'即c++中的，(unsigned long)((N & 0xFFFF0000) >> 16)
	Function hexHigh(ByVal N)
		hexHigh = CLng("&H" & Left(hexN(N), 4))		'注意&H,表示字符串是16进制表示
	End Function

	'即c++中的，(unsigned long)(N & 0x0000FFFF)
	Function hexLow(ByVal N)
		hexLow = CLng("&H" & Right(hexN(N), 4))
	End Function
	
	Function shieldpc(ByVal dataRand, ByVal key1, ByVal key2, ByVal key3, ByVal key4)
		Dim y1, y2, y22, y11
		
		dataHigh = hexHigh(dataRand)
		dataLow = hexLow(dataRand)
		
		y1 = dataLow Xor key2
		y11 = dataHigh Xor key1

		y1 = y1 + y11
		y1 = y1 Mod 65536
		
		If y1 > 32767 Then
			y1 = y1 - 32767
		End If
		
		y1 = y1 Xor 16
		y1 = ( y1 Mod 65536)		'(unsigned short int)
		
		if y1 > 32767 then
			y1 = y1 - 32767
		end if

		y1 = (y1 Mod key4)
		y1 = (y1 Mod 65536) 	'(unsigned short int)
		
		y = y1 Xor key3
		y = ( y Mod 65536) '(unsigned short int)

		if y > 50000 then 
			y = y - 50000 - 1
		end if

		y11 = dataLow + key1
		y11 = y11 Mod 65536

		If y11 > 32767 Then
			y11 = y11 - 32767
		End If

		y22 = y11 Mod key3
		y22 = ( y22 Mod 65536)

		y11 = key4 Xor dataHigh
		y11 = ( y11 Mod 65536)

		y2 = y22 Xor y11
		if y2 > 50000 then
			y2 = y2 - 50000- 1
		end if
		
		y = y Xor y2
		y2 = (y2 Mod 65536)

		y2 = hexN_ShiftLeft16(y2)

		shieldpc = y2 Xor y
	End Function
	%>