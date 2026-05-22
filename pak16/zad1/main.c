#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

// Ваша функция
void dger(int m, int n, double alpha, const double *X, const double *Y, double *A) {
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n/4; j+=4) {
            A[i * n + j] += alpha * X[i] * Y[j];
            A[i * n + j+1] += alpha * X[i] * Y[j+1];
            A[i * n + j+2] += alpha * X[i] * Y[j+2];
            A[i * n + j+3] += alpha * X[i] * Y[j+3];
        }
    }
}

int main() {
    int m = 1000;
    int n = 1000;
    double alpha = 0.5;

    // Выделение памяти
    double *X = (double *)malloc(m * sizeof(double));
    double *Y = (double *)malloc(n * sizeof(double));
    double *A = (double *)malloc(m * n * sizeof(double));

    if (X == NULL || Y == NULL || A == NULL) {
        fprintf(stderr, "Ошибка выделения памяти\n");
        return 1;
    }

    // Инициализация: X_i = 1.0, Y_j = 2.0, A_ij = 0.0
    for (int i = 0; i < m; i++) X[i] = 1.0;
    for (int j = 0; j < n; j++) Y[j] = 2.0;
    for (int i = 0; i < m * n; i++) A[i] = 0.0;

    // Замер времени внутри кода
    clock_t start = clock();
    
    dger(m, n, alpha, X, Y, A);
    
    clock_t end = clock();
    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;

    // Проверка результата
    // Ожидаемое значение: 0.0 + (0.5 * 1.0 * 2.0) = 1.0
    bool success = true;
    for (int i = 0; i < m * n; i++) {
        if (A[i] != 1.0) {
            printf("Ошибка в элементе %d: ожидалось 1.0, получено %.1f\n", i, A[i]);
            success = false;
            break;
        }
    }

    if (success) {
        printf("Тест пройден успешно!\n");
        printf("Время выполнения внутри программы: %f сек.\n", time_spent);
    }

    // Освобождение ресурсов
    free(X);
    free(Y);
    free(A);

    return 0;
}