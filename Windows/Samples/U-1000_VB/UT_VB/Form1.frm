VERSION 5.00
Object = "{BDC217C8-ED16-11CD-956C-0000C04E4C0A}#1.1#0"; "TABCTL32.OCX"
Begin VB.Form Form1 
   Caption         =   "Form1"
   ClientHeight    =   6930
   ClientLeft      =   60
   ClientTop       =   450
   ClientWidth     =   9405
   LinkTopic       =   "Form1"
   ScaleHeight     =   6930
   ScaleWidth      =   9405
   StartUpPosition =   2  '屏幕中心
   Begin VB.CommandButton Command13 
      Caption         =   "错误编码"
      Height          =   375
      Left            =   8040
      TabIndex        =   96
      Top             =   1920
      Width           =   1095
   End
   Begin VB.CheckBox Check2 
      Caption         =   "开启教程"
      Height          =   255
      Left            =   5880
      TabIndex        =   95
      Top             =   2040
      Width           =   1695
   End
   Begin VB.TextBox Text30 
      BackColor       =   &H8000000F&
      Enabled         =   0   'False
      Height          =   4335
      Left            =   5880
      MultiLine       =   -1  'True
      TabIndex        =   79
      Text            =   "Form1.frx":0000
      Top             =   2400
      Width           =   3375
   End
   Begin VB.Frame Frame1 
      Caption         =   "加密狗管理"
      Height          =   1695
      Left            =   120
      TabIndex        =   34
      Top             =   120
      Width           =   9135
      Begin VB.CommandButton Command12 
         Caption         =   "获取序列号"
         Height          =   375
         Left            =   5640
         TabIndex        =   81
         Top             =   1080
         Width           =   1215
      End
      Begin VB.CommandButton Command11 
         Caption         =   "退出"
         Height          =   375
         Left            =   7080
         TabIndex        =   80
         Top             =   1080
         Width           =   1095
      End
      Begin VB.TextBox Text13 
         Height          =   375
         Left            =   960
         TabIndex        =   41
         Text            =   "abcdefgh"
         Top             =   1080
         Width           =   975
      End
      Begin VB.TextBox Text9 
         Height          =   375
         Left            =   2880
         TabIndex        =   36
         Text            =   "0"
         Top             =   1080
         Width           =   975
      End
      Begin VB.TextBox Text14 
         Height          =   375
         Left            =   4680
         TabIndex        =   35
         Text            =   "3"
         Top             =   1080
         Width           =   735
      End
      Begin VB.Label Label6 
         Caption         =   "密码："
         Height          =   255
         Left            =   240
         TabIndex        =   42
         Top             =   1200
         Width           =   615
      End
      Begin VB.Label Label26 
         Caption         =   "同一电脑上实现多狗访问，需提供指定加密狗序列号。关于序列号的使用，请参照相关说明文档"
         Height          =   255
         Left            =   120
         TabIndex        =   40
         Top             =   720
         Width           =   7695
      End
      Begin VB.Label Label25 
         Caption         =   "请输入正确的管理密码(加密狗key值验证和获取序列号不需要密码)，若用到动态密码还需输入正确的Mini值（1-10），详见相关说明文档"
         Height          =   375
         Left            =   120
         TabIndex        =   39
         Top             =   240
         Width           =   7695
      End
      Begin VB.Label Label5 
         Caption         =   "序列号："
         Height          =   255
         Left            =   2160
         TabIndex        =   38
         Top             =   1200
         Width           =   735
      End
      Begin VB.Label Label7 
         Caption         =   "mini："
         Height          =   255
         Left            =   4080
         TabIndex        =   37
         Top             =   1200
         Width           =   495
      End
   End
   Begin TabDlg.SSTab SSTab1 
      Height          =   4695
      Left            =   120
      TabIndex        =   0
      Top             =   2040
      Width           =   5595
      _ExtentX        =   9869
      _ExtentY        =   8281
      _Version        =   393216
      Tabs            =   6
      TabsPerRow      =   6
      TabHeight       =   520
      TabCaption(0)   =   "测试"
      TabPicture(0)   =   "Form1.frx":000D
      Tab(0).ControlEnabled=   -1  'True
      Tab(0).Control(0)=   "Label1"
      Tab(0).Control(0).Enabled=   0   'False
      Tab(0).Control(1)=   "Label2"
      Tab(0).Control(1).Enabled=   0   'False
      Tab(0).Control(2)=   "Label3"
      Tab(0).Control(2).Enabled=   0   'False
      Tab(0).Control(3)=   "Label4"
      Tab(0).Control(3).Enabled=   0   'False
      Tab(0).Control(4)=   "Label28"
      Tab(0).Control(4).Enabled=   0   'False
      Tab(0).Control(5)=   "Label29"
      Tab(0).Control(5).Enabled=   0   'False
      Tab(0).Control(6)=   "Label30"
      Tab(0).Control(6).Enabled=   0   'False
      Tab(0).Control(7)=   "Command1"
      Tab(0).Control(7).Enabled=   0   'False
      Tab(0).Control(8)=   "Text4"
      Tab(0).Control(8).Enabled=   0   'False
      Tab(0).Control(9)=   "Text5"
      Tab(0).Control(9).Enabled=   0   'False
      Tab(0).Control(10)=   "Text6"
      Tab(0).Control(10).Enabled=   0   'False
      Tab(0).Control(11)=   "Text1"
      Tab(0).Control(11).Enabled=   0   'False
      Tab(0).Control(12)=   "Text2"
      Tab(0).Control(12).Enabled=   0   'False
      Tab(0).Control(13)=   "Text3"
      Tab(0).Control(13).Enabled=   0   'False
      Tab(0).Control(14)=   "Text10"
      Tab(0).Control(14).Enabled=   0   'False
      Tab(0).Control(15)=   "Text11"
      Tab(0).Control(15).Enabled=   0   'False
      Tab(0).ControlCount=   16
      TabCaption(1)   =   "读写数据"
      TabPicture(1)   =   "Form1.frx":0029
      Tab(1).ControlEnabled=   0   'False
      Tab(1).Control(0)=   "Text12"
      Tab(1).Control(1)=   "writestr"
      Tab(1).Control(2)=   "readstr"
      Tab(1).Control(3)=   "Label37"
      Tab(1).Control(4)=   "Label35"
      Tab(1).Control(5)=   "Label34"
      Tab(1).Control(6)=   "Label33"
      Tab(1).Control(7)=   "Label32"
      Tab(1).Control(8)=   "Label31"
      Tab(1).Control(9)=   "Label8"
      Tab(1).Control(10)=   "Label9"
      Tab(1).Control(11)=   "Label11"
      Tab(1).ControlCount=   12
      TabCaption(2)   =   "设置期限"
      TabPicture(2)   =   "Form1.frx":0045
      Tab(2).ControlEnabled=   0   'False
      Tab(2).Control(0)=   "Label15"
      Tab(2).Control(1)=   "Label14"
      Tab(2).Control(2)=   "Label13"
      Tab(2).Control(3)=   "Label12"
      Tab(2).Control(4)=   "Label21"
      Tab(2).Control(5)=   "Label27"
      Tab(2).Control(6)=   "Label49"
      Tab(2).Control(7)=   "Label50"
      Tab(2).Control(8)=   "Label51"
      Tab(2).Control(9)=   "Label52"
      Tab(2).Control(10)=   "Label16"
      Tab(2).Control(11)=   "Text29"
      Tab(2).Control(12)=   "Check1"
      Tab(2).Control(13)=   "Command8"
      Tab(2).Control(14)=   "Command7"
      Tab(2).Control(15)=   "Command6"
      Tab(2).Control(16)=   "Command2"
      Tab(2).Control(17)=   "Text25"
      Tab(2).Control(18)=   "Text24"
      Tab(2).Control(19)=   "Text17"
      Tab(2).Control(20)=   "Option3"
      Tab(2).Control(21)=   "Option2"
      Tab(2).Control(22)=   "Option1"
      Tab(2).Control(23)=   "Text23"
      Tab(2).Control(24)=   "Text31"
      Tab(2).Control(25)=   "Text32"
      Tab(2).Control(26)=   "Text33"
      Tab(2).Control(27)=   "Text34"
      Tab(2).Control(28)=   "Text35"
      Tab(2).Control(29)=   "Text19"
      Tab(2).ControlCount=   30
      TabCaption(3)   =   "更改密码"
      TabPicture(3)   =   "Form1.frx":0061
      Tab(3).ControlEnabled=   0   'False
      Tab(3).Control(0)=   "Label22"
      Tab(3).Control(1)=   "Label23"
      Tab(3).Control(2)=   "Label24"
      Tab(3).Control(3)=   "Label36"
      Tab(3).Control(4)=   "Label38"
      Tab(3).Control(5)=   "Label39"
      Tab(3).Control(6)=   "Label41"
      Tab(3).Control(7)=   "Label48"
      Tab(3).Control(8)=   "Text26"
      Tab(3).Control(9)=   "Text27"
      Tab(3).Control(10)=   "Text28"
      Tab(3).Control(11)=   "Command9"
      Tab(3).ControlCount=   12
      TabCaption(4)   =   "时间管理"
      TabPicture(4)   =   "Form1.frx":007D
      Tab(4).ControlEnabled=   0   'False
      Tab(4).Control(0)=   "Label40"
      Tab(4).Control(1)=   "Label42"
      Tab(4).Control(2)=   "Label43"
      Tab(4).Control(3)=   "Label44"
      Tab(4).Control(4)=   "Label45"
      Tab(4).Control(5)=   "Label46"
      Tab(4).Control(6)=   "Label47"
      Tab(4).Control(7)=   "Command5"
      Tab(4).Control(8)=   "Command10"
      Tab(4).ControlCount=   9
      TabCaption(5)   =   "LED管理"
      TabPicture(5)   =   "Form1.frx":0099
      Tab(5).ControlEnabled=   0   'False
      Tab(5).Control(0)=   "Label10(0)"
      Tab(5).Control(1)=   "Label10(1)"
      Tab(5).Control(2)=   "Check3"
      Tab(5).Control(3)=   "Command14"
      Tab(5).Control(4)=   "Text15"
      Tab(5).Control(5)=   "Text18"
      Tab(5).ControlCount=   6
      Begin VB.TextBox Text19 
         Height          =   375
         Left            =   -70560
         TabIndex        =   103
         Text            =   "0"
         Top             =   1920
         Width           =   615
      End
      Begin VB.TextBox Text18 
         Height          =   375
         Left            =   -73080
         TabIndex        =   102
         Text            =   "0"
         Top             =   1560
         Width           =   1335
      End
      Begin VB.TextBox Text15 
         Height          =   375
         Left            =   -73080
         TabIndex        =   101
         Text            =   "0"
         Top             =   1080
         Width           =   1335
      End
      Begin VB.CommandButton Command14 
         Caption         =   "Set"
         Height          =   375
         Left            =   -73200
         TabIndex        =   100
         Top             =   2640
         Width           =   1575
      End
      Begin VB.CheckBox Check3 
         Caption         =   "flag"
         Height          =   375
         Left            =   -73080
         TabIndex        =   99
         Top             =   2040
         Width           =   855
      End
      Begin VB.TextBox Text35 
         Height          =   285
         Left            =   -71400
         TabIndex        =   91
         Text            =   "00"
         Top             =   1560
         Width           =   375
      End
      Begin VB.TextBox Text34 
         Height          =   285
         Left            =   -72120
         TabIndex        =   90
         Text            =   "00"
         Top             =   1560
         Width           =   495
      End
      Begin VB.TextBox Text33 
         Height          =   285
         Left            =   -72720
         TabIndex        =   89
         Text            =   "12"
         Top             =   1560
         Width           =   375
      End
      Begin VB.TextBox Text32 
         Height          =   285
         Left            =   -73320
         TabIndex        =   87
         Text            =   "10"
         Top             =   1560
         Width           =   375
      End
      Begin VB.TextBox Text31 
         Height          =   285
         Left            =   -73920
         TabIndex        =   85
         Text            =   "05"
         Top             =   1560
         Width           =   375
      End
      Begin VB.TextBox Text23 
         Height          =   285
         Left            =   -74760
         TabIndex        =   83
         Text            =   "2011"
         Top             =   1560
         Width           =   495
      End
      Begin VB.OptionButton Option1 
         Caption         =   "限时"
         Height          =   375
         Left            =   -74760
         TabIndex        =   74
         Top             =   360
         Width           =   735
      End
      Begin VB.OptionButton Option2 
         Caption         =   "最终时间"
         Height          =   375
         Left            =   -74760
         TabIndex        =   73
         Top             =   1080
         Width           =   1215
      End
      Begin VB.OptionButton Option3 
         Caption         =   "限次"
         Height          =   375
         Left            =   -73440
         TabIndex        =   72
         Top             =   360
         Width           =   735
      End
      Begin VB.TextBox Text17 
         Height          =   375
         Left            =   -73440
         TabIndex        =   71
         Text            =   "12"
         Top             =   780
         Width           =   975
      End
      Begin VB.TextBox Text24 
         Height          =   375
         Left            =   -73680
         TabIndex        =   70
         Text            =   "1234"
         Top             =   1920
         Width           =   615
      End
      Begin VB.TextBox Text25 
         Height          =   375
         Left            =   -72360
         TabIndex        =   69
         Text            =   "3"
         Top             =   1920
         Width           =   495
      End
      Begin VB.CommandButton Command2 
         Caption         =   "使用限时限次功能"
         Height          =   375
         Left            =   -72480
         TabIndex        =   68
         Top             =   3000
         Width           =   1935
      End
      Begin VB.CommandButton Command6 
         Caption         =   "解除期限"
         Height          =   375
         Left            =   -71760
         TabIndex        =   67
         Top             =   2400
         Width           =   1215
      End
      Begin VB.CommandButton Command7 
         Caption         =   "查询剩余"
         Height          =   375
         Left            =   -73200
         TabIndex        =   66
         Top             =   2400
         Width           =   1215
      End
      Begin VB.CommandButton Command8 
         Caption         =   "设置期限"
         Height          =   375
         Left            =   -74760
         TabIndex        =   65
         Top             =   2400
         Width           =   1215
      End
      Begin VB.CheckBox Check1 
         Caption         =   "到期弹窗提示"
         Height          =   255
         Left            =   -74760
         TabIndex        =   64
         Top             =   3000
         Width           =   1455
      End
      Begin VB.TextBox Text29 
         BackColor       =   &H8000000F&
         Height          =   1095
         Left            =   -74880
         MultiLine       =   -1  'True
         TabIndex        =   52
         Text            =   "Form1.frx":00B5
         Top             =   3480
         Width           =   4455
      End
      Begin VB.CommandButton Command10 
         Caption         =   "重设时间"
         Height          =   495
         Left            =   -72360
         TabIndex        =   33
         Top             =   960
         Width           =   1215
      End
      Begin VB.CommandButton Command5 
         Caption         =   "读取时间"
         Height          =   495
         Left            =   -74160
         TabIndex        =   32
         Top             =   960
         Width           =   1215
      End
      Begin VB.CommandButton Command9 
         Caption         =   "修改密码"
         Height          =   495
         Left            =   -73200
         TabIndex        =   31
         Top             =   2160
         Width           =   1215
      End
      Begin VB.TextBox Text28 
         Height          =   375
         IMEMode         =   3  'DISABLE
         Left            =   -73200
         PasswordChar    =   "*"
         TabIndex        =   30
         Top             =   1680
         Width           =   1215
      End
      Begin VB.TextBox Text27 
         Height          =   375
         IMEMode         =   3  'DISABLE
         Left            =   -73200
         PasswordChar    =   "*"
         TabIndex        =   29
         Top             =   1200
         Width           =   1215
      End
      Begin VB.TextBox Text26 
         Height          =   375
         IMEMode         =   3  'DISABLE
         Left            =   -73200
         PasswordChar    =   "*"
         TabIndex        =   28
         Top             =   720
         Width           =   1215
      End
      Begin VB.TextBox Text16 
         Height          =   375
         Index           =   0
         Left            =   -73320
         TabIndex        =   24
         Text            =   "abcd"
         Top             =   1920
         Width           =   1935
      End
      Begin VB.TextBox Text12 
         Height          =   315
         Left            =   -73920
         TabIndex        =   23
         Text            =   "1"
         Top             =   480
         Width           =   615
      End
      Begin VB.TextBox Text11 
         Height          =   315
         Left            =   3240
         TabIndex        =   22
         Text            =   "12345"
         Top             =   2160
         Width           =   735
      End
      Begin VB.TextBox Text10 
         BackColor       =   &H8000000F&
         Enabled         =   0   'False
         Height          =   315
         Left            =   360
         TabIndex        =   21
         Top             =   1680
         Width           =   3615
      End
      Begin VB.CommandButton writestr 
         Caption         =   "写入字符"
         Height          =   375
         Left            =   -74520
         TabIndex        =   17
         Top             =   2400
         Width           =   1695
      End
      Begin VB.CommandButton readstr 
         Caption         =   "读取字符"
         Height          =   375
         Left            =   -72480
         TabIndex        =   16
         Top             =   2400
         Width           =   1695
      End
      Begin VB.TextBox Text3 
         BackColor       =   &H8000000F&
         Enabled         =   0   'False
         Height          =   315
         Left            =   2280
         TabIndex        =   11
         Top             =   1080
         Width           =   1695
      End
      Begin VB.TextBox Text2 
         BackColor       =   &H8000000F&
         Enabled         =   0   'False
         Height          =   315
         Left            =   360
         TabIndex        =   10
         Top             =   1080
         Width           =   1695
      End
      Begin VB.TextBox Text1 
         BackColor       =   &H8000000F&
         Enabled         =   0   'False
         Height          =   315
         Left            =   1560
         TabIndex        =   9
         Top             =   480
         Width           =   1455
      End
      Begin VB.TextBox Text7 
         Height          =   315
         Index           =   0
         Left            =   -71760
         TabIndex        =   8
         Text            =   "12345"
         Top             =   2160
         Width           =   735
      End
      Begin VB.TextBox Text6 
         Height          =   315
         Left            =   2280
         TabIndex        =   7
         Text            =   "12345"
         Top             =   2160
         Width           =   735
      End
      Begin VB.TextBox Text5 
         Height          =   315
         Left            =   1320
         TabIndex        =   6
         Text            =   "12345"
         Top             =   2160
         Width           =   735
      End
      Begin VB.TextBox Text4 
         Height          =   315
         Left            =   360
         TabIndex        =   5
         Text            =   "12345"
         Top             =   2160
         Width           =   735
      End
      Begin VB.TextBox Text8 
         Height          =   315
         Index           =   0
         Left            =   -74640
         TabIndex        =   4
         Text            =   "Text8"
         Top             =   1680
         Width           =   3615
      End
      Begin VB.CommandButton Command4 
         Caption         =   "Command4"
         Height          =   495
         Index           =   0
         Left            =   -73080
         TabIndex        =   3
         Top             =   2160
         Width           =   1215
      End
      Begin VB.CommandButton Command3 
         Caption         =   "Command3"
         Height          =   495
         Index           =   0
         Left            =   -73200
         TabIndex        =   2
         Top             =   1560
         Width           =   1215
      End
      Begin VB.CommandButton Command1 
         Caption         =   "测试"
         Height          =   495
         Left            =   1440
         TabIndex        =   1
         Top             =   2640
         Width           =   1215
      End
      Begin VB.Label Label16 
         Caption         =   "期限设置："
         Height          =   255
         Left            =   -71520
         TabIndex        =   104
         Top             =   2040
         Width           =   1095
      End
      Begin VB.Label Label10 
         Caption         =   "LedTime:"
         Height          =   375
         Index           =   1
         Left            =   -74160
         TabIndex        =   98
         Top             =   1680
         Width           =   975
      End
      Begin VB.Label Label10 
         Caption         =   "LedOn:"
         Height          =   375
         Index           =   0
         Left            =   -74160
         TabIndex        =   97
         Top             =   1200
         Width           =   975
      End
      Begin VB.Label Label52 
         Caption         =   "秒"
         Height          =   255
         Left            =   -71040
         TabIndex        =   94
         Top             =   1560
         Width           =   255
      End
      Begin VB.Label Label51 
         Caption         =   "分"
         Height          =   255
         Left            =   -71640
         TabIndex        =   93
         Top             =   1560
         Width           =   255
      End
      Begin VB.Label Label50 
         Caption         =   "时"
         Height          =   255
         Left            =   -72360
         TabIndex        =   92
         Top             =   1560
         Width           =   255
      End
      Begin VB.Label Label49 
         Caption         =   "日"
         Height          =   255
         Left            =   -72960
         TabIndex        =   88
         Top             =   1560
         Width           =   255
      End
      Begin VB.Label Label27 
         Caption         =   "月"
         Height          =   255
         Left            =   -73560
         TabIndex        =   86
         Top             =   1560
         Width           =   255
      End
      Begin VB.Label Label21 
         Caption         =   "年"
         Height          =   255
         Left            =   -74280
         TabIndex        =   84
         Top             =   1560
         Width           =   255
      End
      Begin VB.Label Label48 
         Caption         =   "注意：密码必须为8位"
         Height          =   255
         Left            =   -74880
         TabIndex        =   82
         Top             =   3000
         Width           =   3975
      End
      Begin VB.Label Label12 
         Caption         =   "期限密码："
         Height          =   255
         Left            =   -74760
         TabIndex        =   78
         Top             =   2040
         Width           =   975
      End
      Begin VB.Label Label13 
         Caption         =   "mini："
         Height          =   255
         Left            =   -72960
         TabIndex        =   77
         Top             =   2040
         Width           =   495
      End
      Begin VB.Label Label14 
         Caption         =   "限时/限次值："
         Height          =   255
         Left            =   -74760
         TabIndex        =   76
         Top             =   840
         Width           =   1215
      End
      Begin VB.Label Label15 
         Caption         =   "次/分钟"
         Height          =   255
         Left            =   -72360
         TabIndex        =   75
         Top             =   840
         Width           =   735
      End
      Begin VB.Label Label47 
         Caption         =   "重设成功给出成功提示，失败将显示错误码"
         Height          =   255
         Left            =   -74760
         TabIndex        =   63
         Top             =   3000
         Width           =   3975
      End
      Begin VB.Label Label46 
         Caption         =   "动态密码的获取与使用，详见相关文档"
         Height          =   255
         Left            =   -74760
         TabIndex        =   62
         Top             =   2760
         Width           =   3615
      End
      Begin VB.Label Label45 
         Caption         =   "一天之内时间最大可调整范围为10分钟，逐天累计"
         Height          =   255
         Left            =   -74760
         TabIndex        =   61
         Top             =   2520
         Width           =   4095
      End
      Begin VB.Label Label44 
         Caption         =   "密码需要动态密码（在密码输入框中输入动态密码）"
         Height          =   255
         Left            =   -74760
         TabIndex        =   60
         Top             =   2280
         Width           =   4215
      End
      Begin VB.Label Label43 
         Caption         =   "重设时间用于校正加密狗时间与电脑系统时间同步"
         Height          =   255
         Left            =   -74760
         TabIndex        =   59
         Top             =   2040
         Width           =   4215
      End
      Begin VB.Label Label42 
         Caption         =   "读取成功将显示加密狗时间读取失败将显示错误码"
         Height          =   255
         Left            =   -74760
         TabIndex        =   58
         Top             =   1800
         Width           =   4095
      End
      Begin VB.Label Label40 
         Caption         =   "点击读取时间按钮将读取加密狗时间"
         Height          =   255
         Left            =   -74760
         TabIndex        =   57
         Top             =   1560
         Width           =   4215
      End
      Begin VB.Label Label41 
         Caption         =   "在旧密码输入框中输入旧密码"
         Height          =   255
         Left            =   -74880
         TabIndex        =   56
         Top             =   2760
         Width           =   3975
      End
      Begin VB.Label Label39 
         Caption         =   "成功给出成功提示，失败显示错误码"
         Height          =   255
         Left            =   -74880
         TabIndex        =   55
         Top             =   4320
         Width           =   3255
      End
      Begin VB.Label Label38 
         Caption         =   "点击更改密码完成密码修改"
         Height          =   255
         Left            =   -74880
         TabIndex        =   54
         Top             =   4050
         Width           =   3225
      End
      Begin VB.Label Label36 
         Caption         =   "在新密码框中输入新密码（请谨慎使用该功能）重要提示：请牢记修改后的新密码，否则将无法使用密码相关功能。"
         Height          =   615
         Left            =   -74880
         TabIndex        =   53
         Top             =   3360
         Width           =   4215
      End
      Begin VB.Label Label37 
         Caption         =   "注：单个地址容量为4字节（数值最大为2147483647字符最大为四个字符或两个汉字） 用户可操作有效地址范围（0-1151） 总容量4K(时钟锁为2K)"
         Height          =   615
         Left            =   -74760
         TabIndex        =   51
         Top             =   3960
         Width           =   4455
      End
      Begin VB.Label Label35 
         Caption         =   "操作成功，提示操作成功 操作失败，将显示错误码"
         Height          =   255
         Left            =   -74760
         TabIndex        =   50
         Top             =   3720
         Width           =   4215
      End
      Begin VB.Label Label34 
         Caption         =   "点击读取数值或读取字符完成读取操作"
         Height          =   255
         Left            =   -74760
         TabIndex        =   49
         Top             =   3480
         Width           =   3375
      End
      Begin VB.Label Label33 
         Caption         =   "点击写入数值或者写入字符进行写入操作"
         Height          =   255
         Left            =   -74760
         TabIndex        =   48
         Top             =   3240
         Width           =   3375
      End
      Begin VB.Label Label32 
         Caption         =   "在数值或字符串输入框中写入数值或字符"
         Height          =   255
         Left            =   -74760
         TabIndex        =   47
         Top             =   3000
         Width           =   3615
      End
      Begin VB.Label Label31 
         Caption         =   "在地址后的输入框中写入要操作的地址（0-1151）"
         Height          =   255
         Left            =   -74760
         TabIndex        =   46
         Top             =   2805
         Width           =   3975
      End
      Begin VB.Label Label30 
         Caption         =   "验证通过，信息栏将提示'加密狗验证成功！验证失败信息栏将给出错误提示"
         Height          =   375
         Left            =   120
         TabIndex        =   45
         Top             =   3720
         Width           =   4215
      End
      Begin VB.Label Label29 
         Caption         =   "点'测试'按钮进行加密狗key值验证"
         Height          =   255
         Left            =   120
         TabIndex        =   44
         Top             =   3480
         Width           =   3855
      End
      Begin VB.Label Label28 
         Caption         =   "在对应输入框中输入加密狗key值（四组唯一硬件码）"
         Height          =   255
         Left            =   120
         TabIndex        =   43
         Top             =   3240
         Width           =   4215
      End
      Begin VB.Label Label24 
         Caption         =   "新密码："
         Height          =   255
         Left            =   -74160
         TabIndex        =   27
         Top             =   1260
         Width           =   735
      End
      Begin VB.Label Label23 
         Caption         =   "确认新密码："
         Height          =   255
         Left            =   -74520
         TabIndex        =   26
         Top             =   1740
         Width           =   1095
      End
      Begin VB.Label Label22 
         Caption         =   "旧密码："
         Height          =   255
         Left            =   -74160
         TabIndex        =   25
         Top             =   780
         Width           =   735
      End
      Begin VB.Label Label8 
         Caption         =   "地址："
         Height          =   255
         Left            =   -74520
         TabIndex        =   20
         Top             =   600
         Width           =   615
      End
      Begin VB.Label Label9 
         Caption         =   "数据和字符写入的是同一组地址"
         Height          =   255
         Left            =   -73200
         TabIndex        =   19
         Top             =   600
         Width           =   2535
      End
      Begin VB.Label Label11 
         Caption         =   "字符串："
         Height          =   255
         Left            =   -74520
         TabIndex        =   18
         Top             =   1980
         Width           =   1095
      End
      Begin VB.Label Label4 
         Caption         =   "返回结果"
         Height          =   255
         Left            =   360
         TabIndex        =   15
         Top             =   1440
         Width           =   855
      End
      Begin VB.Label Label3 
         Caption         =   "Lock32_Function返回值"
         Height          =   255
         Left            =   2280
         TabIndex        =   14
         Top             =   840
         Width           =   1815
      End
      Begin VB.Label Label2 
         Caption         =   "shieldpc返回值"
         Height          =   255
         Left            =   360
         TabIndex        =   13
         Top             =   840
         Width           =   1215
      End
      Begin VB.Label Label1 
         Caption         =   "随机数："
         Height          =   255
         Left            =   600
         TabIndex        =   12
         Top             =   540
         Width           =   855
      End
   End
End
Attribute VB_Name = "Form1"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Private Sub Command1_Click()

    Dim randnum As Long, randLock32 As Boolean, randShield As Long, key1 As Long, key2 As Long, key3 As Long, key4 As Long, ret
    Dim str As String
    
    If Check2.Value = Checked Then
        strFileName = "..//hlp//test.txt"
        FormHLP.Show
        Exit Sub
    End If
    
    DisStr = "测试"
    Text30.Text = ""
    key1 = CLng(Text4.Text)
    key2 = CLng(Text5.Text)
    key3 = CLng(Text6.Text)
    key4 = CLng(Text11.Text)
    SerialOk = CLng(Text9.Text)
    
    Randomize
    randnum = &H7FFFFFFF * (Rnd() * 2 - 1)          '随机数 -&H7FFFFFF ~ +H7FFFFFFF
    Text1.Text = (randnum)
  
    randShield = shieldpc(randnum, key1, key2, key3, key4)  '程序函数
    'randShield = randShield And &H7FFFFFFF
    Text2.Text = (randShield)
        
    randLock32 = Lock32_Function(randnum, ret, SerialOk)        '加密锁内部函数
    If randLock32 Then
    'ret = ret And &H7FFFFFFF                  '只取后31位有效数字
    Text3.Text = (ret)
    Else
    Text3.Text = "ERR:0x" & Hex(LYFGetLastErr)
    End If
    
    DisStr = DisStr + vbNewLine + "随机数：" + Hex(randnum)
    DisStr = DisStr + vbNewLine + "Lock32_Function返回值：" + Hex(ret)
    DisStr = DisStr + vbNewLine + "shieldpc返回值：" + Hex(randShield)
    If ret = randShield Then
       Text10.Text = "加密锁校验正确！"
       DisStr = DisStr + vbNewLine + "加密狗校验正确！"
       Text30.Text = DisStr
    Else
       str = "key值错误或加密狗不存在！"
       Text10.Text = str
       DisStr = DisStr + vbNewLine + str
       
    End If

End Sub



Private Sub Command10_Click()
    Dim mini As Long, pwd As String, retval As Long
    
    If Check2.Value = Checked Then
        strFileName = "..//hlp//resettime.txt"
        FormHLP.Show
        Exit Sub
    End If
    
    DisStr = "重设加密狗时间"
    Text30.Text = ""
    pwd = Text13.Text
    mini = CLng(Text14.Text)
    SerialOk = CLng(Text9.Text)
    retval = ResetTime(pwd, SerialOk, mini)
    
    If retval Then
        DisStr = DisStr + vbNewLine + "重设时间成功"
        Text30.Text = DisStr
    Else
        DisStr = DisStr + vbNewLine + "重设时间失败，错误码：" + CStr(LYFGetLastErr())
        Text30.Text = DisStr
    End If
End Sub

Private Sub Command11_Click()
    End
End Sub

Private Sub Command12_Click()
    Dim sn As Long, SerialOk As Long, mini As Long, ret As Boolean
    
    If Check2.Value = Checked Then
        strFileName = "..//hlp//setlock8.txt"
        FormHLP.Show
        Exit Sub
    End If
    
    DisStr = "获取序列号"
    Text30.Text = ""
    pwd = Text13.Text
    mini = CLng(Text14.Text)
    SerialOk = CLng(Text9.Text)
    
    ret = SetLock(8, sn, 0, "", pwd, SerialOk, mini)
    If ret Then
        DisStr = DisStr + vbNewLine + "序列号为：" + CStr(sn)
    Else
        DisStr = DisStr + vbNewLine + "序列号获取失败，错误码：" + CStr(LYFGetLastErr())

    End If
        Text30.Text = DisStr

End Sub


Private Sub Command13_Click()
    strFileName = "..//hlp//errinfo.txt"
        FormHLP.Show
        Exit Sub
End Sub

Private Sub Command14_Click()
    Dim LedOn As Long
    Dim LedTime As Long
    Dim ret As Boolean
    Dim strPwd As String
    Dim Serial As Long
    Dim min As Long
    
    If Check2.Value = Checked Then
        strFileName = "..//hlp//setlockled.txt"
        FormHLP.Show
        Exit Sub
    End If
    
    LedOn = CLng(Text15.Text)
    LedTime = CLng(Text18.Text)
    
    If Check3.Value = Checked Then
        ret = SetLedTime(LedOn, LedTime, 1, Text13.Text, 0, 0)
    Else
        ret = SetLedTime(LedOn, LedTime, 0, strPwd, 0, 0)
    End If
    
    If ret <> 0 Then
        Text30.Text = "设置Led成功"
    Else
        Text30.Text = "设置Led失败"
    End If
        
End Sub

Private Sub Command2_Click()
    Dim randnum As Long, randLock32 As Long, randShield As Long, key1 As Long, key2 As Long, key3 As Long, key4 As Long, mini As Long, pwd As String
    Dim tag As Long, retval As Boolean, str As String, uCount As Long
  
    If Check2.Value = Checked Then
        strFileName = "..//hlp//counter.txt"
        FormHLP.Show
        Exit Sub
    End If
    
    Text30.Text = ""
    DisStr = "使用限时限次功能"
    key1 = CLng(Text4.Text)
    key2 = CLng(Text5.Text)
    key3 = CLng(Text6.Text)
    key4 = CLng(Text11.Text)
    SerialOk = CLng(Text9.Text)
    'SerialOK = 0
    mini = CLng(Text14.Text)
    pwd = Text13.Text
    If Check1.Value = 1 Then
    tag = 1
    Else
    tag = 0
    End If
    retval = Counter(pwd, SerialOk, mini, tag, uCount)

     If retval Then
       DisStr = DisStr + vbNewLine + "剩余期限：" + CStr(uCount)
       
    Else
       str = "错误码：" + CStr(LYFGetLastErr())
       DisStr = DisStr + vbNewLine + str
    End If
    Text30.Text = DisStr
End Sub

Private Sub Command5_Click()
    Dim rtime As Long, pwd As String, mini As Long, retval As Boolean
    Dim dd As Date

    If Check2.Value = Checked Then
        strFileName = "..//hlp//readtime.txt"
        FormHLP.Show
        Exit Sub
    End If
    
    Text30.Text = ""
    DisStr = "读取加密狗当前时间"
    rtime = "0000000000000000000"
    pwd = Text13.Text
    mini = CLng(Text14.Text)
    SerialOk = CLng(Text9.Text)

    retval = ReadTime(rtime, pwd, SerialOk, mini)
    If retval Then
        dd = DateAdd("s", rtime + 28800, #1/1/1970#)
        DisStr = DisStr + vbNewLine + "加密狗时间：" + CStr(dd)
        Text30.Text = DisStr
    Else
        DisStr = DisStr + vbNewLine + "读取错误" + LYFGetLastErr()
        Text30.Text = DisStr
    End If

End Sub

Private Sub Command6_Click()
    Dim functioncode, password As String, pass As String, TimeLimit As Long, returnVal As Boolean, mini As Long
    
    If Check2.Value = Checked Then
        strFileName = "..//hlp//setlock4.txt"
        FormHLP.Show
        Exit Sub
    End If
    
    Text30.Text = ""
    DisStr = "解除期限"
    functioncode = 4    '根据需要解除的期限,设置相应期限编码
    password = Text13.Text
    TimeLimit = 1
    mini = CLng(Text25.Text)
    pass = Text24.Text
    SerialOk = CLng(Text9.Text)
    TimeLimit = CLng(Text19.Text)
    
    returnVal = SetLock(functioncode, 0, TimeLimit, pass, password, SerialOk, mini)
  
    If returnVal = False Then
        DisStr = DisStr + vbNewLine + "解除失败，错误编码：" + CStr(LYFGetLastErr())

    Else
        DisStr = DisStr + vbNewLine + "期限解除成功！"
    End If
   Text30.Text = DisStr
End Sub

Private Sub Command7_Click()
    Dim pwd As String, mini As Long, retval As Long, ret As Boolean

    If Check2.Value = Checked Then
        strFileName = "..//hlp//setlock0.txt"
        FormHLP.Show
        Exit Sub
    End If
    
    Text30.Text = ""
    DisStr = "查询剩余"

    pwd = Text13.Text
    mini = CInt(Text25.Text)
    SerialOk = CLng(Text9.Text)
    ret = SetLock(0, retval, 0, "", pwd, SerialOk, mini)
    If ret Then
        DisStr = DisStr + vbNewLine + "在本期限内剩余时间：" + CStr(retval) + "分/次"
    Else
        DisStr = DisStr + vbNewLine + "错误编码：" + CStr(LYFGetLastErr())
    End If
    Text30.Text = DisStr
End Sub

Private Sub Command8_Click()
    Dim puParamu As Long, pszPsd As String, pass As String, mini As Long, retval As Boolean
    Text30.Text = ""
    DisStr = "设置期限"
    
    If Check2.Value = Checked Then
        strFileName = "..//hlp//setlock123.txt"
        FormHLP.Show
        Exit Sub
    End If
    
    pass = Text24.Text
    pszPsd = Text13.Text
    mini = CLng(Text25.Text)
    SerialOk = CLng(Text9.Text)
    puParamu = CLng(Text17.Text)
    
    If Option1.Value = True Then
        CounterType = 2
    ElseIf Option3.Value = True Then
        CounterType = 1
    ElseIf Option2.Value = True Then
        CounterType = 3
    Else
        MsgBox "没有进行限时限次选择！"
    Exit Sub
     End If
   
    If CounterType < 3 Then
        retval = SetLock(CounterType, puParamu, 0, pass, pszPsd, SerialOk, mini)
        
    ElseIf CounterType = 3 Then
        Dim rtime As Long
        retval = ReadTime(rtime, pszPsd, SerialOk, mini)
        
        S1 = Text23.Text + Text31.Text + Text32.Text + Text33.Text + Text34.Text + Text35.Text
        MyDate1 = Format(S1, "####-##-## ##:##:##")
        lsec1 = DateDiff("s", #1/1/1970#, MyDate1)
        
        retval = SetLock(CounterType, rtime - 28800, lsec1 - 28800, pass, pszPsd, SerialOk, mini)
   End If
   
   If retval Then
        DisStr = DisStr + vbNewLine + "期限设置成功！"
   Else
        DisStr = DisStr + vbNewLine + "期限设置失败，错误码：" + CStr(LYFGetLastErr())
   End If
        Text30.Text = DisStr
    
End Sub

Private Sub Command9_Click()
    Dim passw As String, password As String, functioncode, retval As Long, mini As Long, SerialOk As Long
    Dim cofpass As String, ret As Integer
    Dim str As String
    
    If Check2.Value = Checked Then
        strFileName = "..//hlp//setlock7.txt"
        FormHLP.Show
        Exit Sub
    End If
    
    Text30.Text = "修改密码"
    DisStr = ""
    functioncode = 7
    password = Text26.Text
    passw = Text27.Text
    cofpass = Text28.Text
    If passw = "" Then
        MsgBox "新密码不能为空，请输入重试！"
        Exit Sub
    ElseIf passw <> cofpass Then
        MsgBox "新密码与确认新密码不一致，请重新输入！"
        Exit Sub
    End If
    str = "重要提示：" + vbNewLine + "请牢记修改后的密码，否则将导致部分密码功能无法使用" + vbNewLine + "确定修改新密码？"
    If MsgBox(str, vbOKCancel + vbExclamation, "确认提示") = vbCancel Then
        Text30.Text = "取消了密码修改！"
        Exit Sub
    End If
 
 
    mini = CLng(Text14.Text)
    SerialOk = CLng(Text9.Text)
    retval = SetLock(functioncode, 0, 0, passw, password, SerialOk, mini) '调用函数读取序列号
 
    If retval = False Then
        DisStr = DisStr + vbNewLine + "密码修改失败，错误码：" + CStr(LYFGetLastErr())
    Else
        DisStr = DisStr + vbNewLine + "密码修改成功"
        DisStr = DisStr + vbNewLine + "新密码为：" + passw
        Text30.Text = DisStr
    End If
End Sub

Private Sub Form_Load()

Dim SerialOk
SerialOk = CLng(Text9.Text)
If InitiateLock(SerialOk) Then
Text30.Text = "初始化密锁成功"
Else
Text30.Text = "ERR:0x" & Hex(LYFGetLastErr)

End If
End Sub

Private Sub readstr_Click()
    Dim lockdata As String, mini As Long, password As String, addr As Long, y1 As Boolean, showdata
    
    If Check2.Value = Checked Then
        strFileName = "..//hlp//read.txt"
        FormHLP.Show
        Exit Sub
    End If
    
    DisStr = "读取字符"
    Text30.Text = ""
    LockAddress = CLng(Text12.Text) '读取输入地址 0-1151
    password = Text13.Text
    mini = CLng(Text14.Text)
    SerialOk = CLng(Text9.Text)
    lockdata = "0000"
    y1 = ReadLock(LockAddress, lockdata, password, SerialOk, mini)
    If y1 Then
        DisStr = DisStr + vbNewLine + "读取成功！"
        DisStr = DisStr + vbNewLine + "读取地址：" + CStr(LockAddress)
        DisStr = DisStr + vbNewLine + "读取字符为：" + lockdata
    Else
        DisStr = DisStr + vbNewLine + "读取失败，错误码：" + CStr(LYFGetLastErr())
     End If
    Text30.Text = DisStr
End Sub



Private Sub SSTab1_Click(PreviousTab As Integer)

    Select Case Me.SSTab1.Tab
        Case 0

        Case 1
        Case 2
            Text29.Text = "首先选择时间使用方式（限时限次或最终期限功能）" + vbNewLine + "然后在对应输入框中输入要设置的期限值(限时期限值最大为7200分钟（5天）如果大于该值请选择最终时间功能)" + vbNewLine + "点击设置期限完成设置" + vbNewLine + "点击查询剩余按钮查询当前剩余的期限" + vbNewLine + "点击测试期限查看加密期限是否到期。（注：若到期用户可选择弹窗提示或不弹窗提示" + vbNewLine + "点击解除期限解除相应限制。解除期限依赖于期限密码或动态密码，期限密码将一次性永久解除使用限制，而用动态密码解除，则加密锁在解除上一期限的同时会循环设置好下一轮使用期限，动态密码需要结合Mini值使用动态密码的获取及使用请参考相关文档说明" + vbNewLine + "成功给出成功提示，失败给出错误码"

        Case 3
        Case 4
    End Select

End Sub

Private Sub writestr_Click()
    Dim password As String, str As String, mini As Long, addr As Long, y1 As Boolean
    Dim readstr As String
    Dim length As Long
    Dim writestr As String
    
    If Check2.Value = Checked Then
        strFileName = "..//hlp//write.txt"
        FormHLP.Show
        Exit Sub
    End If
    
    DisStr = "写入字符串"
    Text30.Text = ""
    LockAddress = CLng(Text12.Text) '读取输入地址 0-1151
    password = Text13.Text
    mini = CLng(Text14.Text)
    SerialOk = CLng(Text9.Text)
    str = Text12.Text
    
    y1 = WriteLock(LockAddress, str, password, SerialOk, mini)
  
    If y1 Then
        DisStr = DisStr + vbNewLine + "字符串写入成功！"
        DisStr = DisStr + vbNewLine + "写入地址：" + CStr(LockAddress)
        DisStr = DisStr + vbNewLine + "写入字符串为：" + str
   
    Else
        DisStr = DisStr + vbNewLine + "字符串写入错误,错误码：" + CStr(LYFGetLastErr())
    
    End If
    Text30.Text = DisStr
End Sub


