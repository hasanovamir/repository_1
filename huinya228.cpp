#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
// strchr(pointer, symvol) - первое вхожение символа возвращает указатель на первое вхождение symvol

// strcpy(str1, str2) , буквально отчищает строку 1 и дублирует в нее строку 2 
// оставшаяся для заполняется \0

// strncpy(str1, str2, n) дублирует первып n 

//strcat(str1, str2) (конкатенация), объеденение строк, вместо \0 в str1 вставляет str2 
//возвращает указатель на str1

//char *fgets(char *str, int num, FILE *stream) считывает из файла строку длиной n, возвращает указатель на str
//FILE* file = fopen ("file.txt", "r")

// strdup(char* str) создает копию во временной памяти с помощью malloc и возвращает ее адрес

//getline(&buffer,&size,stdin) 
//&buffer is the address of the first character position where the input string will be stored
//&size адрес размера влдных данных
int main (void) 
{ 
    // const char* str1 = "This is main string i guess";
    // const char* str2 = "main string";
    // char* pointer = strstr(str1, str2);
    // printf ("%p", pointer);
    // printf ("%s", pointer);
    // printf ("%d", atoi ("123privet"));
    // char string[] = "-512salam";
    // int i = 0, num = 0;
    // char minus = '0';
    // if (string[0] == '-')
    // {
    //     minus = '-';
    //     i++;
    // }
    // while (1)
    // {
    //     if (string[i] >= 48 && string[i] <= 57 )
    //     {
    //         i++;
    //     }
    //     else
    //     {
    //         break;
    //     }
    // }
    // if (minus == '-')
    // {
    //     i--;
    //     for (int j = 1; i > 0; i--, j++)
    // {
    //     num -= (int) pow (10, i-1) * (string[j] - 48);
    // }
    // }
    // else
    // {
    //     for (int j = 0; i > 0; i--, j++)
    //     {
    //         num += (int) pow (10, i-1) * (string[j] - 48);
    //     }
    // }
    // printf ("%d", num);
    free (NULL);
    fclose (NULL);
    //fputc fwride fread
    return 0;
}
//fread: size_t fread (void* ptrvoid, size_t size, size_t count, FILE* filestream) возвращает size_t readed_count
//fputc: int fputc ( int character, FILE * filestream ) character передается номер символа типом int, возвращает символ которяый вписан
//или EOF в случае ошибки и идентификатор ошибки
//fwrite: size_t fwrite( const void * ptrvoid, size_t size, size_t count, FILE * filestream );