#include <stdio.h>

#define MOD 1000000007
#define MAXN 305

int n, k, P;
int a[MAXN][MAXN];  // расширенная матрица
int x[MAXN];        // решение

// Быстрое возведение в степень по модулю
long long pow_mod(long long base, int exp, int mod) {
    long long result = 1;
    base %= mod;
    while (exp > 0) {
        if (exp & 1) 
            result = (result * base) % mod;
        base = (base * base) % mod;
        exp >>= 1;
    }
    return result;
}

// теорема Ферма
int mod_inv(int a, int p) {
    return pow_mod(a, p - 2, p);
}

// Возвращает 0 если нет решений, 1 если единственное решение, 
// иначе количество решений 
int gauss() {
    int row = 0;
    
    for (int col = 0; col < n && row < k; col++) {
        // Ищем ненулевой элемент (ведущий)
        int pivot = -1;
        for (int i = row; i < k; i++) {
            if (a[i][col] != 0) {
                pivot = i;
                break;
            }
        }
        
        if (pivot == -1) continue;  // свободная переменная
        
        // Меняем строки местами
        if (pivot != row) {
            for (int j = 0; j <= n; j++) {
                int temp = a[row][j];
                a[row][j] = a[pivot][j];
                a[pivot][j] = temp;
            }
        }
        
        // Делим строку на ведущий элемент
        int inv = mod_inv(a[row][col], P);
        for (int j = col; j <= n; j++) {
            a[row][j] = (int)((1LL * a[row][j] * inv) % P);
        }
        
        // Обнуляем столбец в других строках
        for (int i = 0; i < k; i++) {
            if (i != row && a[i][col] != 0) {
                int factor = a[i][col];
                for (int j = col; j <= n; j++) {
                    a[i][j] = (int)((a[i][j] - 1LL * factor * a[row][j] % P + P) % P);
                }
            }
        }
        
        row++;
    }
    
    // Проверяем на несовместность
    for (int i = row; i < k; i++) {
        if (a[i][n] != 0) 
            return 0;  // нет решений
    }
    
    // Если ранг меньше n, есть свободные переменные
    if (row < n) {
        int free_vars = n - row;
        return (int)pow_mod(P, free_vars, MOD);
    }
    
    // Единственное решение
    for (int i = 0; i < n; i++) {
        x[i] = a[i][n];
    }
    return 1;
}

int main() {
    scanf("%d %d %d", &n, &k, &P);
    
    for (int i = 0; i < k; i++) {
        for (int j = 0; j <= n; j++) {
            scanf("%d", &a[i][j]);
        }
    }
    
    int result = gauss();
    
    if (result == 1) {
        printf("1\n");
        for (int i = 0; i < n; i++) {
            printf("%d\n", x[i]); 
        }
    } else {
        printf("%d\n", result);
    }
    
    return 0;
}