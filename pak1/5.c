#include <stdio.h>

int main() {
    int a, b,res3,reminder;
    double ch1,ch2;
    scanf("%d %d", &a, &b);
    
    int res1 = (a < 0 && b >0 && a%b!=0)?(a/b)-1:(a/b);   //     первое число
    
    int res2 = (a % b !=0 && a > 0 && b > 0)?(a/b)+1:(a/b); // второе число
    
    res3 = a / b;// третье число
    
    reminder = a % b;// четвертое число
    if (reminder < 0) reminder += b;
    
    printf("%d %d %d %d\n", res1, res2, res3, reminder);
    
    return 0;
}