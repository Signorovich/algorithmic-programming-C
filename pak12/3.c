#include <stdio.h>
#include <stdlib.h>

// Структура узла АВЛ-дерева (AVL Tree Node)
typedef struct AVLNode {
    int key;         // Ключ (значение), хранящееся в узле
    int height;      // Высота поддерева, корнем которого является этот узел
    struct AVLNode *left, *right; // Указатели на левого и правого потомков
} AVLNode;

// Вспомогательные функции

// Возвращает большее из двух чисел
int max(int a, int b) { return (a > b) ? a : b; }

// Возвращает высоту узла (0, если узел NULL)
int height(AVLNode *node) { return node ? node->height : 0; }

// Возвращает фактор баланса: height(левое) - height(правое)
int balance(AVLNode *node) { return node ? height(node->left) - height(node->right) : 0; }

// Создает новый узел с заданным ключом
AVLNode* newNode(int key) {
    AVLNode* node = (AVLNode*)malloc(sizeof(AVLNode));
    node->key = key;
    node->height = 1; // Новый узел - лист, его высота равна 1
    node->left = node->right = NULL;
    return node;
}

// Операции вращения для балансировки

// Правое вращение: выполняется при дисбалансе Лево-Лево (LL)
AVLNode* rightRotate(AVLNode *y) {
    AVLNode *x = y->left;
    AVLNode *T2 = x->right;

    // Выполняем вращение
    x->right = y;
    y->left = T2;

    // Обновляем высоты y, затем x (порядок важен)
    y->height = max(height(y->left), height(y->right)) + 1;
    x->height = max(height(x->left), height(x->right)) + 1;

    return x; // x становится новым корнем поддерева
}

// Левое вращение: выполняется при дисбалансе Право-Право (RR)
AVLNode* leftRotate(AVLNode *x) {
    AVLNode *y = x->right;
    AVLNode *T2 = y->left;

    // Выполняем вращение
    y->left = x;
    x->right = T2;

    // Обновляем высоты x, затем y
    x->height = max(height(x->left), height(x->right)) + 1;
    y->height = max(height(y->left), height(y->right)) + 1;

    return y; // y становится новым корнем поддерева
}

// Вставка ключа в АВЛ-дерево
AVLNode* insert(AVLNode* node, int key) {
    // Обычная рекурсивная вставка в (BST)
    if (!node) return newNode(key);

    if (key < node->key)
        node->left = insert(node->left, key);
    else if (key > node->key)
        node->right = insert(node->right, key);
    else
        return node; // Ключ уже есть, ничего не делаем

    // Обновление высоты текущего узла
    node->height = max(height(node->left), height(node->right)) + 1;

    // Проверка фактора баланса
    int bal = balance(node);

    // Восстановление баланса через вращения

    // Лево-левый (LL): bal > 1 и ключ в левом поддереве левого потомка
    if (bal > 1 && key < node->left->key)
        return rightRotate(node);

    // Право-правый (RR): bal < -1 и ключ в правом поддереве правого потомка
    if (bal < -1 && key > node->right->key)
        return leftRotate(node);

    // Лево-правый (LR): bal > 1 и ключ в правом поддереве левого потомка
    if (bal > 1 && key > node->left->key) {
        node->left = leftRotate(node->left); // Сначала малое левое вращение
        return rightRotate(node);            // Затем большое правое вращение
    }

    // Право-левый (RL): bal < -1 и ключ в левом поддереве правого потомка
    if (bal < -1 && key < node->right->key) {
        node->right = rightRotate(node->right); // Сначала малое правое вращение
        return leftRotate(node);              // Затем большое левое вращение
    }

    return node; // Узел сбалансирован
}

// Находит узел с минимальным значением в поддереве (крайний левый потомок)
AVLNode* minValueNode(AVLNode* node) {
    AVLNode* current = node;
    while (current->left)
        current = current->left;
    return current;
}

// Удаление ключа из АВЛ-дерева
AVLNode* deleteNode(AVLNode* root, int key) {
    // Обычное рекурсивное удаление в ДБП
    if (!root) return NULL;

    if (key < root->key)
        root->left = deleteNode(root->left, key);
    else if (key > root->key)
        root->right = deleteNode(root->right, key);
    else { // Найден узел для удаления (root)
        // Узел с одним или нулём потомков
        if (!root->left || !root->right) {
            AVLNode* temp = root->left ? root->left : root->right;
            if (!temp) { // Узел-лист
                temp = root;
                root = NULL;
            } else
                *root = *temp; // Копирование данных потомка
            free(temp);
        } else { // Узел с двумя потомками
            AVLNode* temp = minValueNode(root->right); // Находим преемника
            root->key = temp->key; // Копируем ключ преемника
            root->right = deleteNode(root->right, temp->key); // Удаляем преемника
        }
    }

    if (!root) return NULL; // Если дерево стало пустым

    // Обновление высоты узла (после возврата из рекурсии)
    root->height = max(height(root->left), height(root->right)) + 1;

    // Проверка фактора баланса
    int bal = balance(root);

    // Восстановление баланса (аналогично вставке, но условия баланса потомков другие)

    // Лево-левый (LL): bal > 1 и левое поддерево левого потомка сбалансировано (>= 0)
    if (bal > 1 && balance(root->left) >= 0)
        return rightRotate(root);

    // Лево-правый (LR): bal > 1 и правое поддерево левого потомка выше (< 0)
    if (bal > 1 && balance(root->left) < 0) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // Право-правый (RR): bal < -1 и правое поддерево правого потомка сбалансировано (<= 0)
    if (bal < -1 && balance(root->right) <= 0)
        return leftRotate(root);

    // Право-левый (RL): bal < -1 и левое поддерево правого потомка выше (> 0)
    if (bal < -1 && balance(root->right) > 0) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

// Проверка наличия ключа в дереве
int find(AVLNode* root, int key) {
    while (root) {
        if (key == root->key) return 1;
        root = key < root->key ? root->left : root->right;
    }
    return 0; // Не найдено
}

// Находит наименьший ключ, который больше или равен заданному ключу (Lower Bound)
int lowerBound(AVLNode* root, int key) {
    int result = -1; // Значение по умолчанию, если подходящий ключ не найден
    while (root) {
        if (root->key >= key) { // Текущий ключ подходит
            result = root->key; // Запоминаем как наилучший найденный (самый маленький из подходящих)
            root = root->left;  // Ищем еще меньший подходящий ключ в левом поддереве
        } else {
            root = root->right; // Ключ слишком мал, ищем в правом поддереве
        }
    }
    return result;
}

int main() {
    FILE *fin = fopen("input.txt", "r");   
    FILE *fout = fopen("output.txt", "w"); 

    int M;
    fscanf(fin, "%d", &M); 

    AVLNode* root = NULL; // Инициализация пустого АВЛ-дерева
    char op[10];          // Буфер для операции
    int v;                // Значение для операции

    for (int i = 0; i < M; ++i) {
        fscanf(fin, "%s %d", op, &v); // Чтение операции и значения

        if (op[0] == 'a') { // 'add'
            if (find(root, v))
                fprintf(fout, "dupe\n"); // Ключ уже есть
            else {
                root = insert(root, v); // Вставка
                fprintf(fout, "added\n");
            }
        } else if (op[0] == 'r') { // 'remove'
            if (find(root, v)) {
                root = deleteNode(root, v); // Удаление
                fprintf(fout, "removed\n");
            } else
                fprintf(fout, "miss\n"); // Ключ отсутствует
        } else if (op[0] == 'l') { // 'lower bound'
            int lb = lowerBound(root, v);
            if (lb == -1)
                fprintf(fout, "###\n"); // Подходящий ключ не найден
            else
                fprintf(fout, "%d\n", lb); // Вывод найденного ключа
        }
    }

    fclose(fin);
    fclose(fout);
    return 0;
}
/*Этот код представляет собой реализацию АВЛ-дерева (AVL Tree) на языке C.
АВЛ-дерево — это самосбалансированное двоичное дерево поиска (BST),
где для каждой вершины разность высот её левого и правого поддеревьев (называемая фактором баланса) не превышает 1.
Это гарантирует, что операции поиска, вставки и удаления выполняются за логарифмическое время $O(\log n)$.
*/