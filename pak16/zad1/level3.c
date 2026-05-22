#include "myblas.h"

// Вычислить C = alpha * A * B + beta * C
// A(m x k), B(k x n), C(m x n)
void dgemm(int m, int n, int k, double alpha, const double *A, const double *B, double beta, double *C) {
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            double sum = 0.0;
            for (int l = 0; l < k; l++) {
                // A[i][l] * B[l][j]
                sum += A[i * k + l] * B[l * n + j];
            }
            C[i * n + j] = alpha * sum + beta * C[i * n + j];
        }
    }
}