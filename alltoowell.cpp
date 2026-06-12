#include "alltoowell.h"
#include "notes.h"
#include "states.h" // for nextStateRequested
#include <avr/pgmspace.h>

AllTooWell::AllTooWell(ILcd& lcd, IBuzzer& buzzer) : _lcd(lcd), _buzzer(buzzer) {}

void AllTooWell::playNote(int note, int duration) {
  if (nextStateRequested) return;
  _buzzer.playNote(note, duration);
}

void AllTooWell::play() {
  _lcd.displayText("All Too Well    ", "Playing...      ");
  delay(1500);

  // Armazenados em PROGMEM (memória Flash) para economizar RAM
  static const int melody[] PROGMEM = {
    NOTE_C7, NOTE_G7, NOTE_G7, NOTE_G7, NOTE_G7, NOTE_G7, NOTE_C7, NOTE_C7, 0,
    NOTE_G7, NOTE_G7, NOTE_G7, NOTE_G7, 0,
    NOTE_C7, NOTE_G7, NOTE_G7, NOTE_G7, NOTE_G7, NOTE_G7, NOTE_E7, NOTE_E7, NOTE_E7, NOTE_E7, NOTE_D7, NOTE_D7, NOTE_C7, NOTE_C7, 0,
    NOTE_C7, NOTE_C7, NOTE_D7, NOTE_E7, NOTE_C7, NOTE_D7, NOTE_E7,
    NOTE_C7, NOTE_D7, NOTE_E7, NOTE_D7, NOTE_D7, 0,
    NOTE_E7, NOTE_B6, NOTE_C7
  };

  static const int noteDurations[] PROGMEM = {
    4, 4, 4, 4, 8, 4, 8, 2, 4,
    8, 4, 4, 2, 4,
    4, 4, 4, 4, 8, 2, 8, 4, 4, 4, 4, 4, 8, 2, 4,
    4, 4, 4, 2, 4, 4, 2,
    4, 4, 4, 8, 2, 4,
    2, 2, 1
  };

  int notesCount = sizeof(melody) / sizeof(melody[0]);

  for (int thisNote = 0; thisNote < notesCount; thisNote++) {
    if (nextStateRequested) return;

    // Leitura a partir da memória Flash
    int note = pgm_read_word(&(melody[thisNote]));
    int durationVal = pgm_read_word(&(noteDurations[thisNote]));
    int noteDuration = 1000 / durationVal;
    
    // Passamos noteDuration * 0.75 para que o BuzzerHardware::playNote de total de noteDuration * 1.50
    playNote(note, noteDuration * 0.75);
  }
}
