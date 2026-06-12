#ifndef BUZZER_H
#define BUZZER_H

#include <Arduino.h>

class IBuzzer {
public:
    virtual ~IBuzzer() {}
    virtual void begin() = 0;
    virtual void playNote(int note, int duration) = 0;
};

class BuzzerHardware : public IBuzzer {
private:
    int _buzzerPin;

public:
    BuzzerHardware(int buzzerPin);
    void begin() override;
    void playNote(int note, int duration) override;
};

#endif // BUZZER_H
