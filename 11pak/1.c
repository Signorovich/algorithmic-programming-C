#include <stdio.h>
#include <stdlib.h>
#include <math.h> // Для функции abs()

// Размер хеш-таблицы
const int HASH_TABLE_SIZE = 100003; 

// Структура узла для связного списка 
struct node {
    int key;            // Хранимое число
    struct node *next;  
};

// Хеш-таблица: массив указателей на начало списков
struct node *hash_table[100003];

// Хеш-функция
int hash_function(int key) {
    return abs(key) % HASH_TABLE_SIZE;
}

// Проверка, есть ли число в хеш-таблице. если 1, то есть. 0 значит нет
int is_present(int key) {
    struct node *current = hash_table[hash_function(key)];
    while (current != NULL) {
        if (current->key == key) {
            return 1; 
        }
        current = current->next;
    }
    return 0;
}

// Добавление числа в хеш-таблицу
void insert(int key) {
    int index = hash_function(key);
    struct node *new_node = (struct node *)malloc(sizeof(struct node));
    if (new_node == NULL) exit(EXIT_FAILURE); 
    
    new_node->key = key;
    // Добавление в начало списка
    new_node->next = hash_table[index];
    hash_table[index] = new_node;
}

// Очистка памяти хеш-таблицы 
void cleanup_hash_table() {
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        struct node *current = hash_table[i];
        while (current != NULL) {
            struct node *to_delete = current;
            current = current->next;
            free(to_delete);
        }
    }
}

int main() {
    int n, current_number;
    
    
    FILE *input_file = fopen("input.txt", "rb");
    FILE *output_file = fopen("output.txt", "wb");
    
    if (input_file == NULL || output_file == NULL) {
        return 1;
    }
    
    // Чтение n
    if (fread(&n, sizeof(int), 1, input_file) != 1) return 1;
    
    // Массив для хранения уникальных элементов
    int *unique_array = (int *)malloc(n * sizeof(int));
    if (unique_array == NULL) return 1;
    
    int count_unique = 0; // Счетчик уникальных элементов
    
    // Главный цикл обработки n чисел
    for (int i = 0; i < n; i++) {
        if (fread(&current_number, sizeof(int), 1, input_file) != 1) break;
        
        // Если число не встречалось ранее
        if (!is_present(current_number)) {
            // Сохраняем
            unique_array[count_unique++] = current_number;
            // Помечаем как встреченное
            insert(current_number);
        }
        // Иначе пропускаем дубликат
    }
    
    
    // Вывод k, количества уникальных чисел
    fwrite(&count_unique, sizeof(int), 1, output_file);
    
    // Вывод k уникальных чисел в сохраненном порядке
    fwrite(unique_array, sizeof(int), count_unique, output_file);
    
    // Закрываем файлы
    fclose(input_file);
    fclose(output_file);
    
    cleanup_hash_table();
    free(unique_array);
    
    return 0;
}
/*Хеш-таблица в языке программирования C — это структура данных, которая сопоставляет ключи с значениями. 

В основе хэш-таблицы лежит массив, в котором хранятся пары «ключ-значение». 

Ключ — уникальный идентификатор элемента, который передаётся в хэш-функцию. 

Значение — информация, привязанная к ключу (например, число, строка или объект). 

Хэш-функция преобразует ключ в индекс массива, по которому будет храниться значение. Если нужно найти значение по ключу, хэш-функция снова вычислит индекс и возвратит нужные данные. 
*/