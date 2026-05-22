#include <stdio.h>
#include <stdlib.h>
int main()
{
    FILE *input,*output;
    int n,m;
    
    input = fopen("input.txt","rb");
    output = fopen("output.txt","wb");

    fread(&n,4,1,input);//считаем первые 4 байта - n

    //создаем массив для хранения L(длина) каждого символа алфавита
    int *len_c = malloc(n * sizeof(int));
    //создаем массив, где будет храниться биты самого символа
    unsigned char **bits_of_sim = malloc(n * sizeof(unsigned char*));

    for(int i = 0;i<n;i++)
    {
        //читаем длину кода (L)
        fread(&len_c[i],4,1,input);

        //выделяем память для хранения битов символа
        bits_of_sim[i] = malloc(len_c[i] * sizeof(unsigned char));

        //читаем биты
        for(int j = 0;j < len_c[i];j++)
        {
            unsigned char bit;
            fread(&bit,1,1,input);
            bits_of_sim[i][j]=bit;
        }
    }
    //читаем длину текста M
    fread(&m,4,1,input);

    unsigned char *bits_text = malloc(10000000); // буффер для битов текста
    int bitCNT = 0;

    for(int i = 0;i < m;i++)
    {
        unsigned short sym;
        fread(&sym,2,1,input);

        int len = len_c[sym];//берет длину символа, взятый из алфавита
        for(int j = 0;j<len;j++)
        {
            bits_text[bitCNT] = bits_of_sim[sym][j];//добавляет в буфер все биты символа в алфавите
            bitCNT++;
        }
    }

    //доабавление 0 для кратности
    int b_8 = (8 - (bitCNT % 8)) % 8;
    for(int i = 0; i < b_8;i++)
    {
        bits_text[bitCNT] = 0;
        bitCNT++;
    }

    // из бит в байты и little end
    int Bcnt = bitCNT / 8;
    for(int i = 0; i< Bcnt;i++)
    {
        unsigned char byte = 0;
        for(int j = 0; j<8;j++){
        int bit_index = i * 8 + j;
            if (bits_text[bit_index] == 1) {
                byte |= (1 << j);  // Устанавливаем j-й бит
            }
        }
        fwrite(&byte,1,1,output);

    }
    fclose(input);
    fclose(output);
    return 0;
}