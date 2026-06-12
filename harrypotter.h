#ifndef HARRYPOTTER_H
#define HARRYPOTTER_H

#include <Arduino.h>
#include "lcd.h"
#include "buzzer.h"

class HarryPotter {
private:
    ILcd& _lcd;
    IBuzzer& _buzzer;

    void playNote(int note, int duration);

public:
    HarryPotter(ILcd& lcd, IBuzzer& buzzer);
    void play();
};

#endif // HARRYPOTTER_H
