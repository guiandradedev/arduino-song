#include "buzzer.h"

BuzzerHardware::BuzzerHardware(int buzzerPin) 
    : _buzzerPin(buzzerPin), _ledB1(0), _ledG1(0), _ledR1(0), _ledB2(0), _ledG2(0), _ledR2(0), _hasLeds(false) {}

BuzzerHardware::BuzzerHardware(int buzzerPin, int ledB1, int ledG1, int ledR1, int ledB2, int ledG2, int ledR2)
    : _buzzerPin(buzzerPin), _ledB1(ledB1), _ledG1(ledG1), _ledR1(ledR1), _ledB2(ledB2), _ledG2(ledG2), _ledR2(ledR2), _hasLeds(true) {}

void BuzzerHardware::begin() {
  pinMode(_buzzerPin, OUTPUT);
  if (_hasLeds) {
    pinMode(_ledB1, OUTPUT);
    pinMode(_ledG1, OUTPUT);
    pinMode(_ledR1, OUTPUT);
    pinMode(_ledB2, OUTPUT);
    pinMode(_ledG2, OUTPUT);
    pinMode(_ledR2, OUTPUT);
    
    // Inicializa os LEDs desligados
    turnOffLeds();
  }
}

void BuzzerHardware::playNote(int note, int duration) {
  if (note == 0) { // REST is 0
    if (_hasLeds) {
      turnOffLeds();
    }
    delay(duration * 2);
  } else {
    if (_hasLeds) {
      // Gera cores randômicas digitais (HIGH/LOW) para cada um dos canais RGB de ambos os LEDs
      digitalWrite(_ledR1, random(0, 2) ? HIGH : LOW);
      digitalWrite(_ledG1, random(0, 2) ? HIGH : LOW);
      digitalWrite(_ledB1, random(0, 2) ? HIGH : LOW);
      
      digitalWrite(_ledR2, random(0, 2) ? HIGH : LOW);
      digitalWrite(_ledG2, random(0, 2) ? HIGH : LOW);
      digitalWrite(_ledB2, random(0, 2) ? HIGH : LOW);
    }
    
    tone(_buzzerPin, note, duration);
    delay(duration);
    noTone(_buzzerPin);
    delay(duration);
  }
}

void BuzzerHardware::turnOffLeds() {
  if (_hasLeds) {
    digitalWrite(_ledR1, LOW);
    digitalWrite(_ledG1, LOW);
    digitalWrite(_ledB1, LOW);
    
    digitalWrite(_ledR2, LOW);
    digitalWrite(_ledG2, LOW);
    digitalWrite(_ledB2, LOW);
  }
}
