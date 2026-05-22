#include <stdio.h>
int main() {
    int a,nomer1,nomer2;
    int b;
    int max_ch = 10001;
    int min_ch = -10001;
    scanf("%d",&a);
    for (int i = 0;i < a;i++)
    {
        scanf("%d",&b);
        if (b < max_ch) 
        {
            max_ch = b;
            nomer1 = i+1;
        }
        if (b > min_ch) 
        {
            min_ch = b;
            nomer2 = i+1;
        }
    }
    printf("%d %d %d %d",max_ch,nomer1,min_ch,nomer2);
}