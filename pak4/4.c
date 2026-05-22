#include <stdio.h>
#include <string.h>

int CalcLetters(char *istr, int *lovcnt, int *uppcnt, int *digits)
{
    *lovcnt = *uppcnt = *digits = 0;
    int len = 0;
    while (*istr != '\0')
    {
        if (*istr >= 'a' && *istr <= 'z') *lovcnt += 1;//буквы нижнего регистра
        else if (*istr >= 'A' && *istr <= 'Z') *uppcnt += 1;//буквы верхнего регистра
        else if (*istr >= '0' && *istr <= '9') *digits += 1;//цифры
        istr++;
        len++;
    }
    return len;
}

int main()
{
    int cnt = 0;
    int low, high, dig;
    
    char arr[102];
    char strings[10000][102];
    
    FILE *input_file = fopen("input.txt", "r");
    
    FILE *output_file = fopen("output.txt", "w");
    
    for (int i = 0; i < 10000; i++)
    {
        if (fgets(arr, sizeof(arr), input_file) == NULL) break;
        
        size_t len = strlen(arr);
        if (len > 0 && (arr[len-1] == '\n' || arr[len-1] == ' ')) {arr[len-1] = '\0';len--;}
        //если конец строки имеет пробел, перевод строки или строка пустая, то добавляем нулевой символ
        

        strcpy(strings[i], arr);
        cnt += 1;
        
    }
    
    fclose(input_file);
    
    for (int i = 0; i < cnt; i++)
    {
        int len = CalcLetters(strings[i], &low, &high, &dig);
        fprintf(output_file, "Line %d has %d chars: %d are letters (%d lower, %d upper), %d are digits.\n", 
                i+1, len, low+high, low, high, dig);
    }
    
    fclose(output_file);
    
    return 0;
}