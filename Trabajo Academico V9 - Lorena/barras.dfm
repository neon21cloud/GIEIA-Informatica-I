object Form4: TForm4
  Left = 0
  Top = 0
  Caption = 'Form4'
  ClientHeight = 441
  ClientWidth = 624
  Color = clBackground
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -12
  Font.Name = 'Segoe UI'
  Font.Style = []
  TextHeight = 15
  object pbBarras: TPaintBox
    Left = 248
    Top = 104
    Width = 345
    Height = 297
    OnPaint = pbBarrasPaint
  end
  object Label1: TLabel
    Left = -9
    Top = 27
    Width = 633
    Height = 38
    Alignment = taCenter
    AutoSize = False
    Caption = 'Gr'#225'fico de barras de productos'
    Color = clLime
    Font.Charset = ANSI_CHARSET
    Font.Color = clLime
    Font.Height = 40
    Font.Name = 'Small Fonts'
    Font.Style = [fsBold, fsUnderline]
    ParentColor = False
    ParentFont = False
  end
  object Label2: TLabel
    Left = 56
    Top = 112
    Width = 140
    Height = 208
    Alignment = taCenter
    Caption = 'Leyenda:'#13#10#13#10#13#10'Verde: Ligero'#13#10#13#10'Azul: Medio'#13#10#13#10'Rojo: Pesado'
    Color = clLime
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clLime
    Font.Height = 26
    Font.Name = 'Small Fonts'
    Font.Style = []
    ParentColor = False
    ParentFont = False
    WordWrap = True
  end
  object Timer1: TTimer
    Interval = 100
    OnTimer = Timer1Timer
    Left = 592
    Top = 416
  end
end
