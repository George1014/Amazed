/*
** EPITECH PROJECT, 2026
** commands
** File description:
** checks if next is ##start or ##end and sets the flags
*/
#include "amazed.h"

static int str_match(char *a, char *b)
{
    int i = 0;

    while (a[i] && b[i]) {
        if (a[i] != b[i])
            return 0;
        i++;
    }
    if (a[i] == '\n')
        a[i] = '\0';
    return (a[i] == b[i]);
}

int handle_command(char *line, maze_t *maze)
{
    if (str_match(line, "##start")) {
        maze->next_is_start = 1;
        return save_line(&maze->room_lines, &maze->room_line_count,
            &maze->room_line_capacity, line);
    }
    if (str_match(line, "##end")) {
        maze->next_is_end = 1;
        return save_line(&maze->room_lines, &maze->room_line_count,
            &maze->room_line_capacity, line);
    }
    return 0;
}
