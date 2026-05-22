#include <stdio.h>
#include <string.h>
char *concat(char *pref, char *suff)
{
    static char result[100001];
    strcpy(result,pref);//копирует pref в результ
    strcat(result,suff);//добавляет в конец результ suff
    return result;
    
}
int main()
{
    int n;
    scanf("%d",&n);
    getchar();
    char arr[101];
    char string[n][101];
    
    for (int i = 0;i<n;i++)
    {
    fgets(arr,sizeof(arr),stdin);
    if (arr[strlen(arr) - 1] == '\n') arr[strlen(arr)-1] = '\0';
    strcpy(string[i],arr);
    }
    
    char *comb = string[0];
    //переменная, которая сохраняет в себя первое слово
    for (int i = 0;i<n-1;i++)
    {
    comb = concat(comb,string[i+1]);
    //цикл, который склеивает постепенно каждое слово
    }
    printf("%s",comb);
    return 0;
}