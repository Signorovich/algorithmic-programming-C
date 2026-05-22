#include <stdio.h>
#include <stdlib.h>


// Структура для элемента очереди (храним индекс элемента массива)
typedef struct Node {
    int index;
    struct Node* next;
} Node;

// Очередь на основе связного списка для хранения индексов в монотонном порядке
typedef struct {
    Node* front; // начало очереди (максимум)
    Node* back;  // конец очереди
} Deque;

// Инициализация очереди
void initDeque(Deque* dq) {
    dq->front = dq->back = NULL;
}

// Проверка на пустоту
int isEmpty(Deque* dq) {
    return dq->front == NULL;
}

// Добавление в конец (сохранение монотонного убывания)
void pushBack(Deque* dq, int index, long long arr[]) {
    // Удаляем с конца все индексы, значения которых меньше нового
    while (!isEmpty(dq) && arr[dq->back->index] < arr[index]) {
        Node* temp = dq->back;
        if (dq->front == dq->back) { // если один элемент
            dq->front = dq->back = NULL;
        } else {
            // Ищем предпоследний
            Node* prev = dq->front;
            while (prev->next != dq->back) prev = prev->next;
            prev->next = NULL;
            dq->back = prev;
        }
        free(temp);
    }
    // Добавляем новый индекс
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->index = index;
    newNode->next = NULL;
    if (isEmpty(dq)) {
        dq->front = dq->back = newNode;
    } else {
        dq->back->next = newNode;
        dq->back = newNode;
    }
}

// Удаление из начала (если индекс выходит из окна слева)
void popFrontIfOut(Deque* dq, int left) {
    if (!isEmpty(dq) && dq->front->index < left) {
        Node* temp = dq->front;
        dq->front = dq->front->next;
        if (dq->front == NULL) dq->back = NULL;
        free(temp);
    }
}

// Получение текущего максимума (значение в начале очереди)
long long getMax(Deque* dq, long long arr[]) {
    return arr[dq->front->index];
}

int main() {
    int N;
    scanf("%d", &N);

    long long arr[200000];
    for (int i = 0; i < N; i++) {
        scanf("%lld", &arr[i]);
    }

    char commands[2 * 200000]; // для хранения последовательности команд
    scanf("%s", commands);

    Deque dq;
    initDeque(&dq);

    int L = 0, R = 0; // начальное состояние окна [0, 0) — пустое

    // Обрабатываем команды
    for (int i = 0; i < 2 * N - 1; i++) {
        if (commands[i] == 'R') {
            // Расширяем окно справа: добавляем индекс R
            pushBack(&dq, R, arr);
            R++;
        } else {
            // Сужаем окно слева сдвигаем L
            L++;
            popFrontIfOut(&dq, L);
        }

        // Если окно не пустое, выводим максимум
        if (L < R) {
            printf("%lld\n", getMax(&dq, arr));
        } else {
            // Окно пустое, выводим 0
            printf("0");
        }
    }

    while (!isEmpty(&dq)) {
        Node* temp = dq.front;
        dq.front = dq.front->next;
        free(temp);
    }

    return 0;
}