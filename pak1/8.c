#include <stdio.h>
int main()
{
    int h,m,s,k,s1,m1;
    scanf("%d %d %d %d",&h,&m,&s,&k);
    if (s + k > 59)
    {
        s1 = (s+k) / 60;
        s = (s+k) % 60;


        m1 = (m +s1)/ 60;
        m = (m + s1)%60;
        

        h = (h + m1)%24;

    }
    else s +=k;

    printf("%d %d %d",h,m,s);
    return 0;
}