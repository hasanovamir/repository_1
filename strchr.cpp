#include <stdio.h>

const char* my_strchr (const char* str, int symol);

int main (void)
{
    char str[] = "printf salam";
    if (my_strchr (str, 'k') != NULL)
    {
        printf("%p\n", my_strchr (str, 'm'));
        printf("%c", *my_strchr (str, 'm'));
    }
    else
    {
        printf("ne nashlo(");
    }
    return 0;
}


const char* my_strchr (const char* str, int symvol)
{
    int i = 0;

    while (str[i] != '\0')
    {
        if (str[i] == symvol)
        {
            return str + i;
        }
        i++;
    }

    return NULL;
}