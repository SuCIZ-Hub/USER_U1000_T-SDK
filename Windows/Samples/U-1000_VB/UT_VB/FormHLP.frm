VERSION 5.00
Begin VB.Form FormHLP 
   Caption         =   "FormHLP"
   ClientHeight    =   6645
   ClientLeft      =   60
   ClientTop       =   450
   ClientWidth     =   8520
   LinkTopic       =   "Form2"
   ScaleHeight     =   6645
   ScaleMode       =   0  'User
   ScaleWidth      =   8553.412
   StartUpPosition =   2  'CenterScreen
   Begin VB.CommandButton Command_exit 
      Caption         =   "ÍË³ö"
      Height          =   375
      Left            =   6840
      TabIndex        =   1
      Top             =   6120
      Width           =   1095
   End
   Begin VB.TextBox Text1 
      Height          =   5775
      Left            =   120
      MultiLine       =   -1  'True
      ScrollBars      =   3  'Both
      TabIndex        =   0
      Text            =   "FormHLP.frx":0000
      Top             =   240
      Width           =   8295
   End
End
Attribute VB_Name = "FormHLP"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False

Private Sub Form_Load()

    Dim TempFile As Long
    Dim LoadBytes() As Byte
    TempFile = FreeFile
    Open strFileName For Binary As #TempFile
    ReDim LoadBytes(1 To LOF(TempFile)) As Byte
    Get #TempFile, , LoadBytes
    Close TempFile
    Text1.Text = StrConv(LoadBytes, vbUnicode)
    
End Sub
