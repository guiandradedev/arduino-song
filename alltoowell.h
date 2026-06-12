#ifndef ALLTOOWELL_H
#define ALLTOOWELL_H

#include <Arduino.h>
#include "lcd.h"
#include "buzzer.h"

class AllTooWell {
private:
    ILcd& _lcd;
    IBuzzer& _buzzer;

    void playNote(int note, int duration);

public:
    AllTooWell(ILcd& lcd, IBuzzer& buzzer);
    void play();
};

#endif // ALLTOOWELL_H
