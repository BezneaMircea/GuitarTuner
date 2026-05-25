#pragma once
#include <stdint.h>

#define FFT_N       128
#define FFT_FS      4000
#define FFT_LOG2_N  7

extern float vReal[FFT_N];
extern float vImag[FFT_N];

void fft_compute();
uint8_t fft_peak_bin();
float fft_interpolate(uint8_t peak_bin);