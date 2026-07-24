unit Unit1;

interface

//uses
//  Windows, Messages, SysUtils, Variants, Classes, Graphics, Controls, Forms,
//  Dialogs, StdCtrls, ComCtrls,DateUtils;

  uses
  Winapi.Windows, Winapi.Messages, System.SysUtils, System.Variants, System.Classes, System.DateUtils, System.StrUtils,
  Vcl.Graphics, Vcl.Controls, Vcl.Forms, Vcl.Dialogs, Vcl.StdCtrls, Vcl.ComCtrls, Vcl.ExtCtrls;

type
  TForm1 = class(TForm)
    PageControl1: TPageControl;
    TabSheet1: TTabSheet;
    TabSheet2: TTabSheet;
    TabSheet3: TTabSheet;
    Button1: TButton;
    Edit_key1: TEdit;
    Edit_key2: TEdit;
    Edit_key3: TEdit;
    Edit_key4: TEdit;
    TabSheet4: TTabSheet;
    TabSheet5: TTabSheet;
    ListBox_display: TListBox;
    Label8: TLabel;
    Label17: TLabel;
    Edit7: TEdit;
    Label16: TLabel;
    Edit16: TEdit;
    Button3: TButton;
    Button4: TButton;
    Label20: TLabel;
    Edit20: TEdit;
    Label19: TLabel;
    Edit21: TEdit;
    Button5: TButton;
    Button12: TButton;
    Button14: TButton;
    Label23: TLabel;
    Edit24: TEdit;
    Label24: TLabel;
    Edit25: TEdit;
    Button6: TButton;
    Button10: TButton;
    Button8: TButton;
    Label25: TLabel;
    Edit26: TEdit;
    Button7: TButton;
    Label14: TLabel;
    Label28: TLabel;
    Label29: TLabel;
    Label30: TLabel;
    Label31: TLabel;
    Label4: TLabel;
    Label5: TLabel;
    Label6: TLabel;
    Edit1: TEdit;
    Edit2: TEdit;
    Edit3: TEdit;
    Edit4: TEdit;
    Label22: TLabel;
    Label27: TLabel;
    Label32: TLabel;
    Label33: TLabel;
    GroupBox1: TGroupBox;
    Label1: TLabel;
    Edit_pwd: TEdit;
    Label3: TLabel;
    Edit_mini: TEdit;
    Label2: TLabel;
    Edit_Serial: TEdit;
    Button2: TButton;
    Button_Exit: TButton;
    Edit5: TEdit;
    Label39: TLabel;
    GroupBox2: TGroupBox;
    RadioButton1: TRadioButton;
    Label26: TLabel;
    Edit8: TEdit;
    RadioButton2: TRadioButton;
    RadioButton4: TRadioButton;
    Label21: TLabel;
    Label7: TLabel;
    Button13: TButton;
    CheckBox1: TCheckBox;
    DateTimePicker3: TDateTimePicker;
    DateTimePicker4: TDateTimePicker;
    TabSheet6: TTabSheet;
    Label9: TLabel;
    Edit6: TEdit;
    Label10: TLabel;
    Edit9: TEdit;
    CheckBox2: TCheckBox;
    Button9: TButton;
    procedure Button1Click(Sender: TObject);
    procedure Button_ExitClick(Sender: TObject);
    procedure Button3Click(Sender: TObject);
    procedure Button4Click(Sender: TObject);
    procedure Button5Click(Sender: TObject);
    procedure Button12Click(Sender: TObject);
    procedure Button14Click(Sender: TObject);
    procedure Button6Click(Sender: TObject);
    procedure Button8Click(Sender: TObject);
    procedure RadioButton1Click(Sender: TObject);
    procedure RadioButton2Click(Sender: TObject);
    procedure RadioButton4Click(Sender: TObject);
    procedure Button10Click(Sender: TObject);
    procedure Button7Click(Sender: TObject);
    procedure PageControl1Change(Sender: TObject);
    procedure Button2Click(Sender: TObject);
  //  procedure FormCreate(Sender: TObject);
    procedure Button9Click(Sender: TObject);
    procedure Button11Click(Sender: TObject);
    procedure Button13Click(Sender: TObject);
    procedure FormCreate(Sender: TObject);
    //procedure Button15Click(Sender: TObject);
  private
    { Private declarations }
  public
    { Public declarations }
    
  end;

//    Function CheckError(ErrorCode :integer):String;
   type
  Tyear=2008..2099;
  Tmonter=1..12;
  Tday=1..31;
  Thour=0..23;
  Tminter=0..59;
  Tsecond=0..59;
   
var
  Form1: TForm1;
  FileNmae: string;
     limittime:integer=3;
     UseFlag:integer=1;

implementation
Uses Unit2;
Function InitiateLock  (uSerial:LongInt ): Boolean;stdcall;external 'cdll8.dll';
Function TerminateLock(uSerial:LongInt ):Boolean ;stdcall;external 'cdll8.dll';
//Function ShieldPC(uRandomNum:LongWord;uKey1:LongInt;uKey2:LongInt;uKey3:LongInt;uKey4:LongInt):LongWord;stdcall;external 'cdll8.dll'
Function Lock32_Function(uRandomNum: LongInt; puRet: PLongInt; uSerial: LongWord): Boolean;stdcall;external 'cdll8.dll';
//Function WriteLock(uAddr:integer;Buffer:Pointer;pszPsd:PChar ;uSerial:longint;uMini:longint):Boolean;stdcall;external 'cdll8.dll';
//Function ReadLock(uAddr:integer;Buffer:Pointer;pszPsd:PChar ;uSerial:longint;uMini:longint):Boolean;stdcall;external 'cdll8.dll';
function WriteLock(uAddr: LongWord; Buffer: Pointer; pszPsd: PAnsiChar; uSerial: LongWord; uMini: LongWord): Boolean; stdcall; external 'cdll8.dll' name 'WriteLock';
function ReadLock(uAddr: LongWord; Buffer: Pointer; pszPsd: PAnsiChar; uSerial: LongWord; uMini: LongWord): Boolean; stdcall; external 'cdll8.dll' name 'ReadLock';

function WriteLockEx(uAddr: LongWord; Buffer: Pointer; uWLen: LongWord; pszPsd: PAnsiChar; uSerial: LongWord; uMini: LongWord): Boolean; stdcall; external 'cdll8.dll' name 'WriteLockEx';
function ReadLockEx(uAddr: LongWord; Buffer: Pointer; uRLen: LongWord; pszPsd: PAnsiChar; uSerial: LongWord; uMini: LongWord): Boolean; stdcall; external 'cdll8.dll' name 'ReadLockEx';

Function Counter(pszPsd:PAnsiChar ;uSerial:LongInt ;uMini:LongInt ;uSign:LongInt;uCount:PLongInt):Boolean; stdcall;external 'cdll8.dll';
Function SetLock(uFunction:LongInt;puParam:PLongInt;uParam:LongInt;pszParam:PAnsiChar;pszPsd:PAnsiChar;uSerial:LongInt;mini:longint):Boolean;stdcall;external 'cdll8.dll';
Function ResetTime(pszPsd:PAnsiChar;SerialOK:longint;mini:longint):Boolean;stdcall;external 'cdll8.dll';
//Function ReadTime(rtime:PLongInt; psw: PAnsiChar; a:LongInt; b:LongInt):Boolean;stdcall;external 'cdll8.dll';
function ReadTime(rtime:PLongInt; psw: PAnsiChar; uSerial: LongInt; mini: LongInt): Boolean; stdcall; external 'cdll8.dll' name 'ReadTime';
Function LYFGetLastErr():LongInt;stdcall;external 'cdll8.dll';
Function SetLedTime(LedOn:integer;LedTime:integer;flag:integer;pwd:string;uSerial:longint;uMini:longint):Boolean;stdcall;external 'cdll8.dll';
{$R *.dfm}

Function ShieldPC(input_data:longint;key1:longword;key2:longword;key3:longword;key4:longword):longint;
var
  x,x1,x2,y,y1,y11,y2,y22:longword;
  outdata1,outdata2:longword;
  ReTurnData:longint;
begin
  x := input_data And $ffff0000;
  x := x shr 16;

  outdata2 := x;
  outdata1 := input_data And $0000ffff;
  x1 := outdata1;
  x2 := outdata2;

  y1  := x1 xor key2;
  y11 := x2 xor key1;

  y1 := y1 +y11;
  y1 := y1 mod 65536;

  if y1>32767 then
    y1 := y1 - 32767;

  y1 := y1 xor 16;
  y1 := y1 mod 65536;

  if y1>32767 then
    y1 := y1 - 32767;

  y1 := y1 mod key4;
  y1 := y1 mod 65536;

  y  := y1 xor key3;
  if y>50000 then
    y := y - 50000 - 1;

  y11 := x1 + key1;
  y11 := y11 mod 65536;

  if y11>32767 then
    y11 := y11 - 32767;

  y22 := y11 mod key3;
  y22 := y22 mod 65536;

  y11 := key4 xor x2;
  y2  := y22 xor y11;

  if y2>50000 then
    y2 := y2 - 50000 -1;
  y := y xor y2;

  y2 := y2 mod 65536;
  ReTurnData := y2;
  ReTurnData := ReTurnData shl 16;
  ReTurnData := ReTurnData xor y;

  result := ReTurnData;
end;

procedure TForm1.Button1Click(Sender: TObject);
var randnum:LongInt;
    randLock32:LongInt;
    randShield:LongInt;
    key1,key2,key3,key4:integer;
    str:string;
    ret:Boolean;
begin

    if checkbox1.Checked then
    begin
    FileNmae :=  '..\\hlp\\test.txt';
    application.CreateForm(tformhlp,formhlp);
    formhlp.ShowModal;
    end
    else

    listbox_display.Clear;
    listbox_display.Items.Add('测试加密狗合法性');
    //产生随机数
    key1:=StrToInt(Edit_key1.Text);
    key2:=StrToInt(Edit_key2.Text);
    key3:=StrToInt(Edit_key3.Text);
    key4:=StrToInt(Edit_key4.Text);
    Randomize;
    //randnum:=random()* 65535+rand()*32761+rand()*256+rand()*128 ;
    randnum:=$7fffffff-random($ffffffff);
    str:='随机数：'+IntToStr( randnum );
     Edit1.Text:=IntToStr( randnum );

    ListBox_display.Items.Add(str);
    //加密锁内部函数
   ret:=Lock32_Function(randnum,@randLock32,StrToInt(Edit_Serial.Text));
            str:='randLock32:'+IntToStr(randLock32);
            Edit3.Text:=IntToStr(randLock32);
            ListBox_display.Items.Add(str);
   if ret then
     begin
    //程序函数
    randShield:=shieldPC(randnum,key1,key2,key3,key4);
    str:='shieldpc:'+ IntToStr(randShield);
    Edit2.Text:=IntToStr(randShield);
       ListBox_display.Items.Add(str);
    if randLock32=randShield then
    begin
    str:='加密锁校验正确！';
    Edit4.Text:=str;
    ListBox_display.Items.Add(str);
    end
    else
    begin
    str:='加密锁校验错误！';
    Edit4.Text:=str;
    listbox_display.Items.Add(IntToStr(LYFGetLastErr()));
    end
    end

end;

procedure TForm1.Button_ExitClick(Sender: TObject);
  var
  Serial:LongInt;
  ret:Boolean;
begin
  listbox_display.Clear;
  listbox_display.Items.Add('关闭加密锁操作');
  Serial:=StrToInt(Edit_serial.Text);
  ret:=TerminateLock(Serial);
  if ret then
begin
  close
end
  else
  begin
  listbox_display.Items.Add('关闭加密锁失败\n失败代码：');
  listbox_display.Items.Add(IntToStr(LYFGetLastErr()));
  end

end;

procedure TForm1.Button3Click(Sender: TObject);
var
      lockaddress : integer;
      password : PChar;
      mini:longint;
      Serial:longint;
      LockWrite:Boolean;
      writedate:PChar;

//      sendwritedate:array[0..10] of Char;
begin
      if checkbox1.Checked then
      begin
      FileNmae :=  '..\\hlp\\write.txt';
      application.CreateForm(tformhlp,formhlp);
      formhlp.ShowModal;
      end
      else

      listbox_display.Clear;
      listbox_display.Items.Add('写入数据');
      lockaddress:=StrToInt(Edit7.Text);//读取输入地址 0-19
      password:=PChar(Edit_pwd.Text);
      mini:=StrToInt(Edit_mini.Text);
      Serial:=StrToInt(Edit_Serial.Text);
//      GetMem(writedate, 8 * SizeOf(char));
       writedate:=PChar(Edit16.Text);
 //    LockWrite:=WriteLock(lockaddress,PAnsiChar(AnsiString(writedate)),PAnsiChar(AnsiString(password)),Serial,mini); //调用WriteLock函数
       LockWrite:=WriteLockEx(lockaddress,PAnsiChar(AnsiString(writedate)),16,PAnsiChar(AnsiString(password)),Serial,mini);//调用WriteLockEx函数

      if LockWrite then
      begin
      ListBox_display.Items.Add('写入数据成功');
      ListBox_display.Items.Add('写入地址：'+IntToStr(lockaddress));
      ListBox_display.Items.Add('写入数据为：'+ writedate);
      end
      else
      begin
      ListBox_display.Items.Add('数据写入错误！错误编码：');
      ListBox_display.Items.Add(IntToHex(LYFGetLastErr()));
      end
end;

procedure TForm1.Button4Click(Sender: TObject);
var
    password:PChar;
    lockaddress:longint;
    lockdata:Boolean;
    mini:longint;
    Serial:longint;
    plockdata:Pchar;
    str:array[0..15] of AnsiChar;
//    str:array[0..32] of Char;
begin
    if checkbox1.Checked then
    begin
    FileNmae :=  '..\\hlp\\read.txt';
    application.CreateForm(tformhlp,formhlp);
    formhlp.ShowModal;
    end
    else

    listbox_display.Clear;
    listbox_display.Items.Add('读取数据');
    password:=PChar(Edit_pwd.Text);
    mini:=StrToInt(Edit_mini.Text);
    Serial:=StrToInt(Edit_Serial.Text);
    lockaddress:=StrToInt(Edit7.Text);//读取输入地址 0-19
//    lockdata:=ReadLock(lockaddress,@str,PAnsiChar(AnsiString(password)),Serial,mini);//调用ReadLock函数输出
    lockdata:=ReadLockEx(lockaddress,@str,16,PAnsiChar(AnsiString(password)),Serial,mini);//调用ReadLockEx函数输出
    if lockdata then
    begin
    ListBox_display.Items.Add('读取数据成功');
    ListBox_display.Items.Add('读取地址：'+Edit7.Text);
    ListBox_display.Items.Add('读取数据为：'+ str);
    end
    else
    begin
    ListBox_display.Items.Add('数据读取失败！错误编码：');
    //ListBox_display.Items.Add(IntToStr(LYFGetLastErr()));
    ListBox_display.Items.Add(IntToHex(LYFGetLastErr()));
    end

end;


procedure TForm1.Button5Click(Sender: TObject);
var
    puParam:LongInt;
    uParam:LongInt;
    passw:PChar;//声明新密码变量
    password:PChar;
    functioncode:LongInt;
    retval:Boolean;
    mini:longint;
    Serial:longint;
begin
    if checkbox1.Checked then
    begin
      FileNmae :=  '..\\hlp\\setlock7.txt';
      application.CreateForm(tformhlp,formhlp);
      formhlp.ShowModal;
    end
    else

    listbox_display.Clear;
    listbox_display.Items.Add('更改加密狗密码');
    uParam:=0;
    password:=PChar(Edit20.Text);
    functioncode:=7;
    passw:=PChar(Edit21.Text);
    Serial:=StrToInt(Edit_Serial.Text);
    mini:=StrToInt(Edit_mini.Text);
    if edit21.Text='' then
    begin
    MessageBox(0,'新密码不能为空', '提示信息', MB_ICONQUESTION+MB_OK) ;
    exit
    end
    else if edit21.Text<>edit5.Text then
    begin
    MessageBox(0,'新密码和确认新密码不一致，请重新输入', '提示信息', MB_ICONQUESTION+MB_OK);
    exit
    end;
    if MessageBox(0,'重要提示：'#13'请牢记修改后的新密码，否则将无法使用密码相关功能。'#13'确定更改新密码？', '提示信息',MB_ICONWARNING+MB_YESNO)<>IDYES then
    begin
    listbox_display.Items.Add('您选择了放弃更改密码！');
    exit
    end
    else
    begin     //SetLock(uFunction:LongInt;puParam:PLongInt;uParam:LongInt;pszParam:PChar;pszPsd:PChar;uSerial:LongInt;mini:longint):Boolean;
    retval:=SetLock(functioncode,@puParam,uParam,PAnsiChar(AnsiString(passw)),PAnsiChar(AnsiString(password)),Serial,mini);//调用函数读取序列号
    if retval then
       begin
          ListBox_display.Items.Add('读写密码设置成功！,新密码为：'+passw);
       end
    else
    begin
    ListBox_display.Items.Add('读写密码设置失败，错误编码：');
       ListBox_display.Items.Add(IntToHex(LYFGetLastErr()));
    end

    end

end;


function GetGMTDateTime(Value:Int64):TDateTime;
var
  Year,Month,Day:Word;
  Hour,Min,Sec,MSec:Word;
  iYear,iDay:Word;
  iHour,iMin,iSec:Word;
  RInt,i:Integer;
  TempDate,TempTime:TDateTime;
begin
  //GMT是从1970年1月1日开始计算的，所以把它作为初值
  Year:=1970; Month:=1; Day:=1;
  Hour:=0; Min:=0; Sec:=0; MSec:=0;
  //计算文件创建的年份
  iYear:=Value div (365*24*60*60);
  Year:=Year+iYear;
  //计算文件除创建整年份以外还有多少天
  iDay:=(Value mod (365*24*60*60)) div (24*60*60);
  //把瑞年的年份数计算出来
  RInt:=0;
  for i:=1970 to Year-1 do
    begin
      if (i mod 4)=0 then
        RInt:=RInt+1;
    end;

  //计算文件创建的时间(几时)
  iHour:=((Value mod (365*24*60*60)) mod (24*60*60)) div (60*60);
  Hour:=Hour+iHour;
  //计算文件创建的时间(几分)
  iMin:=(((Value mod (365*24*60*60)) mod (24*60*60)) mod (60*60)) div 60;
  Min:=Min+iMin;
  //计算文件创建的时间(几秒)
  iSec:=(((Value mod (365*24*60*60)) mod (24*60*60)) mod (60*60)) mod 60;
  Sec:=Sec+iSec;
  //合并日期和时间
  TempDate:=EncodeDate(Year,Month,Day);
  TempTime:=EncodeTime(Hour,Min,Sec,MSec);
  //由于瑞年的二月份有29天,瑞年年份一年有366年天,而平年一年有365天,上面
  //是用365计算的,所以要减去瑞年年份多出来的一天
  //最后返回值合并日期和时间到TDateTime类型中
  Result:=(TempDate+iDay-RInt)+TempTime;
end;

function time_tToDateTime(vtime_t: Integer): TDateTime;
const
  cDeltaDate : Integer = 25569; // 1970/01/01
  cSecPerMint : Integer = 60;
  cSecPerHour : Integer = (60*60);
  cSecPerDay : Integer = (60*60*24);
var
  hh, mm, ss : Word;
  n : Integer;
begin
  {// GMT=+8,格林时间＋8时区(北京)}
  vtime_t := vtime_t + cSecPerHour*8 ;
  n := vtime_t mod cSecPerDay;
  hh := n div cSecPerHour;
  n := n mod cSecPerHour;
  mm := n div cSecPerMint;
  ss := n mod cSecPerMint;
  Result := (vtime_t div cSecPerDay) +
    cDeltaDate + EncodeTime(hh, mm, ss, 0);
end;

function DateTimeTotime_t(dt: TDateTime): LongInt;
begin
  Result := SecondsBetween(dt,25569)-8*3600;
end;

procedure TForm1.Button12Click(Sender: TObject);
var
    // y:TDateTime;
    password:PChar;
    ret:Boolean;
    str1,str2,strrtctime:string;
    puParam, uParam,gtime:LongWord;
    mini:integer;
    Serial:longint;
    Temp:TDateTime;
    IsTime: Boolean;

begin

    if checkbox1.Checked then
    begin
      FileNmae :=  '..\\hlp\\readtime.txt';
      application.CreateForm(tformhlp,formhlp);
      formhlp.ShowModal;
    end
    else

    listbox_display.Clear;
    listbox_display.Items.Add('读取加密狗时间');
    password:=PChar(Edit_pwd.Text);
    mini:=StrToInt(Edit_mini.Text);
    Serial:=StrToInt(Edit_Serial.Text);

     SetLock(8, @puParam, uParam, PAnsiChar(AnsiString('')), PAnsiChar(AnsiString('')), 0, 0);

     if not ReadTime(@gtime,PAnsiChar(AnsiString(password)),Serial,mini) then
    begin
      Application.MessageBox(PChar(Format('读取加密锁错误 0x%x', [LYFGetLastErr])), '信息提示', MB_ICONERROR or MB_OK);
      Exit;
    end;
    IsTime := gTime > 0;
    if IsTime then
    begin
    //   temp:=time_tToDateTime(rtime);
    //   str1 := DateToStr(Temp);
    //   str2 := TimeToStr(Temp);
        str1:= FormatDateTime('yyyy/MM/dd hh:mm:ss', UnixToDateTime(gTime, False));
        listbox_display.Items.Add('加密狗当前时间：'+ str1);
    end
    else
    begin
        listbox_display.Items.Add('时间读取失败，错误编码：');
        ListBox_display.Items.Add(IntToHex(LYFGetLastErr()));
    end

end;

procedure TForm1.Button14Click(Sender: TObject);
var
    password:PChar;
    y1:Boolean;
    mini:longint;
    Serial:longint;
begin
    if checkbox1.Checked then
    begin
      FileNmae :=  '..\\hlp\\resettime.txt';
      application.CreateForm(tformhlp,formhlp);
      formhlp.ShowModal;
    end
    else

    listbox_display.Clear;
    listbox_display.Items.Add('重设加密狗时间');
    password:=PChar(Edit_pwd.Text);
    mini:=StrToInt(Edit_mini.Text);
    Serial:=StrToInt(Edit_Serial.Text);
    //ResetTime(pszPsd:PChar;SerialOK:longint;mini:longint):Boolean;
    y1:=ResetTime(PAnsiChar(AnsiString(password)),mini,Serial);
    if y1 then
      Listbox_display.Items.Add('重设时间成功')
    else
    begin
    Listbox_display.Items.Add('设置失败，错误编码：');
    ListBox_display.Items.Add(IntToStr(LYFGetLastErr()));
 end

end;

procedure TForm1.Button6Click(Sender: TObject);
var
    functioncode:LongInt;
    mini,Serial:LongInt;
    puParam:LongInt;
    uParam:LongInt;
    pszParam:PChar;
    pszPsd:PChar;
    str,str1:string;
    settime,settime1:TDateTime;
    timelimit,_second:LongInt;
    timeR:LongInt;
    timeL:LongInt;
    ret:Boolean;
    tt: LongWord;
    tt1:  LongWord;
    Present: TDateTime;
    min_year,min_month,min_day,min_hour,min_minter,min_second,min_mrsecond,max_year,max_month,max_day,max_hour,max_minter,max_second:word;
begin
    if checkbox1.Checked then
    begin
      FileNmae :=  '..\\hlp\\setlock123.txt';
      application.CreateForm(tformhlp,formhlp);
      formhlp.ShowModal;
    end
    else

    listbox_display.Clear;
    ListBox_display.Items.Add('设置使用期限');
    pszPsd:=PChar(Edit_pwd.Text);
    mini:=StrToInt(Edit_mini.Text);
    Serial:=StrToInt(Edit_serial.Text);
    puParam:= StrToInt(Edit8.Text) ;
    uParam:=0;
    pszParam:= PChar(Edit24.Text) ;
    if Form1.RadioButton2.Checked =true then
    begin
      functioncode:=1; //限次
      ret:=SetLock(functioncode, @puParam,uParam, PAnsiChar(AnsiString(pszParam)), PAnsiChar(AnsiString(pszPsd)),Serial,mini);
      end
    else if Form1.RadioButton1.Checked =true then
    begin
      functioncode:=2;
      ret:=SetLock(functioncode, @puParam,uParam, PAnsiChar(AnsiString(pszParam)), PAnsiChar(AnsiString(pszPsd)),Serial,mini);
      end
    else  if Form1.RadioButton4.Checked =true then
    begin
      // 读取加密锁硬件时间
      ret := ReadTime(@puParam,PAnsiChar(AnsiString(pszPsd)),Serial,mini);

      // 获取设置的时间
      DecodeDate(DateTimePicker3.Date,max_year,max_month,max_day);
      DecodeTime(DateTimePicker4.Time,max_hour,max_minter,min_second,min_mrsecond);

      //在WinNT内核6.0以上版本日期格式为   yyyy/mm/dd ，这里需要把“-”改成“/”
      str1:=inttostr(max_year)+'-'+inttostr(max_month)+'-'+inttostr(max_day)+' '+inttostr(max_hour)+':'+inttostr(max_minter)+':'+inttostr(max_second);

      settime1:=StrToDateTime(str1);

      // 获取从1970-01-01 08:00:00到设置时间的秒数
      uParam :=SecondsBetween (settime1,strtodatetime('1970-01-01 08:00:00'));
      str:=  IntToStr(puParam)+'    '+IntToStr(uParam);

      functioncode:=3;
      ret:=SetLock(functioncode, @puParam ,uParam, PAnsiChar(AnsiString(pszParam)), PAnsiChar(AnsiString(pszPsd)),Serial,mini);
      end
    else
      begin
  	  MessageBox(0,'没有进行限时、限次选择,无法设置计时、计次功能。', '设置错误', MB_OK);
  	  Exit
	    end;

    if ret then
    begin
        listbox_display.Items.Add('期限设置成功');
        end
    else
      begin
      listbox_display.Items.Add('期限设置错误，错误编码：');
      ListBox_display.Items.Add(IntToStr(LYFGetLastErr()));
      exit;
      end
end;

procedure TForm1.Button8Click(Sender: TObject);
var
    functioncode :LongInt;
    puParam:LongInt;
    uParam:LongInt;
    pszParam:PChar;
    pszPsd:PChar;
    returnVal : integer;
    tempstr:string;
    tempchar:string;
    mini:longint;
    Serial:longint;
    ret:Boolean;
begin
    if checkbox1.Checked then
      begin
      FileNmae :=  '..\\hlp\\setlock0.txt';
      application.CreateForm(tformhlp,formhlp);
      formhlp.ShowModal;
      end
    else

    ListBox_display.Clear;
    ListBox_display.Items.Add('查询剩余');
    functioncode :=0;
    pszParam:='';
    pszPsd :=PChar(Edit_pwd.Text);
    mini:=StrToInt(Edit_mini.Text);
    Serial:=StrToInt(Edit_serial.Text);
    ret:=SetLock(functioncode, @puParam,uParam, PAnsiChar(AnsiString(pszParam)), PAnsiChar(AnsiString(pszPsd)),Serial,mini);
    if ret then
    begin
      listbox_display.Items.Add('剩余期限为'+IntToStr(puParam));
    end
    else
    begin
      listbox_display.Items.Add('查询剩余期限错误，错误代码为;');
       listbox_display.Items.Add(IntToStr(LYFGetLastErr()));
    end
end;

procedure TForm1.RadioButton1Click(Sender: TObject);
begin
limittime:=0;
end;

procedure TForm1.RadioButton2Click(Sender: TObject);
begin
limittime:=1;
end;

procedure TForm1.RadioButton4Click(Sender: TObject);
begin
limittime:=4;
end;

procedure TForm1.Button10Click(Sender: TObject);
var
    functioncode :longint;
    pszPsd : PChar;
    pszParam : PChar;
    timeLimit : longint;
    ret : Boolean;
    mini:longint;
    Serial:longint;
    puParam:LongInt;
    uParam:LongInt;
begin
    if checkbox1.Checked then
    begin
      FileNmae :=  '..\\hlp\\setlock4.txt';
      application.CreateForm(tformhlp,formhlp);
      formhlp.ShowModal;
    end
    else

    ListBox_display.Clear;
    ListBox_display.Items.Add('解除使用期限');
    functioncode :=4;
    pszPsd :=PChar(Edit_pwd.Text);
    timelimit:=StrToInt(Edit8.Text);
    mini:=StrToInt(Edit_mini.Text);
    Serial:=StrToInt(Edit_serial.Text);
    pszParam:=PChar(Edit24.Text);
    uParam:=StrToInt(Edit25.Text);

    ret:=SetLock(functioncode, @puParam,uParam, PAnsiChar(AnsiString(pszParam)), PAnsiChar(AnsiString(pszPsd)),Serial,mini);
    if ret then
    begin
      ListBox_display.Items.Add('已解除使用期限！');
      end
    else
    	begin
    	ListBox_display.Items.Add('错误编码： ');
       ListBox_display.Items.Add(IntToStr(LYFGetLastErr()));
    end

end;

procedure TForm1.Button7Click(Sender: TObject);
var
    lockdata,mini:longint;
    randnum,randShield,randLock32:longint;
    pszPsd:PChar;
    tag:integer;
    count:longint;
    Serial:longint;
    ret:Boolean;
    {实现测试函数}
begin
    if checkbox1.Checked then
      begin
      FileNmae :=  '..\\hlp\\write.txt';
      application.CreateForm(tformhlp,formhlp);
      formhlp.ShowModal;
    end
    else

    ListBox_display.Clear;
    ListBox_display.Items.Add('测试限时限次功能');
    pszPsd:=PChar(Edit_pwd.Text);
    mini:=StrToInt(Edit_mini.Text);
    Serial:=StrToInt(Edit_serial.Text);
    tag:=StrToInt(Edit26.Text);
    ret:= Counter(PAnsiChar(AnsiString(pszPsd)),Serial,mini,tag,@count);
    if ret then
    begin
    ListBox_display.Items.Add('剩余次数为：'+IntToStr(count));
    end
    else
    	begin
    	ListBox_display.Items.Add('错误编码： ');
      ListBox_display.Items.Add(IntToStr(LYFGetLastErr()));
    end

end;

procedure TForm1.PageControl1Change(Sender: TObject);
//var str:string;
begin
    listbox_display.Clear;
    case PageControl1.TabIndex of
      0:
      begin
        listbox_display.Items.Add('在对应输入框中输入加密狗key值（四组唯一硬件码）');
        listbox_display.Items.Add('点击测试按钮进行加密狗key值验证');
        listbox_display.Items.Add('若验证通过，则信息栏将提示加密狗正常');
        listbox_display.Items.Add('若验证失败，则信息栏提示key值错误或加密狗不存在');
      end;
      1:
      begin
        listbox_display.Items.Add('在地址后的输入框中写入要操作的地址（0-1151）');
        listbox_display.Items.Add('在数值或字符串输入框中写入数值或字符');
        listbox_display.Items.Add('点击写入数值或者写入字符进行写入操作');
        listbox_display.Items.Add('点击读取数值或读取字符完成读取操作') ;
        listbox_display.Items.Add('操作成功，信息栏提示操作成功');
        listbox_display.Items.Add('操作失败，将显示错误码');
        listbox_display.Items.Add('注：单个地址容量为4字节（数值最大为2147483647字符');
        listbox_display.Items.Add('最大为四个字符或两个汉字） 用户可操作有效地址范围');
        listbox_display.Items.Add('（0-1151） 总容量4K');
      end;
      2:
      begin
        listbox_display.Items.Add('首先选择时间使用方式（限时限次或最终期限功能）');
        listbox_display.Items.Add('然后在对应输入框中输入要设置的期限值');
        listbox_display.Items.Add('点击"设置期限"完成设置');
        listbox_display.Items.Add('点击"查询剩余"查询当前剩余的期限');
        listbox_display.Items.Add('点击"使用限时/限次功能"查看加密期限是否正常。');
        listbox_display.Items.Add ('若选择的是限次功能，点击后可使用次数减1。')  ;
        listbox_display.Items.Add('（注：若到期用户可选择弹窗提示或不弹窗提示');
        listbox_display.Items.Add('点击"解除期限"解除相应限制。解除期限依赖于期限');
        listbox_display.Items.Add('密码或动态密码，期限密码将一次性永久解除使用限');
        listbox_display.Items.Add('制，而用动态密码解除，则加密锁在解除上一期限的');
        listbox_display.Items.Add('同时会循环设置好下一轮使用期限，动态密码需要结');
        listbox_display.Items.Add('合Mini值使用动态密码的获取及使用请参考相关文档说明');
        listbox_display.Items.Add('成功给出成功提示，失败给出错误码');
      end;
      3:
      begin
        listbox_display.Items.Add('在旧密码输入框中输入旧密码');
        listbox_display.Items.Add('在新密码框中输入新密码（请谨慎使用该功能）。');
        listbox_display.Items.Add('重要提示：新密码必须为8位！请牢记修改后的新密码，否则将无法使用');
        listbox_display.Items.Add('密码相关功能。');
        listbox_display.Items.Add('点击更改密码完成密码修改');
        listbox_display.Items.Add('成功给出成功提示，失败显示错误码');
      end;
      4:
      begin
        listbox_display.Items.Add('点击读取时间按钮将读取加密狗时间');
        listbox_display.Items.Add('读取成功将显示加密狗时间读取失败将显示错误码');
        listbox_display.Items.Add('重设时间用于校正加密狗时间与电脑系统时间同步');
        listbox_display.Items.Add('密码需要动态密码（在密码输入框中输入动态密码）');
        listbox_display.Items.Add('一天之内时间最大可调整范围为10分钟，逐天累计');
        listbox_display.Items.Add('动态密码的获取与使用，详见相关文档');
        listbox_display.Items.Add('重设成功给出成功提示，失败将显示错误码');
end;

      end ;

end;



procedure TForm1.Button2Click(Sender: TObject);
var
pszParam  :PChar;
     puParam:LongInt;
    uParam:LongInt;
     pszPsd:PChar;
     functioncode:longint;
     mini:longint;
     Serial:longint;
     ret:Boolean;
begin
    if checkbox1.Checked then
    begin
    FileNmae :=  '..\\hlp\\setlock8.txt';
    application.CreateForm(tformhlp,formhlp);
    //formhlp.strFileName := '..\\hlp\\setlock8.txt';
    formhlp.ShowModal;
    end
    else
    ret:=InitiateLock(0);//初始化加密锁
    
    uParam:=0;
    pszParam:='';
    listbox_display.Clear;
    listbox_display.Items.add('读取序列号');
    pszPsd:=PChar(Edit_pwd.Text);
    functioncode:=8;
    mini:=StrToInt(Edit_mini.Text);
    Serial:=StrToInt(Edit_serial.Text);
    ret:=SetLock(functioncode, @puParam,uParam, PAnsiChar(AnsiString(pszParam)), PAnsiChar(AnsiString(pszPsd)),Serial,mini);
    if ret then
    begin
      ListBox_display.Items.Add('序列号为：'+IntToStr(puParam));
      end
    else
    	begin
    	ListBox_display.Items.Add('错误编码： ');
      ListBox_display.Items.Add(IntToStr(LYFGetLastErr()));
    end

end;

procedure TForm1.Button9Click(Sender: TObject);
var
  pszPsd:PChar;
  ret:Boolean;
  str1,str2:string;
  LedOn,LedTime,mini:integer;
  Serial:longint;
begin
  listbox_display.Clear;
  if checkbox1.Checked then
  begin
  FileNmae :=  '..\\hlp\\setlockled.txt';
  application.CreateForm(tformhlp,formhlp);
  formhlp.ShowModal;
  end
  else
  LedOn := StrToInt(Edit6.Text);
  LedTime := StrToInt(Edit9.Text);

  pszPsd:=PChar(Edit_pwd.Text);
  mini:=StrToInt(Edit_mini.Text);
  Serial:=StrToInt(Edit_serial.Text);
  if checkbox2.Checked then
  begin
    ret := SetLedTime(LedOn,LedTime,1,pszPsd,Serial,mini);
  end
  else
  begin
    ret := SetLedTime(LedOn,LedTime,0,str1,Serial,mini);
  end;

  if ret then
  begin
    ListBox_display.Items.Add('设置Led成功');
  end
  else
  begin
    ListBox_display.Items.Add('设置Led失败');
  end
end;

procedure TForm1.Button11Click(Sender: TObject);
var
Serial:LongInt;
ret:Boolean;
begin
listbox_display.Clear;
listbox_display.Items.Add('关闭加密锁操作');
Serial:=StrToInt(Edit_serial.Text);
ret:=TerminateLock(Serial);
if ret then
begin

end
 else
 begin
  listbox_display.Items.Add('关闭加密锁失败\n失败代码：');
  listbox_display.Items.Add(IntToStr(LYFGetLastErr()));
 end

end;


procedure TForm1.Button13Click(Sender: TObject);
begin
listbox_display.Clear;
ListBox_display.Items.Add('通用错误:');
ListBox_display.Items.Add('0x20000000----成功 \n');
ListBox_display.Items.Add('0x20000001----未知错误');
ListBox_display.Items.Add('0x20000002----参数不正确');
ListBox_display.Items.Add('0x20000004----密码错误');
ListBox_display.Items.Add('0x20000005----创建线程失败');
ListBox_display.Items.Add('0x20000006----无效的句柄');
ListBox_display.Items.Add('0x20000007----时间转换出错');
ListBox_display.Items.Add('0x20000008----未初始化');
ListBox_display.Items.Add('0x20000106----找不到加密狗');
ListBox_display.Items.Add('0x20000107----管理密码错误');
ListBox_display.Items.Add('0x20000108----动态密码错误');
ListBox_display.Items.Add('0x20000109----底层硬件操作失败');
ListBox_display.Items.Add('0x2000010A----地址校验错误');
ListBox_display.Items.Add('0x20000201----每天只能重设一次');
ListBox_display.Items.Add('0x20000202----每天允许最大时间误差为分钟');
ListBox_display.Items.Add('0x20000203----设置时间出错');
ListBox_display.Items.Add('0x20000204----读取时间出错');
ListBox_display.Items.Add('0x20000205----未知的计时计次类型');
end;

procedure TForm1.FormCreate(Sender: TObject);
var
  //Serial:LongInt;
  ret:Boolean;
begin
  listbox_display.Clear;
  begin
  DateTimePicker3.Date:=date;
  DateTimePicker4.DateTime:=time;
  end;
  ret:=InitiateLock(0);
  if ret =true then
  begin
  listbox_display.Items.Add('打开加密锁成功');
  end

  
end;

end.
