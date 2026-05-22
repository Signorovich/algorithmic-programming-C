#include <stdio.h>

int main() {
    int a1, a2, b1, b2, c1, c2,i;
    i = 0;
    scanf("%d %d %d %d %d %d", &a1, &a2, &b1, &b2, &c1, &c2);
    while (i < 2) { // создаем циклы for чтобы рассмотреть случай без поворота прямоугольников и случай после переворота
        int A = i ? a2 : a1;
        int B = i ? a1 : a2;  
        
            for (int pov_b = 0;pov_b<2;pov_b++){
                int bw = pov_b? b2 : b1; 
                int bh = pov_b ? b1 : b2;

                    for (int pov_c = 0; pov_c < 2; pov_c++) {
                        int cw = pov_c ? c2 : c1;  
                        int ch = pov_c ? c1 : c2;  


                        if ((bw + cw <= A && bh <= B && ch <= B) || (bw <= A && cw <= A && bh + ch <= B) || (bw + cw <= A && bh + ch <= B) || (bw + ch <= A && bh + cw <= B)) {     
                        // первый вариант рассматривает когда оба прямоугольника вертикально стоят, второй вариант для горизонтали, третий и четвертый это комбинированный где один прямоугольник вертикальный, а другой горизонтальный и наоборот    
                    printf("YES");
                    return 0;
                    }
            }

    }
i +=1;
}
printf("NO");
return 0;
}