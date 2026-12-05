#include <stdio.h>
#include <stdlib.h>
#define TAM 5
int main()
{
    int a[TAM];
    for(int i = 0;i < TAM;i++)
    {
        printf("\nValor a [%i]=%i",i,a[i]);
    }
    for(int i = 0;i < TAM;i++)
    {
        a[i] = 178;
    }
    printf("\n----------------------\n");
    for(int i = 0;i < TAM;i++)
    {
        printf("\nValor a [%i]=%i",i,a[i]);
    }
    return 0;
}
