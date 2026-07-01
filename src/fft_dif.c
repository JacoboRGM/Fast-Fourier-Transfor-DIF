#include "fft_dif_v1.h"



void FFT_init(FFT_typedef *fft, double *data, int size){
    //init typedef 
    fft->data= data;
    fft->size= size;

    //CS factors is generated here, for embedded applications will be pre-computed and allocated on program memory
    int lengthCS = size/4 +1;
    CS_FACTORS factors[lengthCS];

    for(int index=0; index < lengthCS; index++){
        factors->cosine = cos(2.0 * M_PI * index / size);
        factors->sine = sin(2.0 * M_PI * index / size);
    }

    fft->factors=&factors;
}

// 1. Bit-Reversal N/2
void bit_reversal(Complex_Mapping *signal, int n2) {
    int i, j = 0, k;
    for (i = 0; i < n2; i++) {
        if (i < j) { Complex_Mapping t = signal[i]; signal[i] = signal[j]; signal[j] = t; }
        for (k = n2 >> 1; (j ^= k) < k; k >>= 1);
    }
}

// 2. RVFFT In-place con LUT de N/4
void rvfft_n4_lut(double *data, int N, CS_FACTORS *lut_n4) {
    int n2 = N / 2;
    int n4 = N / 4;
    Complex_Mapping *signal = (Complex_Mapping *)data;

    // --- FASE 1: FFT DIF (Gentleman-Sande) ---
    int size_op = n2, num_op = 1;
    while (size_op > 1) {
        int half = size_op / 2;
        for (int k = 0; k < num_op; k++) {
            int start = k * size_op;
            for (int i = 0; i < half; i++) {
                int idx = i * num_op; 
                double wr, wi;

                // Simetría para obtener ángulos hasta N/2 usando tabla de N/4
                if (idx <= n4) {
                    wr = lut_n4[idx].cosine;
                    wi = -lut_n4[idx].sine;
                } else { // Segundo cuadrante
                    wr = -lut_n4[n2 - idx].sine;
                    wi = -lut_n4[n2 - idx].cosine;
                }

                int a = start + i, b = a + half;
                double dr = signal[a].real - signal[b].real;
                double di = signal[a].imag - signal[b].imag;
                signal[a].real += signal[b].real;
                signal[a].imag += signal[b].imag;
                signal[b].real = dr * wr - di * wi;
                signal[b].imag = dr * wi + di * wr;
            }
        }
        num_op <<= 1; size_op >>= 1;
    }

    bit_reversal(signal, n2);

    // --- FASE 2: Recombinación ---
    double r0 = signal[0].real;
    double i0 = signal[0].imag;
    double invN = 2.0 / N;

     // Para evitar borrar datos que el bucle aún necesita, 
    // calculamos las magnitudes y las guardamos temporalmente o en orden inverso
    // Aquí usamos variables locales para no "pisar" el buffer de entrada
    for (int k = 1; k <= n4; k++) {
        int j = n2 - k;
        Complex_Mapping A = signal[k];
        Complex_Mapping B = signal[j];

        // Usamos lut_n4 directamente (siempre k <= n4)
        double ck = lut_n4[k].cosine;
        double sk = lut_n4[k].sine;

        double Xrp = (A.real + B.real) * 0.5;
        double Xrm = (A.real - B.real) * 0.5;
        double Xip = (A.imag + B.imag) * 0.5;
        double Xim = (A.imag - B.imag) * 0.5;

        double rk = Xrp + ck * Xip - sk * Xrm;
        double ik = Xim - sk * Xip - ck * Xrm;
        double rj = Xrp - (ck * Xip - sk * Xrm);
        double ij = -Xim - (sk * Xip + ck * Xrm);

        data[k] = sqrt(rk * rk + ik * ik) * invN;
        if (k != j) data[j] = sqrt(rj * rj + ij * ij) * invN;
    }

    data[0] = fabs(r0 + i0) * invN;
    data[n2] = fabs(r0 - i0) * invN;
}
