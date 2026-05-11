/*
** EPITECH PROJECT, 2026
** main
** File description:
** main file for project
*/
#include "amazed.h"

static void init_maze(maze_t *maze)
{
    maze->robots = 0;
    maze->rooms = NULL;
    maze->room_count = 0;
    maze->room_capacity = 0;
    maze->tunnels = NULL;
    maze->tunnel_count = 0;
    maze->tunnel_capacity = 0;
    maze->start = -1;
    maze->end = -1;
    maze->next_is_start = 0;
    maze->next_is_end = 0;
    maze->parsing_tunnels = 0;
    maze->room_lines = NULL;
    maze->room_line_count = 0;
    maze->room_line_capacity = 0;
    maze->tunnel_lines = NULL;
    maze->tunnel_line_count = 0;
    maze->tunnel_line_capacity = 0;
}

static int parse_or_fail(maze_t *maze)
{
    if (parse_input(maze) == 84) {
        print_error();
        return 84;
    }
    return 0;
}

static path_t *alloc_paths(maze_t *maze)
{
    int path_max = maze->robots;

    if (maze->room_count < path_max)
        path_max = maze->room_count;
    return malloc(sizeof(path_t) * path_max);
}

static int solve_or_fail(maze_t *maze, path_t *paths, int *path_count)
{
    if (find_paths(maze, paths, path_count) == 84) {
        print_error();
        free(paths);
        return 84;
    }
    return 0;
}

int main(void)
{
    maze_t maze;
    path_t *paths;
    int path_count;

    init_maze(&maze);
    if (parse_or_fail(&maze) == 84)
        return 84;
    paths = alloc_paths(&maze);
    if (!paths) {
        print_error();
        return 84;
    }
    if (solve_or_fail(&maze, paths, &path_count) == 84)
        return 84;
    print_map(&maze);
    simulate_robots(&maze, paths, path_count);
    free(paths);
    return 0;
}
