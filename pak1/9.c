#include <stdio.h>

long long zad9(long long n) {
    long long result1 = 0;
    
    for (long long i = 1; i * i <= n; i++) { // перебор i до кв.корня n
        for (long long j = i; i * j * j <= n; j++) { //перебор j от i  до кв.корня (n / i)
            long long k = n / (i * j); // находит максимальное k для i,j
            if (k < j) break;
            result1 += (k - j + 1); // складывает все правильные вариации сторон
        }
    }
    
    return result1;
}

int main() {
    long long int n;
    scanf("%lld", &n);
    printf("%lld", zad9(n));
    return 0;
}