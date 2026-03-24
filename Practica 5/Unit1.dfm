object Form1: TForm1
  Left = 0
  Top = 0
  Caption = 'Form1'
  ClientHeight = 473
  ClientWidth = 793
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -12
  Font.Name = 'Segoe UI'
  Font.Style = []
  TextHeight = 15
  object Lestado: TLabel
    Left = 336
    Top = 8
    Width = 116
    Height = 50
    Caption = 'Estado'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -37
    Font.Name = 'Segoe UI'
    Font.Style = [fsBold]
    ParentFont = False
  end
  object Lestado1: TLabel
    Left = 336
    Top = 81
    Width = 116
    Height = 50
    Caption = 'Estado'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -37
    Font.Name = 'Segoe UI'
    Font.Style = [fsBold]
    ParentFont = False
  end
  object BLeerEstado: TButton
    Left = 64
    Top = 80
    Width = 193
    Height = 65
    Caption = 'LEER SENSOR'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -23
    Font.Name = 'Segoe UI'
    Font.Style = []
    ParentFont = False
    TabOrder = 0
    OnClick = BLeerEstadoClick
  end
  object Biniciar: TButton
    Left = 64
    Top = 304
    Width = 193
    Height = 65
    Caption = 'INICIAR TARJETA'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -23
    Font.Name = 'Segoe UI'
    Font.Style = []
    ParentFont = False
    TabOrder = 1
    OnClick = BiniciarClick
  end
  object BExit: TButton
    Left = 64
    Top = 400
    Width = 193
    Height = 65
    Caption = 'SALIR'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -23
    Font.Name = 'Segoe UI'
    Font.Style = []
    ParentFont = False
    TabOrder = 2
    OnClick = BExitClick
  end
  object Bon: TButton
    Left = 8
    Top = 191
    Width = 129
    Height = 50
    Caption = 'T ON'
    TabOrder = 3
    OnClick = BonClick
  end
  object Boff: TButton
    Left = 176
    Top = 191
    Width = 137
    Height = 50
    Caption = 'T OFF'
    Enabled = False
    TabOrder = 4
    OnClick = BoffClick
  end
  object Edit1: TEdit
    Left = 104
    Top = 264
    Width = 121
    Height = 23
    TabOrder = 5
    Text = 'Edit1'
  end
  object LHistorial: TListBox
    Left = 336
    Top = 152
    Width = 425
    Height = 313
    ItemHeight = 15
    TabOrder = 6
  end
  object Button1: TButton
    Left = 238
    Top = 263
    Width = 75
    Height = 25
    Caption = 'Limpiar'
    TabOrder = 7
    OnClick = Button1Click
  end
  object Timer1: TTimer
    Enabled = False
    Interval = 500
    OnTimer = Timer1Timer
    Left = 32
    Top = 24
  end
end
