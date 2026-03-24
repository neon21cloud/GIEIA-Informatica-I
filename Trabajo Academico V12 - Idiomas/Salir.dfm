object Form2: TForm2
  Left = 0
  Top = 0
  Cursor = crCross
  BorderIcons = [biSystemMenu, biMinimize]
  BorderStyle = bsSingle
  Caption = 'Salida'
  ClientHeight = 200
  ClientWidth = 300
  Color = clBlack
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clBlack
  Font.Height = -12
  Font.Name = 'Segoe UI'
  Font.Style = []
  Position = poMainFormCenter
  TextHeight = 15
  object Label1: TLabel
    Left = 0
    Top = 48
    Width = 300
    Height = 16
    Alignment = taCenter
    AutoSize = False
    Caption = #191'SEGURO QUE QUIERES SALIR?'
    Font.Charset = ANSI_CHARSET
    Font.Color = clLime
    Font.Height = -15
    Font.Name = 'Small Fonts'
    Font.Style = [fsBold]
    ParentFont = False
  end
  object Panel1: TPanel
    Left = 34
    Top = 87
    Width = 97
    Height = 42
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
    Width = 97
    Height = 42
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
