#ifndef BUZZER_H
#define BUZZER_H

#include <Arduino.h>

class IBuzzer {
public:
    virtual ~IBuzzer() {}
    virtual void begin() = 0;
    virtual void playNote(int note, int duration) = 0;
    virtual void turnOffLeds() = 0;
};

class BuzzerHardware : public IBuzzer {
private:
    int _buzzerPin;
    int _ledB1, _ledG1, _ledR1;
    int _ledB2, _ledG2, _ledR2;
    bool _hasLeds;

public:
    BuzzerHardware(int buzzerPin);
    BuzzerHardware(int buzzerPin, int ledB1, int ledG1, int ledR1, int ledB2, int ledG2, int ledR2);
    void begin() override;
    void playNote(int note, int duration) override;
    void turnOffLeds() override;
};

#endif // BUZZER_H
