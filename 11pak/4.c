#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Структура для хранения записи ActorBio
typedef struct {
    char name[31];      // имя актера
    int birthYear;      // год рождения
    char country[11];   // страна 
} ActorBio;

// Структура для хранения записи ActorInMovie
typedef struct {
    char actorName[31]; // имя актера
    char movieName[21]; // название фильма 
} ActorInMovie;

int main() {
    FILE *input = fopen("input.txt", "r");
    FILE *output = fopen("output.txt", "w");

    int n, m;
    fscanf(input, "%d\n", &n);

    // Читаем таблицу ActorBio
    ActorBio *bio = malloc(n * sizeof(ActorBio));
    for (int i = 0; i < n; i++) {
        fscanf(input, "\"%30[^\"]\" %d \"%10[^\"]\"\n", bio[i].name, &bio[i].birthYear, bio[i].country);
    }

    fscanf(input, "%d\n", &m);

    // Читаем таблицу ActorInMovie
    ActorInMovie *movies = malloc(m * sizeof(ActorInMovie));
    for (int i = 0; i < m; i++) {
        fscanf(input, "\"%30[^\"]\" \"%20[^\"]\"\n", movies[i].actorName, movies[i].movieName);
    }

    // Выполняем INNER JOIN. для каждой записи в bio ищем совпадения в movies
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (strcmp(bio[i].name, movies[j].actorName) == 0) { //сравнивает строки, если равны, значит истина
                // Выводим объединенную запись
                fprintf(output, "\"%s\" %d \"%s\" \"%s\" \"%s\"\n",
                        bio[i].name,
                        bio[i].birthYear,
                        bio[i].country,
                        movies[j].actorName,
                        movies[j].movieName);
            }
        }
    }

    free(bio);
    free(movies);

    fclose(input);
    fclose(output);
    return 0;
}