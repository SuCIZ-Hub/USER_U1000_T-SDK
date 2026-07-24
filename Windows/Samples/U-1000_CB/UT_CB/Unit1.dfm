object Form1: TForm1
  Left = 649
  Top = 157
  Width = 562
  Height = 481
  Caption = 'Demo'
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
  object GroupBox1: TGroupBox
    Left = 8
    Top = 8
    Width = 537
    Height = 105
    Caption = #31649#29702#21152#23494#38145
    TabOrder = 0
    object Label1: TLabel
      Left = 8
      Top = 80
      Width = 36
      Height = 13
      Caption = #23494#30721#65306
    end
    object Label2: TLabel
      Left = 160
      Top = 80
      Width = 31
      Height = 13
      Caption = 'Mini'#65306
    end
    object Label3: TLabel
      Left = 240
      Top = 80
      Width = 72
      Height = 13
      Caption = #25351#23450#24207#21015#21495#65306
    end
    object Label20: TLabel
      Left = 8
      Top = 16
      Width = 525
      Height = 25
      AutoSize = False
      Caption = 
        #35831#36755#20837#27491#30830#30340#31649#29702#23494#30721'('#21152#23494#29399'key'#20540#39564#35777#21644#33719#21462#24207#21015#21495#19981#38656#35201#23494#30721')'#65292#33509#29992#21040#21160#24577#23494#30721#36824#38656#36755#20837#27491#30830#30340'Mini'#20540#65288'1-10'#65289#65292#35814#35265#30456#20851#35828 +
        #26126#25991#26723
      DragMode = dmAutomatic
      WordWrap = True
    end
    object Label21: TLabel
      Left = 8
      Top = 48
      Width = 525
      Height = 17
      AutoSize = False
      Caption = #21516#19968#30005#33041#19978#23454#29616#22810#29399#35775#38382#65292#38656#25552#20379#25351#23450#21152#23494#29399#24207#21015#21495#12290#35814#32454#20351#29992#35831#21442#29031#30456#20851#35828#26126#25991#26723
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -11
      Font.Name = 'MS Sans Serif'
      Font.Style = []
      ParentFont = False
      WordWrap = True
    end
    object Edit_Psd: TEdit
      Left = 48
      Top = 72
      Width = 100
      Height = 21
      TabOrder = 0
      Text = 'abcdefgh'
    end
    object Edit_Mini: TEdit
      Left = 192
      Top = 72
      Width = 33
      Height = 21
      TabOrder = 1
      Text = '3'
    end
    object Edit_SN: TEdit
      Left = 320
      Top = 72
      Width = 100
      Height = 21
      TabOrder = 2
      Text = '0'
    end
    object ButtonGetSN: TButton
      Left = 432
      Top = 72
      Width = 97
      Height = 25
      BiDiMode = bdLeftToRight
      Caption = #33719#21462#24207#21015#21495
      ParentBiDiMode = False
      TabOrder = 3
      OnClick = ButtonGetSNClick
    end
  end
  object PageControl1: TPageControl
    Left = 8
    Top = 120
    Width = 337
    Height = 313
    ActivePage = TabSheet2
    TabIndex = 1
    TabOrder = 1
    object TabSheet1: TTabSheet
      Caption = #27979#35797
      object Label4: TLabel
        Left = 40
        Top = 16
        Width = 49
        Height = 13
        AutoSize = False
        Caption = #38543#26426#25968
      end
      object Label5: TLabel
        Left = 16
        Top = 40
        Width = 97
        Height = 13
        AutoSize = False
        Caption = 'ShieldPc'#36820#22238#20540
      end
      object Label7: TLabel
        Left = 176
        Top = 40
        Width = 129
        Height = 13
        AutoSize = False
        Caption = 'Lock32_Function'#36820#22238#20540
      end
      object Label6: TLabel
        Left = 16
        Top = 88
        Width = 65
        Height = 13
        AutoSize = False
        Caption = #36820#22238#32467#26524
      end
      object Label8: TLabel
        Left = 16
        Top = 144
        Width = 41
        Height = 13
        Caption = 'key'#20540#65306
      end
      object Label22: TLabel
        Left = 8
        Top = 200
        Width = 239
        Height = 13
        Caption = #22312#23545#24212#26694#20013#36755#20837#21152#23494#38145'key'#20540'('#22235#32452#21807#19968#30828#20214#30721')'
      end
      object Label23: TLabel
        Left = 8
        Top = 216
        Width = 185
        Height = 13
        Caption = #28857#20987#27979#35797#25353#38062#36827#34892#21152#23494#38145'key'#20540#39564#35777
      end
      object Label24: TLabel
        Left = 8
        Top = 232
        Width = 204
        Height = 13
        Caption = #33509#39564#35777#36890#36807#65292#21017#20449#24687#26639#25552#31034#21152#23494#38145#27491#24120
      end
      object Label25: TLabel
        Left = 8
        Top = 248
        Width = 257
        Height = 13
        Caption = #33509#39564#35777#22833#36133#65292#21017#20449#24687#26639#25552#31034'key'#20540#38169#35823#25110#26080#21152#23494#38145
      end
      object Edit_Rand: TEdit
        Left = 96
        Top = 8
        Width = 100
        Height = 21
        ReadOnly = True
        TabOrder = 0
      end
      object Edit_ShieldPc: TEdit
        Left = 16
        Top = 56
        Width = 100
        Height = 21
        TabOrder = 1
      end
      object Edit_Lock32: TEdit
        Left = 176
        Top = 56
        Width = 100
        Height = 21
        TabOrder = 2
      end
      object Edit_Ret: TEdit
        Left = 16
        Top = 104
        Width = 265
        Height = 21
        TabOrder = 3
      end
      object Edit_key1: TEdit
        Left = 64
        Top = 136
        Width = 49
        Height = 21
        TabOrder = 4
        Text = '12345'
      end
      object Edit_key2: TEdit
        Left = 128
        Top = 136
        Width = 49
        Height = 21
        TabOrder = 5
        Text = '12345'
      end
      object Edit_key3: TEdit
        Left = 192
        Top = 136
        Width = 49
        Height = 21
        TabOrder = 6
        Text = '12345'
      end
      object Edit_key4: TEdit
        Left = 256
        Top = 136
        Width = 49
        Height = 21
        TabOrder = 7
        Text = '12345'
      end
      object ButtonTest: TButton
        Left = 120
        Top = 168
        Width = 75
        Height = 25
        Caption = #27979#35797
        TabOrder = 8
        OnClick = ButtonTestClick
      end
    end
    object TabSheet2: TTabSheet
      Caption = #35835#20889#21152#23494#38145
      ImageIndex = 1
      object Label9: TLabel
        Left = 40
        Top = 16
        Width = 49
        Height = 13
        AutoSize = False
        Caption = #22320#22336
      end
      object Label10: TLabel
        Left = 136
        Top = 16
        Width = 153
        Height = 13
        AutoSize = False
        Caption = #23383#31526#21644#25968#20540#20351#29992#21516#19968#22320#22336
      end
      object Label11: TLabel
        Left = 16
        Top = 48
        Width = 65
        Height = 13
        AutoSize = False
        Caption = #20889#20837#25968#20540
      end
      object Label12: TLabel
        Left = 16
        Top = 80
        Width = 65
        Height = 13
        AutoSize = False
        Caption = #20889#20837#23383#31526
      end
      object Edit_Addr: TEdit
        Left = 80
        Top = 9
        Width = 49
        Height = 21
        TabOrder = 0
        Text = '1'
      end
      object Edit_Num: TEdit
        Left = 80
        Top = 40
        Width = 121
        Height = 21
        TabOrder = 1
        Text = '123456789'
      end
      object Edit_Str: TEdit
        Left = 80
        Top = 72
        Width = 121
        Height = 21
        TabOrder = 2
        Text = 'abcd'
      end
      object Button_WriteN: TButton
        Left = 216
        Top = 40
        Width = 81
        Height = 25
        Caption = #20889#20837#25968#20540
        TabOrder = 3
        OnClick = Button_WriteNClick
      end
      object Button_WriteS: TButton
        Left = 216
        Top = 72
        Width = 81
        Height = 25
        Caption = #20889#20837#23383#31526#20018
        TabOrder = 4
        OnClick = Button_WriteSClick
      end
      object Button_ReadN: TButton
        Left = 40
        Top = 104
        Width = 81
        Height = 25
        Caption = #35835#21462#25968#20540
        TabOrder = 5
        OnClick = Button_ReadNClick
      end
      object Button_ReadS: TButton
        Left = 152
        Top = 104
        Width = 81
        Height = 25
        Caption = #35835#21462#23383#31526#20018
        TabOrder = 6
        OnClick = Button_ReadSClick
      end
      object Memo2: TMemo
        Left = 8
        Top = 136
        Width = 313
        Height = 129
        Lines.Strings = (
          #22312#25805#20316#22320#22336#36755#20837#26694#20013#20889#20837#35201#25805#20316#30340#22320#22336
          #22312#25968#20540#25110#23383#31526#20018#36755#20837#26694#20013#20889#20837#25968#20540#25110#23383#31526
          #28857#20987#20889#20837#25968#20540#25110#32773#20889#20837#23383#31526#36827#34892#20889#20837#25805#20316
          #28857#20987#35835#21462#25968#20540#25110#35835#21462#23383#31526#23436#25104#35835#21462#25805#20316
          #25805#20316#25104#21151#65292#20449#24687#26639#25552#31034#25805#20316#25104#21151
          #25805#20316#22833#36133#65292#23558#26174#31034#38169#35823#30721
          #27880#65306#21333#20010#22320#22336#23481#37327#20026'4'#23383#33410#65288#25968#20540#26368#22823#20026
          '2147483647'#23383#31526#26368#22823#20026#22235#20010#23383#31526#25110#20004#20010#27721#23383#65289
          #29992#25143#21487#25805#20316#26377#25928#22320#22336#33539#22260#65288'0-1151'#65289' '#24635#23481#37327'4K'
          '')
        TabOrder = 7
      end
    end
    object TabSheet3: TTabSheet
      Caption = #35774#32622#26399#38480
      ImageIndex = 2
      object Label13: TLabel
        Left = 24
        Top = 160
        Width = 60
        Height = 13
        Caption = #26399#38480#23494#30721#65306
      end
      object Label28: TLabel
        Left = 24
        Top = 192
        Width = 60
        Height = 13
        Caption = #26399#38480#35774#32622#65306
      end
      object GroupBox2: TGroupBox
        Left = 8
        Top = 8
        Width = 217
        Height = 73
        Caption = #38480#26102#38480#27425#21151#33021
        TabOrder = 0
        object Label14: TLabel
          Left = 8
          Top = 48
          Width = 77
          Height = 13
          Caption = #38480#26102'/'#38480#27425#20540#65306
        end
        object Label15: TLabel
          Left = 176
          Top = 48
          Width = 29
          Height = 13
          Caption = #27425'/'#20998
        end
        object Edit_Limit: TEdit
          Left = 96
          Top = 40
          Width = 73
          Height = 21
          TabOrder = 0
          Text = '12345'
        end
        object RadioButton1: TRadioButton
          Left = 8
          Top = 16
          Width = 73
          Height = 17
          Caption = #38480#26102
          TabOrder = 1
          OnClick = RadioButton1Click
        end
        object RadioButton2: TRadioButton
          Left = 104
          Top = 16
          Width = 57
          Height = 17
          Caption = #38480#27425
          TabOrder = 2
          OnClick = RadioButton2Click
        end
      end
      object GroupBox3: TGroupBox
        Left = 8
        Top = 80
        Width = 217
        Height = 65
        Caption = #26368#32456#26399#38480#21151#33021
        TabOrder = 1
        object RadioButton3: TRadioButton
          Left = 8
          Top = 16
          Width = 113
          Height = 17
          Caption = #26368#32456#26399#38480
          TabOrder = 0
          OnClick = RadioButton3Click
        end
      end
      object ButtonSetLock: TButton
        Left = 240
        Top = 16
        Width = 75
        Height = 25
        Caption = #35774#32622#26399#38480
        TabOrder = 2
        OnClick = ButtonSetLockClick
      end
      object Button2: TButton
        Left = 240
        Top = 56
        Width = 75
        Height = 25
        Caption = #26597#35810#21097#20313
        TabOrder = 3
        OnClick = Button2Click
      end
      object Button3: TButton
        Left = 240
        Top = 104
        Width = 75
        Height = 25
        Caption = #35299#38500#26399#38480
        TabOrder = 4
        OnClick = Button3Click
      end
      object Button4: TButton
        Left = 240
        Top = 144
        Width = 75
        Height = 25
        Caption = #27979#35797#26399#38480
        TabOrder = 5
        OnClick = Button4Click
      end
      object Edit_TermPsd: TEdit
        Left = 96
        Top = 152
        Width = 65
        Height = 21
        TabOrder = 6
        Text = '1234'
      end
      object DateTimePicker1: TDateTimePicker
        Left = 16
        Top = 120
        Width = 89
        Height = 21
        CalAlignment = dtaLeft
        Date = 40912.6008763657
        Time = 40912.6008763657
        DateFormat = dfShort
        DateMode = dmUpDown
        Kind = dtkDate
        ParseInput = False
        TabOrder = 7
      end
      object DateTimePicker2: TDateTimePicker
        Left = 120
        Top = 120
        Width = 89
        Height = 21
        CalAlignment = dtaLeft
        Date = 40912.6022166088
        Time = 40912.6022166088
        DateFormat = dfShort
        DateMode = dmUpDown
        Kind = dtkTime
        ParseInput = False
        TabOrder = 8
      end
      object CheckBox4: TCheckBox
        Left = 208
        Top = 184
        Width = 113
        Height = 17
        Caption = #21040#26399#24377#31383#25552#31034
        TabOrder = 9
      end
      object Memo1: TMemo
        Left = 8
        Top = 216
        Width = 313
        Height = 65
        Lines.Strings = (
          #39318#20808#36873#25321#26102#38388#20351#29992#26041#24335#65288#38480#26102#38480#27425#25110#26368#32456#26399#38480#21151#33021#65289
          #28982#21518#22312#23545#24212#36755#20837#26694#20013#36755#20837#35201#35774#32622#30340#26399#38480#20540
          #28857#20987#8220#35774#32622#26399#38480#8221#23436#25104#35774#32622
          #28857#20987#8220#26597#35810#21097#20313#8221#25353#38062#26597#35810#24403#21069#21097#20313#30340#26399#38480
          #28857#20987#8220#27979#35797#26399#38480#8221#26597#30475#21152#23494#26399#38480#26159#21542#21040#26399#12290#65288#27880#65306#33509
          #21040#26399#29992#25143#21487#36873#25321#24377#31383#25552#31034#25110#19981#24377#31383#25552#31034
          #28857#20987#8220#35299#38500#26399#38480#8221#35299#38500#30456#24212#38480#21046#12290#35299#38500#26399#38480#20381#36182#20110#26399
          #38480#23494#30721#25110#21160#24577#23494#30721#65292#26399#38480#23494#30721#23558#19968#27425#24615#27704#20037#35299#38500#20351#29992
          #38480#21046#65292#32780#29992#21160#24577#23494#30721#35299#38500#65292#21017#21152#23494#38145#22312#35299#38500#19978#19968#26399#38480
          #30340#21516#26102#20250#24490#29615#35774#32622#22909#19979#19968#36718#20351#29992#26399#38480#65292#21160#24577#23494#30721#38656#35201
          #32467#21512'Mini'#20540#20351#29992#21160#24577#23494#30721#30340#33719#21462#21450#20351#29992#35831#21442#32771#30456#20851#25991
          #26723#35828#26126
          #25104#21151#32473#20986#25104#21151#25552#31034#65292#22833#36133#32473#20986#38169#35823#30721
          '')
        ScrollBars = ssVertical
        TabOrder = 10
      end
      object Edit3: TEdit
        Left = 96
        Top = 184
        Width = 65
        Height = 21
        TabOrder = 11
        Text = '0'
      end
    end
    object TabSheet4: TTabSheet
      Caption = #26356#25913#23494#30721
      ImageIndex = 3
      object Label16: TLabel
        Left = 64
        Top = 16
        Width = 48
        Height = 13
        Caption = #26087#23494#30721#65306
      end
      object Label17: TLabel
        Left = 64
        Top = 48
        Width = 48
        Height = 13
        Caption = #26032#23494#30721#65306
      end
      object Label18: TLabel
        Left = 36
        Top = 80
        Width = 72
        Height = 13
        Caption = #30830#35748#26032#23494#30721#65306
      end
      object EditOldPass: TEdit
        Left = 128
        Top = 8
        Width = 121
        Height = 21
        PasswordChar = '*'
        TabOrder = 0
      end
      object EditNewPass: TEdit
        Left = 128
        Top = 40
        Width = 121
        Height = 21
        PasswordChar = '*'
        TabOrder = 1
      end
      object EditNewPassR: TEdit
        Left = 128
        Top = 72
        Width = 121
        Height = 21
        PasswordChar = '*'
        TabOrder = 2
      end
      object ButtonModPass: TButton
        Left = 128
        Top = 104
        Width = 75
        Height = 25
        Caption = #26356#25913#23494#30721
        TabOrder = 3
        OnClick = ButtonModPassClick
      end
      object Memo3: TMemo
        Left = 8
        Top = 136
        Width = 313
        Height = 129
        Lines.Strings = (
          #22312#26087#23494#30721#36755#20837#26694#20013#36755#20837#26087#23494#30721
          #22312#26032#23494#30721#26694#20013#36755#20837#26032#23494#30721#65288#35831#35880#24910#20351#29992#35813#21151#33021#65289#12290
          #37325#35201#25552#31034#65306#26032#23494#30721#24517#39035#20026'8'#20301#65281
          #35831#29282#35760#20462#25913#21518#30340#26032#23494#30721#65292
          #21542#21017#23558#26080#27861#20351#29992#23494#30721#30456#20851#21151#33021#12290
          #28857#20987#26356#25913#23494#30721#23436#25104#23494#30721#20462#25913
          #25104#21151#32473#20986#25104#21151#25552#31034#65292#22833#36133#26174#31034#38169#35823#30721)
        TabOrder = 4
      end
    end
    object TabSheet5: TTabSheet
      Caption = #26102#38388#31649#29702
      ImageIndex = 4
      object Label19: TLabel
        Left = 16
        Top = 24
        Width = 96
        Height = 13
        Caption = #21152#23494#38145#24403#21069#26102#38388#65306
      end
      object Edit_Time: TEdit
        Left = 128
        Top = 16
        Width = 161
        Height = 21
        TabOrder = 0
      end
      object ButtonReadTime: TButton
        Left = 24
        Top = 56
        Width = 75
        Height = 25
        Caption = #35835#21462#26102#38388
        TabOrder = 1
        OnClick = ButtonReadTimeClick
      end
      object ButtonClear: TButton
        Left = 128
        Top = 56
        Width = 75
        Height = 25
        Caption = #28165#31354#26174#31034
        TabOrder = 2
        OnClick = ButtonClearClick
      end
      object ButtonReSetTime: TButton
        Left = 232
        Top = 56
        Width = 75
        Height = 25
        Caption = #37325#35774#26102#38388
        TabOrder = 3
        OnClick = ButtonReSetTimeClick
      end
      object Memo4: TMemo
        Left = 8
        Top = 96
        Width = 313
        Height = 169
        Lines.Strings = (
          #28857#20987#35835#21462#26102#38388#25353#38062#23558#35835#21462#21152#23494#29399#26102#38388
          #35835#21462#22833#36133#23558#26174#31034#38169#35823#30721
          #37325#35774#26102#38388#29992#20110#26657#27491#21152#23494#29399#26102#38388#19982#30005#33041#31995#32479#26102#38388#21516#27493
          #23494#30721#38656#35201#21160#24577#23494#30721#65288#22312#23494#30721#36755#20837#26694#20013#36755#20837#21160#24577#23494#30721#65289
          #19968#22825#20043#20869#26102#38388#26368#22823#21487#35843#25972#33539#22260#20026'10'#20998#38047#65292#36880#22825#32047#35745
          #21160#24577#23494#30721#30340#33719#21462#19982#20351#29992#65292#35814#35265#30456#20851#25991#26723
          #37325#35774#25104#21151#32473#20986#25104#21151#25552#31034#65292#22833#36133#23558#26174#31034#38169#35823#30721)
        TabOrder = 4
      end
    end
    object TabSheet6: TTabSheet
      Caption = 'Led'#31649#29702
      ImageIndex = 5
      object Label26: TLabel
        Left = 56
        Top = 48
        Width = 35
        Height = 13
        Caption = 'LedOn:'
      end
      object Label27: TLabel
        Left = 56
        Top = 80
        Width = 44
        Height = 13
        Caption = 'LedTime:'
      end
      object Edit1: TEdit
        Left = 112
        Top = 40
        Width = 121
        Height = 21
        TabOrder = 0
        Text = '0'
      end
      object Edit2: TEdit
        Left = 112
        Top = 72
        Width = 121
        Height = 21
        TabOrder = 1
        Text = '0'
      end
      object CheckBox2: TCheckBox
        Left = 112
        Top = 112
        Width = 97
        Height = 17
        Caption = 'flag'
        TabOrder = 2
      end
      object Button5: TButton
        Left = 112
        Top = 152
        Width = 75
        Height = 25
        Caption = 'Set'
        TabOrder = 3
        OnClick = Button5Click
      end
    end
  end
  object Memo_Out: TMemo
    Left = 352
    Top = 144
    Width = 185
    Height = 289
    Lines.Strings = (
      '')
    TabOrder = 2
  end
  object CheckBox1: TCheckBox
    Left = 352
    Top = 120
    Width = 97
    Height = 17
    Caption = #24320#21551#25945#31243
    TabOrder = 3
  end
  object Button1: TButton
    Left = 440
    Top = 120
    Width = 97
    Height = 17
    Caption = #38169#35823#21015#34920
    TabOrder = 4
    OnClick = Button1Click
  end
end
