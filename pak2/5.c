#include <stdio.h>

int main() {
    int N;
    scanf("%d", &N);
    
    int c;
    
    int byte = 0;
    int bit_pos = 0;

    do{
    c = getchar();
    }
    while (c != '\n' && c != EOF); // пропуск всех пробелов и переходов на новую строку
    
    for (int i = 0; i < N; i++) {
        c = getchar();

        
        int bit_value;
        if (c == '0') {
            bit_value = 0;
        } else {
            bit_value = 1;
        }
        
        if (bit_value == 1) {
            if (bit_pos == 0) byte += 1;
            else if (bit_pos == 1) byte += 2; // сопоставляя позицию бита и условие что он равен 1, мы прибавляем к байту числа, относительно позиции бита
            else if (bit_pos == 2) byte += 4;
            else if (bit_pos == 3) byte += 8;
            else if (bit_pos == 4) byte += 16;
            else if (bit_pos == 5) byte += 32;
            else if (bit_pos == 6) byte += 64;
            else if (bit_pos == 7) byte += 128;
        }
        
        bit_pos++;
        
        if (bit_pos == 8 || i == N-1) { // проверка если байт дошел до 8 или это последний бит в строке
            printf("%d ", byte);
            byte = 0;
            bit_pos = 0;
        }
    }
    
    return 0;
}