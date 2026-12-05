#include <stdio.h>
#include <stdlib.h>

int main()
{
    char c = 'a';
    printf("\nEscribe un caracter:");
    scanf("%c",&c);
    if(c >= 'A' && c <= 'Z')
    {
        int i = (int)c;
        printf("\n -%c[%i] es Mayuscuala, su version en Minusculas es %c", c,i, c + 32);
    }
    if(c >= 'a' && c <= 'z')
    {
        int i = (int)c;
       printf("\n -%c[%i] es Minuscula, su version en Mayusculas es %c", c,i, c - 32);
    }
    return 0;
}
