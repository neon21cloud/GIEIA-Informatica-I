object Form2: TForm2
  Left = 0
  Top = 0
  Cursor = crCross
  Caption = 'Form2'
  ClientHeight = 185
  ClientWidth = 300
  Color = clBlack
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clBlack
  Font.Height = -12
  Font.Name = 'Segoe UI'
  Font.Style = []
  TextHeight = 15
  object Label1: TLabel
    Left = 32
    Top = 48
    Width = 231
    Height = 16
    Caption = #191'Est'#225's seguro que quieres salir?'
    Font.Charset = ANSI_CHARSET
    Font.Color = clLime
    Font.Height = -15
    Font.Name = 'Small Fonts'
    Font.Style = [fsBold]
    ParentFont = False
  end
  object Panel1: TPanel
    Left = 58
    Top = 87
    Width = 73
    Height = 34
    Cursor = crHandPoint
    Caption = 'SI'
    Color = clLime
    Font.Charset = ANSI_CHARSET
    Font.Color = clBlack
    Font.Height = -15
    Font.Name = 'Small Fonts'
    Font.Style = [fsBold]
    ParentBackground = False
    ParentFont = False
    TabOrder = 0
    OnClick = Panel1Click
  end
  object Panel2: TPanel
    Left = 168
    Top = 87
    Width = 75
    Height = 34
    Caption = 'NO'
    Color = clLime
    Font.Charset = ANSI_CHARSET
    Font.Color = clBlack
    Font.Height = -15
    Font.Name = 'Small Fonts'
    Font.Style = [fsBold]
    ParentBackground = False
    ParentFont = False
    TabOrder = 1
    OnClick = Panel2Click
  end
end
