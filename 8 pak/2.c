#include <stdio.h>
#include <stdlib.h>
int main()
{
    int n;
    scanf("%d",&n);
    int *arr = malloc(n * sizeof(int));
    for (int i = 0;i<n;i++) scanf("%d",&arr[i]);
    int q,Q,a = 0;
    scanf("%d",&Q);
    int *otv = malloc(Q * sizeof(int));
    for (int i = 0;i < Q;i++)
    {
        
        scanf("%d",&q);
        q = q + a;
        for (int j = 0;j<n;j++)
        {   //если запрос + пред.ответ равен числу в массиве и след. число массива не равно, то сохраняем
            if(arr[j] == q && arr[j] != arr[j+1]) 
            {
                a = j;//записываем индекс в ответ
                break;
            }
            else a = -1;
        }
        otv[i] = a;

    }
    for(int i = 0;i<Q;i++) printf("%d\n",otv[i]);
    return 0; 

}