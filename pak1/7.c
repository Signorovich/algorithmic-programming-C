#include <stdio.h>
int main()
{
    float n,m,p,k,l,etazh;
    scanf("%f %f %f %f %f",&n,&m,&p,&k,&l);


    int cnt_kv = ((int)m % (int)((p-1) * l + k) != 0) ?(int)m / (int)((p-1) * l + k) + 1 : (int)m / (int)((p-1) * l + k); // количество квартир на этаже
    int pod = ((int)n % (int)(cnt_kv * l) != 0) ?(int)n / (int)(cnt_kv * l) + 1 : (int)n / (int)(cnt_kv * l);    // вычисление первого номера т.е. номер подъезда
    printf("%d ", pod);
    

    int b = (n-1) / cnt_kv;
    etazh = (b % (int)l)+1;     // переменная для вычисления этажа искомой квартиры
                        
    printf("%d",(int)etazh);
return 0;
}