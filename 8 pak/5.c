#include <stdio.h>
#include <stdlib.h>

long long absll(long long x) {
    return x < 0 ? -x : x;
}

int main() {
    int N;
    scanf("%d", &N);
    long long *a = malloc(N * sizeof(long long));
    for (int i = 0; i < N; i++) {
        scanf("%lld", &a[i]);
    }

    int q;
    scanf("%d", &q);

    while (q--) {
        long long y;
        scanf("%lld", &y);

        int l = 0, r = N - 1; //сортировка слиянием
        while (l < r) {//находит самый минимальный элемент >y
            int mid = (l + r) / 2;
            if (a[mid] < y)
                l = mid + 1;
            else
                r = mid-1;
        }

        // сравнивается два элемента массива, который слева(a[l-1] - y) и справа(a[l])
        int best_idx = l;
        long long best_dist = absll(a[l] - y);

        if (l > 0) {
            long long d = absll(a[l - 1] - y);
            if (d < best_dist) {
                best_dist = d;
                best_idx = l - 1;
            }
        }

        printf("%d %lld\n", best_idx, best_dist);
    }

    free(a);
    return 0;
}