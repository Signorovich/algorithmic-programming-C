#include <stdio.h>

int main()
{
    int n, r1 = 0, l1 = 0;
    int sum = 0, res;
    scanf("%d", &n);
    int arr[n];
    
    for (int i = 0; i < n; i++) scanf("%d", &arr[i]);
        
    
    res = arr[0];
    l1 = 0;
    r1 = 0;
    
    for (int i = 0; i < n; i++) 
    {
        sum = 0; 
        for (int j = i; j < n; j++) // перебор последовательности от i до arr[j]
                                    // следующая итерация будет от i+1 до arr[j]
        {
            sum += arr[j];
            
            if (sum > res) 
            {
                res = sum;
                l1 = i;
                r1 = j;
            }
        }
    }
    
    printf("%d %d %d\n", l1, r1, res);
    return 0;
}