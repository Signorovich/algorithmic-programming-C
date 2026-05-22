#include <stdio.h>
int main()
{
       int a,b,k;
       int cnt = 0;
       scanf("%d %d %d",&a,&b,&k);

       for (int i = a;i < b; i++)
       {
        for (int j = 1;j <= b;j++)
        {
            
            if(((b-i) / j) +1 == k) cnt+=1;
        }
       }
    printf("%d",cnt);
}