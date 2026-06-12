#include "states.h"
#include "golden.h"
#include "keyboardcat.h"
#include "alltoowell.h"
#include "harrypotter.h"

States::States()
    : currentState(State::STARTUP), _lcd(nullptr), _buzzer(nullptr),
      _golden(nullptr), _keyboardcat(nullptr), _alltoowell(nullptr), _harrypotter(nullptr) {}

void States::begin(State state, ILcd& lcd, IBuzzer& buzzer, Golden& golden, KeyboardCat& keyboardcat, AllTooWell& alltoowell, HarryPotter& harrypotter) {
    currentState = state;
    _lcd = &lcd;
    _buzzer = &buzzer;
    _golden = &golden;
    _keyboardcat = &keyboardcat;
    _alltoowell = &alltoowell;
    _harrypotter = &harrypotter;
}

void States::play() {   
    // Se o botão foi pressionado, cicla o estado (pulando STARTUP)
    if (nextStateRequested) {
        nextStateRequested = false;
        if (currentState == State::STARTUP || currentState == State::HARRYPOTTER) {
            currentState = State::GOLDEN;
        } else if (currentState == State::GOLDEN) {
            currentState = State::MESSAGE;
        } else if (currentState == State::MESSAGE) {
            currentState = State::KEYBOARDCAT;
        } else if (currentState == State::KEYBOARDCAT) {
            currentState = State::ALLTOOWELL;
        } else if (currentState == State::ALLTOOWELL) {
            currentState = State::HARRYPOTTER;
        }
    }

    if (currentState == State::STARTUP) {
        if (_buzzer) {
            _buzzer->turnOffLeds();
        }
        showStartupScreen();
        if (currentState == State::STARTUP) {
            currentState = State::GOLDEN;
        }
    }
    else if (currentState == State::GOLDEN) {
        if (_golden) {
            _golden->play();
        }
        // Se terminou naturalmente sem o botão ter sido pressionado durante a música
        if (!nextStateRequested) {
            currentState = State::MESSAGE;
        }
    }
    else if (currentState == State::MESSAGE) {
        if (_lcd) {
            _lcd->displayText("Te amo sasa!    ", "Sempre golden <3");
        }
        if (_buzzer) {
            _buzzer->turnOffLeds();
        }
    }
    else if (currentState == State::KEYBOARDCAT) {
        if (_keyboardcat) {
            _keyboardcat->play();
        }
        // Se terminou naturalmente
        if (!nextStateRequested) {
            currentState = State::ALLTOOWELL;
        }
    }
    else if (currentState == State::ALLTOOWELL) {
        if (_alltoowell) {
            _alltoowell->play();
        }
        // Se terminou naturalmente
        if (!nextStateRequested) {
            currentState = State::HARRYPOTTER;
        }
    }
    else if (currentState == State::HARRYPOTTER) {
        if (_harrypotter) {
            _harrypotter->play();
        }
        // Se terminou naturalmente
        if (!nextStateRequested) {
            currentState = State::GOLDEN;
        }
    }
}

void States::showStartupScreen() {
  if (_lcd) {
    _lcd->displayText("      O O       ", "       -        ");
    delay(1000);
    _lcd->displayText("Te amo sasa!", "Meu bobbie goods");
    delay(2000);
    delay(1900);
  }
}
