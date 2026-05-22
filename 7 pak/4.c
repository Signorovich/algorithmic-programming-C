#include <stdio.h>
#include <stdlib.h>

// структура для узла списка
typedef struct Node {
    int val;  // значение
    int next; // следующий
    int prev; // предыдущий
} Node;

// для хранения того что получилось в операциях
typedef struct Result {
    int res;
} Result;

// для тестов
typedef struct Test {
    int* operations; // что вернули операции
    int* values;     // значения в конце
    int op_count;    // сколько операций
    int val_count;   // сколько значений
} Test;

int main() {
    int T;
    scanf("%d", &T);
    
    // делаем массив для тестов
    Test* tests = (Test*)malloc(T * sizeof(Test));
    if (tests == NULL) return 1;
    
    // для каждого теста
    for (int t_idx = 0; t_idx < T; t_idx++) {
        int N, first, last, Q;
        scanf("%d %d %d %d", &N, &first, &last, &Q);
        
        // создаем узлы
        Node* nodes = (Node*)malloc((N + Q) * sizeof(Node));
        if (nodes == NULL) return 1;
        
        // читаем начальные узлы
        for (int i = 0; i < N; i++) {
            scanf("%d %d %d", &nodes[i].val, &nodes[i].next, &nodes[i].prev);
        }
        
        int next_free = N; // следующий свободный индекс
        
        // память для результатов операций
        tests[t_idx].operations = (int*)malloc(Q * sizeof(int));
        tests[t_idx].op_count = 0;
        
        // обрабатываем запросы
        for (int q_idx = 0; q_idx < Q; q_idx++) {
            int type, idx, value;
            scanf("%d %d", &type, &idx);
            
            if (type == 0) { // удаление
                Node* curr = &nodes[idx];
                tests[t_idx].operations[tests[t_idx].op_count++] = curr->val;
                
                // меняем связи
                if (curr->prev != -1) {
                    nodes[curr->prev].next = curr->next;
                }
                if (curr->next != -1) {
                    nodes[curr->next].prev = curr->prev;
                }
                
                // обновляем первый и последний если нужно
                if (idx == first) {
                    first = curr->next;
                }
                if (idx == last) {
                    last = curr->prev;
                }
                
            } else { // вставка
                scanf("%d", &value);
                int new_idx = next_free++;
                tests[t_idx].operations[tests[t_idx].op_count++] = new_idx;
                
                if (type == 1) { // вставка перед
                    if (idx == -1) { // в самое начало
                        nodes[new_idx].val = value;
                        nodes[new_idx].next = first;
                        nodes[new_idx].prev = -1;
                        
                        if (first != -1) {
                            nodes[first].prev = new_idx;
                        }
                        first = new_idx;
                        if (last == -1) {
                            last = new_idx;
                        }
                    } else {
                        Node* curr = &nodes[idx];
                        nodes[new_idx].val = value;
                        nodes[new_idx].next = curr->next;
                        nodes[new_idx].prev = idx;
                        
                        if (curr->next != -1) {
                            nodes[curr->next].prev = new_idx;
                        }
                        curr->next = new_idx;
                        
                        if (last == idx) {
                            last = new_idx;
                        }
                    }
                    
                } else if (type == -1) { // вставка после
                    if (idx == -1) { // в самый конец
                        nodes[new_idx].val = value;
                        nodes[new_idx].next = -1;
                        nodes[new_idx].prev = last;
                        
                        if (last != -1) {
                            nodes[last].next = new_idx;
                        }
                        last = new_idx;
                        if (first == -1) {
                            first = new_idx;
                        }
                    } else {
                        Node* curr = &nodes[idx];
                        nodes[new_idx].val = value;
                        nodes[new_idx].next = idx;
                        nodes[new_idx].prev = curr->prev;
                        
                        if (curr->prev != -1) {
                            nodes[curr->prev].next = new_idx;
                        }
                        curr->prev = new_idx;
                        
                        if (first == idx) {
                            first = new_idx;
                        }
                    }
                }
            }
        }
        
        // собираем финальные значения
        tests[t_idx].val_count = 0;
        tests[t_idx].values = (int*)malloc((N + Q) * sizeof(int));
        
        int cur = first;
        while (cur != -1) {
            tests[t_idx].values[tests[t_idx].val_count++] = nodes[cur].val;
            cur = nodes[cur].next;
        }
        
        free(nodes);
    }
    
    // выводим результаты
    for (int t_idx = 0; t_idx < T; t_idx++) {
        // результаты операций
        for (int i = 0; i < tests[t_idx].op_count; i++) {
            printf("%d\n", tests[t_idx].operations[i]);
        }
        
        printf("===\n");
        
        // финальные значения
        for (int i = 0; i < tests[t_idx].val_count; i++) {
            printf("%d\n", tests[t_idx].values[i]);
        }
        
        printf("===\n");
    }
    
    // чистим память
    for (int i = 0; i < T; i++) {
        free(tests[i].operations);
        free(tests[i].values);
    }
    free(tests);
    
    return 0;
}