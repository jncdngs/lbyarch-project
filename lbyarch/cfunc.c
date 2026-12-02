#include <stddef.h>

void dot_c(double* sdot, double A[], double B[], size_t n) {
	double dp = 0.0;

	for(size_t i = 0; i < n; i++)
		dp += A[i] * B[i];

	*sdot = dp;
}
