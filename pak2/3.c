#include <stdio.h>
int main()
{
    int a;
    scanf("%d",&a);
    double n;
    double sum1,sum2,sum3 = 0;
    for (int i = 0;i < a; i++)
    {
        scanf("%lf",&n);
        if (n < 0) sum1 += 1;
        else if (n > 0) sum2 += 1;
        else sum3 += 1;
    }
    printf("%0.5lf %0.5lf %0.5lf",sum1/a,sum3/a,sum2/a);
    return 0;
}