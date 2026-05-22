#include <stdio.h>
#include <stdlib.h>

// функция для слияния двух отсортированных частей массива
void merge(int arr[], int left, int mid, int right) {
    // размеры левой и правой частей
    int len_left = mid - left + 1;
    int len_right = right - mid;

    // выделяем память под временные массивы
    int *L = (int*)malloc(len_left * sizeof(int));
    int *R = (int*)malloc(len_right * sizeof(int));

    // копируем данные в левую и правую части
    for (int i = 0; i < len_left; i++) {
        L[i] = arr[left + i];
    }
    for (int j = 0; j < len_right; j++) {
        R[j] = arr[mid + 1 + j];
    }

    // индексы:
    int i = 0;     // левый указатель
    int j = 0;     // правый указатель
    int k = left;  // главный указатель в основном массиве

    // сливаем: пока не закончились элементы в одной из частей
    while (i < len_left && j < len_right) {
        if (L[i] <= R[j]) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    // если что-то осталось в левой части, копируем
    while (i < len_left) {
        arr[k] = L[i];
        i++;
        k++;
    }

    // если что-то осталось в правой, тоже копируем
    while (j < len_right) {
        arr[k] = R[j];
        j++;
        k++;
    }

    // Освобождаем память
    free(L);
    free(R);
    
}

// рекурсивная сортировка слиянием
int mergeSort(int arr[], int left, int right) {
    // если границы нормальные (левая < правой)
    if (left < right) {
        // середина, так считают, чтобы не было переполнения (нашёл в интернете)
        int mid = left + (right - left) / 2;

        // сортируем левую половину
        mergeSort(arr, left, mid);
        // сортируем правую половину
        mergeSort(arr, mid + 1, right);

        merge(arr, left, mid, right);
    }
    return 0;
}

int main() {
    // перенаправляем ввод/вывод в файлы
    // rb/wb — потому что данные бинарные
    freopen("input.txt", "rb", stdin);
    freopen("output.txt", "wb", stdout);

    int N;
    // читаем количество чисел (1 int)
    int read_ok = fread(&N, sizeof(int), 1, stdin);
    if (read_ok != 1) {
        // если не прочиталось — возможно, файл пустой или битый
        // но в задаче сказано, что N есть, так что игнорируем (на всякий случай проверил)
        N = 0;
    }

    if (N <= 0) {
        return 0;
    }

    // выделяем память под массив
    int *arr = (int*)malloc(N * sizeof(int));

    fread(arr, sizeof(int), N, stdin);

    // сортируем
    mergeSort(arr, 0, N - 1);

    // записываем результат обратно
    fwrite(arr, sizeof(int), N, stdout);

    free(arr);


    return 0;
}