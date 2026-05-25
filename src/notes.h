#pragma once
#include <stdint.h>
#include <avr/pgmspace.h>

struct NoteEntry {
    float freq;
    const char* name;
};

static const NoteEntry NOTES[] PROGMEM = {
    {  82.41f, "E2" },
    {  87.31f, "F2" },
    {  92.50f, "F2" },
    {  98.00f, "G2" },
    { 103.83f, "G2" },
    { 110.00f, "A2" },
    { 116.54f, "A2" },
    { 123.47f, "B2" },
    { 130.81f, "C3" },
    { 138.59f, "C3" },
    { 146.83f, "D3" },
    { 155.56f, "D3" },
    { 164.81f, "E3" },
    { 174.61f, "F3" },
    { 185.00f, "F3" },
    { 196.00f, "G3" },
    { 207.65f, "G3" },
    { 220.00f, "A3" },
    { 233.08f, "A3" },
    { 246.94f, "B3" },
    { 261.63f, "C4" },
    { 277.18f, "C4" },
    { 293.66f, "D4" },
    { 311.13f, "D4" },
    { 329.63f, "E4" },
    { 349.23f, "F4" },
    { 369.99f, "F4" },
    { 392.00f, "G4" },
    { 415.30f, "G4" },
    { 440.00f, "A4" },
    { 466.16f, "A4" },
    { 493.88f, "B4" },
    { 523.25f, "C5" },
    { 587.33f, "D5" },
    { 659.25f, "E5" },
};

#define NOTES_COUNT (sizeof(NOTES) / sizeof(NOTES[0]))

static inline uint8_t note_find(float freq) {
    uint8_t best = 0;
    float bestD = 1e9f;
    for (uint8_t i = 0; i < NOTES_COUNT; i++) {
        float f = pgm_read_float(&NOTES[i].freq);
        float d = freq - f;
        if (d < 0)
            d = -d;

        if (d < bestD) {
            bestD = d;
            best = i;
        }
    }
    return best;
}