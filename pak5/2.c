#include <stdio.h>

int main()
{
    int n;
    scanf("%d", &n);
    double arr[n];
    
    for (int j = 0; j < n; j++)
    {
        double x;
        scanf("%lf", &x);
        
        double res = x, term = x;
        
        for (int i = 1; i < 100; i++)
        {
            term = term * (-x*x) / ((2.0*i) * (2.0*i + 1.0));
            res += term;
        }
        arr[j] = res;
    }
    
    for(int i = 0; i < n; i++){
        printf("%0.15lf\n", arr[i]);
    }

    return 0;
}