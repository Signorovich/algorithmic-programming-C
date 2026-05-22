#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Структура для хранения записи из таблицы ActorBio
typedef struct {
    char name[31];   // имя актёра
    int birthYear;   // год рождения
    char country[11]; // страна 
} ActorBio;

// Структура для хранения записи из таблицы ActorInMovie
typedef struct {
    char actorName[31]; // имя актёра
    char movieName[21]; // название фильма
} ActorInMovie;

// Функция сравнения для сортировки ActorBio по имени
int cmpActor(const void *a, const void *b) {
    return strcmp(((ActorBio*)a)->name, ((ActorBio*)b)->name);
}

// Бинарный поиск первого вхождения имени в отсортированном массиве ActorBio
int findFirst(ActorBio *arr, int n, const char *name) {
    int left = 0, right = n - 1, result = -1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        int cmp = strcmp(arr[mid].name, name);
        if (cmp == 0) {
            result = mid;           // найдено совпадение
            right = mid - 1;        // продолжаем искать слева — первое вхождение
        } else if (cmp < 0) {
            left = mid + 1;         // искомое имя правее
        } else {
            right = mid - 1;        // искомое имя левее
        }
    }
    return result; // -1, если не найдено
}

int main() {
    FILE *fin = fopen("input.txt", "r");
    FILE *fout = fopen("output.txt", "w");

    int N, M;
    fscanf(fin, "%d\n", &N);

    // Чтение таблицы ActorBio
    ActorBio *bios = (ActorBio*)malloc(N * sizeof(ActorBio));
    for (int i = 0; i < N; ++i) {
        char name[31], country[11];
        int year;
        //"имя" год "страна"
        fscanf(fin, "\"%[^\"]\" %d \"%[^\"]\"\n", name, &year, country);
        strcpy(bios[i].name, name);
        bios[i].birthYear = year;
        strcpy(bios[i].country, country);
    }

    fscanf(fin, "%d\n", &M);
    
    // Чтение таблицы ActorInMovie
    ActorInMovie *movies = (ActorInMovie*)malloc(M * sizeof(ActorInMovie));
    for (int i = 0; i < M; ++i) {
        char actor[31], movie[21];
        // формат: "имя" "фильм"
        fscanf(fin, "\"%[^\"]\" \"%[^\"]\"\n", actor, movie);
        strcpy(movies[i].actorName, actor);
        strcpy(movies[i].movieName, movie);
    }

    //сортировка. сортируем биографии по имени для быстрого поиска
    qsort(bios, N, sizeof(ActorBio), cmpActor);

    //соединение (inner join) с использованием бинарного поиска
    for (int i = 0; i < M; ++i) {
        const char *actorName = movies[i].actorName;
        //Находим первое вхождение имени в отсортированном массиве bios
        int firstIdx = findFirst(bios, N, actorName);
        if (firstIdx == -1) continue; // если не нашли — пропускаем

        // Так как имена могут повторяться, выводим все подряд идущие записи с этим именем
        for (int j = firstIdx; j < N && strcmp(bios[j].name, actorName) == 0; ++j) {
            // Формируем строку результата. поля из ActorBio + ActorInMovie
            fprintf(fout, "\"%s\" %d \"%s\" \"%s\" \"%s\"\n",
                    bios[j].name, bios[j].birthYear, bios[j].country,
                    actorName, movies[i].movieName);
        }
    }

    
    free(bios);
    free(movies);
    fclose(fin);
    fclose(fout);
    return 0;
}