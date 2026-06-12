#include "keyboardcat.h"
#include "notes.h"
#include "states.h" // for nextStateRequested
#include <avr/pgmspace.h>

KeyboardCat::KeyboardCat(ILcd& lcd, IBuzzer& buzzer) : _lcd(lcd), _buzzer(buzzer) {}

void KeyboardCat::playNote(int note, int duration) {
  if (nextStateRequested) return;
  _buzzer.playNote(note, duration);
}

void KeyboardCat::play() {
  _lcd.displayText("Keyboard Cat    ", "Playing...      ");
  delay(1500);

  int tempo = 160;
  int wholenote = (60000 * 4) / tempo;

  // Armazenado em PROGMEM (memória Flash) para economizar RAM
  static const int melody[] PROGMEM = {
    REST,1,
    REST,1,
    NOTE_C4,4, NOTE_E4,4, NOTE_G4,4, NOTE_E4,4, 
    NOTE_C4,4, NOTE_E4,8, NOTE_G4,-4, NOTE_E4,4,
    NOTE_A3,4, NOTE_C4,4, NOTE_E4,4, NOTE_C4,4,
    NOTE_A3,4, NOTE_C4,8, NOTE_E4,-4, NOTE_C4,4,
    NOTE_G3,4, NOTE_B3,4, NOTE_D4,4, NOTE_B3,4,
    NOTE_G3,4, NOTE_B3,8, NOTE_D4,-4, NOTE_B3,4,

    NOTE_G3,4, NOTE_G3,8, NOTE_G3,-4, NOTE_G3,8, NOTE_G3,4, 
    NOTE_G3,4, NOTE_G3,4, NOTE_G3,8, NOTE_G3,4,
    NOTE_C4,4, NOTE_E4,4, NOTE_G4,4, NOTE_E4,4, 
    NOTE_C4,4, NOTE_E4,8, NOTE_G4,-4, NOTE_E4,4,
    NOTE_A3,4, NOTE_C4,4, NOTE_E4,4, NOTE_C4,4,
    NOTE_A3,4, NOTE_C4,8, NOTE_E4,-4, NOTE_C4,4,
    NOTE_G3,4, NOTE_B3,4, NOTE_D4,4, NOTE_B3,4,
    NOTE_G3,4, NOTE_B3,8, NOTE_D4,-4, NOTE_B3,4,

    NOTE_G3,-1
  };

  int notesCount = sizeof(melody) / sizeof(melody[0]) / 2;

  for (int thisNote = 0; thisNote < notesCount * 2; thisNote += 2) {
    if (nextStateRequested) return;

    // Leitura a partir da memória Flash
    int note = pgm_read_word(&(melody[thisNote]));
    int divider = pgm_read_word(&(melody[thisNote + 1]));
    int noteDuration = 0;
    if (divider > 0) {
      noteDuration = wholenote / divider;
    } else if (divider < 0) {
      noteDuration = wholenote / abs(divider);
      noteDuration *= 1.5;
    }

    playNote(note, noteDuration / 2);
  }
}
