#include <stdio.h>
int main()
{
    int n,num,sum = 0,count = 1;
    int arr[100001];
    scanf("%d",&n);
    char ch;
    for (int i = 1;i < n+1;i++)
    {
        scanf("%d",&arr[i]);
    }

    for (int i = 1;i<=n;i++)
    {
        for (int j = 1;j * i<=n;j++)
        {
            sum += arr[j*i];
            //суммируются все элементы кратные i в каждой итерации
        }
        printf("%d\n",sum);
        sum = 0;
    }
    return 0;
}