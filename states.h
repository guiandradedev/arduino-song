#ifndef STATES_H
#define STATES_H

#include <Arduino.h>
#include "lcd.h"
#include "buzzer.h"

// Declarações antecipadas das classes para evitar dependência circular
class Golden;
class KeyboardCat;
class AllTooWell;
class HarryPotter;

// Flag global de solicitação de mudança de estado pelo botão
extern volatile bool nextStateRequested;

enum class State {
    STARTUP,
    GOLDEN,
    MESSAGE,
    KEYBOARDCAT,
    ALLTOOWELL,
    HARRYPOTTER
};

class States {
private:
    State currentState;
    ILcd* _lcd;
    IBuzzer* _buzzer;
    Golden* _golden;
    KeyboardCat* _keyboardcat;
    AllTooWell* _alltoowell;
    HarryPotter* _harrypotter;

public:
    States();

    void begin(State state, ILcd& lcd, IBuzzer& buzzer, Golden& golden, KeyboardCat& keyboardcat, AllTooWell& alltoowell, HarryPotter& harrypotter);
    void play();
    void showStartupScreen();
};

#endif
