#include <stdio.h>
void bubblesort(int arr[],int n)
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
int main ()
{
    int n1,n2;
    scanf("%d",&n1);
    int arr1[n1];
    int count = 0;
    for (int i = 0; i < n1;i++) scanf("%d",&arr1[i]);
    scanf("%d",&n2);
    int arr2[n2];
    int otv[100000];
    for (int i = 0; i < n2;i++) scanf("%d",&arr2[i]);
    for (int i = 0; i < n1;i++)
    {
        int found = 0;
        for (int j = 0; j < n2;j ++)
        {
            if(arr1[i] == arr2[j]) found = 1;
        }
        if (found == 0) otv[count++] = arr1[i];
        found =0;
    }
    bubblesort(otv,count);
    int res = count;
    for (int i = 0; i < count-1;i++) if (otv[i] == otv[i+1]) {res -= 1; continue;} 
    // если дубль, то отнимаем кол-во элементов в выводе
    printf("%d\n",res);
    for (int i = 0; i < count;i++) if (otv[i] == otv[i+1]) continue; 
    //если дубль, то скип
    else printf("%d ",otv[i]);
    return 0;
}