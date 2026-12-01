// Yuan Miguel A. Panlilio - LBYARCH S30G
#include <stddef.h>

float cDotProduct(size_t n, float *A, float *B) {
    float sdot = 0.0;
    for (size_t i = 0; i < n; i++) {
        sdot += A[i] * B[i];
    }
    return sdot;
}
