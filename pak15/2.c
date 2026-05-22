#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_ITER 1000
#define EPS 1e-10

// Прямой метод Гаусс с выбором главного элемента
void solve_gauss(int n, double **matrix, double *result) {
    double **a = (double **)malloc(n * sizeof(double *));
    for (int i = 0; i < n; i++) {
        a[i] = (double *)malloc((n + 1) * sizeof(double));
        for (int j = 0; j <= n; j++) a[i][j] = matrix[i][j];
    }

    for (int i = 0; i < n; i++) {
        int pivot = i;
        for (int j = i + 1; j < n; j++)
            if (fabs(a[j][i]) > fabs(a[pivot][i])) pivot = j;
        
        double *temp = a[i]; a[i] = a[pivot]; a[pivot] = temp;

        for (int j = i + 1; j < n; j++) {
            double factor = a[j][i] / a[i][i];
            for (int k = i; k <= n; k++) a[j][k] -= factor * a[i][k];
        }
    }

    for (int i = n - 1; i >= 0; i--) {
        double sum = 0;
        for (int j = i + 1; j < n; j++) sum += a[i][j] * result[j];
        result[i] = (a[i][n] - sum) / a[i][i];
    }

    for (int i = 0; i < n; i++) free(a[i]);
    free(a);
}

// Итерационный метод Якоби
void solve_jacobi(int n, double **a, double *x) {
    double *next_x = (double *)malloc(n * sizeof(double));
    for (int iter = 0; iter < MAX_ITER; iter++) {
        for (int i = 0; i < n; i++) {
            double sum = 0;
            for (int j = 0; j < n; j++) if (i != j) sum += a[i][j] * x[j];
            next_x[i] = (a[i][n] - sum) / a[i][i];
        }
        double error = 0;
        for (int i = 0; i < n; i++) error += fabs(next_x[i] - x[i]);
        for (int i = 0; i < n; i++) x[i] = next_x[i];
        if (error < EPS) break;
    }
    free(next_x);
}

// Функция проверки диагонального преобладания
int is_diagonally_dominant(int n, double **a) {
    for (int i = 0; i < n; i++) {
        double sum = 0;
        for (int j = 0; j < n; j++) if (i != j) sum += fabs(a[i][j]);
        if (fabs(a[i][i]) <= sum) return 0; // Метод Якоби может не сойтись
    }
    return 1;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    double **matrix = (double **)malloc(n * sizeof(double *));
    for (int i = 0; i < n; i++) {
        matrix[i] = (double *)malloc((n + 1) * sizeof(double));
        for (int j = 0; j <= n; j++) scanf("%lf", &matrix[i][j]);
    }

    double *res = (double *)calloc(n, sizeof(double));

    // Если есть диагональное преобладание, выбираем Якоби.
    // В противном случае Гаусс, так как он решит систему в любом случае
    if (is_diagonally_dominant(n, matrix)) {
        solve_jacobi(n, matrix, res);
    } else {
        solve_gauss(n, matrix, res);
    }

    for (int i = 0; i < n; i++) {
        printf("%.10f\n", res[i]);
    }

    for (int i = 0; i < n; i++) free(matrix[i]);
    free(matrix); free(res);
    return 0;
}