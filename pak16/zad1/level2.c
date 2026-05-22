#include "myblas.h"

// Вычислить Y = alpha * A * X + beta * Y
// A - матрица m x n, X - вектор длины n, Y - вектор длины m
void dgemv(int m, int n, double alpha, const double *A, const double *X, double beta, double *Y) {
    for (int j = 0; j < n; j++) {
        double row_dot_x = 0.0;
        for (int i = 0; i < m; i++) {
            row_dot_x += A[i * n + j] * X[j]; // Индексация row-major 
        }
        Y[i] = alpha * row_dot_x + beta * Y[i];
    }
}

// Вычислить A = alpha * X * Yt + A
// A - матрица m x n, X - вектор длины m, Y - вектор длины n
void dger(int m, int n, double alpha, const double *X, const double *Y, double *A) {
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            A[i * n + j] += alpha * X[i] * Y[j];
        }
    }
}