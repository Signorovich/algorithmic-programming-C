#include <stdio.h>
#include <string.h>

typedef struct Label_s {
    char name[16]; 
    int age;  
} Label; // более краткое имя структуры

typedef struct NameStats_s {
    int cntTotal; 
    int cntLong;
} NameStats;// более краткое имя структуры

typedef struct AgeStats_s {
    int cntTotal;  
    int cntAdults; 
    int cntKids;   
} AgeStats; // более краткое имя структуры

void calcStats(const Label *arr, int cnt, NameStats *oNames, AgeStats *oAges) {
    // Инициализация структур статистики
    oNames->cntTotal = cnt; // присваивает в поле cntTotal структуры NameStats значение сколько имен, на которую указывает oNames
    oNames->cntLong = 0;
    
    oAges->cntTotal = cnt; // аналогично
    oAges->cntAdults = 0;
    oAges->cntKids = 0;
    
    for (int i = 0; i < cnt; i++) {
        // Статистика по именам
        if (strlen(arr[i].name) > 10) {
            oNames->cntLong++;
        }
        
        // Статистика по возрастам
        if (arr[i].age >= 18) {
            oAges->cntAdults++;
        } else if (arr[i].age < 14) {
            oAges->cntKids++;
        }
    }
}

int main() {
    int n;
    scanf("%d", &n);
    
    Label labels[1000]; // массив, где каждый элемент - это структура label, где хранится имя и возраст
    
    for (int i = 0; i < n; i++) {
        scanf("%s %d let", labels[i].name, &labels[i].age);
    }
    
    NameStats nameStats; //создание переменных типа наших структур
    AgeStats ageStats;
    
    // Вычисление статистик
    calcStats(labels, n, &nameStats, &ageStats);
    
    // Вывод результатов
    printf("names: total = %d\n", nameStats.cntTotal);
    printf("names: long = %d\n", nameStats.cntLong);
    printf("ages: total = %d\n", ageStats.cntTotal);
    printf("ages: adult = %d\n", ageStats.cntAdults);
    printf("ages: kid = %d\n", ageStats.cntKids);
    
    return 0;
}