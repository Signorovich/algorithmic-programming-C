#include <stdio.h>
#include <string.h>

struct Asymptotic {
    double p;  
    double s;   
    double l; 
};

// Функция для разбора строки с асимптотикой
void read_line(char* str, struct Asymptotic* a) {
    a->p = 1.0;  
    a->s = 0.0;  
    a->l = 0.0;  
    
    
    if (strstr(str, "O( 1 )")) {
        return;//ничего не меняем
    }
    
    // Разбиваем строку на части
    // strtok модифицирует исходную строку, заменяя разделители на '\0'
    char* token = strtok(str, " ()");
    
    // Обрабатываем все токены пока они не закончатся
    while (token != NULL) {
        // ---------p
        if (strstr(token, "^N")) {
            sscanf(token, "%lf^N", &a->p);// sscanf читает число из токена до символа '^'
        }
        // ----------s
        else if (strncmp(token, "N^", 2) == 0) { // сравнивает первых 2 символа в token
            sscanf(token + 2, "%lf", &a->s);//записывает в s все числа после N^
        }
        else if (strcmp(token, "N") == 0) { //если просто N, то пишем 1
            a->s = 1.0; // степень = 1
        }
        // ----------l
        else if (strncmp(token, "logN^", 5) == 0) {
            // Читаем число после "logN^"
            sscanf(token + 5, "%lf", &a->l);
        }
        else if (strcmp(token, "logN") == 0) {
            a->l = 1.0; // степень = 1
        }
        
        token = strtok(NULL, " ()");
    }
}

int compare(struct Asymptotic* a, struct Asymptotic* b) {
    if (a->p > b->p + 1e-9) return 1;   
    if (a->p < b->p - 1e-9) return -1;  
    
    
    if (a->s > b->s + 1e-9) return 1;   
    if (a->s < b->s - 1e-9) return -1;  
    
   
    if (a->l > b->l + 1e-9) return 1;   
    if (a->l < b->l - 1e-9) return -1;  

    return 0;
}

int main() {
    int q;  
    scanf("%d\n", &q);  
    int res[q];
    
    for (int i = 0; i < q; i++) {
        char arr1[100], arr2[100];  
        
        fgets(arr1, sizeof(arr1), stdin);
        fgets(arr2, sizeof(arr2), stdin);
        
        // Убираем символы перевода строки в конце
        arr1[strcspn(arr1, "\n")] = 0;
        arr2[strcspn(arr2, "\n")] = 0;
        
        // Создаем копии строк, потому что strtok изменяет исходные строки
        char copy1[100], copy2[100];
        strcpy(copy1, arr1);
        strcpy(copy2, arr2);
        
        struct Asymptotic a1, a2;
        read_line(copy1, &a1);
        read_line(copy2, &a2);
        
        res[i] = compare(&a1,&a2);
        
       
    }
    for(int i = 0;i<q;i++)  printf("%d\n", res[i]);
    
    return 0;
}