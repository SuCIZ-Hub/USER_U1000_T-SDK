object Form1: TForm1
  Left = 692
  Top = 264
  Caption = 'Form1'
  ClientHeight = 423
  ClientWidth = 621
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'MS Sans Serif'
  Font.Style = []
  OldCreateOrder = False
  Position = poDesktopCenter
  OnCreate = FormCreate
  PixelsPerInch = 96
  TextHeight = 13
  object PageControl1: TPageControl
    Left = 5
    Top = 128
    Width = 356
    Height = 281
    ActivePage = TabSheet3
    TabOrder = 0
    OnChange = PageControl1Change
    object TabSheet1: TTabSheet
      Caption = #27979#35797
      object Label28: TLabel
        Left = -1
        Top = 117
        Width = 23
        Height = 13
        Caption = 'key1'
      end
      object Label29: TLabel
        Left = 71
        Top = 117
        Width = 23
        Height = 13
        Caption = 'key2'
      end
      object Label30: TLabel
        Left = 143
        Top = 117
        Width = 23
        Height = 13
        Caption = 'key3'
      end
      object Label31: TLabel
        Left = 215
        Top = 117
        Width = 23
        Height = 13
        Caption = 'key4'
      end
      object Label22: TLabel
        Left = 10
        Top = 70
        Width = 62
        Height = 13
        AutoSize = False
        Caption = #36820#22238#32467#26524
      end
      object Label27: TLabel
        Left = 23
        Top = 27
        Width = 89
        Height = 13
        AutoSize = False
        Caption = 'shieldpc'#36820#22238#20540
      end
      object Label32: TLabel
        Left = 153
        Top = 27
        Width = 127
        Height = 13
        AutoSize = False
        Caption = 'Lock32_Function'#36820#22238#20540
      end
      object Label33: TLabel
        Left = 22
        Top = 6
        Width = 49
        Height = 13
        AutoSize = False
        Caption = #38543#26426#25968
      end
      object Button1: TButton
        Left = 103
        Top = 144
        Width = 75
        Height = 25
        Caption = #27979#35797
        TabOrder = 0
        OnClick = Button1Click
      end
      object Edit_key1: TEdit
        Left = 23
        Top = 113
        Width = 41
        Height = 21
        TabOrder = 1
        Text = '12345'
      end
      object Edit_key2: TEdit
        Left = 95
        Top = 113
        Width = 41
        Height = 21
        TabOrder = 2
        Text = '12345'
      end
      object Edit_key3: TEdit
        Left = 167
        Top = 113
        Width = 41
        Height = 21
        TabOrder = 3
        Text = '12345'
      end
      object Edit_key4: TEdit
        Left = 239
        Top = 113
        Width = 41
        Height = 21
        TabOrder = 4
        Text = '12345'
      end
      object Edit1: TEdit
        Left = 79
        Top = 2
        Width = 121
        Height = 21
        Color = clBtnFace
        ReadOnly = True
        TabOrder = 5
      end
      object Edit2: TEdit
        Left = 10
        Top = 44
        Width = 121
        Height = 21
        Color = clBtnFace
        ReadOnly = True
        TabOrder = 6
      end
      object Edit3: TEdit
        Left = 155
        Top = 44
        Width = 126
        Height = 21
        Color = clBtnFace
        ReadOnly = True
        TabOrder = 7
      end
      object Edit4: TEdit
        Left = 7
        Top = 88
        Width = 273
        Height = 21
        Color = clBtnFace
        ReadOnly = True
        TabOrder = 8
      end
    end
    object TabSheet2: TTabSheet
      Caption = #35835#20889#21152#23494#29399
      ImageIndex = 1
      object Label8: TLabel
        Left = 131
        Top = 24
        Width = 137
        Height = 13
        AutoSize = False
        Caption = #23383#31526#21644#25968#23383#26159#21516#19968#22320#22336
      end
      object Label17: TLabel
        Left = 43
        Top = 24
        Width = 36
        Height = 13
        Caption = #22320#22336#65306
      end
      object Label16: TLabel
        Left = 43
        Top = 52
        Width = 36
        Height = 13
        Caption = #25968#25454#65306
      end
      object Label6: TLabel
        Left = 35
        Top = 152
        Width = 225
        Height = 13
        AutoSize = False
        Caption = #23545#21152#23494#29399#25351#23450#22320#22336#36827#34892#35835#20889#25805#20316
      end
      object Edit7: TEdit
        Left = 91
        Top = 20
        Width = 38
        Height = 21
        ImeName = #20013#25991' ('#31616#20307') - '#24494#36719#25340#38899
        TabOrder = 0
        Text = '1'
      end
      object Edit16: TEdit
        Left = 91
        Top = 44
        Width = 121
        Height = 21
        TabOrder = 1
        Text = '1a2s'
      end
      object Button3: TButton
        Left = 43
        Top = 72
        Width = 70
        Height = 20
        Caption = #20889#20837#25968#25454
        TabOrder = 2
        OnClick = Button3Click
      end
      object Button4: TButton
        Left = 139
        Top = 72
        Width = 70
        Height = 20
        Caption = #35835#21462#25968#25454
        TabOrder = 3
        OnClick = Button4Click
      end
    end
    object TabSheet3: TTabSheet
      Caption = #35774#32622#26399#38480
      ImageIndex = 2
      object Label23: TLabel
        Left = 8
        Top = 155
        Width = 60
        Height = 13
        Caption = #26399#38480#23494#30721#65306
      end
      object Label24: TLabel
        Left = 176
        Top = 155
        Width = 60
        Height = 13
        Caption = #26399#38480#35774#32622#65306
      end
      object Label25: TLabel
        Left = 8
        Top = 211
        Width = 84
        Height = 13
        Caption = #21040#26399#25552#31034#26041#24335#65306
      end
      object Label14: TLabel
        Left = 8
        Top = 235
        Width = 273
        Height = 13
        AutoSize = False
        Caption = '1'#20026#24377#31383#25552#31034#65292'0'#20026#19981#24377#65292#35814#35265#30456#20851#35828#26126#25991#26723
      end
      object Edit24: TEdit
        Left = 72
        Top = 155
        Width = 57
        Height = 21
        TabOrder = 0
        Text = '1234'
      end
      object Edit25: TEdit
        Left = 240
        Top = 155
        Width = 49
        Height = 21
        TabOrder = 1
        Text = '0'
      end
      object Button6: TButton
        Left = 8
        Top = 179
        Width = 80
        Height = 20
        Caption = #35774#32622#26399#38480
        TabOrder = 2
        OnClick = Button6Click
      end
      object Button10: TButton
        Left = 104
        Top = 179
        Width = 80
        Height = 20
        Caption = #35299#38500#26399#38480
        TabOrder = 3
        OnClick = Button10Click
      end
      object Button8: TButton
        Left = 200
        Top = 179
        Width = 80
        Height = 20
        Caption = #26597#35810#21097#20313
        TabOrder = 4
        OnClick = Button8Click
      end
      object Edit26: TEdit
        Left = 96
        Top = 203
        Width = 33
        Height = 21
        TabOrder = 5
        Text = '1'
      end
      object Button7: TButton
        Left = 152
        Top = 204
        Width = 129
        Height = 20
        Caption = #20351#29992#35745#26102#21151#33021
        TabOrder = 6
        OnClick = Button7Click
      end
      object GroupBox2: TGroupBox
        Left = 3
        Top = 0
        Width = 286
        Height = 145
        Caption = #38480#26102#38480#27425
        TabOrder = 7
        object Label26: TLabel
          Left = 11
          Top = 49
          Width = 89
          Height = 13
          Caption = #38480#26102'/'#38480#27425#25968#20540#65306
        end
        object Label7: TLabel
          Left = 163
          Top = 49
          Width = 119
          Height = 13
          Caption = #20998'/'#27425'('#20165#38480#38480#26102#38480#27425#29992')'
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object RadioButton1: TRadioButton
          Left = 16
          Top = 19
          Width = 81
          Height = 17
          Caption = #38480#26102#21151#33021
          TabOrder = 0
          OnClick = RadioButton1Click
        end
        object Edit8: TEdit
          Left = 107
          Top = 46
          Width = 54
          Height = 21
          ImeName = #20013#25991' ('#31616#20307') - '#24494#36719#25340#38899
          TabOrder = 1
          Text = '123456'
        end
        object RadioButton2: TRadioButton
          Left = 168
          Top = 21
          Width = 78
          Height = 17
          Caption = #38480#27425#21151#33021
          TabOrder = 2
          OnClick = RadioButton2Click
        end
        object RadioButton4: TRadioButton
          Left = 16
          Top = 78
          Width = 121
          Height = 17
          Caption = #35774#32622#20351#29992#26399#38480
          TabOrder = 3
          OnClick = RadioButton4Click
        end
        object DateTimePicker3: TDateTimePicker
          Left = 8
          Top = 112
          Width = 129
          Height = 21
          Date = 41144.658186666670000000
          Time = 41144.658186666670000000
          TabOrder = 4
        end
        object DateTimePicker4: TDateTimePicker
          Left = 160
          Top = 112
          Width = 121
          Height = 21
          Date = 41144.658232233790000000
          Time = 41144.658232233790000000
          Kind = dtkTime
          TabOrder = 5
        end
      end
    end
    object TabSheet4: TTabSheet
      Caption = #26356#25913#23494#30721
      ImageIndex = 3
      object Label20: TLabel
        Left = 48
        Top = 24
        Width = 48
        Height = 13
        Caption = #26087#23494#30721#65306
      end
      object Label19: TLabel
        Left = 48
        Top = 55
        Width = 48
        Height = 13
        Caption = #26032#23494#30721#65306
      end
      object Label5: TLabel
        Left = 72
        Top = 136
        Width = 161
        Height = 13
        AutoSize = False
        Caption = #26356#25913#21152#23494#29399#30340#31649#29702#23494#30721
      end
      object Label39: TLabel
        Left = 25
        Top = 88
        Width = 72
        Height = 13
        Caption = #30830#35748#26032#23494#30721#65306
      end
      object Label21: TLabel
        Left = 72
        Top = 160
        Width = 169
        Height = 13
        AutoSize = False
        Caption = #27880#24847#65306#26032#23494#30721#24517#39035#20026'8'#20301#65281
      end
      object Edit20: TEdit
        Left = 112
        Top = 16
        Width = 121
        Height = 21
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'MS Sans Serif'
        Font.Style = []
        ParentFont = False
        PasswordChar = '*'
        TabOrder = 0
      end
      object Edit21: TEdit
        Left = 112
        Top = 47
        Width = 121
        Height = 21
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'MS Sans Serif'
        Font.Style = []
        ParentFont = False
        PasswordChar = '*'
        TabOrder = 1
      end
      object Button5: TButton
        Left = 80
        Top = 106
        Width = 137
        Height = 20
        BiDiMode = bdRightToLeftNoAlign
        Caption = #20462#25913#21152#23494#29399#23494#30721
        ParentBiDiMode = False
        TabOrder = 2
        OnClick = Button5Click
      end
      object Edit5: TEdit
        Left = 112
        Top = 80
        Width = 121
        Height = 21
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'MS Sans Serif'
        Font.Style = []
        ParentFont = False
        PasswordChar = '*'
        TabOrder = 3
      end
    end
    object TabSheet5: TTabSheet
      Caption = #26102#38388#31649#29702
      ImageIndex = 4
      object Label4: TLabel
        Left = 56
        Top = 96
        Width = 193
        Height = 13
        AutoSize = False
        Caption = #29992#20110#31649#29702#21152#23494#29399#20013#30340#26102#38388
      end
      object Button12: TButton
        Left = 24
        Top = 56
        Width = 120
        Height = 20
        Caption = #35835#21462#26102#38388
        TabOrder = 0
        OnClick = Button12Click
      end
      object Button14: TButton
        Left = 152
        Top = 56
        Width = 120
        Height = 20
        Caption = #37325#26032#35774#32622#26102#38388
        TabOrder = 1
        OnClick = Button14Click
      end
    end
    object TabSheet6: TTabSheet
      Caption = 'Led'#31649#29702
      ImageIndex = 5
      object Label9: TLabel
        Left = 64
        Top = 40
        Width = 35
        Height = 13
        Caption = 'LedOn:'
      end
      object Label10: TLabel
        Left = 64
        Top = 80
        Width = 44
        Height = 13
        Caption = 'LedTime:'
      end
      object Edit6: TEdit
        Left = 120
        Top = 32
        Width = 121
        Height = 21
        TabOrder = 0
        Text = '0'
      end
      object Edit9: TEdit
        Left = 120
        Top = 72
        Width = 121
        Height = 21
        TabOrder = 1
        Text = '0'
      end
      object CheckBox2: TCheckBox
        Left = 120
        Top = 112
        Width = 97
        Height = 17
        Caption = 'flag'
        TabOrder = 2
      end
      object Button9: TButton
        Left = 128
        Top = 144
        Width = 75
        Height = 25
        Caption = 'Set'
        TabOrder = 3
        OnClick = Button9Click
      end
    end
  end
  object ListBox_display: TListBox
    Left = 376
    Top = 152
    Width = 241
    Height = 257
    Color = clMenuBar
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -12
    Font.Name = 'MS Sans Serif'
    Font.Style = []
    ItemHeight = 13
    ParentFont = False
    TabOrder = 1
  end
  object GroupBox1: TGroupBox
    Left = 8
    Top = 8
    Width = 609
    Height = 105
    Caption = #31649#29702#21152#23494#29399
    TabOrder = 2
    object Label1: TLabel
      Left = 8
      Top = 79
      Width = 36
      Height = 13
      Caption = #23494#30721#65306
    end
    object Label3: TLabel
      Left = 141
      Top = 79
      Width = 31
      Height = 13
      Caption = 'Mini'#65306
    end
    object Label2: TLabel
      Left = 235
      Top = 79
      Width = 48
      Height = 13
      Caption = #24207#21015#21495#65306
    end
    object Edit_pwd: TEdit
      Left = 48
      Top = 71
      Width = 86
      Height = 21
      TabOrder = 0
      Text = 'abcdefgh'
    end
    object Edit_mini: TEdit
      Left = 176
      Top = 71
      Width = 58
      Height = 21
      TabOrder = 1
      Text = '3'
    end
    object Edit_Serial: TEdit
      Left = 287
      Top = 71
      Width = 86
      Height = 21
      TabOrder = 2
      Text = '0'
    end
    object Button2: TButton
      Left = 394
      Top = 67
      Width = 89
      Height = 25
      Caption = #35835#21462#24207#21015#21495
      TabOrder = 3
      OnClick = Button2Click
    end
    object Button_Exit: TButton
      Left = 499
      Top = 67
      Width = 89
      Height = 25
      Caption = #36864#20986
      TabOrder = 4
      OnClick = Button_ExitClick
    end
  end
  object Button13: TButton
    Left = 488
    Top = 120
    Width = 120
    Height = 25
    Caption = #26597#30475#38169#35823#32534#30721
    TabOrder = 3
    OnClick = Button13Click
  end
  object CheckBox1: TCheckBox
    Left = 376
    Top = 128
    Width = 97
    Height = 17
    Caption = #24320#21551#25945#31243
    TabOrder = 4
  end
end
