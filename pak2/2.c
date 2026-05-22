#include <stdio.h>
int per(char a)
{
    if (a >= '0' && a <= '9') return a - '0';
    if (a >= 'a' && a <= 'f') return a - 'a' + 10;
    if (a >= "A" && a <= "F") return a - 'A' + 10; // перевод из 16 в 10ричную
    return -1;
    
}
int main()
{
    char ch;
    int k = 0;
    char c1,c2,c3,c4,c5,c6,c7;

    c1 = getchar();
    if (c1 == '\n' || c1 == EOF) {
        printf("%d %d %d",-1,-1,-1);
        return 0;
    }
    c2 = getchar();
    if (c2 == '\n' || c2 == EOF) {
        printf("%d %d %d",-1,-1,-1);
        return 0;
    }
    c3 = getchar();
    if (c3 == '\n' || c3 == EOF) {
        printf("%d %d %d",-1,-1,-1);
        return 0;
    }
    c4 = getchar();
    if (c4 == '\n' || c4 == EOF) {
        printf("%d %d %d",-1,-1,-1);
        return 0;
    }
    c5 = getchar();
    if (c5 == '\n' || c5 == EOF) {
        printf("%d %d %d",-1,-1,-1);
        return 0;
    }
    c6 = getchar();
    if (c6 == '\n' || c6 == EOF) {
        printf("%d %d %d",-1,-1,-1);
        return 0;
    }
    c7 = getchar();
    if (c7 != '\n') {printf("%d %d %d",-1,-1,-1); return 0;
    }

    if (per(c1) != -1 && per(c2) != -1 && per(c3) != -1 && per(c4) != -1 && per(c5) != -1 && per(c6) != -1){

        printf("%d %d %d",per(c1)*16 + per(c2),per(c3) * 16 + per(c4), per(c5) * 16 + per(c6));
    }
        
    else printf("%d %d %d",-1,-1,-1);
    return 0;


    

}