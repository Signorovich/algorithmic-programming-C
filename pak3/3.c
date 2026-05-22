#include <stdio.h>
void bubblesort(int arr[],int n)
//выводит максимальное число в конец массива с каждой итерацией
{
    for (int i = 0;i < n - 1; i ++)
    {
        for(int j = 0;j < n - 1 -i;j++)
        {
            if (arr[j] > arr[j+1])
            {
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}
int main()
{
    int n,cnt = 0;
    scanf("%d",&n);
    int arr[10000];
    for (int i = 0;i<n;i++) scanf("%d",&arr[i]);
    bubblesort(arr,n);
    int k = 0;

    
    for (int i = 0; i < n;i++)
    {
        cnt = 0;
        for (int j = 0;j < n;j++) if (arr[i] == arr[j]) cnt++;
        
        if (arr[i] == arr[i+1]) continue;
        //если дубли есть, то скипаем
        else printf("%d: %d\n",arr[i],cnt);
        
        
    }
    return 0;
}