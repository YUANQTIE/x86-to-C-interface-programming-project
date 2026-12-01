// Yuan Miguel A. Panlilio - LBYARCH S30G
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define RUNS 20

extern float cDotProduct(size_t n, float *A, float *B);
extern float asmDotProduct(size_t n, float *A, float *B);

double now_ms() {
    return (double)clock() * 1000.0 / CLOCKS_PER_SEC; // returns the processor time used by the program so far in milliseconds.
}

void display_border() {
    printf("------------------------\n"); //displays decoarative border
}

void run_test(size_t n, int exponent) {
    display_border();
    printf("n = 2^%d = %zu\n", exponent, n);

	float* A = (float*)malloc(n * sizeof(float)); // allocates memory for two arrays of floats of size n
	float* B = (float*)malloc(n * sizeof(float)); // these are based on variable 'n', where 'n' is a power of 2 (2^20, 2^24, or 2^28) as specified by the user.

    // Small values in [0.0, 1.0] keep the sum well within range
    srand((unsigned int)time(NULL));
    //srand(99);
    
	for (size_t i = 0; i < n; i++) { //generates random values for the two arrays A and B where the value is a float in the range [0.0, 1.0]. 
        A[i] = (float)(rand() % 101) / 100.0f;
        B[i] = (float)(rand() % 101) / 100.0f;
    }

	float cResult = 0.0f; //sDot in C kernel
    float asmResult = 0.0f; //sDot in x86-64 kernel
	double cTotalTime = 0.0; //total time for C result
    double asmTotalTime = 0.0; //total time for ASM result
    double cAvgTime = 0.0; //Average time for C result
    double asmAvgTime = 0.0; //Average time for ASM result
    double start, elapsed;

    printf("First 5 elements:\n");
    for (size_t i = 0; i < 5 && i < n; i++)
        printf("  A[%zu] = %.2f  B[%zu] = %.2f\n", i, A[i], i, B[i]);

    // C kernel
    display_border();
    printf("C Kernel: \n");
    for (int r = 0; r < RUNS; r++) {
        start = now_ms();
        cResult = cDotProduct(n, A, B);
        elapsed = now_ms() - start;
        cTotalTime += elapsed;
        printf("Run %d: %.4f ms\n", r + 1, elapsed);
    }
    
    display_border();
    // x86-64 kernel
    printf("x86-64 Kernel: \n");
    for (int r = 0; r < RUNS; r++) {
        start = now_ms();
        asmResult = asmDotProduct(n, A, B);
        elapsed = now_ms() - start;
        asmTotalTime += elapsed;
        printf("Run %2d: %.4f ms\n", r + 1, elapsed);
    }

    display_border();
	cAvgTime = cTotalTime / RUNS;
	asmAvgTime = asmTotalTime / RUNS;

    printf("C   sdot = %.6f | avg time over %d runs = %.4f ms\n", cResult, RUNS, cAvgTime);
    printf("ASM sdot = %.6f | avg time over %d runs = %.4f ms\n", asmResult, RUNS, asmAvgTime);

    printf("Correctness check: difference = %.10f\n", fabsf(cResult - asmResult));
    if (fabsf(cResult - asmResult) <= 1e-6f * fabsf(cResult)) // 1e-6 is used as the relative tolerance based from Squassabia (2020).
        printf("Correctness check: PASSED\n");
    else
        printf("Correctness check: FAILED\n");

    free(A);
    free(B);
}

int main() {
    int choice;

    while (1) {
        printf("==================================================\n");
        printf("Dot Product - choose vector size\n");
        printf("  [1] n = 2^20\n");
        printf("  [2] n = 2^24\n");
        printf("  [3] n = 2^28\n");
        printf("  [0] Exit\n");
        printf("Enter choice: ");

        if (scanf_s("%d", &choice) != 1) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {} 
            printf("Invalid input. Please enter 0-3.\n");
            continue;
        }

        switch (choice) {
        case 1: 
            run_test((size_t)1 << 20, 20); // << shift the 1 bit to left
            break;
        case 2: 
            run_test((size_t)1 << 24, 24); 
            break;
        case 3: 
            run_test((size_t)1 << 28, 28); 
            break;
        case 0:
            printf("Exiting.\n");
            return 0;
        default:
            printf("Invalid choice. Please enter 0-3.\n");
        }
    }
}
