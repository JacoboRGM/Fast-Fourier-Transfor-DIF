FFT DIF V1 – RADIX-2 DECIMATION IN FREQUENCY (WITH LUT OPTIMIZATION)
1. Overview

This project implements a Fast Fourier Transform (FFT) using a Decimation-In-Frequency (DIF) radix-2 algorithm.

The implementation is optimized using a Lookup Table (LUT) to reduce trigonometric computations and improve execution efficiency.

The program:

Generates a synthetic multi-tone signal
Applies FFT using DIF radix-2 algorithm
Uses a cosine/sine LUT (N/4 optimization)
Prints the resulting frequency spectrum

This version is designed for embedded DSP applications where computational efficiency is important.

2. Algorithm Description
2.1 FFT DIF (Decimation-In-Frequency)

The FFT used here follows the DIF radix-2 approach.

Key idea:

The output is decomposed recursively
Butterfly operations are applied in frequency domain
Input remains in natural order, output becomes bit-reversed (depending on implementation)

Complexity:

O(N log2 N)

For N = 1024:

10 stages of butterfly operations
3. Optimization: LUT (Lookup Table)

To reduce computational cost, a LUT is used for sine and cosine values.

Instead of computing:

sin(θ), cos(θ)

at runtime, values are precomputed:

lut_n4[i] = {
cos(2π i / 16),
sin(2π i / 16)
}

Why N/4 LUT?

Due to symmetry properties of sine and cosine:

Only 0 to 90 degrees need to be stored
The rest is reconstructed mathematically

This reduces:

CPU cycles
Floating-point operations
Execution time in real-time systems
4. Project Structure

FFT_Project/
│
├── main.c
├── fft_dif_v1.h
└── fft_dif_v1.c

5. Signal Generation

A synthetic test signal is created with four sinusoidal components:

60 Hz → amplitude 30
120 Hz → amplitude 20
180 Hz → amplitude 10
240 Hz → amplitude 5

Mathematical representation:

x[n] =
30·sin(2π·60·t)

20·sin(2π·120·t)
10·sin(2π·180·t)
5·sin(2π·240·t)
6. Sampling Configuration

Number of samples:

N = 1024

Sampling interval:

sampleT = 1 / N

This defines a 1-second observation window.

Sampling frequency:

Fs = 1024 Hz

Frequency resolution:

Δf = Fs / N

Δf = 1024 / 1024

Δf = 1 Hz

This means each FFT bin represents 1 Hz resolution.

7. LUT Initialization

The LUT is initialized as:

for (int i = 0; i < N/4 + 1; i++) {
cosine = cos(2π i / 16)
sine = sin(2π i / 16)
}

This reduces the need for runtime trigonometric calculations inside the FFT butterflies.

8. FFT Execution

The transform is executed using:

rvfft_n4_lut(data, N, lut_n4);

Input:
Time domain signal
Output:
Frequency domain spectrum (magnitude per bin)

The operation is performed in-place.

9. Output

The program prints:

FFT Spectrum for N = 1024 (LUT N/4):

Bin [0]: ...
Bin [1]: ...
Bin [2]: ...
...

Each bin corresponds to a frequency component:

f = k · Fs / N

10. Expected Results

The spectrum should show clear peaks at:

60 Hz
120 Hz
180 Hz
240 Hz

This validates:

Correct FFT implementation
Correct sampling
Correct LUT optimization
11. Performance Considerations

This implementation is optimized for embedded DSP systems.

Possible improvements:

Replace double with float
Use fixed-point arithmetic (Q15/Q31)
Store LUT in Flash memory
Vectorize butterfly operations (SIMD)
Reduce memory footprint for MCU usage
12. Applications

This FFT implementation can be used in:

Power quality analysis
Harmonic detection
Audio signal processing
Vibration monitoring
Motor diagnostics
Embedded spectrum analyzers
13. Summary

This project demonstrates a complete FFT pipeline using a radix-2 DIF algorithm with LUT optimization.

It is designed for efficient real-time execution and serves as a foundation for embedded DSP applications.
