#include <stdio.h>
int main() 
{
    int n;
    scanf("%d",&n);
    int a = 0;
    int cnt = 0;
    int cnt1=2;
    int cnt_res = 0;
    int a1;
    for (int i = 0;i < n;i++)
    {
        scanf("%d",&a);
        a1 = a;
        while (a1 > 0) //считает исходное кол-во "9"
        {
            if (a1 % 10 == 9) cnt +=1;
            a1 = a1 / 10;
        }
        a = a-1;
        while (a > 0) // считает новые девятки включая исходные
        {
            if (a % 10 == 9) cnt1 +=1;
            a = a / 10;
        }
        cnt_res += cnt1 - cnt; // находим разницу между ними
        cnt1 = 2;
        cnt = 0;
    }
    printf("%d",cnt_res);
    return 0;
}