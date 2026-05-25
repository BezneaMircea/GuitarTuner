#include <Arduino.h>
#include <Wire.h>
#include "lcd_tuner.h"
#include "fft.h"
#include "sampling.h"
#include "notes.h"

#define MIN_MAGNITUDE 200UL
#define BUTTON_PIN 2

LCDTuner lcd;
bool tuner_active = false;

void setup() {
    Serial.begin(9600);
    pinMode(LED_BUILTIN, OUTPUT);
    pinMode(BUTTON_PIN, INPUT_PULLUP);
    lcd.begin();

    sampling_begin();
}

void loop() {
    if (!tuner_active) {
        if (digitalRead(BUTTON_PIN) == LOW)
            tuner_active = true;
        return;
    }

    sampling_tick();
    if (!sampling_ready())
        return;

    fft_compute();

    uint8_t peak = fft_peak_bin();
    int32_t r = vReal[peak];
    int32_t i = vImag[peak];
    uint32_t mag = (uint32_t)(r * r + i * i);

    static uint8_t no_signal_count = 0;

    if (mag < MIN_MAGNITUDE) {
        no_signal_count++;
        if (no_signal_count >= 5) {
            lcd.showNoSignal();
        }
    } else {
        no_signal_count = 0;

        float freq = fft_interpolate(peak);
        Serial.print("freq: "); Serial.println(freq);

        uint8_t note_idx = note_find(freq);
        float target_freq = pgm_read_float(&NOTES[note_idx].freq);
        const char* note_name = (const char*)pgm_read_word(&NOTES[note_idx].name);

        lcd.update(target_freq, freq, note_name);
    }

    sampling_reset();
}