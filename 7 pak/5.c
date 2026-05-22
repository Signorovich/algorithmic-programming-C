#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Tokens_s {
    int num;     // количество слов в строке
    char **arr;  // массив слов (каждый элемент - строка, т.е. char*)
} Tokens;

// Функция для проверки, является ли символ разделителем
int is_delim(char c, const char *delims) {
    for (int i = 0; delims[i] != '\0'; i++) {
        if (c == delims[i]) {
            return 1;
        }
    }
    return 0;
}

// Основная функция для разделения строки на слова
void tokensSplit(Tokens *tokens, const char *str, const char *delims) {
    int len = strlen(str);
    int word_count = 0;
    int in_word = 0;
    
    // Первый проход: подсчет количества слов
    for (int i = 0; i < len; i++) {
        if (!is_delim(str[i], delims)) {
            if (!in_word) {
                word_count++;
                in_word = 1;
            }
        } else {
            in_word = 0;
        }
    }
    
    tokens->num = word_count;
    
    // Если массив уже выделен, заполняем его словами
    if (tokens->arr != NULL) {
        int word_index = 0;
        int word_start = -1;
        in_word = 0;
        
        for (int i = 0; i <= len; i++) {
            // Если нашли начало слова (не разделитель и не конец строки)
            if (i < len && !is_delim(str[i], delims)) {
                if (!in_word) {
                    word_start = i;
                    in_word = 1;
                }
            }
            // Если нашли конец слова
            else if (in_word) {
                int word_length = i - word_start;
                
                // Выделяем память для слова
                tokens->arr[word_index] = (char*)malloc((word_length + 1) * sizeof(char));
                if (tokens->arr[word_index] == NULL) {
                    return;
                }
                
                // Копируем слово
                for (int j = 0; j < word_length; j++) {
                    tokens->arr[word_index][j] = str[word_start + j];
                }
                tokens->arr[word_index][word_length] = '\0';
                
                word_index++;
                in_word = 0;
                word_start = -1;
            }
        }
    }
}

// Функция для освобождения памяти
void tokensFree(Tokens *tokens) {
    if (tokens->arr != NULL) {
        for (int i = 0; i < tokens->num; i++) {
            if (tokens->arr[i] != NULL) {
                free(tokens->arr[i]);
            }
        }
        free(tokens->arr);
        tokens->arr = NULL;
    }
    tokens->num = 0;
}

int main() {
    char input[1000001];
    Tokens tokens;
    
    // Читаем строку
    if (scanf("%1000000s", input) != 1) {
        return 1;
    }
    
    // Разделители: точка, запятая, точка с запятой, двоеточие
    const char *delims = ".,;:";
    
    // Первый вызов: подсчет количества слов
    tokens.arr = NULL;
    tokensSplit(&tokens, input, delims);
    
    // Выделяем память для массива слов
    tokens.arr = (char**)malloc(tokens.num * sizeof(char*));
    if (tokens.arr == NULL) {
        return 1;
    }
    
    // Второй вызов: заполнение массива словами
    tokensSplit(&tokens, input, delims);
    
    // Выводим только слова, каждое на новой строке
    printf("%d\n",tokens.num);
    for (int i = 0; i < tokens.num; i++) {
        printf("%s\n", tokens.arr[i]);
    }
    
    // Освобождаем память
    tokensFree(&tokens);
    
    return 0;
}