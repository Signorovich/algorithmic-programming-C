#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Структура для хранения записи
typedef struct {
    int key;
    char value[8];  // максимум 7 символов + '\0'
} Record;

// Структура для массива переменного размера
typedef struct {
    Record* data;     // указатель на данные
    int size;         // текущее количество элементов
    int capacity;     // текущая вместимость
} DynamicArray;

// Инициализация динамического массива
void init_array(DynamicArray* arr) {
    arr->data = NULL;
    arr->size = 0;
    arr->capacity = 0;
}

// Добавление элемента в динамический массив
void push_back(DynamicArray* arr, Record record) {
    // Если места нет, увеличиваем вместимость
    if (arr->size >= arr->capacity) {
        int new_capacity = (arr->capacity == 0) ? 1 : arr->capacity * 2;
        Record* new_data = realloc(arr->data, new_capacity * sizeof(Record));
        arr->data = new_data;
        arr->capacity = new_capacity;
    }
    // Добавляем элемент
    arr->data[arr->size++] = record;
}

int main() {
    int N;
    scanf("%d", &N);
    
    // Создаем 1000001 массивов
    DynamicArray* arrays = malloc(1000001 * sizeof(DynamicArray));
    
    // Инициализируем все массивы
    for (int i = 0; i <= 1000000; i++) {
        init_array(&arrays[i]);
    }
    
    // Читаем и распределяем записи по массивам
    for (int i = 0; i < N; i++) {
        Record record;
        scanf("%d %7s", &record.key, record.value);
        push_back(&arrays[record.key], record);
    }
    
    // Выводим записи в отсортированном порядке
    for (int key = 0; key <= 1000000; key++) {
        DynamicArray* arr = &arrays[key];
        for (int i = 0; i < arr->size; i++) {
            printf("%d %s\n", arr->data[i].key, arr->data[i].value);
        }
    }
    
    for (int i = 0; i <= 1000000; i++) {
        free(arrays[i].data);
    }
    free(arrays);
    
    return 0;
}
/*
Алгоритм работы:

Создаем 1,000,001 динамических массивов - по одному для каждого возможного ключа от 0 до 10^6

Читаем записи и складываем каждую в соответствующий массив по ключу

Выводим результат - проходим по всем массивам от 0 до 10^6 и печатаем их содержимое

Преимущества подхода:

Автоматическая сортировка по ключу (просто перебираем массивы по порядку)

Сохранение исходного порядка для одинаковых ключей (динамические массивы сохраняют порядок добавления)

Эффективное использование памяти (расширяем массивы только при необходимости)*/