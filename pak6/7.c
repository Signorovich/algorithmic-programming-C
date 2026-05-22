#include <stdio.h>
#include <stdlib.h>

typedef unsigned long long ull;

int main() {
    int n;
    scanf("%d", &n);
    
    // Читаем все маски
    ull *masks = (ull*)malloc(n * sizeof(ull));
    for (int i = 0; i < n; i++) {
        scanf("%llx", &masks[i]);
    }
    
    long long count = 0;
    
    // Простой перебор всех пар
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            // Проверяем, есть ли общие единичные биты
            if ((masks[i] & masks[j]) == 0) {
                count++;
            }
        }
    }
    
    printf("%lld\n", count);
    
    
    return 0;
}