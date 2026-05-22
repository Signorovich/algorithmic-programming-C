#include <stdio.h>
#include <string.h>


// Структура для узла связного списка
typedef struct {
    char value[8];      // Значение узла
    int next;           // Индекс следующего узла
} Node;

Node nodes[200010];  // Массив всех узлов
int node_count;         // Текущее количество узлов

int main() {
    int t;  // Количество тестов
    scanf("%d", &t);
    
    // Обрабатываем каждый тест
    while (t--) {
        int n, f, q;  // n начальное число узлов, f индекс первого вагона, q число операций
        scanf("%d %d %d", &n, &f, &q);
        
        node_count = n;  //нумерация с n
        
        // Читаем начальные узлы списка
        for (int i = 0; i < n; i++) {
            scanf("%s %d", nodes[i].value, &nodes[i].next);
        }
        
        // Обрабатываем Q операций
        for (int i = 0; i < q; i++) {
            int op, prev;  // op тип операции, prev индекс предыдущего узла
            scanf("%d %d", &op, &prev);
            
            if (op == 0) {  // Операция добавления
                char val[8];
                scanf("%s", val);
                
                // Создаем новый узел
                int new_idx = node_count++;
                strcpy(nodes[new_idx].value, val);//копирует в массив nodes массив val
                
                if (prev == -1) {
                    // Вставка в начало списка
                    nodes[new_idx].next = f;
                    f = new_idx;  // Обновляем голову списка
                } else {
                    // Вставка после узла с индексом prev
                    nodes[new_idx].next = nodes[prev].next;
                    nodes[prev].next = new_idx;
                }
                
                // Выводим индекс нового узла
                printf("%d\n", new_idx);
            } 
            else {  // Операция удаления
                int remove;  // Индекс удаляемого узла
                
                if (prev == -1) {
                    // Удаление первого узла
                    remove = f;
                    f = nodes[f].next;  // Обновляем голову списка
                } else {
                    // Удаление узла после prev
                    remove = nodes[prev].next;
                    nodes[prev].next = nodes[remove].next;
                }
                
                // Выводим значение удаленного узла
                printf("%s\n", nodes[remove].value);
            }
        }
        
        // Выводим разделитель между результатами операций и финальным списком
        printf("===\n");
        
        // Выводим финальный список
        int current = f;  // Начинаем с головы списка
        while (current != -1) {
            printf("%s\n", nodes[current].value);
            current = nodes[current].next;  // Переходим к следующему узлу
        }
        
        printf("===\n");
    }
    
    return 0;
}