#include <stdio.h>

int main() 
{
    int x,y,z;
    scanf("%d %d %d",&x,&y,&z);
    if (x > 0 && y > 0 && z > 0) printf("%d",2 * x * y + 2 * y * z + 2 * x * z);
    else if (x < 1) printf("%d",-1);
    else if (y < 1) printf("%d",-2);
    else if (z < 1) printf("%d", -3);
}