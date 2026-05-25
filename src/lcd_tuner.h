#pragma once

#include <LiquidCrystal_I2C.h>

#define LCD_I2C_ADDR  0x27
#define LCD_COLS      16
#define LCD_ROWS       2

#define TUNE_THRESHOLD_CENTS 5

#define CGRAM_BAR_FULL 0

class LCDTuner {
public:
    LCDTuner();

    void begin();
    void update(float targetFreq, float detectedFreq, const char* noteName);
    void showSplash();
    void showNoSignal();

private:
    LiquidCrystal_I2C _lcd;

    void renderRow0(const char* noteName, int centsRounded, bool inTune);
    void renderRow1(int centsRounded, bool inTune);
    float freqToCents(float target, float detected);
    void buildBar(int cents, char* buf);
};
