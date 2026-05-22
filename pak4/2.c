#include <stdio.h>
#include <string.h>
void reverse(char *start, int len) // функция, переворачивующая строку наоборот
{
    char *end = start + len - 1;

    
            for(int i = 0;i < len / 2;i++)
            {
                char temp = *start;
                *start = *end;
                *end = temp;
                start++;
                end--;
            }
     
}
int main()
{
    int n;
    scanf("%d",&n);
    getchar();
    char arr[102];
    char strings[n][102]; // массив, сохраняющий в себе все строки, в будущем будет хранить уже перевернтуые
    for (int i = 0; i < n;i++)
    {
        if (fgets(arr,sizeof(arr),stdin) != NULL)
        {
            int len = strlen(arr);
            if (len > 0 && arr[len-1] == '\n')// условие, которое убирает ненужные переходы на строку
            arr[len-1] = '\0';
            len--;
        }
        strcpy(strings[i],arr); // копирует строку с ввода в массив
    }
    for (int i = 0;i<n;i++)
    {
        int len = strlen(strings[i]);
        reverse(strings[i],len); // переворот строки
        printf("%s\n",strings[i]);
    }
    

    return 0;
}