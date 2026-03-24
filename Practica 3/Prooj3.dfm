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
  object Shape2: TShape
    Left = 104
    Top = 48
    Width = 392
    Height = 337
    Brush.Color = clFuchsia
  end
  object Shape1: TShape
    Left = 128
    Top = 72
    Width = 129
    Height = 97
    Shape = stCircle
    OnMouseMove = Shape1MouseMove
  end
  object Label1: TLabel
    Left = 288
    Top = 160
    Width = 6
    Height = 15
    Caption = '0'
  end
  object Label2: TLabel
    Left = 288
    Top = 72
    Width = 6
    Height = 15
    Caption = '0'
  end
  object Label3: TLabel
    Left = 128
    Top = 349
    Width = 135
    Height = 15
    Caption = 'Valor Max. de Contadores'
  end
  object Label4: TLabel
    Left = 431
    Top = 192
    Width = 6
    Height = 15
    Caption = '0'
  end
  object Button1: TButton
    Left = 128
    Top = 240
    Width = 75
    Height = 25
    Caption = 'Timer_On'
    TabOrder = 0
    OnClick = Button1Click
  end
  object Button2: TButton
    Left = 424
    Top = 339
    Width = 41
    Height = 25
    Caption = 'Exit'
    TabOrder = 1
    OnClick = Button2Click
  end
  object Button3: TButton
    Left = 128
    Top = 280
    Width = 121
    Height = 25
    Caption = 'Reset contadores'
    TabOrder = 2
    OnClick = Button3Click
  end
  object RadioGroup1: TRadioGroup
    Left = 334
    Top = 60
    Width = 131
    Height = 115
    Caption = 'Direccion de Contador'
    Items.Strings = (
      'UP'
      'DOWN')
    TabOrder = 3
  end
  object Edit1: TEdit
    Left = 128
    Top = 320
    Width = 145
    Height = 23
    TabOrder = 4
    OnChange = Edit1Change
  end
  object ScrollBar1: TScrollBar
    Left = 128
    Top = 192
    Width = 289
    Height = 17
    Max = 1000
    Min = 100
    PageSize = 0
    Position = 100
    TabOrder = 5
    OnChange = ScrollBar1Change
  end
  object Timer1: TTimer
    Enabled = False
    OnTimer = Timer1Timer
    Left = 432
    Top = 240
  end
end
