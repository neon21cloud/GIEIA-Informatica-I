object Form5: TForm5
  Left = 0
  Top = 0
  BorderIcons = [biSystemMenu, biMinimize]
  BorderStyle = bsSingle
  Caption = 'Gr'#225'fico de torta'
  ClientHeight = 441
  ClientWidth = 634
  Color = clBackground
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -12
  Font.Name = 'Segoe UI'
  Font.Style = []
  TextHeight = 15
  object pbTorta: TPaintBox
    Left = 272
    Top = 96
    Width = 313
    Height = 289
    Color = 2288168
    ParentColor = False
    OnPaint = pbTortaPaint
  end
  object Label1: TLabel
    Left = 0
    Top = 27
    Width = 633
    Height = 38
    Alignment = taCenter
    AutoSize = False
    Caption = 'Gr'#225'fico de torta de productos'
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
    Width = 96
    Height = 26
    Alignment = taCenter
    Caption = 'Leyenda:'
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
  object Label3: TLabel
    Left = 136
    Top = 182
    Width = 78
    Height = 130
    Caption = 'Ligero'#13#10#13#10'Medio'#13#10#13#10'Pesado'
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
  object Shape1: TShape
    Left = 56
    Top = 182
    Width = 65
    Height = 35
    Brush.Color = clLime
  end
  object Shape2: TShape
    Left = 56
    Top = 230
    Width = 65
    Height = 35
    Brush.Color = clBlue
  end
  object Shape3: TShape
    Left = 56
    Top = 280
    Width = 65
    Height = 33
    Brush.Color = clRed
  end
  object timerTorta: TTimer
    OnTimer = timerTortaTimer
    Left = 600
    Top = 408
  end
end
