#include <stdio.h>

void prnt_w(char* wordarr, int* index, int* length, int* A_Z) {// функция, которая закрывает строку нулевым символом и принтует его
    wordarr[*index] = '\0';
    printf("%d/%d %s\n", *A_Z, *length, wordarr);
    *index = 0;
    *length = 0;
    *A_Z = 0;
}

void word_in_arr(char* wordarr, int c, int* index, int* length, int* A_Z) {//основная функция, которая вписывает в массив слово и считает заглавные,
    // а также длину слова
    wordarr[(*index)++] = c;
    (*length)++;
    if (c >= 'A' && c <= 'Z') (*A_Z)++;
}

int main() {
    int c;
    int len = 0;
    int AZ = 0;
    int in_word = 0;
    
    char wordarr[1000001];
    int idx = 0;
    
    while ((c = getchar()) != '\n' && c != EOF) 
    {
        if (c >= 'A' && c <= 'Z'|| c >= 'a' && c <= 'z') 
        {
            if (in_word == 0) in_word = 1;// как только входим в слово, меняем флаг

            word_in_arr(wordarr, c, &idx, &len, &AZ);
        } 

        
        else if (in_word == 1) // если встречаем не букву, то проверяем, находимся ли мы в слове, если да, то выводим слово целиком
        {
            prnt_w(wordarr, &idx, &len, &AZ);
            in_word = 0;
        }
    }
    
    if (in_word==1) { // если строка оканчивается словом, то тоже учитываем
        prnt_w(wordarr, &idx, &len, &AZ);
    }
    
    return 0;
}