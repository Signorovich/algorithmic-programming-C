#include <stdio.h>
#include <string.h>//для memcpy
#include <stdint.h>//для uint64_t
#include <stdlib.h>//для malloc
int main()
{
    int n;
    scanf("%d",&n);
    int p,q;
    uint64_t m;
    double x;
    double *res = (double*)malloc(n*sizeof(double));

    for (int i= 0;i<n;i++)
    {
        scanf("%d/%d xor %llx",&p,&q,&m);
        x = (double)p / (double)q;
        uint64_t bitX;
        memcpy(&bitX, &x,sizeof(double));//копирует double x в uint64_t bitX
        bitX ^= m;//xor или исключающее или
        
        memcpy(&res[i],&bitX,sizeof(double));//копирует из uint64_t в результат дабл
        
    }
    for(int i = 0;i<n;i++) printf("%0.15g\n",res[i]);
    
return 0;
}