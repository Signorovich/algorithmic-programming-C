#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Узел для хранения записи об актере 
typedef struct BioNode {
    char name[31];        // Имя актера
    int birthYear;        // Год рождения
    char country[11];     // Страна 
    struct BioNode *next; // Указатель на следующий узел в цепочке (для коллизий)
} BioNode;

// Структура для хранения записи актер-фильм
typedef struct {
    char actorName[31];   // Имя актера
    char movieName[21];   // Название фильма
} ActorInMovie;

// Хеш-функция, преобразует строку в число от 0 до 100001. для коллизий используем метод цепочек(в место где должны быть данные, мы пишем адрес, где хранятся данные)
unsigned int hash(const char *str) {
    unsigned int h = 0;
    while (*str) {
        h = h * 31 + (*str++); // Умножаем на простое число и добавляем ASCII-код символа
    }
    return h % 100001; // Делим по модулю на простое число (размер таблицы)
}

// Добавляет запись об актере в хеш-таблицу
void insertBio(BioNode **table, const char *name, int year, const char *country) {
    unsigned int index = hash(name); // Вычисляем индекс в таблице
    BioNode *node = malloc(sizeof(BioNode));
    strcpy(node->name, name);
    node->birthYear = year;
    strcpy(node->country, country);
    node->next = table[index]; // Вставляем в начало цепочки
    table[index] = node;
}

// Находит все записи об актере по имени 
BioNode* findBio(BioNode **table, const char *name) {
    unsigned int index = hash(name);
    return table[index]; // Возвращаем первый узел в цепочке для этого индекса
}

int main() {
    FILE *input = fopen("input.txt", "r");
    FILE *output = fopen("output.txt", "w");

    // Создаем хеш-таблицу
    BioNode **bioTable = calloc(100001, sizeof(BioNode*));

    int n, m;
    fscanf(input, "%d\n", &n); // Читаем количество записей в первой таблице

    // Читаем таблицу с биографиями актеров и добавляем в хеш-таблицу
    for (int i = 0; i < n; i++) {
        char name[31];
        int year;
        char country[11];
        
        fscanf(input, "\"%30[^\"]\" %d \"%10[^\"]\"\n", name, &year, country);
        insertBio(bioTable, name, year, country);
    }

    fscanf(input, "%d\n", &m); // Читаем количество записей во второй таблице

    // Читаем таблицу актер-фильм в обычный массив
    ActorInMovie *movies = malloc(m * sizeof(ActorInMovie));
    for (int i = 0; i < m; i++) {
        
        fscanf(input, "\"%30[^\"]\" \"%20[^\"]\"\n", movies[i].actorName, movies[i].movieName);
    }

    // Выполняем INNER JOIN с использованием хеш-таблицы
    for (int i = 0; i < m; i++) {
        const char *actorName = movies[i].actorName; // Имя актера из второй таблицы
        BioNode *node = findBio(bioTable, actorName); // Находим соответствующую цепочку
        
        // Проходим по всей цепочке
        while (node != NULL) {
            // Проверяем точное совпадение имен если коллизия
            if (strcmp(node->name, actorName) == 0) {
                
                fprintf(output, "\"%s\" %d \"%s\" \"%s\" \"%s\"\n",
                        node->name,
                        node->birthYear,
                        node->country,
                        movies[i].actorName,
                        movies[i].movieName);
            }
            node = node->next; // Переходим к следующему узлу в цепочке
        }
    }

    for (int i = 0; i < 100002; i++) {
        BioNode *node = bioTable[i];
        while (node != NULL) {
            BioNode *temp = node;
            node = node->next;
            free(temp);
        }
    }
    free(bioTable); 
    free(movies);   

    fclose(input);
    fclose(output);
    return 0;
}