/*
** EPITECH PROJECT, 2026
** parse_input
** File description:
** read lines with getline
*/
#include "amazed.h"

static int is_valid_robot_line(char *line)
{
    int i = 0;

    if (line[0] == '\n' || line[0] == '\0')
        return 0;
    while (line[i] >= '0' && line[i] <= '9')
        i++;
    return (line[i] == '\n' || line[i] == '\0');
}

static int parse_robots(char *line, maze_t *maze)
{
    int robots;

    if (!is_valid_robot_line(line))
        return 84;
    robots = my_atoi(line);
    if (robots <= 0)
        return 84;
    maze->robots = robots;
    return 0;
}

static int is_maze_complete(maze_t *maze)
{
    if (maze->room_count == 0)
        return 0;
    if (maze->start == -1 || maze->end == -1)
        return 0;
    return 1;
}

static int is_skippable_before_robots(char *line)
{
    if (line[0] == '\n' || line[0] == '\0')
        return 1;
    if (line[0] == '#')
        return 1;
    return 0;
}

static int read_robot_line(maze_t *maze, char **line, size_t *size)
{
    int status = 0;

    while (getline(line, size, stdin) != -1) {
        if (is_skippable_before_robots(*line)) {
            free(*line);
            *line = NULL;
            continue;
        }
        status = parse_robots(*line, maze);
        free(*line);
        *line = NULL;
        if (status == 84)
            return 84;
        return 0;
    }
    return 84;
}

static int read_map_lines(maze_t *maze, char **line, size_t *size)
{
    int status;

    while (getline(line, size, stdin) != -1) {
        status = process_line(*line, maze);
        free(*line);
        *line = NULL;
        if (status == 84)
            return 84;
        if (status == 1)
            break;
    }
    return 0;
}

static int validate_maze(maze_t *maze)
{
    if (!is_maze_complete(maze))
        return 84;
    return 0;
}

int parse_input(maze_t *maze)
{
    char *line = NULL;
    size_t size = 0;

    if (read_robot_line(maze, &line, &size) == 84)
        return 84;
    if (read_map_lines(maze, &line, &size) == 84)
        return 84;
    return validate_maze(maze);
}
