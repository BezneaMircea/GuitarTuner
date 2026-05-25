#include "fft.h"
#include <Arduino.h>
#include <math.h>

float vReal[FFT_N];
float vImag[FFT_N];

static void swap(float *a, float *b) {
    float aux = *a;
    *a = *b;
    *b = aux;
}

static void bit_reverse() {
    uint8_t j = 0;
    for (uint8_t i = 0; i < FFT_N - 1; i++) {
        if (i < j) {
            swap(&vReal[i], &vReal[j]);
            swap(&vImag[i], &vImag[j]);
        }
        uint8_t bit = FFT_N >> 1;
        while (j & bit) {
            j ^= bit;
            bit >>= 1;
        }
        j ^= bit;
    }
}

void fft_compute() {
    bit_reverse();

    for (uint8_t stage = 1; stage <= FFT_LOG2_N; stage++) {
        uint8_t len = 1 << stage;
        uint8_t half_len = len >> 1;

        for (uint8_t k = 0; k < FFT_N; k += len) {
            for (uint8_t n = 0; n < half_len; n++) {
                float angle = -2.0f * M_PI * n / len;
                float wr = cos(angle);
                float wi = sin(angle);

                uint8_t ia = k + n;
                uint8_t ib = k + n + half_len;

                float ar = vReal[ia], ai = vImag[ia];
                float br = vReal[ib], bi = vImag[ib];

                float wbr = wr * br - wi * bi;
                float wbi = wr * bi + wi * br;

                vReal[ia] = ar + wbr;
                vImag[ia] = ai + wbi;
                vReal[ib] = ar - wbr;
                vImag[ib] = ai - wbi;
            }
        }
    }
}

uint8_t fft_peak_bin() {
    float max_mag = 0.0f;
    uint8_t peak = 4;

    for (uint8_t k = 4; k <= 76; k++) {
        float mag = vReal[k] * vReal[k] + vImag[k] * vImag[k];
        if (mag > max_mag) {
            max_mag = mag;
            peak = k;
        }
    }
    return peak;
}

float fft_interpolate(uint8_t peak) {
    if (peak < 1 || peak >= FFT_N / 2 - 1)
        return (float)peak * FFT_FS / FFT_N;

    float y1 = vReal[peak - 1] * vReal[peak - 1] + vImag[peak - 1] * vImag[peak - 1];
    float y2 = vReal[peak] * vReal[peak] + vImag[peak] * vImag[peak];
    float y3 = vReal[peak + 1] * vReal[peak + 1] + vImag[peak + 1] * vImag[peak + 1];

    float denom = y1 - 2.0f * y2 + y3;
    float delta = (denom != 0.0f) ? 0.5f * (y1 - y3) / denom : 0.0f;

    return ((float)peak + delta) * (float)FFT_FS / (float)FFT_N;
}