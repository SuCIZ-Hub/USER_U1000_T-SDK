Attribute VB_Name = "Module1"
Declare Function Lock32_Function Lib "cdllt.dll" (ByVal X As Long, ByVal con As Long) As Long
Declare Function shieldpc Lib "cdllt.dll" Alias "shieldPC" (ByVal X As Long, ByVal key1 As Long, ByVal key2 As Long, ByVal key3 As Long, ByVal key4 As Long) As Long
Declare Function Counter Lib "cdllt.dll" (ByVal Y As String, ByVal con As Long, ByVal mini As Long, ByVal tag As Integer) As Integer
Declare Function SetLock Lib "cdllt.dll" (ByVal addr As Integer, ByVal b As Integer, ByVal c As String, ByVal d As String, ByVal con As Double, ByVal mini As Long) As Long
Declare Function WriteLock Lib "cdllt.dll" (ByVal address As Integer, ByVal shuju As Long, ByVal pass As String, ByVal cou As Long, ByVal mini As Long) As Integer
Declare Function ReadLock Lib "cdllt.dll" (ByVal address As Integer, ByRef data As Long, ByVal pass As String, ByVal cou As Long, ByVal mini As Long) As Long
'Declare Function UpdateData Lib "cdll5.dll" (ByVal True1 As Boolean, ByVal False1 As Boolean) As Boolean
Declare Function WriteSystemTime Lib "cdllt.dll" (ByVal SetData As Long, ByVal settime As Long, ByVal password As String, ByVal con As Long, ByVal key1 As Long, ByVal key2 As Long, ByVal key3 As Long, ByVal key4 As Long) As Integer
Declare Function ReadSystemTime Lib "cdllt.dll" (ByVal rtime As String, ByVal pass As String, ByVal con As Long, ByVal mini As Long) As Long
Declare Function WriteLockS Lib "cdllt.dll" (ByVal addr As Integer, ByVal str As String, ByVal password As String, ByVal con As Long, ByVal mini As Long) As Integer
Declare Function ReadLockS Lib "cdllt.dll" (ByVal data As String, ByVal address As Integer, ByVal pass As String, ByVal SerialOK As Long, ByVal mini As Long) As Long
Declare Function Resettime Lib "cdllt.dll" (ByVal mini As Long, ByVal password As String, ByVal SerialOK As Long) As Integer
Declare Function Read_Data Lib "cdllt.dll" (ByVal password As String, ByVal SerialOK As Long, ByVal mini As Long) As Long
Declare Function Read_Time Lib "cdllt.dll" (ByVal password As String, ByVal SerialOK As Long, ByVal mini As Long) As Long

Declare Function ReadTimeS Lib "cdllt.dll" (ByVal lockdata As String, ByVal password As String, ByVal SerialOK As Long, ByVal mini As Long) As Long
Declare Function SetOnlyTime Lib "cdllt.dll" (ByVal year As Integer, ByVal mon As Integer, ByVal day As Integer, ByVal hour As Integer, ByVal min As Integer, ByVal second As Integer, ByVal password As String, ByVal pwd As String, ByVal SerialOK As Long, ByVal mini As Long) As Long

Declare Sub UnShieldLock Lib "cdllt.dll" ()
Public CounterType As Integer  '计时计次类型标志
Public SerialOK As Long




Function HextoDec(InputData As String) As Double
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
  MsgBox "Number given is not in Hex format", vbCritical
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
   MsgBox "Something is Screwed up, Wahhhhhhhhhhh", vbCritical
 End If

Next I



HextoDec = DecOut

eds:
End Function

