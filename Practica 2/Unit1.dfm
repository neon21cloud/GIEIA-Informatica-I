object Form1: TForm1
  Left = 0
  Top = 0
  Caption = 'Form1'
  ClientHeight = 571
  ClientWidth = 685
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -16
  Font.Name = 'Segoe UI'
  Font.Style = []
  TextHeight = 21
  object Shape1: TShape
    Left = 248
    Top = 104
    Width = 200
    Height = 200
    Shape = stCircle
  end
  object lblColor: TLabel
    Left = 296
    Top = 194
    Width = 107
    Height = 15
    Caption = 'Color actual: blanco'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -12
    Font.Name = 'Segoe UI'
    Font.Style = [fsBold]
    ParentFont = False
  end
  object btnRed: TButton
    Left = 40
    Top = 56
    Width = 129
    Height = 25
    Caption = 'Cambia a rojo'
    TabOrder = 0
    OnClick = btnRedClick
  end
  object btnWhite: TButton
    Left = 40
    Top = 104
    Width = 129
    Height = 25
    Caption = 'Cambia a blanco'
    TabOrder = 1
    OnClick = btnWhiteClick
  end
  object btnBlue: TButton
    Left = 40
    Top = 152
    Width = 129
    Height = 25
    Caption = 'Cambia a azul'
    TabOrder = 2
    OnClick = btnBlueClick
  end
  object exitBtn: TButton
    Left = 576
    Top = 56
    Width = 75
    Height = 25
    Caption = 'X'
    TabOrder = 3
    OnClick = exitBtnClick
  end
  object SizeUpBtn: TButton
    Left = 72
    Top = 216
    Width = 75
    Height = 25
    Caption = '+'
    TabOrder = 4
    OnClick = SizeUpBtnClick
  end
  object _: TButton
    Left = 72
    Top = 256
    Width = 75
    Height = 25
    Caption = '_'
    TabOrder = 5
    OnClick = _Click
  end
  object fontBtn: TButton
    Left = 40
    Top = 335
    Width = 129
    Height = 25
    Caption = 'Font'
    TabOrder = 6
    OnClick = fontBtnClick
  end
  object sizeBtn: TButton
    Left = 40
    Top = 376
    Width = 129
    Height = 25
    Caption = 'Size'
    TabOrder = 7
    OnClick = sizeBtnClick
  end
  object Formas: TComboBox
    Left = 272
    Top = 320
    Width = 145
    Height = 29
    TabOrder = 8
    Text = 'Formas'
    OnChange = FormasChange
    Items.Strings = (
      'Circulo'
      'Cuadrado'
      'Cuadrado Redondeado'
      'Elipse')
  end
  object Button1: TButton
    Left = 496
    Top = 376
    Width = 155
    Height = 25
    Caption = 'Restaurar'
    TabOrder = 9
    OnClick = Button1Click
  end
end
