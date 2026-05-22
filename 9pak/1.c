#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// создадим структуру для элемента: ключ, строка и исходный номер
struct element {
    int key;
    char value[10];
    int original_pos; // запомнить, где стоял изначально
};

// функция сравнения для qsort, сначала по ключу, потом по позиции
int compare(const void* p1, const void* p2) {
    struct element* a = (struct element*)p1;
    struct element* b = (struct element*)p2;

    // если ключи разные,сортируем по ключу
    if (a->key < b->key) {
        return -1;
    }
    if (a->key > b->key) {
        return 1;
    }
    // если ключи одинаковые,сортируем по исходной позиции (чтобы не "прыгали" одинаковые элементы)
    if (a->original_pos < b->original_pos) {
        return -1;
    }
    if (a->original_pos > b->original_pos) {
        return 1;
    }
    return 0;
}

int main() {
    FILE* fin = fopen("input.txt", "r");
    FILE* fout = fopen("output.txt", "w");

    if (fin == NULL || fout == NULL) {
        return 1;
    }

    int n;
    fscanf(fin, "%d", &n);

    // выделим массив структур под все элементы
    struct element* data = (struct element*)malloc(n * sizeof(struct element));

    // считаем данные
    for (int i = 0; i < n; i++) {
        fscanf(fin, "%d", &data[i].key);
        fscanf(fin, "%s", data[i].value);
        data[i].original_pos = i; // запоминаем порядок
    }

    // сортируем
    qsort(data, n, sizeof(struct element), compare);

    for (int i = 0; i < n; i++) {
        fprintf(fout, "%d %s\n", data[i].key, data[i].value);
    }

    free(data);
    fclose(fin);
    fclose(fout);

    
    return 0;
}