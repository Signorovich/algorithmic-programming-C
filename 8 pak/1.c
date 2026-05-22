#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct {
    char *data;
}array;
int main()
{
    
    int n,cnt = 0;
    scanf("%d",&n);
    array *masivs = malloc(n* sizeof(array));
    
    for (int i = 0;i<n;i++){
    int zapros;
    char *arr = NULL;
    scanf("%d",&zapros);
    if (zapros == 0)
    {
        int len;
        scanf("%d",&len);
        masivs[cnt].data = malloc((len+1) * sizeof(char));
        scanf("%s",masivs[cnt++].data);
    }

    if (zapros == 1) {
        int id;
        scanf("%d",&id);
        free(masivs[id].data);
    }

    if (zapros == 2)
    {
        int id;
        scanf("%d",&id);
        printf("%s\n",masivs[id].data);
    }
    
    if (zapros == 3)
    {
        int id, count = 0;
        scanf("%d",&id);
        char sym;
        scanf(" %c",&sym);
        for(int j = 0;j < strlen(masivs[id].data);j++)
        {
            if (sym == masivs[id].data[j]) count++;
        }
        printf("%d\n",count);
    }
    }
    return 0;
}