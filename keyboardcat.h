#ifndef KEYBOARDCAT_H
#define KEYBOARDCAT_H

#include <Arduino.h>
#include "lcd.h"
#include "buzzer.h"

class KeyboardCat {
private:
    ILcd& _lcd;
    IBuzzer& _buzzer;

    void playNote(int note, int duration);

public:
    KeyboardCat(ILcd& lcd, IBuzzer& buzzer);
    void play();
};

#endif // KEYBOARDCAT_H
