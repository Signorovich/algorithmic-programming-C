#include <stdio.h>

int main() {   
    int n;
    scanf("%d", &n);
    double x;
    double arr[n];
    for (int i = 0; i < n; i++) {
        scanf("%lf", &x);
        
       
        int negative = 0;
         // если x < 0, то мы делаем его положительным
        // и в конце программы переворачиваем результат 
        if (x < 0) {
            negative = 1;
            x = -x;
        }
        
        double res = 1.0;
        double term = 1.0;
        
        // Рекуррентное соотношение для экспоненты
        for(int j = 1; j <= 200; j++) {
            term *= x / j;
            res += term;
        }
        
        if (negative) res = 1.0 / res;//переворот если x < 0
        
        arr[i] = res;
    }
    for (int i = 0; i < n; i++) printf("%0.15g\n",arr[i]);
    return 0;
}