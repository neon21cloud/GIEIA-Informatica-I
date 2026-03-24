object Form3: TForm3
  Left = 0
  Top = 0
  Cursor = crCross
  BorderIcons = [biSystemMenu, biMinimize]
  BorderStyle = bsSingle
  Caption = 'Pausa'
  ClientHeight = 200
  ClientWidth = 300
  Color = clBackground
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -12
  Font.Name = 'Segoe UI'
  Font.Style = []
  Position = poMainFormCenter
  TextHeight = 15
  object Label1: TLabel
    Left = 0
    Top = 35
    Width = 302
    Height = 32
    Alignment = taCenter
    AutoSize = False
    Caption = 'EN PAUSA'#13#10#191'QU'#201' QUIERES HACER?'
    Font.Charset = ANSI_CHARSET
    Font.Color = clLime
    Font.Height = -15
    Font.Name = 'Small Fonts'
    Font.Style = [fsBold]
    ParentFont = False
    WordWrap = True
  end
  object Panel1: TPanel
    Left = 170
    Top = 91
    Width = 97
    Height = 42
    Cursor = crHandPoint
    Caption = 'REANUDAR'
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
    Left = 34
    Top = 91
    Width = 97
    Height = 42
    Caption = 'REINICIAR'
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
