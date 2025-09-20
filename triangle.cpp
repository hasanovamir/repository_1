#include <stdio.h>

int main (void)
{
    int massive[81] = {};

    for (int j = 0; j < sizeof (massive) / sizeof (massive[0]); j++)
    {
        massive[j] = j;
    }

    int* pointer_massiv[9] = {};

    for (int i = 0; i < sizeof (pointer_massiv) / sizeof (pointer_massiv[0]); i++)
    {
        pointer_massiv[i] =  massive + i * i;
    }

    for (int count = 0; count < sizeof (pointer_massiv) / sizeof (pointer_massiv[0]); count++)
    {
        //printf ("%d\t", count + 1);
        for (int g = 0; g < (9 - count) - 1; g++)
        {
            printf ("   ");
        }
        
        for (int k = 0; k < count * 2 + 1; k++)
        {
            printf ("%2d ", pointer_massiv[count][k]);
        }

        printf ("\n");
    }

    return 0;
}
dfghjkjhgfdsfghjk