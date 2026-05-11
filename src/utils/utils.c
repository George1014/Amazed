/*
** EPITECH PROJECT, 2026
** utils
** File description:
** small functions to help
*/
#include "amazed.h"

int my_strlen(char *str)
{
    int i = 0;

    while (str[i] != '\0')
        i++;
    return i;
}

int my_atoi(char *str)
{
    int i = 0;
    int result = 0;

    while (str[i] >= '0' && str[i] <= '9') {
        result = result * 10 + (str[i] - '0');
        i++;
    }
    return result;
}

static void copy_lines(char **dest, char **src, int count)
{
    int i = 0;

    while (i < count) {
        dest[i] = src[i];
        i++;
    }
}

static int grow_lines(char ***lines, int *capacity, int count)
{
    char **new_lines = NULL;
    int new_capacity = 0;

    if (*capacity == 0)
        new_capacity = 16;
    else
        new_capacity = *capacity * 2;
    new_lines = malloc(sizeof(char *) * new_capacity);
    if (!new_lines)
        return 84;
    if (*lines)
        copy_lines(new_lines, *lines, count);
    free(*lines);
    *lines = new_lines;
    *capacity = new_capacity;
    return 0;
}

char *my_strdup(char *src)
{
    int len = my_strlen(src);
    char *dest = malloc(len + 1);
    int i = 0;

    if (!dest)
        return NULL;
    while (src[i] != '\0' && src[i] != '\n') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
    return dest;
}

int save_line(char ***lines, int *count, int *capacity, char *line)
{
    char *copy;

    if (*count >= *capacity) {
        if (grow_lines(lines, capacity, *count) == 84)
            return 84;
    }
    copy = my_strdup(line);
    if (!copy)
        return 84;
    (*lines)[*count] = copy;
    (*count)++;
    return 0;
}

void write_number(int number)
{
    if (number >= 10)
        write_number(number / 10);
    write(1, &(char){number % 10 + '0'}, 1);
}
