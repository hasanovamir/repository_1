#include <stdio.h>
#include <stdlib.h>

int my_getline (char** ptr, int* n, FILE* stream);

int main (void)
{
    FILE* stream = fopen ("text.txt", "r+");
    int n = 10;
    char* str_1 = (char*)malloc (n);

    my_getline (&str_1, &n, stream);

    fclose(stream);

    puts (str_1);

    free (str_1);

    return 0;
}


int my_getline (char** ptr, int* n, FILE* stream)
{
    if (*ptr == NULL)
    {
        *ptr = (char*)malloc (*n);
    }

    int position = 0;
    int symvol = 0;

    while ((symvol = fgetc (stream)) != EOF)
    {
        if (symvol == '\n')
        {
            break;
        }

        if ( position + 1 == *n)
        {   
            *n += 20;
            *ptr = (char*)realloc (*ptr, *n);
        }

        (*ptr)[position] = symvol;

        position++;
    }

    if (symvol == EOF)
    {
        return -1;
    }

    (*ptr)[position] = '\0';

    return position;
}