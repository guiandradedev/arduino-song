#include "buzzer.h"

BuzzerHardware::BuzzerHardware(int buzzerPin) : _buzzerPin(buzzerPin) {}

void BuzzerHardware::begin() {
  pinMode(_buzzerPin, OUTPUT);
}

void BuzzerHardware::playNote(int note, int duration) {
  if (note == 0) { // REST is 0
    delay(duration * 2);
  } else {
    tone(_buzzerPin, note, duration);
    delay(duration);
    noTone(_buzzerPin);
    delay(duration);
  }
}
