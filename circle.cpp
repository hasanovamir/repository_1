#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAGENTA "\033[35m"

int** make_circle (int radius, int *n);
int count_x_max (int radius, int y);
int print (int radius, int** mas);
int swap_string (int** str1, int** str2);

int main (void)
{
    int radius = 25, n = radius + 1;
    int num_of_el = 0;

    int** main_mas = make_circle (radius, &num_of_el);

    //swap_string (&main_mas[10], &main_mas[11]);

    print (radius, main_mas);

    free (main_mas[0]);
    free (main_mas);

    return 0;
}


int** make_circle (int radius, int *n)
{
    int num_of_el = int(4 * radius * radius), y = radius, x_max = 0;

    int** main_mas = (int**)calloc (2 * radius, sizeof (int*));
    int* mas_of_el = (int*)calloc ((int)(4 * radius * radius), sizeof (int));

    for (int i = 0; i < (int)(4 * radius * radius); i++)
    {
        mas_of_el[i] = rand () % 10;
    }

    main_mas[0] = mas_of_el; 

    (*n)++;

    for (int i = 1; i < radius; i++, y--)
    {
        main_mas[i] = main_mas[i - 1] + count_x_max (radius + 1, y);

        *n += count_x_max (radius + 1, y);
    }

    for (int i = 0; i < radius; i++, y--)
    {
        main_mas[i + radius] = main_mas[i - 1 + radius] + count_x_max (radius + 1, y - 1);

        *n += count_x_max (radius + 1, y);
    } 

    return main_mas;
}


int count_x_max (int radius, int y)
{   
    if (y)
    {
        return 2 * (int)sqrt (radius * radius - fabs (y) * fabs (y));
    }
    else
    {
        y = 1;
        return 2 * (int)sqrt (radius * radius - y * y);
    }
}


int print (int radius, int** mas)
{
    int max = 0;

    for (int i = 0; i < radius; i++)
    {
        max = (max > count_x_max (radius + 1, radius - i)) ? max: count_x_max (radius + 1, radius - i);
    }
    
    for (int i = 0; i < radius; i++)
    {
        for (int j = 0; j < (max - count_x_max (radius + 1, radius - i)) * 3 / 2 ; j++)
        {
            printf (" ");
        }

        for (int j = 0; j < count_x_max (radius + 1, radius - i); j++)
        {
            printf ("%2d ", mas[i][j]);
        }

        printf ("\n");
    }

    for (int i = 0; i < radius; i++)
    {
        for (int j = 0; j < (max - count_x_max (radius + 1, - 1 - i)) * 3 / 2; j++)
        {
            printf (" ");
        }
        
        for (int j = 0; j < count_x_max (radius + 1, - i - 1); j++)
        {
            printf ("%2d ", mas[i + radius][j]);
        }

        printf ("\n");
    }

    return 0;
}


int swap_string (int** str1, int** str2)
{
    int* help_str = NULL;

    help_str = *str1;
    *str1 = *str2;
    *str2 = help_str;

    return 0;
}