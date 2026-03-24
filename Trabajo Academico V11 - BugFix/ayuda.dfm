object Form7: TForm7
  Left = 0
  Top = 0
  BorderIcons = [biSystemMenu, biMinimize]
  BorderStyle = bsSingle
  Caption = 'Ayuda'
  ClientHeight = 441
  ClientWidth = 624
  Color = clBackground
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -12
  Font.Name = 'Segoe UI'
  Font.Style = []
  DesignSize = (
    624
    441)
  TextHeight = 15
  object Label1: TLabel
    Left = 29
    Top = 56
    Width = 558
    Height = 300
    Alignment = taCenter
    Anchors = []
    Caption = 
      'Esta apliacaci'#243'n utiliza la tarjeta NIUsb6008 SimSeny simulada. ' +
      #13#10'Esta arranca al darle a comenzar luego se le da a OK sin defin' +
      'ir ningun puerto.'#13#10#13#10'Para ejecutar el programa, se activa manual' +
      'mente el interruptor de la entrada digital (P0.0) para indicar p' +
      'resencia de objeto.'#13#10'Luego se mueve el deslizador de la entrada ' +
      'anal'#243'gica (AI0) (peso) para ver cambios en la GUI.'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clLime
    Font.Height = 30
    Font.Name = 'Small Fonts'
    Font.Style = []
    ParentFont = False
    WordWrap = True
    ExplicitLeft = 31
  end
end
