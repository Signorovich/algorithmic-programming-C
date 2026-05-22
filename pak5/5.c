#include <stdio.h>

typedef struct LongNum_s {
    int len;        
    int arr[500]; 
} LongNum;

LongNum long_num(int n) {
    LongNum num;
    num.len = 0;
    
    for (int i = 0; i < 500; i++) {
        num.arr[i] = 0;
    }
    
    
    if (n == 0) {
        num.arr[0] = 0;// Если число 0
        num.len = 1;
        return num;
    }
    
    //переворот числа
    int i = 0;
    while (n > 0) {
        num.arr[i] = n % 10;  
        n = n / 10;         
        i++;
    }
    num.len = i;
    
    return num;
}


LongNum sum(LongNum a, LongNum b) {// Сложение двух длинных чисел
    LongNum result = long_num(0);
    int perenos = 0;  // перенос если число больше 9
    
    // Складываем цифры пока есть что складывать
    int max_len = (a.len > b.len) ? a.len : b.len; // берем больший len
    
    for (int i = 0; i < max_len || perenos > 0; i++) {
        int sum = a.arr[i] + b.arr[i] + perenos;
        result.arr[i] = sum % 10;  //записываем последнюю цифру
        perenos = sum / 10;         // запоминаем перенос
        result.len = i + 1;
    }
    
    return result;
}

// Печать длинного числа
void print_long_num(LongNum num) {
    // Печатаем цифры от старших к младшим
    for (int i = num.len - 1; i >= 0; i--) {
        printf("%d", num.arr[i]);
    }
    printf("\n");
}

int main() {
    int n;
    scanf("%d", &n);
    
    // Первые два числа Фибоначчи равны 1
    if (n == 1) {
        printf("%d",1);
        return 0;
    }
    if (n == 2) {
        printf("%d",1);
        return 0;
    }
    
    LongNum prev1 = long_num(1);  // F(1)
    LongNum prev2 = long_num(1);  // F(2)
    LongNum current;
    
    for (int i = 3; i <= n; i++) {
        current = sum(prev1, prev2);  // F(n) = F(n-1) + F(n-2)
        prev1 = prev2;    // сдвигаем числа
        prev2 = current;
    }
    
    for (int i = current.len - 1; i >= 0; i--) {
        printf("%d", current.arr[i]);
    }
    printf("\n");
    
    return 0;
}