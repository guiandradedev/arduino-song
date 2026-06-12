#ifndef GOLDEN_H
#define GOLDEN_H

#include <Arduino.h>
#include "lcd.h"
#include "buzzer.h"

class Golden {
private:
    ILcd& _lcd;
    IBuzzer& _buzzer;
    
    // Configurações de tempo e durações
    int tempo;
    int sixteenth;
    int eighth;
    int quarter;
    int dottedQuarter;
    int half;
    int whole;
    int threeQuarters;
    int threeDottedQuarters;

    // Abreviações para as durações de notas
    int h, w, q, e, s, t, sf, de;

    // Métodos internos auxiliares da música
    void playNote(int note, int duration);
    void playNoteSlide(int note, int duration);
    void playNoteSlide6(int note, int duration);
    void playNoteSlideT(int note, int duration);

    // Partes da música
    void chorus1();
    void chorus2();
    void postChorus();

public:
    Golden(ILcd& lcd, IBuzzer& buzzer);
    void play();
};

#endif // GOLDEN_H
