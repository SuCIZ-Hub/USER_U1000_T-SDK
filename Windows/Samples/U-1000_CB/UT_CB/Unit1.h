//---------------------------------------------------------------------------

#ifndef Unit1H
#define Unit1H
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
#include <ComCtrls.hpp>

#define LIMIT_TYPE_COUNT	1	// 期限类型为计次
#define LIMIT_TYPE_LENGTH	2	// 期限类型时间长度
#define LIMIT_TYPE_QUANTUM	3	// 期限类型为时间段

//---------------------------------------------------------------------------
class TForm1 : public TForm
{
__published:	// IDE-managed Components
        TGroupBox *GroupBox1;
        TPageControl *PageControl1;
        TTabSheet *TabSheet1;
        TTabSheet *TabSheet2;
        TTabSheet *TabSheet3;
        TTabSheet *TabSheet4;
        TTabSheet *TabSheet5;
        TLabel *Label1;
        TEdit *Edit_Psd;
        TLabel *Label2;
        TEdit *Edit_Mini;
        TLabel *Label3;
        TEdit *Edit_SN;
        TButton *ButtonGetSN;
        TLabel *Label4;
        TEdit *Edit_Rand;
        TEdit *Edit_ShieldPc;
        TEdit *Edit_Lock32;
        TLabel *Label5;
        TLabel *Label7;
        TLabel *Label6;
        TEdit *Edit_Ret;
        TLabel *Label8;
        TEdit *Edit_key1;
        TEdit *Edit_key2;
        TEdit *Edit_key3;
        TEdit *Edit_key4;
        TButton *ButtonTest;
        TMemo *Memo_Out;
        TLabel *Label9;
        TEdit *Edit_Addr;
        TLabel *Label10;
        TLabel *Label11;
        TLabel *Label12;
        TEdit *Edit_Num;
        TEdit *Edit_Str;
        TButton *Button_WriteN;
        TButton *Button_WriteS;
        TButton *Button_ReadN;
        TButton *Button_ReadS;
        TGroupBox *GroupBox2;
        TGroupBox *GroupBox3;
        TButton *ButtonSetLock;
        TButton *Button2;
        TButton *Button3;
        TButton *Button4;
        TLabel *Label13;
        TEdit *Edit_TermPsd;
        TLabel *Label14;
        TEdit *Edit_Limit;
        TLabel *Label15;
        TDateTimePicker *DateTimePicker1;
        TDateTimePicker *DateTimePicker2;
        TCheckBox *CheckBox4;
        TMemo *Memo1;
        TRadioButton *RadioButton1;
        TRadioButton *RadioButton2;
        TRadioButton *RadioButton3;
        TLabel *Label16;
        TEdit *EditOldPass;
        TLabel *Label17;
        TEdit *EditNewPass;
        TLabel *Label18;
        TEdit *EditNewPassR;
        TButton *ButtonModPass;
        TLabel *Label19;
        TEdit *Edit_Time;
        TButton *ButtonReadTime;
        TButton *ButtonClear;
        TButton *ButtonReSetTime;
        TLabel *Label20;
        TLabel *Label21;
        TLabel *Label22;
        TLabel *Label23;
        TLabel *Label24;
        TLabel *Label25;
        TMemo *Memo2;
        TMemo *Memo3;
        TMemo *Memo4;
        TCheckBox *CheckBox1;
        TButton *Button1;
        TTabSheet *TabSheet6;
        TLabel *Label26;
        TEdit *Edit1;
        TLabel *Label27;
        TEdit *Edit2;
        TCheckBox *CheckBox2;
        TButton *Button5;
        TEdit *Edit3;
        TLabel *Label28;
        void __fastcall ButtonGetSNClick(TObject *Sender);
        void __fastcall ButtonTestClick(TObject *Sender);
        void __fastcall Button_WriteNClick(TObject *Sender);
        void __fastcall Button_WriteSClick(TObject *Sender);
        void __fastcall Button_ReadNClick(TObject *Sender);
        void __fastcall Button_ReadSClick(TObject *Sender);
        void __fastcall FormCreate(TObject *Sender);
        int  __fastcall GetRadio(void);
        void __fastcall ButtonSetLockClick(TObject *Sender);
        void __fastcall RadioButton3Click(TObject *Sender);
        void __fastcall RadioButton2Click(TObject *Sender);
        void __fastcall RadioButton1Click(TObject *Sender);
        void __fastcall Button2Click(TObject *Sender);
        void __fastcall Button3Click(TObject *Sender);
        void __fastcall InitData(void);
        void __fastcall Button4Click(TObject *Sender);
        void __fastcall ButtonModPassClick(TObject *Sender);
        void __fastcall ButtonReadTimeClick(TObject *Sender);
        void __fastcall ButtonClearClick(TObject *Sender);
        void __fastcall ButtonReSetTimeClick(TObject *Sender);
        void __fastcall Button1Click(TObject *Sender);
        void __fastcall Button5Click(TObject *Sender);
private:	// User declarations
        unsigned long Serial,Mini,timeLimit;
        int ret;
        char* password;
        char* termpsd;
        AnsiString strPsd,strTermPsd;
public:		// User declarations
        __fastcall TForm1(TComponent* Owner);
        AnsiString strFileName;
};
//---------------------------------------------------------------------------
extern PACKAGE TForm1 *Form1;
//---------------------------------------------------------------------------
#endif
