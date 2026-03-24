object Form1: TForm1
  Left = 0
  Top = 0
  Caption = 'Form1'
  ClientHeight = 441
  ClientWidth = 624
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -12
  Font.Name = 'Segoe UI'
  Font.Style = []
  TextHeight = 15
  object Shape1: TShape
    Left = 232
    Top = 112
    Width = 129
    Height = 129
    Shape = stCircle
  end
  object Shape2: TShape
    Left = 232
    Top = 256
    Width = 129
    Height = 129
    Shape = stCircle
  end
  object Bon: TButton
    Left = 56
    Top = 56
    Width = 129
    Height = 57
    Caption = 'LED ON'
    Enabled = False
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -23
    Font.Name = 'Segoe UI'
    Font.Style = []
    ParentFont = False
    TabOrder = 0
    OnClick = BonClick
  end
  object Boff: TButton
    Left = 56
    Top = 152
    Width = 129
    Height = 57
    Caption = 'LED OFF'
    Enabled = False
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -23
    Font.Name = 'Segoe UI'
    Font.Style = []
    ParentFont = False
    TabOrder = 1
    OnClick = BoffClick
  end
  object Biniciar: TButton
    Left = 24
    Top = 352
    Width = 161
    Height = 57
    Caption = 'Iniciar tarjeta'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -23
    Font.Name = 'Segoe UI'
    Font.Style = []
    ParentFont = False
    TabOrder = 2
    OnClick = BiniciarClick
  end
  object Bexit: TButton
    Left = 448
    Top = 352
    Width = 129
    Height = 57
    Caption = 'Exit'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -23
    Font.Name = 'Segoe UI'
    Font.Style = []
    ParentFont = False
    TabOrder = 3
    OnClick = BexitClick
  end
  object Bton: TButton
    Left = 400
    Top = 8
    Width = 161
    Height = 57
    Caption = 'Timer On '
    TabOrder = 4
    OnClick = BtonClick
  end
  object Btoff: TButton
    Left = 400
    Top = 71
    Width = 161
    Height = 57
    Caption = 'Timer Off'
    Enabled = False
    TabOrder = 5
    OnClick = BtoffClick
  end
  object ScrollBar1: TScrollBar
    Left = 400
    Top = 240
    Width = 193
    Height = 17
    PageSize = 0
    TabOrder = 6
    OnChange = ScrollBar1Change
  end
  object Timer1: TTimer
    Enabled = False
    OnTimer = Timer1Timer
    Left = 312
    Top = 24
  end
end
