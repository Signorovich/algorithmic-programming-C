#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {//ячейка связного списка
    char data[8];
    struct Node* next;
} Node;

int main() {
    int n;
    scanf("%d", &n);
    
    // Создаем массив из связных списков через calloc (динамическая память)
    Node** lists = (Node**)calloc(1000001, sizeof(Node*));
    
    // Читаем и распределяем записи по спискам
    for (int i = 0; i < n; i++) {
        int key;
        char val[8];
        scanf("%d %s", &key, val);
        
        // Создаем новый узел
        Node* newnode = (Node*)malloc(sizeof(Node));
        strcpy(newnode->data, val);
        newnode->next = NULL;
        
        if (lists[key] == NULL) {//если попадается ключ впервые, то пишем слово сразу
            lists[key] = newnode;
        } else {//иначе мы доходим до конца связного списка и вставляем слово в данном ключе
            Node* current = lists[key];
            while (current->next != NULL) {
                current = current->next;
            }
            current->next = newnode;
        }
    }
    
    for (int key = 0; key < 1000001; key++) {
        Node* current = lists[key];
        while (current != NULL) {
            printf("%d %s\n", key, current->data);
            current = current->next;
        }
    }
    return 0;
}