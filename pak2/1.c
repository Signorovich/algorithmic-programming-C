#include <stdio.h>

int main() {
    char c1, c2, c3, c4, c5,c6, c7, c8, c9, c10;
    char ch;
    int len = 0,cnt = 0;
    while((ch = getchar()) != '\n' && ch != EOF)
    {
    len++;
    switch (len){
        case 1: c1 = ch; break;
        case 2: c2 = ch; break;
        case 3: c3 = ch; break;
        case 4: c4 = ch; break;
        case 5: c5 = ch; break;
        case 6: c6 = ch; break;
        case 7: c7 = ch; break;
        case 8: c8 = ch; break;
        case 9: c9 = ch; break;
        case 10: c10 = ch; break;
    }
}
    if ((c1 == 'T' || c1 == 'S') && len == 1){
        printf("Ambiguous");
        return 0;
    }
    if (len <= 6 && c1 == 'M') {
        cnt = 0;
        if (c1 == 'M') cnt++;
        if (c2 == 'o') cnt++;
        if (c3 == 'n') cnt++;
        if (cnt == len) {
            printf("%d",1);
            return 0;
        }
    }
    if (len <= 7 && c1 == 'T') {
        cnt = 0;
        if (c1 == 'T') cnt++;
        if (c2 == 'u') cnt++;
        if (c3 == 'e') cnt++;
        if (cnt == len) {
            printf("%d",2);
            return 0;
        }
    }
    if (len <= 9 && c1 =='W') {
        cnt = 0;
        if (c1 == 'W') cnt++;
        if (c2 == 'e') cnt++;
        if (c3 == 'd') cnt++;
        if (cnt == len) {
            printf("%d",3);
            return 0;
        }
    }
    
    if (len <= 8 && c1 == 'T') {
        cnt = 0;
        if (c1 == 'T') cnt++;
        if (c2 == 'h') cnt++;
        if (c3 == 'u') cnt++;
        if (cnt == len) {
            printf("%d",4);
            return 0;
        }
    }
    
    if (len <= 6 && c1 == 'F') {
        cnt = 0;
        if (c1 == 'F') cnt++;
        if (c2 == 'r') cnt++;
        if (c3 == 'i') cnt++;
        if (cnt == len) {
            printf("%d",5);
            return 0;
        }
    }
    
    if (len <= 8 && c1 == 'S') {
        cnt = 0;
        if (c1 == 'S') cnt++;
        if (c2 == 'a') cnt++;
        if (c3 == 't') cnt++;
        if (cnt == len) {
            printf("%d",6);
            return 0;
        }
    }
    
    if (len <= 6 && c1 == 'S') {
        cnt = 0;
        if (c1 == 'S') cnt++;
        if (c2 == 'u') cnt++;
        if (c3 == 'n') cnt++;
        if (cnt == len) {
            printf("%d",7);
            return 0;
        }
    }
    printf("Invalid");
    return 0;
}