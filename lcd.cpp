#include "lcd.h"

// Caractere customizado para o ponto de interrogação (representando dúvida)
static const byte questionMark[8] = {
    B00000, 
    B00100, 
    B00000, 
    B00100,
    B01000, 
    B10000, 
    B10001, 
    B01110
};

// Caractere customizado para o ponto de exclamação
static const byte exclamationMark[8] = {
    B00000, 
    B00100, 
    B00000, 
    B00100,
    B00100, 
    B00100, 
    B00100, 
    B00000
};

LcdHardware::LcdHardware(int rs, int en, int d4, int d5, int d6, int d7)
    : _lcd(rs, en, d4, d5, d6, d7) {}

void LcdHardware::begin() {
  // Inicializa o display LCD com 16 colunas e 2 linhas
  _lcd.begin(16, 2);

  // Registra os caracteres customizados
  _lcd.createChar(7, const_cast<byte*>(questionMark));
  _lcd.createChar(8, const_cast<byte*>(exclamationMark));
}

void LcdHardware::displayText(const String& topText, const String& bottomText) {
  _lcd.setCursor(0, 0);
  _lcd.print(topText);
  _lcd.setCursor(0, 1);
  _lcd.print(bottomText);
}

void LcdHardware::displayTextBottom(const String& text) {
  _lcd.setCursor(0, 1);
  _lcd.print(text);
}

void LcdHardware::printEighthNoteBottom(int col) {
  _lcd.setCursor(col, 1);
  _lcd.write(byte(7));
}