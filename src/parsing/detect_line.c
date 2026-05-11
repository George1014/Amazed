/*
** EPITECH PROJECT, 2026
** detect_line
** File description:
** understands which line we're currently on
*/
#include "amazed.h"

int is_comment(char *line)
{
    if (line[0] == '#' && line[1] != '#')
        return 1;
    return 0;
}

int is_command(char *line)
{
    if (line[0] == '#' && line[1] == '#')
        return 1;
    return 0;
}

int is_tunnel(char *line)
{
    int i = 0;
    int dash_count = 0;

    while (line[i] != '\0' && line[i] != '\n') {
        if (line[i] == ' ')
            return 0;
        if (line[i] == '-')
            dash_count++;
        i++;
    }
    return (dash_count == 1);
}

int is_room(char *line)
{
    int i = 0;

    while (line[i] != '\0') {
        if (line[i] == ' ')
            return 1;
        i++;
    }
    return 0;
}
