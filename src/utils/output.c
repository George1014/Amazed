/*
** EPITECH PROJECT, 2026
** output
** File description:
** prints map and errors
*/
#include "amazed.h"

static void print_lines(char **lines, int count)
{
    int i = 0;

    while (i < count) {
        write(1, lines[i], my_strlen(lines[i]));
        write(1, "\n", 1);
        i++;
    }
}

void print_map(maze_t *maze)
{
    write(1, "#number_of_robots\n", 18);
    write_number(maze->robots);
    write(1, "\n#rooms\n", 8);
    print_lines(maze->room_lines, maze->room_line_count);
    write(1, "#tunnels\n", 9);
    print_lines(maze->tunnel_lines, maze->tunnel_line_count);
    write(1, "#moves\n", 7);
}

void print_error(void)
{
    write(2, "Error\n", 6);
}
