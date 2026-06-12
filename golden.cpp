#include "golden.h"
#include "notes.h"
#include "states.h"

Golden::Golden(ILcd& lcd, IBuzzer& buzzer) : _lcd(lcd), _buzzer(buzzer) {
  tempo = 123;
  sixteenth = 60000 / (tempo * 4 * 2);
  eighth = 2 * sixteenth;
  quarter = eighth * 2;
  dottedQuarter = eighth * 3;
  half = quarter * 2;
  whole = half * 2;
  threeQuarters = 3 * quarter;
  threeDottedQuarters = 3 * quarter + 3 * eighth;

  h = half;
  w = 2 * h;
  q = quarter;
  e = eighth;
  s = sixteenth;
  t = s / 2;
  sf = t / 2;
  de = e + s;
}

void Golden::play() {
  _lcd.displayText("Golden          ", "HUNTR/X         ");
  delay(1500);
  
  chorus1();
  chorus2();
  postChorus();
}

void Golden::playNote(int note, int duration) {
  if (nextStateRequested) return;
  _buzzer.playNote(note, duration);
}

// Executa um slide de frequência ascendente de 6 semitons em etapas curtas
void Golden::playNoteSlide6(int note, int duration) {
  int stepDuration = sf / 2;
  playNote(note * 0.70710678118, stepDuration);
  playNote(note * 0.74915353843, stepDuration);
  playNote(note * 0.79370052598, stepDuration);
  playNote(note * 0.84089641525, stepDuration);
  playNote(note * 0.89089871814, stepDuration);
  playNote(note * 0.94387431268, stepDuration);

  playNote(note, duration - 6 * stepDuration);
}

// Transpõe a nota de início 2 semitons abaixo e executa um slide ascendente de 3 etapas
void Golden::playNoteSlideT(int note, int duration) {
  note = note * 0.89089871814;
  int stepDuration = sf / 2;

  playNote(note * 0.84089641525, stepDuration);
  playNote(note * 0.89089871814, stepDuration);
  playNote(note * 0.94387431268, stepDuration);

  playNote(note, duration - 3 * stepDuration);
}

// Executa um slide ascendente de 3 etapas curtas até a nota final
void Golden::playNoteSlide(int note, int duration) {
  int stepDuration = sf / 2;

  playNote(note * 0.84089641525, stepDuration);
  playNote(note * 0.89089871814, stepDuration);
  playNote(note * 0.94387431268, stepDuration);

  playNote(note, duration - 3 * stepDuration);
}

// Primeiro Coro
void Golden::chorus1() {
  _lcd.displayText("We're goin'     ", "                ");
  playNoteSlide(NOTE_B5, h / 3);
  playNote(NOTE_B5, h / 3);
  playNote(NOTE_E6, h / 3);
  _lcd.displayText("We're goin'     ", "up              ");
  playNote(NOTE_E6, q);
  _lcd.displayText("We're goin'     ", "up, up          ");
  playNote(NOTE_E6, q);
  _lcd.displayText("We're goin'     ", "up, up, up      ");
  playNote(NOTE_E6, de);
  _lcd.displayText("it's our        ", "                ");
  playNote(NOTE_B5, s);
  playNote(NOTE_B5, de);
  playNote(NOTE_D6, s);
  _lcd.displayText("it's our moment ", "                ");
  playNote(NOTE_D6, q);
  playNote(NOTE_D6, q);
  _lcd.displayText("You know        ", "together        ");
  playNoteSlide(NOTE_D6, q / 3);
  playNote(NOTE_D6, q / 3);
  playNote(NOTE_D6, q / 3);
  playNote(NOTE_D6, q / 3);
  playNote(NOTE_C6, q / 3);
  _lcd.displayText("we're glowin'   ", "                ");
  playNote(NOTE_C6, q / 3);
  playNote(NOTE_C6, de);
  playNote(NOTE_B5, s);

  playNote(REST, q);

  _lcd.displayText("Gonna be        ", "                ");
  playNote(NOTE_D6, q / 3);
  playNote(NOTE_D6, q / 3);
  playNote(NOTE_D6, q / 3);

  _lcd.displayText("Gonna be        ", "gonna be        ");
  playNote(NOTE_D6, q / 3);
  playNote(NOTE_C6, q / 3);
  playNote(NOTE_C6, q / 3);
  _lcd.displayText("Gonna be        ", "gonna be golden ");
  playNote(NOTE_C6, de);
  playNote(NOTE_B5, s);

  playNote(REST, q);
}

// Segundo Coro
void Golden::chorus2() {
  _lcd.displayText("Oh oh oh        ", "                ");
  playNote(NOTE_A5, h / 3);
  playNote(NOTE_B5, h / 3);
  playNote(NOTE_G5, h / 3);
  _lcd.displayText("Oh oh oh        ", "up              ");
  playNote(NOTE_E6, q);
  _lcd.displayText("Oh oh oh        ", "up, up          ");
  playNote(NOTE_E6, q);
  _lcd.displayText("Oh oh oh        ", "up, up, up      ");
  playNoteSlide(NOTE_G6, de);
  _lcd.displayText("with our        ", "                ");
  playNote(NOTE_FS6, s);
  playNote(NOTE_E6, de);
  playNote(NOTE_D6, s);
  _lcd.displayText("with our voices ", "                ");
  playNote(NOTE_D6, q);
  playNote(NOTE_D6, q);

  // Letra em coreano: "Yeong-wonhi kkaejil su eobsneun" (Inquebrável para sempre)
  _lcd.displayText("Yeong-wonhi     ", "kkaejil su      ");
  playNoteSlide(NOTE_D6, q / 3);
  playNote(NOTE_D6, q / 3);
  playNote(NOTE_D6, q / 3);
  playNote(NOTE_D6, q / 3);
  playNote(NOTE_C6, q / 3);
  playNote(NOTE_C6, q / 3);
  _lcd.displayText("eobsneun        ", "                ");
  playNote(NOTE_C6, de);
  playNote(NOTE_B5, s);

  playNote(REST, q);

  _lcd.displayText("Gonna be        ", "                ");
  playNote(NOTE_D6, q / 3);
  playNote(NOTE_D6, q / 3);
  playNote(NOTE_D6, q / 3);

  _lcd.displayText("Gonna be        ", "gonna be        ");
  playNote(NOTE_D6, q / 3);
  playNote(NOTE_C6, q / 3);
  playNote(NOTE_C6, q / 3);
  _lcd.displayText("Gonna be        ", "gonna be golden ");
  playNote(NOTE_C6, de);
  playNote(NOTE_B5, s);

  playNote(REST, q);
}

// Pós-Coro
void Golden::postChorus() {
  _lcd.displayText("Oh oh oh        ", "                ");
  playNote(NOTE_A5, h / 3);
  playNote(NOTE_B5, h / 3);
  playNote(NOTE_G5, h / 3);
  _lcd.displayText("I'm done hidin' ", "                ");
  playNoteSlide(NOTE_E5, q);
  playNote(NOTE_G5, q);
  playNote(NOTE_C6, q);
  playNote(NOTE_B5, q);
  _lcd.displayText("I'm done hidin' ", "now I'm shinin' ");
  playNote(NOTE_D5, q);
  playNote(NOTE_FS5, q);
  playNote(NOTE_E6, q);
  playNote(NOTE_D6, q);
  _lcd.displayText("like            ", "I'm born to be  ");
  playNote(NOTE_G5, q);
  playNote(NOTE_B5, q);
  playNote(NOTE_A6, q);
  playNote(NOTE_FS6, e);
  playNote(NOTE_G6, q);
  playNote(NOTE_E6, e);
  playNote(REST, 2 * q);
  _lcd.displayText("Oh, our time,   ", "                ");
  playNote(NOTE_G5, q);

  playNote(NOTE_E5, q);
  playNote(NOTE_G5, q);
  _lcd.displayText("Oh, our time,   ", "no fears        ");
  playNote(NOTE_C6, q);
  playNote(NOTE_B5, q);
  _lcd.displayText("Oh, our time,   ", "no fears no lies");
  playNote(NOTE_D5, q);
  playNote(NOTE_FS5, q);
  _lcd.displayText("That's who we're", " born to be     ");
  playNote(NOTE_E6, q);
  playNote(NOTE_D6, q);
  playNote(NOTE_G5, q);
  playNote(NOTE_B5, q);
  playNote(NOTE_A6, q);
  playNote(NOTE_FS6, e);
  playNote(NOTE_G6, e + q + e);
  playNote(NOTE_E6, e);
  playNote(REST, 2 * q);
}
