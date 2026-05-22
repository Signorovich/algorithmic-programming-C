#include <stdio.h>

int main() {
    int p, q;
    long long ch_10 = 0;
    char c;
    
    scanf("%d %d", &p, &q);
    
    while ((c = getchar()) == ' ') {} // пропускаем пробелы пока не дойдем до n
    
    while (c != '\n' && c != EOF) {
        int n;
        if (c >= '0' && c <= '9') n = c - '0';  
        else if (c >= 'a' && c <= 'z') n = c - 'a' + 10;  
        else break;
           
        
        ch_10 = ch_10 * p + n; // перевод в 10-чную
        c = getchar();
    }
    
    long long max_step = 1;
    if (ch_10 > 0) {
        while (max_step <= ch_10 / q) { // нахождение максимальной степени q
            max_step *= q;
        }
    } else {
        printf("0\n");
        return 0;
    }
    
    while (max_step > 0) {
        long long ch_q = ch_10 / max_step; //перевод из 10-чной в q-чную
        ch_10 %= max_step;
        max_step /= q;
        
        if (ch_q < 10) {
            printf("%lld", ch_q);
        } else {
            printf("%c",'a' + ch_q - 10);
        }
    }
    return 0;
}