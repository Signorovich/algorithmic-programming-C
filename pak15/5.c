#include <stdio.h>

typedef struct {
    long long x, y;
} Point;

Point points[100000];
Point hull[100000]; // Здесь будет храниться выпуклая оболочка
int n, hullSize;

// Функция для определения ориентации тройки точек (p, q, r)
// > 0 если против часовой стрелки (левый поворот)
// < 0 если по часовой стрелке (правый поворот)
// = 0 если коллинеарны
long long orientation(Point p, Point q, Point r) {
    return (q.y - p.y) * (r.x - q.x) - (q.x - p.x) * (r.y - q.y);
}

// Функция для нахождения самой левой нижней точки
int findStartPoint() {
    int start = 0;
    for (int i = 1; i < n; i++) {
        // Если нашли точку левее (x меньше), или
        // если x такой же, но y меньше (ниже)
        if (points[i].x < points[start].x || 
           (points[i].x == points[start].x && points[i].y < points[start].y)) {
            start = i;
        }
    }
    return start;
}

// Алгоритм Джарвиса
void jarvis() {
    hullSize = 0;
    
    // Находим стартовую точку
    int start = findStartPoint();
    int current = start;
    
    do {
        // Добавляем текущую точку в оболочку
        hull[hullSize] = points[current];
        hullSize++;
        
        // Ищем следующую точку, которая дает максимальный левый поворот
        // (минимальный по часовой стрелке относительно текущей)
        int next = -1;
        
        for (int i = 0; i < n; i++) {
            if (i == current) continue; // Пропускаем текущую точку
            
            if (next == -1) {
                // Если следующая еще не выбрана, берем любую
                next = i;
                continue;
            }
            
            // Смотрим ориентацию тройки (current, next, i)
            long long orient = orientation(points[current], points[next], points[i]);
            
            if (orient > 0) {
                // Если левый поворот (против часовой), то i лучше, чем next
                next = i;
            } else if (orient < 0) {
                // Если правый поворот, то next остается лучшим
            } else {
                // Если коллинеарны, выбираем более дальнюю точку
                // Нам нужна самая дальняя точка на прямой
                long long distNext = (points[next].x - points[current].x) * (points[next].x - points[current].x) +
                                     (points[next].y - points[current].y) * (points[next].y - points[current].y);
                long long distI = (points[i].x - points[current].x) * (points[i].x - points[current].x) +
                                  (points[i].y - points[current].y) * (points[i].y - points[current].y);
                
                if (distI > distNext) {
                    next = i;
                }
            }
        }
        
        current = next; // Переходим к следующей точке
        
    } while (current != start); // Пока не вернемся в начало
}

int main() {
    FILE *input = fopen("input.txt", "r");
    FILE *output = fopen("output.txt", "w");
    
    // Читаем количество точек
    fscanf(input, "%d", &n);
    
    // Читаем все точки
    for (int i = 0; i < n; i++) {
        fscanf(input, "%lld %lld", &points[i].x, &points[i].y);
    }
    
    // Строим выпуклую оболочку
    jarvis();
    
    // Выводим результат
    fprintf(output, "%d\n", hullSize);
    for (int i = 0; i < hullSize; i++) {
        fprintf(output, "%lld %lld\n", hull[i].x, hull[i].y);
    }
    
    fclose(input);
    fclose(output);
    
    return 0;
}