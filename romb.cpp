#include <stdio.h>
#include <stdlib.h>

int** make_romb (int n);
int print (int** romb_pointer, int n);

int main (void)
{
    int n = 31;

    int** romb = make_romb (31);

    int num_of_el = (n / 2) * (n / 2) + ((n + 1) / 2) * ((n + 1) / 2);

    for (int i = 0; i < num_of_el; i++)
    {
        romb[0][i] = i;
    }

    print (romb, n);

    free (romb[0]);
    free (romb);

    return 0;
}


int** make_romb (int n)
{
    int* romb = NULL;
    int** romb_pointer = NULL;

    int num_of_el = (n / 2) * (n / 2) + ((n + 1) / 2) * ((n + 1) / 2);

    romb = (int*)calloc (num_of_el, sizeof (int));
    romb_pointer = (int**)calloc (n, sizeof (int*));

    int half = n / 2;

    for (int i = 0; i < half + 1; i++)
    {
        romb_pointer[i] = romb + i * i;
    }

    for (int i = half - 1, count = half + 1; count < n; i--, count++)
    {
        romb_pointer[count] = romb + num_of_el - i * i - 2 * i - 1;
    }

    return romb_pointer;
}


int print (int** romb_pointer, int n)
{
    int num_of_el = (n / 2) * (n / 2) + ((n + 1) / 2) * ((n + 1) / 2);
    int half = n / 2;

    for (int i = 0; i < half + 1; i++)
    {
        printf ("%d\t", i);
        
        for (int j = 0; j < half - i; j++)
        {
            printf ("    ");
        }

        for (int j = 0; j < 2 * i + 1; j++)
        {
            printf ("%3d ", romb_pointer[i][j]);
        }

        printf ("\n");
    }
    for (int count = half + 1; count < n; count++)
    { 
        printf ("%d\t", count);

        for (int j = 0; j < count - half; j++)
        {
            printf ("    ");
        }

        for (int j = 0; j < (n - count - 1) * 2 + 1; j++)
        {
            printf ("%3d ", romb_pointer[count][j]);
        }
        printf ("\n");
    }

    return 0;
}