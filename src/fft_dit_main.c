#include <stdio.h>
#include <stdlib.h>
#include "fft_dif_v1.h"


#define SIZE 1024


int main(void){

    printf("FFT DIF for a N point sequebnce\r\n");

    int N = SIZE;
    double data[SIZE];
    int lut_size = N/4 + 1;
    CS_FACTORS lut_n4[lut_size]; // N/4 + 1 elementos para incluir 90 grados

    // Inicializar LUT N/4
    for (int i = 0; i < lut_size; i++) {
        lut_n4[i].cosine = cos(2.0 * M_PI * i / 16);
        lut_n4[i].sine = sin(2.0 * M_PI * i / 16);
    }

    double sampleT = (double)(1 / (double)N);
    for (int index = 0; index < N; index++)
    {

        data[index] = 30 * sin(2 * M_PI * 60 * sampleT * index) + 
                        20 * sin(2 * M_PI * 120 * sampleT * index) + 
                        10 * sin(2 * M_PI * 180 * sampleT * index)+
                        5 * sin(2 * M_PI * 240 * sampleT * index);
    }

    rvfft_n4_lut(data, N, lut_n4);

    printf("Espectro N=%d (LUT N/4):\n",SIZE);
    for (int k = 0; k < SIZE; k++) printf("Bin [%d]: %.4f\n", k, data[k]);

    return 0;
}


