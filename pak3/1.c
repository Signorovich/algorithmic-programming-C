#include <stdio.h>
int main()
{
    int arr[100];
    char ch;
    int n,cnt = 0,count = 0, num = 0;
    scanf("%d",&n);
    for (int i = 0; i <n;i++)
    {
        scanf("%d",&arr[i]);
    }
    
    for (int i = 0;i < n;i++)
    {
        cnt = 0;
        for (int j = i+1; j < n;j++)
        {
            if (arr[i] > arr[j]) cnt++;
            //каждый i-тый элемент проходится по всем числам справа
        }
        printf("%d ",cnt);
    }
   return 0;
}
