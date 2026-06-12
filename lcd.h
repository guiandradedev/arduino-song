#ifndef LCD_H
#define LCD_H

#include <Arduino.h>
#include <LiquidCrystal.h>

class ILcd {
public:
    virtual ~ILcd() {}
    virtual void begin() = 0;
    virtual void displayText(const String& topText, const String& bottomText) = 0;
    virtual void displayTextBottom(const String& text) = 0;
    virtual void printEighthNoteBottom(int col) = 0;
};

class LcdHardware : public ILcd {
private:
    LiquidCrystal _lcd;

public:
    LcdHardware(int rs, int en, int d4, int d5, int d6, int d7);
    void begin() override;
    void displayText(const String& topText, const String& bottomText) override;
    void displayTextBottom(const String& text) override;
    void printEighthNoteBottom(int col) override;
};

#endif // LCD_H
