#include <stdio.h>
#include <stdlib.h>
#include <stdint.h> 

//Структура узла BST
typedef struct Node {
    int32_t value;      // Значение элемента
    int count;          // Количество его вхождений (для дубликатов)
    struct Node *left, *right; 
} Node;

// Создание нового узла
Node* createNode(int32_t val) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) { exit(1); }
    newNode->value = val;
    newNode->count = 1;
    newNode->left = newNode->right = NULL;
    return newNode;
}

// Вставка элемента, сохраняющая свойство BST
Node* insert(Node* root, int32_t val) {
    if (root == NULL) return createNode(val);
    if (val == root->value) {
        root->count++;
    } else if (val < root->value) {
        root->left = insert(root->left, val);
    } else {
        root->right = insert(root->right, val);
    }
    return root;
}

// Функция для подсчёта общего числа элементов (с учётом count)
int getTotalCount(Node* root) {
    if (root == NULL) return 0;
    return root->count + getTotalCount(root->left) + getTotalCount(root->right);
}

// Заполняет массив отсортированными значениями
void fillArray(Node* root, int32_t* arr, int* index) {
    if (root == NULL) return;
    fillArray(root->left, arr, index);
    for (int i = 0; i < root->count; i++) {
        arr[(*index)++] = root->value;
    }
    fillArray(root->right, arr, index);
}

void freeTree(Node* root) {
    if (root != NULL) {
        freeTree(root->left);
        freeTree(root->right);
        free(root);
    }
}

int main() {
    FILE *input_fp, *output_fp;
    int32_t N, value;
    Node* root = NULL;

    input_fp = fopen("input.txt", "rb");
    if (input_fp == NULL) { return 1; }
    
    if (fread(&N, sizeof(int32_t), 1, input_fp) != 1) N = 0;

    for (int i = 0; i < N; i++) {
        if (fread(&value, sizeof(int32_t), 1, input_fp) != 1) break;
        root = insert(root, value);
    }
    fclose(input_fp);

    // Создаём массив и заполняем его
    int total = getTotalCount(root); // на случай, если N=0 или данные повреждены
    if (total != N) total = N;       

    int32_t* sorted_array = NULL;
    if (N > 0) {
        sorted_array = (int32_t*)malloc(N * sizeof(int32_t));
        if (sorted_array == NULL) {
            freeTree(root);
            return 1;
        }

        int index = 0;
        fillArray(root, sorted_array, &index);
    }

    // Пишем массив в output.txt
    output_fp = fopen("output.txt", "wb");
    if (output_fp == NULL) {
        free(sorted_array);
        freeTree(root);
        return 1;
    }

    if (N > 0) {
        fwrite(sorted_array, sizeof(int32_t), N, output_fp);
    }

    fclose(output_fp);
    free(sorted_array);
    freeTree(root);

    return 0;
}