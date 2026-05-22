#include <stdio.h>

void bubblesort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    int res1 = 0, res2 = 0, res3 = 0, res4 = 0, res5 = 0;
    int arr[m][2];
    int prov[n];
    int prov1[n];
    int ans[6];
    for (int i = 0; i < 6; i++) ans[i] = 0;
    
    for (int i = 0; i < m; i++) scanf("%d %d", &arr[i][0], &arr[i][1]);
    
    // ------------ условие 1
    int is_function = 1;
    for (int i = 0; i < m; i++) 
    {
        int cnt1 = 0;
        for (int j = 0; j < m; j++) 
        {
            if (arr[i][0] == arr[j][0]) 
            {
                if (arr[i][1] != arr[j][1]) 
                { // если одинаковые x но разные y, то досрочное завершение
                    is_function = 0;
                    break;
                }
            }
        }
        if (!is_function) break;
    }
    
    if (!is_function) {
        printf("%d",0);
        return 0;
    }
    ans[1] = 1;

    // ------------ 2 условие
    int everywhere = 1;
    for (int x = 1; x <= n; x++) {
        int found = 0;
        for (int i = 0; i < m; i++) { // все ли x прописаны в парах
            if (arr[i][0] == x) {
                found = 1;
                break;
            }
        }
        if (!found) {
            everywhere = 0;
            break;
        }
    }
    if (everywhere) ans[2] = 1;

    // ------------ 3 условие
    int injective = 1;
    for (int i = 0; i < m; i++) {
        int y_count = 0;
        for (int j = 0; j < m; j++) {
            if (arr[i][1] == arr[j][1]) { // не повторяются ли y
                y_count++;
            }
        }
        if (y_count > 1) {
            injective = 0;
            break;
        }
    }
    if (injective) ans[3] = 1;

    // ------------ 4 условие
    int surjective = 1;
    for (int y = 1; y <= n; y++) {
        int found = 0;
        for (int i = 0; i < m; i++) { // все ли y прописаны
            if (arr[i][1] == y) {
                found = 1;
                break;
            }
        }
        if (!found) {
            surjective = 0;
            break;
        }
    }
    if (surjective) ans[4] = 1;

    // ------------ 5 условие
    if (ans[3] && ans[4]) ans[5] = 1;

    for (int i = 1; i <= 5; i++) {
        if (ans[i]) {
            if (i == 1) {
                printf("%d", i);
            } else {
                printf(" %d", i);
            }
        }
    }

    return 0;
}