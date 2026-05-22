#include <stdio.h>
#include <stdint.h>

int main() {
    // Открываем бинарные файлы
    FILE *input_file = fopen("input.txt", "rb");
    FILE *output_file = fopen("output.txt", "wb");
    
    
    unsigned char bytes[4];
    
    fread(bytes, 1, 4, input_file);
    
    uint32_t n_big = ((uint32_t)bytes[0] << 24) | // перенос байта чтоб выдавал нужное число
                     ((uint32_t)bytes[1] << 16) | 
                     ((uint32_t)bytes[2] << 8) | 
                     bytes[3];
    
    uint32_t n_little = ((uint32_t)bytes[3] << 24) | // перенос наоборот т.к. little end
                        ((uint32_t)bytes[2] << 16) | 
                        ((uint32_t)bytes[1] << 8) | 
                        bytes[0];
    
    int big_end;
    uint32_t n;
    
    if (n_big >= 1 && n_big <= 10000) { // проверка N на big end или little
        big_end = 1;
        n = n_big;
    } else {
        big_end = 0;
        n = n_little;
    }
    
    int64_t sum = 0;// делаем 64 бит, чтоб избежать переполнения
    
    for (uint32_t i = 0; i < n; i++) {
        fread(bytes, 1, 4, input_file);
        
        uint32_t num;
        if (big_end) {
            num = ((uint32_t)bytes[0] << 24) | 
                  ((uint32_t)bytes[1] << 16) | 
                  ((uint32_t)bytes[2] << 8) | 
                  bytes[3];
        } else {
            num = ((uint32_t)bytes[3] << 24) | 
                  ((uint32_t)bytes[2] << 16) | 
                  ((uint32_t)bytes[1] << 8) | 
                  bytes[0];
        }
        
        int32_t signed_num = (int32_t)num; // приводим число в 32 битовое значение
        sum += signed_num;
    }
    
    uint32_t result = (uint32_t)sum;
    if (big_end) {
        // с помощью побитового умножения (& 0xFF) мы берем ровно 8 бит = 1 байт
        bytes[0] = (result >> 24) & 0xFF; //перевод результата из 10чной системы в 4 байта
        bytes[1] = (result >> 16) & 0xFF;
        bytes[2] = (result >> 8) & 0xFF;
        bytes[3] = result & 0xFF;
    } else {
        bytes[0] = result & 0xFF;
        bytes[1] = (result >> 8) & 0xFF;
        bytes[2] = (result >> 16) & 0xFF;
        bytes[3] = (result >> 24) & 0xFF;
    }
    
    // Записываем бинарные данные
    fwrite(bytes, 1, 4, output_file);
    
    fclose(input_file);
    fclose(output_file);
    
    return 0;
}