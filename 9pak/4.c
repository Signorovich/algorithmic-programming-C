#include <stdio.h>
#include <stdlib.h>

// функция сравнения для qsort
int sravn(const void* a, const void* b) {
    long long ch1 = *(long long*)a;
    long long ch2 = *(long long*)b;
    if (ch1 < ch2) return -1;
    if (ch1 > ch2) return 1;
    return 0;
}

int main() {
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);

    int kolvo; // количество чисел
    scanf("%d", &kolvo);

    if (kolvo <= 0) {
        printf("0");
        return 0;
    }

    long long* mas = (long long*)malloc(kolvo * sizeof(long long));

    // считываем все числа
    for (int i = 0; i < kolvo; i++) {
        scanf("%lld", &mas[i]);
    }

    // сортируем по возрастанию
    qsort(mas, kolvo, sizeof(long long), sravn);

    // теперь считаем взвешенную сумму:
    // после сортировки: a0, a1, ..., a_{n-1}
    // a0 умножается на (n-1), a1 на (n-2), ..., a{n-2} на 1, a{n-1} на 0
    // поэтому цикл до kolvo-1
    long long otvet = 0;
    for (int i = 0; i < kolvo - 1; i++) {
        otvet += mas[i] * (kolvo - 1 - i);
    }

    

    printf("%lld", otvet);

    
    free(mas);

    

    return 0;
}