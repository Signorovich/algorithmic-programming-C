#include <stdio.h>
#include <stdlib.h>

// функция сравнения для qsort — сравнивает два long long
int sravni(const void *a, const void *b) {
    long long x = *(long long *)a;
    long long y = *(long long *)b;
    if (x < y) return -1;
    if (x > y) return 1;
    return 0;
}

int main() {
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);

    int n;
    scanf("%d", &n);

    if (n <= 0) {
        printf("0\n");
        return 0;
    }

    // выделяем память под массив
    long long *a = (long long*)malloc(n * sizeof(long long));

    // считываем числа
    for (int i = 0; i < n; i++) {
        scanf("%lld", &a[i]);
    }

    // сортируем
    qsort(a, n, sizeof(long long), sravni);

    // теперь будем искать уникальные элементы
    long long *unik = (long long*)malloc(n * sizeof(long long));

    // cnt — счётчик уникальных
    int cnt = 0;

    // пробегаем по отсортированному массиву
    for (int i = 0; i < n; i++) {
        // если это первый элемент, точно уникальный
        if (i == 0) {
            unik[cnt] = a[i];
            cnt++;
        }
        else 
        {
            // если текущий != предыдущего, новый уникальный
            if (a[i] != a[i-1]) {
                unik[cnt] = a[i];
                cnt++;
            }
            // иначе, пропускаем (дубликат)
        }
    }

    // выводим сначала количество уникальных
    printf("%d\n", cnt);

    for (int i = 0; i < cnt; i++) {
        printf("%lld\n", unik[i]);
    }

    free(a);
    free(unik);

    

    return 0;
}