#include <stdio.h>
#include <stdlib.h>

int compare_int(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);
    //фунцкия которая возвращает число >0,<0 или =0
}

int main() {
    int n1,n2,cnt = 0;

    scanf("%d",&n1);
    int arr1[n1];
    for (int i = 0;i<n1;i++) scanf("%d",&arr1[i]);
    
    scanf("%d",&n2);
    int arr2[n2];
    for (int i = 0;i<n2;i++) scanf("%d",&arr2[i]);

    int arr3[100000];
    
    for (int i = 0;i<n1;i++){
        int found = 0; 
        for (int j = 0;j<n2;j++)
        {
            if (arr1[i] == arr2[j]) found = 1;
        }
        if (found == 0) {arr3[cnt++] = arr1[i];}
    }
    int cnt1 = cnt;
    qsort(arr3, cnt, sizeof(int), compare_int);
    //если число <0, то меняет два числа местами, иначе оставляет
    for (int i = 0; i < cnt-1;i++) if(arr3[i] == arr3[i+1]) cnt1 -= 1;
    printf("%d\n",cnt1);
    for (int i = 0; i < cnt; i++) if(arr3[i] ==arr3[i+1]) continue;
    //если дубль, то скип
    else printf("%d ", arr3[i]);
    return 0;
}