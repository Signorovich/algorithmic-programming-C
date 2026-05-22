#include <stdio.h>

#define MAXN 1000001
#define MOD 1000000007LL

long long fact[MAXN];

// Функция быстрого возведения в степень (a^b % MOD)
long long power(long long a, long long b) {
    long long res = 1;
    a %= MOD;
    while (b > 0) {
        if (b % 2 == 1) res = (res * a) % MOD;
        a = (a * a) % MOD;
        b /= 2;
    }
    return res;
}

// Функция нахождения модульной инверсии через Малую теорему Ферма
long long modInverse(long long n) {
    return power(n, MOD - 2);
}

// Основная логика вычисления C(n, k)
long long nCr(int n, int k) {
    if (k < 0 || k > n) return 0;
    
    // Формула: n! / (k! * (n-k)!)
    long long num = fact[n];
    long long den = (fact[k] * fact[n - k]) % MOD;
    
    return (num * modInverse(den)) % MOD;
}

int main() {
    //предподсчет факториалов
    fact[0] = 1;
    for (int i = 1; i < MAXN; i++) {
        fact[i] = (fact[i - 1] * i) % MOD;
    }

    int t;
    if (scanf("%d", &t) != 1) return 0;

    while (t--) {
        int n, k;
        scanf("%d %d", &n, &k);
        printf("%lld\n", nCr(n, k));
    }

    return 0;
}