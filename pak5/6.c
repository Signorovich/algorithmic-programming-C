#include <stdio.h>
int main()
{
    int n;
    int carry = 0;
    scanf("%d", &n);
    int sum;
    int arr[3000] = {1};
    int len = 1;
    
    for(int j = 1; j <= n; j++) {
        carry = 0; // Сбрасываем перенос для каждого нового умножения
        for (int i = 0; i < len; i++) {
            sum = arr[i] * j + carry;
            arr[i] = sum % 10;
            carry = sum / 10;
        }
        
        // Обрабатываем оставшийся перенос
        while(carry > 0) {
            arr[len] = carry % 10;
            carry = carry / 10;
            len++;
        }
    }

    for(int i = len - 1; i >= 0; i--) 
        printf("%d", arr[i]);
    
    return 0;
}