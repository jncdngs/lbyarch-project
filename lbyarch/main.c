#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

extern void dot_c(double* sdot, double A[], double B[], size_t n);
extern void dot_asm(double* sdot, double A[], double B[], size_t n);

int main() {
	const size_t n = (size_t)1 << 20;
	double* A = malloc(n * sizeof *A);
	double* B = malloc(n * sizeof *B);

	srand(1);
	for (size_t i = 0; i < n; i++) {
		A[i] = 10 * (double)rand() / RAND_MAX;
		B[i] = 10 * (double)rand() / RAND_MAX;
	}

	double result_c;
	double result_asm;

	dot_c(&result_c, A, B, n);
	dot_asm(&result_asm, A, B, n);

	printf("C:       %g\n", result_c);
	printf("x86-x64: %g\n", result_asm);

	free(A);
	free(B);

	return 0;
}
