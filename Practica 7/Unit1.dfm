object Form1: TForm1
  Left = 0
  Top = 0
  Caption = 'Form1'
  ClientHeight = 675
  ClientWidth = 695
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -12
  Font.Name = 'Segoe UI'
  Font.Style = []
  TextHeight = 15
  object Label1: TLabel
    Left = 64
    Top = 208
    Width = 121
    Height = 45
    Caption = 'Temp '#186'C'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -33
    Font.Name = 'Segoe UI'
    Font.Style = []
    ParentFont = False
  end
  object ShapeAlarma: TShape
    Left = 272
    Top = 136
    Width = 49
    Height = 241
  end
  object Level: TShape
    Left = 272
    Top = 355
    Width = 49
    Height = 20
    Brush.Color = clRed
  end
  object Label2: TLabel
    Left = 248
    Top = 504
    Width = 197
    Height = 37
    Caption = 'Salida Anal'#243'gica'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -27
    Font.Name = 'Segoe UI'
    Font.Style = []
    ParentFont = False
  end
  object Biniciar: TButton
    Left = 64
    Top = 80
    Width = 177
    Height = 65
    Caption = 'INICIAR TARJETA'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -20
    Font.Name = 'Segoe UI'
    Font.Style = []
    ParentFont = False
    TabOrder = 0
    OnClick = BiniciarClick
  end
  object Bexit: TButton
    Left = 64
    Top = 328
    Width = 177
    Height = 65
    Caption = 'SALIR'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -20
    Font.Name = 'Segoe UI'
    Font.Style = []
    ParentFont = False
    TabOrder = 1
    OnClick = BexitClick
  end
  object ScrollBar1: TScrollBar
    Left = 176
    Top = 560
    Width = 329
    Height = 17
    Enabled = False
    PageSize = 0
    TabOrder = 2
    OnChange = ScrollBar1Change
  end
  object ScrollBar2: TScrollBar
    Left = 368
    Top = 328
    Width = 305
    Height = 17
    PageSize = 0
    TabOrder = 3
  end
  object Timer1: TTimer
    Enabled = False
    OnTimer = Timer1Timer
    Left = 616
    Top = 472
  end
end
