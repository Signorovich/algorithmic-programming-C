#include <stdio.h>

int main() {
    FILE *in = fopen("input.txt", "r");
    FILE *out = fopen("output.txt", "w");

    if (in == NULL || out == NULL) return 0;

    char line[105];
    // Читаем строку 
    if (fgets(line, sizeof(line), in) == NULL) {
        fclose(in);
        fclose(out);
        return 0;
    }

    int in_quotes = 0;   // 0  снаружи кавычек, 1 если внутри
    int arg_started = 0; // 0 аргумент еще не начали писать, 1 то пишем

    for (int i = 0; line[i] != '\0' && line[i] != '\n' && line[i] != '\r'; i++) {
        char c = line[i];

        if (c == '"') {
            // Переключаем состояние
            in_quotes = !in_quotes;
            
            // Если кавычка открывает новый аргумент, ставим скобку
            if (in_quotes && !arg_started) {
                fprintf(out, "[");
                arg_started = 1;
            }
            continue; // Саму кавычку не печатаем
        }

        // Если встретили пробел и мы не в кавычках
        if (c == ' ' && !in_quotes) {
            if (arg_started) {
                fprintf(out, "]\n"); // Закрываем текущий аргумент
                arg_started = 0;
            }
        } else {
            // Если это буква/цифра или пробел внутри кавычек
            if (!arg_started) {
                fprintf(out, "[");
                arg_started = 1;
            }
            fputc(c, out);
        }
    }

    // Если в конце строки остался открытый аргумент то закрываем его
    if (arg_started) {
        fprintf(out, "]\n");
    }

    fclose(in);
    fclose(out);
    return 0;
}