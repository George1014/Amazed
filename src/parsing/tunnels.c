/*
** EPITECH PROJECT, 2026
** tunnel
** File description:
** parse the tunnels, count and store them
*/
#include "amazed.h"

static int grow_tunnels(maze_t *maze)
{
    tunnel_t *new_tunnels = NULL;
    int new_capacity = 0;
    int i = 0;

    if (maze->tunnel_capacity == 0)
        new_capacity = 16;
    else
        new_capacity = maze->tunnel_capacity * 2;
    new_tunnels = malloc(sizeof(tunnel_t) * new_capacity);
    if (!new_tunnels)
        return 84;
    while (i < maze->tunnel_count) {
        new_tunnels[i] = maze->tunnels[i];
        i++;
    }
    free(maze->tunnels);
    maze->tunnels = new_tunnels;
    maze->tunnel_capacity = new_capacity;
    return 0;
}

static int add_tunnel(maze_t *maze, tunnel_t *tunnel)
{
    if (maze->tunnel_count >= maze->tunnel_capacity) {
        if (grow_tunnels(maze) == 84)
            return 84;
    }
    maze->tunnels[maze->tunnel_count] = *tunnel;
    maze->tunnel_count++;
    return 0;
}

static char *copy_until_dash(char *line)
{
    int len = 0;
    int i = 0;
    char *name;

    while (line[len] != '-' && line[len] != '\0')
        len++;
    name = malloc(len + 1);
    if (!name)
        return NULL;
    while (i < len) {
        name[i] = line[i];
        i++;
    }
    name[i] = '\0';
    return name;
}

static char *copy_after_dash(char *line)
{
    int i = 0;
    int j = 0;
    char *name;

    while (line[i] != '-' && line[i] != '\0')
        i++;
    i++;
    name = malloc(my_strlen(&line[i]) + 1);
    if (!name)
        return NULL;
    while (line[i] != '\0' && line[i] != '\n') {
        name[j] = line[i];
        j++;
        i++;
    }
    name[j] = '\0';
    return name;
}

static int is_valid_tunnel(char *line)
{
    int i = 0;

    if (line[i] == '-' || line[i] == '\n' || line[i] == '\0')
        return 0;
    while (line[i] != '-' && line[i] != '\n' && line[i] != '\0') {
        if (line[i] == ' ')
            return 0;
        i++;
    }
    if (line[i] != '-')
        return 0;
    i++;
    if (line[i] == '\n' || line[i] == '\0')
        return 0;
    while (line[i] != '\n' && line[i] != '\0') {
        if (line[i] == ' ' || line[i] == '-')
            return 0;
        i++;
    }
    return 1;
}

static int same_name(char *a, char *b)
{
    int i = 0;

    while (a[i] == b[i] && b[i] != '\0')
        i++;
    return (a[i] == '\0' && b[i] == '\0');
}

static int find_room_id(maze_t *maze, char *name)
{
    int i = 0;
    int value = 0;
    int j = 0;

    while (name[j] >= '0' && name[j] <= '9') {
        value = value * 10 + (name[j] - '0');
        j++;
    }
    if (j > 0 && name[j] == '\0' && value < maze->room_count) {
        if (my_atoi(maze->rooms[value].name) == value &&
            maze->rooms[value].name[j] == '\0')
            return value;
    }
    while (i < maze->room_count) {
        if (same_name(maze->rooms[i].name, name))
            return maze->rooms[i].id;
        i++;
    }
    return -1;
}

static int load_names(char *line, char **a, char **b)
{
    *a = copy_until_dash(line);
    *b = copy_after_dash(line);
    if (!*a || !*b) {
        free(*a);
        free(*b);
        return 84;
    }
    return 0;
}

static int store_tunnel(maze_t *maze, tunnel_t *tunnel, char *line)
{
    if (add_tunnel(maze, tunnel) == 84)
        return 84;
    if (save_line(&maze->tunnel_lines, &maze->tunnel_line_count,
        &maze->tunnel_line_capacity, line) == 84)
        return 84;
    maze->parsing_tunnels = 1;
    return 0;
}

int parse_tunnel(char *line, maze_t *maze)
{
    tunnel_t tunnel;
    char *a;
    char *b;
    int status;

    if (!is_valid_tunnel(line))
        return 1;
    status = load_names(line, &a, &b);
    if (status != 0)
        return status;
    tunnel.from = find_room_id(maze, a);
    tunnel.to = find_room_id(maze, b);
    free(a);
    free(b);
    if (tunnel.from == -1 || tunnel.to == -1)
        return 1;
    return store_tunnel(maze, &tunnel, line);
}
