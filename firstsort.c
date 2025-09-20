#include <stdio.h>//enum с возвращаемыми значениями
#include <stdlib.h>
#include <ctype.h>
#include <string.h>//передача констов
#include <sys/stat.h>
#include <assert.h>
//make my assert через ifdef
// #define NDEBUG
// #ifdef NDEBUG
// #define MYASSERT
struct contecst 
{
    int num_of_el;
    int num_of_lines;
    int readed_val;
    char* elements_array;
    char** line_array;
    FILE* readable_file;
    FILE* writable_file;
};

enum is_boundary_cond 
{
    NOONEEND = -2,
    LEFTEND  = -1,
    BOTHEND  =  0,
    RIGHTEND =  1
};

// enum func_status
// {

// };

int open_R_file (struct contecst* data);
int creat_el_array (struct contecst* data);//может туда и название стоит передавать?
int add_nstrsym_to_end (struct contecst* data);
int creat_line_array (struct contecst* data);
int open_W_file (struct contecst* data);
int write_to_file (struct contecst* data);
int booble_sort (struct contecst* data);
int count_num_of_lines (struct contecst* data);
int filling_line_array (struct contecst* data);
char* find_nextstr (char* string);
int my_strcmp (char* str1, char* str2);
enum is_boundary_cond check_boundary_cond (char sym_1, char sym_2);
int swap (char** str1, char** str2);
char* skip_useless_sym (char* str);
char* search_alpha_or_digit (char* str);


//fprintf (stderr, errstr); 
#define RETURN_IF_ERR(cond, errstr, data)\
    if (cond)\
    {\
        printf (errstr);\
        fclose (data->readable_file);\
        fclose (data->writable_file);\
        free   (data->line_array);\
        free   (data->elements_array);\
        return -1;\
    }
// a тут не abort должен быть?

int main (void)
{
    struct contecst data = {};
    
    open_R_file (&data);

    creat_line_array (&data);

    booble_sort (&data);
    
    open_W_file (&data);

    return 0;
}


int open_R_file (struct contecst* data)
{
    assert (data != NULL);

    data->readable_file = fopen ("onegin.txt", "r");
    RETURN_IF_ERR (data->readable_file == NULL, "readable file didnt open", data);

    struct stat statistic = {};
    int stat_return_val = stat ("onegin.txt", &statistic);
    RETURN_IF_ERR (stat_return_val == -1, "incorrect operation of the stat", data);

    data->num_of_el = statistic.st_size;

    creat_el_array (data);
    RETURN_IF_ERR (data->elements_array == NULL, "no mem to el array", data);

    data->readed_val = fread (data->elements_array, sizeof (char), data->num_of_el, data->readable_file);
    RETURN_IF_ERR (data->readed_val == 0, "incorrect operation of the fread", data);

    add_nstrsym_to_end (data);
    
    fclose (data->readable_file);

    return 0;
}


int creat_el_array (struct contecst* data)
{
    assert (data != NULL);

    data->elements_array = (char*)calloc ((data->num_of_el), sizeof (char)); // there is need to my_assert
    RETURN_IF_ERR (data->elements_array == NULL, "no memory allocated to elements array", data);

    return 0;
}


int add_nstrsym_to_end (struct contecst* data)
{
    assert (data != NULL);

    if ((data->readed_val) > 0 && data->elements_array[(data->readed_val) - 1] != '\n')// need to check last sym
    {
        data->elements_array[data->readed_val] = '\n';
        data->readed_val++;
    }
}


int creat_line_array (struct contecst* data)
{
    assert (data != NULL);

    count_num_of_lines (data);
    RETURN_IF_ERR (data->num_of_lines == 0, "incorrect operation of the count_num_of_lines", data);

    data->line_array = (char**)calloc (data->num_of_lines, sizeof (char*));// there is need to my_assert
    RETURN_IF_ERR (data->line_array == NULL, "no mem to line array", data);

    int status_of_filling_line_array = filling_line_array (data);
    RETURN_IF_ERR (status_of_filling_line_array != 0, "no filled line array", data);

    return 0;
}


int open_W_file (struct contecst* data)
{
    assert (data != NULL);

    data->writable_file = fopen ("sortedtext.txt", "w");//my assert
    RETURN_IF_ERR (data->writable_file == NULL, "cant open writable file", data);

    int status_of_writing_to_file = write_to_file (data);
    RETURN_IF_ERR (status_of_writing_to_file != 0, "incorrect operation of the write_to_file", data);

    fclose (data->writable_file);

    return 0;
}


int write_to_file (struct contecst* data)
{
    assert (data != NULL);

    for (int i = 0; i < data->num_of_lines; i++)
    {
        char* new_pos = strchr ((data->line_array)[i], '\n');
        RETURN_IF_ERR (new_pos == NULL, "didnt detect \\n", data);

        int n = new_pos - (data->line_array)[i] + 1;

        if (i == data->num_of_lines - 1)
        {
            fwrite( (data->line_array)[i], sizeof (char), n - 1, data->writable_file);
            break;
        }

        fwrite( (data->line_array)[i], sizeof (char), n, data->writable_file);
    }

    return 0;
}


int booble_sort (struct contecst* data)
{
    assert (data != NULL);

    int status = 0;

    while (status != 1)
    {
        status = 1;

        for (int i = 0; i < (data->num_of_lines) - 1; i++)
        {
            if (my_strcmp((data->line_array)[i], (data->line_array)[i + 1]) > 0)
            {
                int swap_status = swap ((data->line_array) + i, (data->line_array) + i + 1);
                RETURN_IF_ERR (swap_status != 0, "incorrect operation of the swap", data);

                status = 0;
            }
        }
    }
    
    return 0;
}


int swap (char** str1, char** str2)
{
    assert (str1 != NULL);
    assert (str2 != NULL);

    char* help_pointer = NULL;

    help_pointer = *str1;
    *str1 = *str2;
    *str2 = help_pointer;

    return 0;
}


int count_num_of_lines (struct contecst* data)
{
    assert (data != NULL);

    int i = 0;
    char* help_pointer = data->elements_array;

    do
    {
        help_pointer = strchr (help_pointer, '\n');

        if (help_pointer != NULL)
        {
            i++;
            help_pointer++;
        }
    } while (help_pointer != NULL);

    data->num_of_lines = i;

    return 0;
}


int filling_line_array (struct contecst* data)
{
    assert (data != NULL);

    char* help_pointer = data->elements_array;

    for (int i = 0; i < data->num_of_lines; i++)
    {
        (data->line_array)[i] = help_pointer;
        help_pointer = strchr (help_pointer, '\n') + 1;
    }

    return 0;
}


char* find_nextstr (char* string)
{
    int i = 0;
    while (string[i] != '\n')
        i++;

    return &string[i];
}


int my_strcmp (char* str1, char* str2)
{
    int status_of_boundary_cond = 0;
    if ((status_of_boundary_cond = check_boundary_cond (*str1, *str2)) != NOONEEND)
        return status_of_boundary_cond;

    str1 = search_alpha_or_digit (str1);
    str2 = search_alpha_or_digit (str2);

    while (1)
    {
        str1 = skip_useless_sym (str1);
        str2 = skip_useless_sym (str2);

        if (tolower (*str1) == tolower (*str2))
        {
            if (*str1 == '\n' && *str2 == '\n')
                return 0;

            str1++;
            str2++;
        }
        else 
            return tolower (*str1) - tolower (*str2);
    }
}

enum is_boundary_cond check_boundary_cond (char sym_1, char sym_2)
{
    if (sym_1 == '\n' && sym_2 != '\n')
        return LEFTEND;
    if (sym_2 == '\n' && sym_1 != '\n')
        return RIGHTEND;
    if (sym_1 == '\n' && sym_2 == '\n')
        return BOTHEND;

    return NOONEEND;
}


char* skip_useless_sym (char* str)
{
    assert (str != NULL);

    while (!isalpha (*str) && !isdigit (*str) && !isspace (*str))
        str++;

    return str;
}


char* search_alpha_or_digit (char* str)
{
    assert (str != NULL);

    while (!isalpha (*str) && !isdigit (*str))
        str++;

    return str;
}