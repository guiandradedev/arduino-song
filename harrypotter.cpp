#include "harrypotter.h"
#include "notes.h"
#include "states.h" // for nextStateRequested
#include <avr/pgmspace.h>

HarryPotter::HarryPotter(ILcd& lcd, IBuzzer& buzzer) : _lcd(lcd), _buzzer(buzzer) {}

void HarryPotter::playNote(int note, int duration) {
  if (nextStateRequested) return;
  _buzzer.playNote(note, duration);
}

void HarryPotter::play() {
  _lcd.displayText("Harry Potter    ", "Playing...      ");
  delay(1500);

  int tempo = 144;
  int wholenote = (60000 * 4) / tempo;

  // Armazenado em PROGMEM (memória Flash) para economizar RAM
  static const int melody[] PROGMEM = {
    REST, 2, NOTE_D4, 4,
    NOTE_G4, -4, NOTE_AS4, 8, NOTE_A4, 4,
    NOTE_G4, 2, NOTE_D5, 4,
    NOTE_C5, -2, 
    NOTE_A4, -2,
    NOTE_G4, -4, NOTE_AS4, 8, NOTE_A4, 4,
    NOTE_F4, 2, NOTE_GS4, 4,
    NOTE_D4, -1, 
    NOTE_D4, 4,

    NOTE_G4, -4, NOTE_AS4, 8, NOTE_A4, 4,
    NOTE_G4, 2, NOTE_D5, 4,
    NOTE_F5, 2, NOTE_E5, 4,
    NOTE_DS5, 2, NOTE_B4, 4,
    NOTE_DS5, -4, NOTE_D5, 8, NOTE_CS5, 4,
    NOTE_CS4, 2, NOTE_B4, 4,
    NOTE_G4, -1,
    NOTE_AS4, 4,
       
    NOTE_D5, 2, NOTE_AS4, 4,
    NOTE_D5, 2, NOTE_AS4, 4,
    NOTE_DS5, 2, NOTE_D5, 4,
    NOTE_CS5, 2, NOTE_A4, 4,
    NOTE_AS4, -4, NOTE_D5, 8, NOTE_CS5, 4,
    NOTE_CS4, 2, NOTE_D4, 4,
    NOTE_D5, -1, 
    REST, 4, NOTE_AS4, 4,  

    NOTE_D5, 2, NOTE_AS4, 4,
    NOTE_D5, 2, NOTE_AS4, 4,
    NOTE_F5, 2, NOTE_E5, 4,
    NOTE_DS5, 2, NOTE_B4, 4,
    NOTE_DS5, -4, NOTE_D5, 8, NOTE_CS5, 4,
    NOTE_CS4, 2, NOTE_AS4, 4,
    NOTE_G4, -1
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
