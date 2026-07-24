; CLW file contains information for the MFC ClassWizard

[General Info]
Version=1
LastClass=CDlgSetLed
LastTemplate=CDialog
NewFileInclude1=#include "stdafx.h"
NewFileInclude2=#include "8K_Demo60.h"

ClassCount=10
Class1=CMy8K_Demo60App
Class2=CMy8K_Demo60Dlg
Class3=CAboutDlg

ResourceCount=10
Resource1=IDD_FORMVIEW_PSD
Resource2=IDR_MAINFRAME
Resource3=IDD_MY8K_DEMO60_DIALOG
Resource4=IDD_FORMVIEW_TEST
Resource5=IDD_FORMVIEW_RW
Resource6=IDD_ABOUTBOX
Resource7=IDD_DIALOG_HLP
Class4=CDlgPsd
Class5=CDlgRW
Class6=CDlgSet
Class7=CDlgTest
Class8=CDlgTime
Resource8=IDD_FORMVIEW_TIME
Class9=CDlgHLP
Resource9=IDD_FORMVIEW_SET
Class10=CDlgSetLed
Resource10=IDD_DIALOG_SETLED

[CLS:CMy8K_Demo60App]
Type=0
HeaderFile=8K_Demo60.h
ImplementationFile=8K_Demo60.cpp
Filter=N

[CLS:CMy8K_Demo60Dlg]
Type=0
HeaderFile=8K_Demo60Dlg.h
ImplementationFile=8K_Demo60Dlg.cpp
Filter=D
LastObject=IDC_CHECK1
BaseClass=CDialog
VirtualFilter=dWC

[CLS:CAboutDlg]
Type=0
HeaderFile=8K_Demo60Dlg.h
ImplementationFile=8K_Demo60Dlg.cpp
Filter=D

[DLG:IDD_ABOUTBOX]
Type=1
Class=CAboutDlg
ControlCount=4
Control1=IDC_STATIC,static,1342177283
Control2=IDC_STATIC,static,1342308480
Control3=IDC_STATIC,static,1342308352
Control4=IDOK,button,1342373889

[DLG:IDD_MY8K_DEMO60_DIALOG]
Type=1
Class=CMy8K_Demo60Dlg
ControlCount=11
Control1=IDC_TAB_SUBFRAME,SysTabControl32,1342177280
Control2=IDC_STATIC,static,1342177287
Control3=IDC_EDIT_SERIAL,edit,1350631552
Control4=IDC_EDIT_MINI,edit,1350631552
Control5=IDC_EDIT_PSD,edit,1350631552
Control6=IDC_BUTTON_GET_SERIAL,button,1342242816
Control7=IDC_STATIC,static,1342308352
Control8=IDC_STATIC,static,1342308352
Control9=IDC_EDIT_DISPLAY,edit,1352730628
Control10=IDC_STATIC,static,1342308352
Control11=IDC_CHECK1,button,1342242819

[CLS:CDlgPsd]
Type=0
HeaderFile=DlgPsd.h
ImplementationFile=DlgPsd.cpp
BaseClass=CDialog
Filter=D
LastObject=IDC_BUTTON_SET
VirtualFilter=dWC

[CLS:CDlgRW]
Type=0
HeaderFile=DlgRW.h
ImplementationFile=DlgRW.cpp
BaseClass=CDialog
Filter=D
LastObject=IDC_BUTTON_WSTR
VirtualFilter=dWC

[CLS:CDlgSet]
Type=0
HeaderFile=DlgSet.h
ImplementationFile=DlgSet.cpp
BaseClass=CDialog
Filter=D
LastObject=IDC_DATETIME_PICKER_DATE
VirtualFilter=dWC

[CLS:CDlgTest]
Type=0
HeaderFile=DlgTest.h
ImplementationFile=DlgTest.cpp
BaseClass=CDialog
Filter=D
LastObject=IDC_BUTTON_TEST
VirtualFilter=dWC

[CLS:CDlgTime]
Type=0
HeaderFile=DlgTime.h
ImplementationFile=DlgTime.cpp
BaseClass=CDialog
Filter=D
LastObject=IDC_BUTTON_RESET
VirtualFilter=dWC

[DLG:IDD_FORMVIEW_TIME]
Type=1
Class=CDlgTime
ControlCount=4
Control1=IDC_EDIT_TIME,edit,1350633600
Control2=IDC_BUTTON_READ,button,1342242816
Control3=IDC_BUTTON_CLEAN,button,1342242816
Control4=IDC_BUTTON_RESET,button,1342242816

[DLG:IDD_FORMVIEW_SET]
Type=1
Class=CDlgSet
ControlCount=17
Control1=IDC_STATIC,button,1342177287
Control2=IDC_RADIO_CONFINE_M,button,1342308361
Control3=IDC_RADIO_CONFINE_COUNT,button,1342177289
Control4=IDC_RADIO_CONFINE_SECTION,button,1342177289
Control5=IDC_EDIT_MINUTE,edit,1350631552
Control6=IDC_EDIT_COUNT,edit,1350631552
Control7=IDC_DATETIME_PICKER_DATE,SysDateTimePick32,1342242848
Control8=IDC_DATETIMEPICKER_TIME,SysDateTimePick32,1342242857
Control9=IDC_BUTTON_SET,button,1342242816
Control10=IDC_BUTTON_QUERY,button,1342242816
Control11=IDC_BUTTON_BREAK,button,1342242816
Control12=IDC_BUTTON_TEST,button,1342242816
Control13=IDC_CHECK_PUP_WIN,button,1342242819
Control14=IDC_EDIT_CONFINE_PSD,edit,1350631552
Control15=IDC_STATIC,static,1342308352
Control16=IDC_EDIT1,edit,1350631556
Control17=IDC_STATIC,static,1342308352

[DLG:IDD_FORMVIEW_RW]
Type=1
Class=CDlgRW
ControlCount=10
Control1=IDC_EDIT_ADDR,edit,1350631552
Control2=IDC_EDIT_DIGITAL,edit,1350631552
Control3=IDC_EDIT_STR,edit,1350631552
Control4=IDC_BUTTON_RD,button,1342242816
Control5=IDC_BUTTON_WD,button,1342242816
Control6=IDC_BUTTON_RSTR,button,1342242816
Control7=IDC_BUTTON_WSTR,button,1342242816
Control8=IDC_STATIC,static,1342308352
Control9=IDC_STATIC,static,1342308352
Control10=IDC_STATIC,static,1342308352

[DLG:IDD_FORMVIEW_PSD]
Type=1
Class=CDlgPsd
ControlCount=7
Control1=IDC_EDIT_OLD,edit,1350631552
Control2=IDC_EDIT_NEW,edit,1350631552
Control3=IDC_EDIT_NEW_REPT,edit,1350631552
Control4=IDC_BUTTON_SET,button,1342242816
Control5=IDC_STATIC,static,1342308352
Control6=IDC_STATIC,static,1342308352
Control7=IDC_STATIC,static,1342308352

[DLG:IDD_FORMVIEW_TEST]
Type=1
Class=CDlgTest
ControlCount=17
Control1=IDC_EDIT_RAND,edit,1350633600
Control2=IDC_EDIT_SPC,edit,1350633600
Control3=IDC_EDIT_LF32,edit,1350633600
Control4=IDC_EDIT_RET,edit,1350633600
Control5=IDC_EDIT_KEY1,edit,1350631552
Control6=IDC_EDIT_KEY2,edit,1350631552
Control7=IDC_EDIT_KEY3,edit,1350631552
Control8=IDC_EDIT_KEY4,edit,1350631552
Control9=IDC_BUTTON_TEST,button,1342242816
Control10=IDC_STATIC,static,1342308352
Control11=IDC_STATIC,static,1342308352
Control12=IDC_STATIC,static,1342308352
Control13=IDC_STATIC,static,1342308352
Control14=IDC_STATIC,static,1342308352
Control15=IDC_STATIC,static,1342308352
Control16=IDC_STATIC,static,1342308352
Control17=IDC_STATIC,static,1342308352

[DLG:IDD_DIALOG_HLP]
Type=1
Class=CDlgHLP
ControlCount=2
Control1=IDCANCEL,button,1342242816
Control2=IDC_EDIT2,edit,1353785348

[CLS:CDlgHLP]
Type=0
HeaderFile=DlgHLP.h
ImplementationFile=DlgHLP.cpp
BaseClass=CDialog
Filter=D
LastObject=CDlgHLP
VirtualFilter=dWC

[DLG:IDD_DIALOG_SETLED]
Type=1
Class=CDlgSetLed
ControlCount=6
Control1=IDOK,button,1342242817
Control2=IDC_STATIC,static,1342308352
Control3=IDC_EDIT1,edit,1350631552
Control4=IDC_STATIC,static,1342308352
Control5=IDC_EDIT3,edit,1350631552
Control6=IDC_CHECK1,button,1342242819

[CLS:CDlgSetLed]
Type=0
HeaderFile=DlgSetLed.h
ImplementationFile=DlgSetLed.cpp
BaseClass=CDialog
Filter=D
LastObject=CDlgSetLed
VirtualFilter=dWC

