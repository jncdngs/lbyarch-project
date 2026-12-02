#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <windows.h>

// external c and x86-64 kernels
extern void dot_c(double* sdot, double A[], double B[], size_t n);
extern void dot_asm(double* sdot, double A[], double B[], size_t n);

int main() {
	const int NUM_RUNS = 20;
	const int EXPONENTS[] = { 20, 24, 30 };
	const size_t VEC_SIZES[] = { (size_t)1 << 20, (size_t)1 << 24, (size_t)1 << 30 };

	int num_sizes = sizeof(VEC_SIZES) / sizeof(VEC_SIZES[0]);
	LARGE_INTEGER freq, start, end;
	QueryPerformanceFrequency(&freq); // timer frequency

	#ifdef _DEBUG
		printf("Debug Build (%d runs per size)\n", NUM_RUNS);
	#else
		printf("Release Build (%d runs per size)\n", NUM_RUNS);
	#endif

	printf("===============================================\n");

	for (int i = 0; i < num_sizes; i++) {
		size_t n = VEC_SIZES[i];
		int exp = EXPONENTS[i];

		double* A = malloc(n * sizeof *A);
		double* B = malloc(n * sizeof *B);

		srand((unsigned int)time(NULL));
		for(size_t j = 0; j < n; j++) {
			A[j] = 10 * (double)rand() / RAND_MAX;
			B[j] = 10 * (double)rand() / RAND_MAX;
		}

		double result_c = 0.0;
		double result_asm = 0.0;
		double c_time = 0.0;
		double asm_time = 0.0;

		// time c kernel
		for (int k = 0; k < NUM_RUNS; k++) {
			QueryPerformanceCounter(&start);
			dot_c(&result_c, A, B, n);
			QueryPerformanceCounter(&end);
			c_time += (double)(end.QuadPart - start.QuadPart) * 1000.0 / freq.QuadPart;
		}
		
		// time x86-64 kernel
		for (int k = 0; k < NUM_RUNS; k++) {
			QueryPerformanceCounter(&start);
			dot_asm(&result_asm, A, B, n);
			QueryPerformanceCounter(&end);
			asm_time += (double)(end.QuadPart - start.QuadPart) * 1000.0 / freq.QuadPart;
		}

		printf("n = 2^%d\n", exp);
		printf("C:       %.6f (%.3fms avg)\n", result_c, c_time / NUM_RUNS);
		printf("x86-x64: %.6f (%.3fms avg)\n", result_asm, asm_time / NUM_RUNS);

		// compare outputs
		double diff = fabs(result_c - result_asm);

		if (diff > 0.0)
			printf("Output is incorrect!\n");
		else
			printf("Output is correct\n");

		printf("Average execution time diff: %.3fms\n", fabs(c_time / NUM_RUNS - asm_time / NUM_RUNS));
		printf("===============================================\n");

		free(A);
		free(B);
	}

	return 0;
}
