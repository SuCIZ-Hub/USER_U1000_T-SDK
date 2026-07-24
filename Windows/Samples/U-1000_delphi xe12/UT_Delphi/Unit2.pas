unit Unit2;

interface

uses
  Windows, Messages, SysUtils, Variants, Classes, Graphics, Controls, Forms,
  Dialogs, StdCtrls,Unit1;

type
  TFormHlp = class(TForm)
    Memo1: TMemo;
    procedure FormCreate(Sender: TObject);
  private
    { Private declarations }
  public
    { Public declarations }
    strFileName: string;
  end;

var
  FormHlp: TFormHlp;

implementation

{$R *.dfm}

procedure TFormHlp.FormCreate(Sender: TObject);
begin
  strFileName :=unit1.FileNmae;
  memo1.Lines.LoadFromFile(strFileName);
end;

end.
