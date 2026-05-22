#include <stdio.h>


long long paw(long long a, long long b, long long m) {
    long long res = 1;
    a %= m;  // берем a по модулю
    
    while (b >0) 
    {
        if (b % 2 == 1)
        {
            res = (res * a) % m;
        }
        a = (a * a) % m;
        b/=2;
    }
    return res;
}

int main() {
    long long t, m;
    scanf("%lld %lld", &t, &m);
    
    for (long long i = 0; i < t; i++) 
    {
        long long a;
        scanf("%lld", &a);
        
        //если a^(m-1)==1
        if (paw(a, m-1, m) == 1) {
            // b = ...
            long long res = paw(a, m-2, m);
            printf("%lld\n", res);
        } else {
            printf("-1\n");
        }
    }
    
    return 0;
}