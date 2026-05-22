#include <stdio.h>
#include <stdlib.h>

// Тип указателя на callback-функцию
typedef void (*callback)(void *ctx, int *value);

// Функция foreach для массива
void arrayForeach(void *ctx, callback func, int *arr, int n) {
    for (int i = 0; i < n; i++) {
        func(ctx, &arr[i]);
    }
}

// Структура узла связного списка
typedef struct Node {
    int data;
    struct Node *next;
} Node;

// Функция foreach для связного списка
void listForeach(void *ctx, callback func, Node *head) {
    Node *current = head;
    while (current != NULL) {
        func(ctx, &current->data);
        current = current->next;
    }
}

// Структура для хранения контекста (суммы)
typedef struct {
    int sum;
} Context;

// Callback-функция для подсчета четных чисел
void sumEven(void *ctx, int *value) {
    Context *context = (Context *)ctx;
    if (*value % 2 == 0) {
        context->sum += *value;
    }
}

int main() {
    int n;
    scanf("%d", &n);
    
    int *arr = malloc(n * sizeof(int));
    Node *head = NULL, *tail = NULL;
    
    // Чтение данных и заполнение структур
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
        
        // Добавление в связный список
        Node *newNode = malloc(sizeof(Node));
        newNode->data = arr[i];
        newNode->next = NULL;
        
        if (head == NULL) {
            head = newNode;
            tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
    }
    
    Context ctx1 = {0}, ctx2 = {0};
    
    // Обработка массива
    arrayForeach(&ctx1, sumEven, arr, n);
    // Обработка списка
    listForeach(&ctx2, sumEven, head);
    
    printf("%d %d\n", ctx1.sum, ctx2.sum);
    
    free(arr);
    Node *current = head;
    while (current != NULL) {
        Node *temp = current;
        current = current->next;
        free(temp);
    }
    
    return 0;
}