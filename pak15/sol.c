#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Определяем перечисление для операций
typedef enum {
    OP_NONE,
    OP_ADD,
    OP_SUB,
    OP_MUL
} Operation;

int main(int argc, char* argv[]) {
    if (argc == 1) {
        fprintf(stderr, "No parameters specified.");
        return 13;
    }

    long long m = 0;
    int op_idx = 1;
    int use_mod = 0;

    // Определяем позицию операции и наличие модуля
    if (argc > 4) {
        if (strcmp(argv[1], "-m") == 0) {
            op_idx = 3;
            m = atoll(argv[2]);
        } else {
            op_idx = 1;
            m = atoll(argv[argc - 1]);
        }
        use_mod = 1;
    }

    // Сопоставляем строку с элементом enum
    Operation op = OP_NONE;
    if (strcmp(argv[op_idx], "add") == 0) op = OP_ADD;
    else if (strcmp(argv[op_idx], "sub") == 0) op = OP_SUB;
    else if (strcmp(argv[op_idx], "mul") == 0) op = OP_MUL;

    long long a = atoll(argv[op_idx + 1]);
    long long b = atoll(argv[op_idx + 2]);
    long long res = 0;

    // Выполняем вычисления через switch
    switch (op) {
        case OP_ADD: res = a + b; break;
        case OP_SUB: res = a - b; break;
        case OP_MUL: res = a * b; break;
        default: return 0; // Если не add, sub или mul — ничего не выводим
    }

    if (use_mod) {
        // Математически корректный остаток для отрицательных чисел
        printf("%lld", ((res % m) + m) % m);
    } else {
        printf("%lld", res);
    }

    return 0;
}