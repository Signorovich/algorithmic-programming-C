#include <stdio.h>
#include <stdlib.h>
int main()
{
    
    int m,t,n,k,max_n=2000;
    scanf("%d %d",&m,&t);

    //выделяем память для массива
    long long int **C = (long long int**)malloc((max_n+1) * sizeof(long long int*));

    for (int i =0;i<=max_n;i++)//выделяем память для каждой строки
        C[i] = (long long int*)malloc((max_n + 1) * sizeof(long long int));

    

    for(int n = 0;n<=max_n;n++)
    {   
        C[n][0]=1;
        C[n][n]=1;
        for (int k = 1; k < n; k++)
            C[n][k] = (C[n-1][k-1] + C[n-1][k]) % m;
    }

    
    for(int i=0;i<t;i++)
    {
        scanf("%d %d",&n,&k);
        if (k < 0 || k > n)
            printf("0\n");
        else
            printf("%d\n",C[n][k]);
    }
}