#include <stdio.h>
#include <math.h>
#include <limits.h>
#include <float.h>

int* table_1 (void);
int table_2 (void);

int main (void)
{
    printf ("%s", *table_1 ());

    return 0;
}

int* table_1 (void)
{
    printf ("type        size\t\t min\t\t      max\t   min(macros)\t\tmax(macros)\n");
    printf ("char          %d %20d %20d %20d %20d\n", sizeof(char), -128, 127, CHAR_MIN, CHAR_MAX);
    printf ("int           %d %20d %20d %20d %20d\n", sizeof(int), -(int)pow (2, 31), (int)pow (2, 31)-1,
    INT_MIN, INT_MAX);
    printf ("unsigned int  %d %20d %20u %20d %20u\n", sizeof(unsigned int), 0, (unsigned int)pow (2, 32) - 1,
    0, UINT_MAX);
    printf ("float         %d %20f %20E %20E %20E\n", sizeof(float), 3.14159, 3.14159, FLT_MIN, FLT_MAX);
    printf ("long long int %d %20lld %20lld %20lld %20lld\n", sizeof(long long int),
    -(long long int)pow (2, 63), (long long int)pow (2, 63)-1, LONG_LONG_MIN, LONG_LONG_MAX);
    int i = 52;
    printf("%p\n", &i);
    return &i;
}

int table_2 (void)
{
    return 0;
}