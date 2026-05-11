/*
** EPITECH PROJECT, 2026
** process_line
** File description:
** process to check which line we're on
*/
#include "amazed.h"

static int is_empty_line(char *line)
{
    return (line[0] == '\n' || line[0] == '\0');
}

int process_line(char *line, maze_t *maze)
{
    if (is_empty_line(line))
        return 1;
    if (is_comment(line))
        return 0;
    if (is_command(line))
        return handle_command(line, maze);
    if (is_tunnel(line))
        return parse_tunnel(line, maze);
    if (is_room(line))
        return parse_room(line, maze);
    return 1;
}
