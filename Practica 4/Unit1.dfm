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
  Menu = MainMenu
  TextHeight = 15
  object Shape2: TShape
    Left = 216
    Top = 183
    Width = 153
    Height = 17
  end
  object Shape1: TShape
    Left = 216
    Top = 105
    Width = 153
    Height = 17
  end
  object Label1: TLabel
    Left = 264
    Top = 105
    Width = 52
    Height = 15
    Caption = 'Resultado'
  end
  object Label2: TLabel
    Left = 81
    Top = 78
    Width = 33
    Height = 15
    Caption = 'Radio:'
  end
  object Label3: TLabel
    Left = 264
    Top = 183
    Width = 34
    Height = 15
    Caption = 'Label3'
  end
  object Label4: TLabel
    Left = 81
    Top = 156
    Width = 24
    Height = 15
    Caption = 'Base'
  end
  object Label5: TLabel
    Left = 80
    Top = 208
    Width = 32
    Height = 15
    Caption = 'Altura'
  end
  object Shape3: TShape
    Left = 488
    Top = 144
    Width = 9
    Height = 109
  end
  object Shape4: TShape
    Left = 391
    Top = 74
    Width = 26
    Height = 178
  end
  object Edit1: TEdit
    Left = 81
    Top = 99
    Width = 121
    Height = 23
    TabOrder = 0
  end
  object Button1: TButton
    Left = 216
    Top = 74
    Width = 153
    Height = 25
    Caption = 'Calcular Area Circulo'
    TabOrder = 1
    OnClick = Button1Click
  end
  object Button2: TButton
    Left = 216
    Top = 152
    Width = 153
    Height = 25
    Caption = 'Calcular Area Rectangulo'
    TabOrder = 2
    OnClick = Button2Click
  end
  object Edit2: TEdit
    Left = 81
    Top = 177
    Width = 121
    Height = 23
    TabOrder = 3
  end
  object Edit3: TEdit
    Left = 80
    Top = 229
    Width = 121
    Height = 23
    TabOrder = 4
  end
  object Button3: TButton
    Left = 294
    Top = 228
    Width = 75
    Height = 25
    Caption = 'Exit'
    TabOrder = 5
    OnClick = Button3Click
  end
  object Button4: TButton
    Left = 216
    Top = 228
    Width = 72
    Height = 25
    Caption = 'M'#225's'
    TabOrder = 6
    OnClick = Button4Click
  end
  object MainMenu: TMainMenu
    Left = 448
    Top = 80
    object Mas1: TMenuItem
      Caption = 'Mas'
      OnClick = Mas1Click
    end
    object Salir1: TMenuItem
      Caption = 'Salir'
      OnClick = Salir1Click
    end
  end
end
