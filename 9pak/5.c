#include <stdio.h>
#include <stdlib.h>

void swap(int *a, int *b) {
    int t = *a; *a = *b; *b = t;
}

// Разделение массива относительно опорного элемента (последний в диапазоне)
// Все элементы <= pivot перемещаются влево, остальные вправо
// Возвращает индекс опорного элемента после разделения
int partition(int a[], int l, int r) {
    int pivot = a[r];          // Опорный элемент
    int i = l - 1;             // Индекс меньшей части
    for (int j = l; j < r; j++) {
        if (a[j] <= pivot) {   // Если текущий элемент меньше pivot
            swap(&a[++i], &a[j]); // Перемещаем его в меньшую часть
        }
    }
    swap(&a[++i], &a[r]);      // Ставим pivot на правильное место
    return i;                  
}

// Рекурсивная быстрая сортировка
void qsort_manual(int a[], int l, int r) {
    if (l < r) {               
        int mid = partition(a, l, r); // Разделяем и получаем позицию pivot
        qsort_manual(a, l, mid - 1);  // Сортируем левую часть
        qsort_manual(a, mid + 1, r);  // Сортируем правую часть
    }
}

int main() {
    FILE *in = fopen("input.txt", "rb");
    FILE *out = fopen("output.txt", "wb");

    int n;
    fread(&n, sizeof(int), 1, in);

    if (n <= 0) {
        fclose(in); fclose(out);
        return 0;
    }

    int *a = malloc(n * sizeof(int));
    fread(a, sizeof(int), n, in);

    qsort_manual(a, 0, n - 1);

    fwrite(a, sizeof(int), n, out);

    free(a);
    fclose(in); fclose(out);
    return 0;
}