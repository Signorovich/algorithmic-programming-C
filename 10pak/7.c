#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Структура для хранения точки и её расстояния до начала координат
typedef struct {
    int x;
    int y;
    double distance;
} Point;

// Функция сравнения для qsort - сортируем по расстоянию
int compare(const void* a, const void* b) {
    Point* pointA = (Point*)a;
    Point* pointB = (Point*)b;
    
    if (pointA->distance < pointB->distance) return -1;
    if (pointA->distance > pointB->distance) return 1;
    return 0;
}

int main() {
    int k, n = 0;
    int capacity = 10; // Начальная вместимость массива
    
    FILE *input, *output;
    
    // Открываем файлы для чтения и записи
    input = fopen("input.txt", "r");
    output = fopen("output.txt", "w");
    
    
    // Читаем количество точек для вывода из файла
    fscanf(input, "%d", &k);
    
    // Выделяем начальную память для массива точек
    Point* points = (Point*)malloc(capacity * sizeof(Point));
    
    if (points == NULL) {
        fclose(input);
        fclose(output);
        return 1;
    }
    
    // Читаем координаты точек до конца файла
    int x, y;
    while (fscanf(input, "%d %d", &x, &y) == 2) {
        // Если массив заполнен, увеличиваем его размер
        if (n >= capacity) {
            capacity *= 2;
            points = (Point*)realloc(points, capacity * sizeof(Point));
            if (points == NULL) {
                fclose(input);
                fclose(output);
                return 1;
            }
        }
        
        // Сохраняем точку и вычисляем квадрат расстояния
        points[n].x = x;
        points[n].y = y;
        points[n].distance = x * x + y * y; // квадрат расстояния (без корня)
        n++;
    }
    
    // Сортируем точки по расстоянию до начала координат
    qsort(points, n, sizeof(Point), compare);
    
    // Выводим k ближайших точек в файл
    for (int i = 0; i < k; i++) {
        fprintf(output, "%d %d\n", points[i].x, points[i].y);
    }
    
    // Закрываем файлы
    fclose(input);
    fclose(output);
    
    // Освобождаем память
    free(points);
    
    return 0;
}