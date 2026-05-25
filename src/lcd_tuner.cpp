#include "lcd_tuner.h"
#include <math.h>
#include <string.h>

static const uint8_t CHAR_BLOCK[8] = {
    0b11111,
    0b11111,
    0b11111,
    0b11111,
    0b11111,
    0b11111,
    0b11111,
    0b11111,
};

LCDTuner::LCDTuner()
: _lcd(LCD_I2C_ADDR, LCD_COLS, LCD_ROWS)
{}

void LCDTuner::begin() {
    _lcd.init();
    _lcd.backlight();

    _lcd.createChar(CGRAM_BAR_FULL, (uint8_t*)CHAR_BLOCK);

    showSplash();
}

void LCDTuner::showSplash() {
    _lcd.clear();
    _lcd.setCursor(0, 0);
    _lcd.print("  Guitar Tuner  ");
    _lcd.setCursor(0, 1);
    _lcd.print(" Play a string  ");
}

void LCDTuner::showNoSignal() {
    _lcd.clear();
    _lcd.setCursor(0, 0);
    _lcd.print("  No signal...  ");
    _lcd.setCursor(0, 1);
    _lcd.print("                ");
}

void LCDTuner::update(float targetFreq, float detectedFreq, const char* noteName) {
    float cents = freqToCents(targetFreq, detectedFreq);
    int centsRound = (int)roundf(cents);
    bool inTune = (centsRound >= -TUNE_THRESHOLD_CENTS &&
                    centsRound <=  TUNE_THRESHOLD_CENTS);

    renderRow0(noteName, centsRound, inTune);
    renderRow1(centsRound, inTune);
}

void LCDTuner::renderRow0(const char* noteName, int centsRounded, bool inTune) {
    char buf[17];
    memset(buf, ' ', 16);
    buf[16] = '\0';

    buf[1] = noteName[0];
    if (noteName[1])
        buf[2] = noteName[1];
    
    if (noteName[2])
        buf[3] = noteName[2];

    if (inTune) {
        const char* msg = "IN TUNE";
        for (uint8_t i = 0; i < 7; i++)
            buf[5 + i] = msg[i];
    } else {
        char sign = (centsRounded >= 0) ? '+' : '-';
        int mag = abs(centsRounded);
        if (mag > 99) mag = 99;

        buf[5] = sign;
        buf[6] = '0' + (mag / 10);
        buf[7] = '0' + (mag % 10);
        buf[8] = 'c';
        buf[9] = 't';
    }

    _lcd.setCursor(0, 0);
    _lcd.print(buf);
}

void LCDTuner::renderRow1(int centsRounded, bool inTune) {
    char bar[17];
    buildBar(inTune ? 0 : centsRounded, bar);

    _lcd.setCursor(0, 1);
    _lcd.print(bar);
}

void LCDTuner::buildBar(int cents, char* buf) {
    const uint8_t HALF = 7;

    int filled = (int)roundf((float)abs(cents) / 50.0f * HALF);
    if (filled > HALF) filled = HALF;

    buf[0]  = '[';
    buf[8]  = '|';
    buf[16] = '\0';
    buf[15] = ']';

    if (cents > 0) {
        for (uint8_t i = 0; i < HALF; i++)
            buf[1 + i] = ' ';
        
        for (uint8_t i = 0; i < HALF; i++) {
            buf[9 + i] = (i < (uint8_t)filled) ? (char)CGRAM_BAR_FULL : ' ';
        }
    } else if (cents < 0) {
        for (uint8_t i = 0; i < HALF; i++)
            buf[9 + i] = ' ';
        
        for (uint8_t i = 0; i < HALF; i++) {
            uint8_t cell = HALF - 1 - i;
            buf[1 + cell] = (i < (uint8_t)filled) ? (char)CGRAM_BAR_FULL : ' ';
        }
    } else {
        for (uint8_t i = 0; i < HALF; i++) {
            buf[1 + i] = ' ';
            buf[9 + i] = ' ';
        }
    }
}

float LCDTuner::freqToCents(float target, float detected) {
    if (target <= 0.0f || detected <= 0.0f)
        return 0.0f;

    return 1200.0f * (logf(detected / target) * 1.4426950f);
}
