#ifndef H_FFT_DIF_V1_H
#define H_FFT_DIF_V1_H

#include <stdio.h>
#include <stdlib.h>
#include <math.h>


#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
typedef struct { 
    double cosine; 
    double sine; 
} CS_FACTORS;

typedef struct{
    int size;
    double *data;
    CS_FACTORS *factors;
}FFT_typedef;


typedef struct { double real; double imag; } Complex_Mapping;

void FFT_init(FFT_typedef *fft, double *data, int size);

void bit_reversal(Complex_Mapping *signal, int n2);

void rvfft_n4_lut(double *data, int N, CS_FACTORS *lut_n4);


#endif /*H_FFT_DIF_V1_H*/