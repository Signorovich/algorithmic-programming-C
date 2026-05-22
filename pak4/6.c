#include <stdio.h>
#include <string.h>
int  readTime(char *iStr, int *oHours, int *oMinutes, int *oSeconds)
{
    int count = sscanf(iStr, "%d%*[^0-9]%d%*[^0-9]%d", oHours,oMinutes,oSeconds);
    char *prov = strchr(iStr,'|');
    if (count==3) if( 23 >= *oHours  && *oHours >= 0 && 59 >= *oMinutes &&  *oMinutes >= 0 && 59 >= *oSeconds && *oSeconds >= 0 && prov == NULL)
    {
        return 1;
    }
    if (count==2) if (23 >= *oHours  && *oHours >= 0 && 59 >= *oMinutes &&  *oMinutes >= 0) return 1;
    if (count==1) if (23 >= *oHours  && *oHours >= 0) return 1;
    if (oHours == NULL) return 1;
    if (oMinutes == NULL) return 1;
    if (oSeconds == NULL) return 1;
    
}

int main() {
    char input[100];
    int h1=0, h2=0, m1=0,m2=0,s1=0,s2;
    
    
    fgets(input, sizeof(input), stdin);
    
    int count = readTime(input,&h1,&m1,&s1);
    printf("%d %d %d %d\n",count,h1,m1,s1);

    count = readTime(input,&h1,&m1,NULL);
    printf("%d %d %d\n",count,h1,m1);

    count = readTime(input,&h1,NULL,NULL);
    printf("%d %d",count,h1);
    
        
    
    
    return 0;
}