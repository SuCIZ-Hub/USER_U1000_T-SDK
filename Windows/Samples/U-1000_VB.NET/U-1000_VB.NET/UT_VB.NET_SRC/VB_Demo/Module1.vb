Module Module1
    'C prototype:BOOL InitiateLock(unsigned long uSerial);初始化加密锁函数
    Declare Function InitiateLock Lib "cdll8.dll" (ByVal uSerial As Int32) As Int32

    'C prototype:BOOL CALLAPI Lock32_Function(unsigned long uRandomNum,unsigned long *puRet,unsigned long uSerial);
    Declare Function Lock32_Function Lib "cdll8.dll" (ByVal X As Int32, ByRef puRet As Int32, ByVal uSerial As Int32) As Int32

    'C prototype:unsigned long ShieldPC(unsigned long uRandomNum,unsigned short int uKey1,unsigned short int uKey2, unsigned short int uKey3,unsigned short int uKey4);
    'Declare Function ShieldPC Lib "cdll8.dll" Alias "ShieldPC" (ByVal X As Int32, ByVal key1 As Int32, ByVal key2 As Int32, ByVal key3 As Int32, ByVal key4 As Int32) As Int32

    'C prototype:BOOL Counter(char *pszPsd,unsigned long uSerial,unsigned long uMini,unsigned long uSign,unsigned long *uCount);
    Declare Function Counter Lib "cdll8.dll" (ByVal pszPsd As String, ByVal uSerial As Int32, ByVal Umini As Int32, ByVal uSign As Int32, ByRef uCount As Int32) As Int32

    'C prototype:BOOL SetLock(unsigned long uFunction, unsigned long *puParam,unsigned long uParam,char *pszParam,char *pszPsd,unsigned long uSerial,unsigned long uMini);
    Declare Function SetLock Lib "cdll8.dll" (ByVal uFunction As Int32, ByRef puParam As Int32, ByVal uParam As Int32, ByVal pszParam As String, ByVal pszPsd As String, ByVal uSerial As Int32, ByVal Umini As Int32) As Int32

    'C prototype:BOOL WriteLock(unsigned long uAddr,void *Buffer,char *pszPsd,unsigned long uSerial,unsigned long uMini);
    Declare Function WriteLock Lib "cdll8.dll" (ByVal uAddr As Int32, ByRef Buffer As Int32, ByVal pszPsd As String, ByVal uSerial As Int32, ByVal Umini As Int32) As Int32
    Declare Function WriteLock Lib "cdll8.dll" (ByVal uAddr As Int32, ByVal Buffer As String, ByVal pszPsd As String, ByVal uSerial As Int32, ByVal Umini As Int32) As Int32
    Declare Function WriteLockEx Lib "cdll8.dll" (ByVal uAddr As Int32, ByVal Buffer As String, ByVal iBufLen As Integer, ByVal pszPsd As String, ByVal uSerial As Int32, ByVal Umini As Int32) As Int32


    'C prototype:BOOL ReadLock(unsigned long uAddr,void *pBuffer,char *pszPsd,unsigned long uSerial,unsigned long uMini);
    Declare Function ReadLock Lib "cdll8.dll" (ByVal uAddr As Int32, ByRef pBuffer As Int32, ByVal pszPsd As String, ByVal uSerial As Int32, ByVal Umini As Int32) As Int32
    Declare Function ReadLock Lib "cdll8.dll" (ByVal uAddr As Int32, ByVal pBuffer As String, ByVal pszPsd As String, ByVal uSerial As Int32, ByVal Umini As Int32) As Int32
    Declare Function ReadLockEx Lib "cdll8.dll" (ByVal uAddr As Int32, ByVal pBuffer As String, ByVal iBufLen As Integer, ByVal pszPsd As String, ByVal uSerial As Int32, ByVal Umini As Int32) As Int32


    'C prototype:BOOL ReadTime(time_t *ptTime,char *pszPsd,unsigned long uSerial,unsigned long uMini);
    Declare Function ReadTime Lib "cdll8.dll" (ByRef lockdata As Int32, ByVal password As String, ByVal SerialOk As Int32, ByVal mini As Int32) As Int32

    'C prototype:OOL ResetTime(char* pszPsd,unsigned long uSerial,unsigned long uMini);
    Declare Function ResetTime Lib "cdll8.dll" (ByVal password As String, ByVal Serial As Int32, ByVal mini As Int32) As Int32

    'unsigned long LYFGetLastErr();
    Declare Function LYFGetLastErr Lib "cdll8.dll" () As Int32

    'BOOL SetLedTime(In unsigned short Led_on , unsigned short Led_Time, unsigned char flag, const char* password, unsigned long uSerial,unsigned long uMini);
    Declare Function SetLedTime Lib "cdll8.dll" (ByVal Led_on As Short, ByVal Led_Time As Short, ByVal flag As Short, ByVal password As String, ByVal uSerial As Integer, ByVal mini As Integer) As Integer

    Public SerialOK As Int32
    Public m_bReadDogTime As Boolean

    '----------------------------------------------------------------------------------------
    '函数功能：加密锁校验函数
    '参数1：outdata随机数
    '参数2：key1
    '参数3：key2
    '参数4：key3
    '参数5：key4
    '----------------------------------------------------------------------------------------
    Function shieldpc(ByVal dataRand, ByVal key1, ByVal key2, ByVal key3, ByVal key4)
        Dim y, y1, y2, y22, y11
        Dim dataHigh, dataLow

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
        y1 = (y1 Mod 65536)         '(unsigned short int)

        If y1 > 32767 Then
            y1 = y1 - 32767
        End If

        y1 = (y1 Mod key4)
        y1 = (y1 Mod 65536)     '(unsigned short int)

        y = y1 Xor key3
        y = (y Mod 65536)  '(unsigned short int)

        If y > 50000 Then
            y = y - 50000 - 1
        End If

        y11 = dataLow + key1
        y11 = y11 Mod 65536

        If y11 > 32767 Then
            y11 = y11 - 32767
        End If

        y22 = y11 Mod key3
        y22 = (y22 Mod 65536)

        y11 = key4 Xor dataHigh
        y11 = (y11 Mod 65536)

        y2 = y22 Xor y11
        If y2 > 50000 Then
            y2 = y2 - 50000 - 1
        End If

        y = y Xor y2
        y2 = (y2 Mod 65536)

        y2 = hexN_ShiftLeft16(y2)

        shieldpc = Xor2(y2, y)
    End Function

    Function Xor2(ByVal A, ByVal B)
        'and2=(A\65536 and B\65536) *65536 + ( (A mod 65536) and (B mod 65536) )  '使用\ 或 mod 就溢出
        REM 求A,B的异或值

        REM &hFFFF

        Dim nShiftNum, highA, lowA, highB, lowB, highRet, lowRet, bSigned, highRet_UnSign, ret_Unsigned, ret_Signed, hignRet

        nShiftNum = 65536


        REM 分别求A，B的高2字节,低2字节
        highA = Int(A / nShiftNum)
        lowA = A - Int(A / nShiftNum) * nShiftNum
        highB = Int(B / nShiftNum)
        lowB = B - Int(B / nShiftNum) * nShiftNum

        REM A,B的高字节部分和低字节部分，分别异或
        highRet = highA Xor highB
        lowRet = lowA Xor lowB

        REM 保存符号位
        bSigned = highRet And &H8000

        REM 高字节部分，去掉符号位
        highRet_UnSign = highRet And &H7FFF

        REM 求A,B的异或值，等于高低字节部分的异或值相加
        REM 不带符号位的值
        ret_Unsigned = highRet_UnSign * nShiftNum + lowRet

        REM 带符号位的值，此时如果符号位为1，ret_signed会转化double,再转换成Long时会溢出
        ret_Signed = hignRet * nShiftNum + lowRet

        If bSigned Then
            REM Xor2的符号位应当为1
        End If

        REM 返回不带符号位的值，相当于，Xor2 = Xor2 And &h7FFFFFFF
        Xor2 = ret_Unsigned

        REM Xor2 = (Int(A / 65536) Xor Int(B / 65536)) * 65536 + ((A - Int(A / 65536) * 65536) Xor (B - Int(B / 65536) * 65536))


    End Function

    Public Function HextoDec(ByVal InputData As String) As Double
        ''
        ''  Converts Hexadecimal to Decimal
        ''
        Dim I As Integer
        Dim DecOut As Double
        Dim Lenhex As Integer
        Dim HexStep As Double


        '' Zeroise the output
        DecOut = 0

        ''  The length of the input
        ''
        InputData = UCase(InputData)
        Lenhex = Len(InputData)

        ''
        ''  Check to make sure its a valid Hex Number
        ''
        For I = 1 To Lenhex

            If IsNumeric(Mid(InputData, I, 1)) Then
                ''
                GoTo NumOk
            ElseIf Mid(InputData, I, 1) = "A" Then
                GoTo NumOk
            ElseIf Mid(InputData, I, 1) = "B" Then
                GoTo NumOk
            ElseIf Mid(InputData, I, 1) = "C" Then
                GoTo NumOk
            ElseIf Mid(InputData, I, 1) = "D" Then
                GoTo NumOk
            ElseIf Mid(InputData, I, 1) = "E" Then
                GoTo NumOk
            ElseIf Mid(InputData, I, 1) = "F" Then
                GoTo NumOk
            Else
                MsgBox("Number given is not in Hex format", vbCritical)
                Exit Function
            End If

NumOk:
        Next I

        HexStep = 0

        ''
        ''
        ''  Convert the Number to Decimal
        ''
        For I = Lenhex To 1 Step -1

            HexStep = HexStep * 16
            If HexStep = 0 Then
                HexStep = 1
            End If

            If Mid(InputData, I, 1) = "0" Then
                DecOut = DecOut + (0 * HexStep)
            ElseIf Mid(InputData, I, 1) = "1" Then
                DecOut = DecOut + (1 * HexStep)
            ElseIf Mid(InputData, I, 1) = "2" Then
                DecOut = DecOut + (2 * HexStep)
            ElseIf Mid(InputData, I, 1) = "3" Then
                DecOut = DecOut + (3 * HexStep)
            ElseIf Mid(InputData, I, 1) = "4" Then
                DecOut = DecOut + (4 * HexStep)
            ElseIf Mid(InputData, I, 1) = "5" Then
                DecOut = DecOut + (5 * HexStep)
            ElseIf Mid(InputData, I, 1) = "6" Then
                DecOut = DecOut + (6 * HexStep)
            ElseIf Mid(InputData, I, 1) = "7" Then
                DecOut = DecOut + (7 * HexStep)
            ElseIf Mid(InputData, I, 1) = "8" Then
                DecOut = DecOut + (8 * HexStep)
            ElseIf Mid(InputData, I, 1) = "9" Then
                DecOut = DecOut + (9 * HexStep)
            ElseIf Mid(InputData, I, 1) = "A" Then
                DecOut = DecOut + (10 * HexStep)
            ElseIf Mid(InputData, I, 1) = "B" Then
                DecOut = DecOut + (11 * HexStep)
            ElseIf Mid(InputData, I, 1) = "C" Then
                DecOut = DecOut + (12 * HexStep)
            ElseIf Mid(InputData, I, 1) = "D" Then
                DecOut = DecOut + (13 * HexStep)
            ElseIf Mid(InputData, I, 1) = "E" Then
                DecOut = DecOut + (14 * HexStep)
            ElseIf Mid(InputData, I, 1) = "F" Then
                DecOut = DecOut + (15 * HexStep)
            Else
                MsgBox("Something is Screwed up, Wahhhhhhhhhhh", vbCritical)
            End If

        Next I



        HextoDec = DecOut

eds:
    End Function

    Function hexN_ShiftLeft16(ByVal N)
        Dim hexN
        hexN = Hex(N)

        hexN_ShiftLeft16 = hexN & "0000"
        hexN_ShiftLeft16 = CLng("&H" & hexN_ShiftLeft16)
    End Function

    Function hexN(ByVal N)
        hexN = Hex(N)

        hexN = Replace(Space(8 - Len(hexN)) & hexN, " ", "0")
    End Function

    Function hexHigh(ByVal N)
        hexHigh = CLng("&H" & Left(hexN(N), 4))     '×¢Òâ&H,±íÊ¾×Ö·û´®ÊÇ16½øÖÆ±íÊ¾
    End Function

    Function hexLow(ByVal N)
        hexLow = CLng("&H" & Right(hexN(N), 4))
    End Function

End Module
