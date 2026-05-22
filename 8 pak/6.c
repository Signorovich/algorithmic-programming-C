#include <stdio.h>
#include <stdlib.h>

// Один человек в круге это узел списка
struct Person {
    int number;               // его номер
    struct Person* next;      // следующий в круге
};

int main() {
    int N, K;
    scanf("%d %d", &N, &K);

    //Создаём круг из N человек
    struct Person* first = malloc(sizeof(struct Person));
    first->number = 1;
    struct Person* cur = first;

    // Добавляем людей 2, 3, ..., N
    for (int i = 2; i <= N; i++) {
        cur->next = malloc(sizeof(struct Person));
        cur = cur->next;
        cur->number = i;
    }
    cur->next = first;  // Последний указывает на первого

    //Начинаем удалять каждые K-го
    struct Person* prev = cur;   // prev последний человек (стоит перед first)
    cur = first;                 // cur с кого начинаем считать

    // Пока в круге есть хоть кто то
    for (int left = N; left > 0; left--) {
        // Считаем до K-го. делаем K-1 шагов вперёд
        for (int step = 1; step < K; step++) {
            prev = cur;
            cur = cur->next;
        }

        // cur тот, кого нужно вывести и убрать
        printf("%d\n", cur->number);

        // Убираем cur из круга. prev теперь ссылается на cur->next
        prev->next = cur->next;

        free(cur);

        // Переходим к следующему после удалённого
        cur = prev->next;
    }

    return 0;
}