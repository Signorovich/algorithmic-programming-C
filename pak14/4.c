#include <stdio.h>

// Алгоритм Евклида
long long gcd(long long a, long long b) {
    while (b != 0) {
        a %= b;
        // Меняем числа местами
        long long temp = a;
        a = b;
        b = temp;
    }
    return a;
}

int main() {
    long long a, b;
    int t;
    scanf("%d", &t);

    while (t--) {
        scanf("%lld %lld", &a, &b);
        printf("%lld\n", gcd(a, b));
        
    }
    return 0;
}