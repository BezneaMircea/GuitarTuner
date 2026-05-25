#include "sampling.h"
#include "fft.h"
#include <avr/io.h>
#include <avr/interrupt.h>
#include <Arduino.h>

static volatile uint16_t idx = 0;
static volatile bool ready = false;
static volatile bool take_sample = false;

void sampling_begin() {
    TCCR1A = 0;
    TCCR1B = (1 << WGM12) | (1 << CS11);
    OCR1A = 499;
    TIMSK1 = (1 << OCIE1A);
    sei();
}

ISR(TIMER1_COMPA_vect) {
    if (!ready)
        take_sample = true;
}

void sampling_tick() {
    if (!take_sample)
        return;

    take_sample = false;

    vReal[idx] = (int16_t)analogRead(A0) - 262;
    vImag[idx] = 0;
    idx++;

    if (idx >= FFT_N) {
        idx = 0;
        ready = true;
    }
}

bool sampling_ready() {
    return ready;
}

void sampling_reset() {
    ready = false;
}
