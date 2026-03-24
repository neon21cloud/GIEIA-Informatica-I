object Form6: TForm6
  Left = 0
  Top = 0
  Caption = 'Form6'
  ClientHeight = 441
  ClientWidth = 624
  Color = clBackground
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -12
  Font.Name = 'Segoe UI'
  Font.Style = []
  TextHeight = 15
  object Label1: TLabel
    Left = -9
    Top = 27
    Width = 633
    Height = 38
    Alignment = taCenter
    AutoSize = False
    Caption = 'Gr'#225'fica en tiempo real'
    Color = clLime
    Font.Charset = ANSI_CHARSET
    Font.Color = clLime
    Font.Height = 40
    Font.Name = 'Small Fonts'
    Font.Style = [fsBold, fsUnderline]
    ParentColor = False
    ParentFont = False
  end
  object pbTiempoReal: TPaintBox
    Left = 40
    Top = 96
    Width = 537
    Height = 313
    OnPaint = pbTiempoRealPaint
  end
  object Timer1: TTimer
    Interval = 50
    OnTimer = Timer1Timer
    Left = 592
    Top = 392
  end
end
