#include <stdio.h>
int main() {
    int a;
    scanf("%d",&a);
    if (a < 2)
    {
        printf("NO");
        return 0;
    }
    for(int i = 2;i*i <= a;i++)
    {
    if (a % i == 0) 
    {
    printf("NO");
    return 0;
    }
    
    }
    printf("YES");
    return 0; 
}