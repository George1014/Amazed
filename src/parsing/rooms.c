/*
** EPITECH PROJECT, 2026
** room
** File description:
** parse the rooms, count and store them
*/
#include "amazed.h"

static int grow_rooms(maze_t *maze)
{
    room_t *new_rooms;
    int new_capacity = 0;
    int i = 0;

    if (maze->room_capacity == 0)
        new_capacity = 16;
    else
        new_capacity = maze->room_capacity * 2;
    new_rooms = malloc(sizeof(room_t) * new_capacity);
    if (!new_rooms)
        return 84;
    while (i < maze->room_count) {
        new_rooms[i] = maze->rooms[i];
        i++;
    }
    free(maze->rooms);
    maze->rooms = new_rooms;
    maze->room_capacity = new_capacity;
    return 0;
}

static int add_room(maze_t *maze, room_t *room)
{
    if (maze->room_count >= maze->room_capacity) {
        if (grow_rooms(maze) == 84)
            return 84;
    }
    maze->rooms[maze->room_count] = *room;
    maze->room_count++;
    return 0;
}

static char *copy_room_name(char *line)
{
    int len = 0;
    int i = 0;
    char *name;

    while (line[len] != ' ' && line[len] != '\0')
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

static int read_number(char *line, int *i, int *value)
{
    int sign = 1;
    int result = 0;

    if (line[*i] == '-') {
        sign = -1;
        (*i)++;
    }
    if (line[*i] < '0' || line[*i] > '9')
        return 0;
    while (line[*i] >= '0' && line[*i] <= '9') {
        result = result * 10 + (line[*i] - '0');
        (*i)++;
    }
    *value = result * sign;
    return 1;
}

static int is_valid_room(char *line)
{
    int i = 0;
    int value = 0;

    if (line[i] == '#' || line[i] == 'L')
        return 0;
    while (line[i] != ' ' && line[i] != '\n' && line[i] != '\0') {
        if (line[i] == '-')
            return 0;
        i++;
    }
    if (i == 0 || line[i] != ' ')
        return 0;
    i++;
    if (!read_number(line, &i, &value) || line[i] != ' ')
        return 0;
    i++;
    if (!read_number(line, &i, &value))
        return 0;
    return (line[i] == '\n' || line[i] == '\0');
}

static int parse_coords(char *line, int *x, int *y)
{
    int i = 0;

    while (line[i] != ' ' && line[i] != '\0')
        i++;
    i++;
    read_number(line, &i, x);
    i++;
    read_number(line, &i, y);
    return 0;
}

static int init_room(room_t *room, char *line, maze_t *maze)
{
    if (maze->room_count >= 10000)
        return 84;
    if (maze->parsing_tunnels || !is_valid_room(line))
        return 1;
    room->name = copy_room_name(line);
    if (!room->name)
        return 84;
    parse_coords(line, &room->x, &room->y);
    room->id = maze->room_count;
    return 0;
}

static int store_room(maze_t *maze, room_t *room, char *line)
{
    if (add_room(maze, room) == 84) {
        free(room->name);
        return 84;
    }
    if (save_line(&maze->room_lines, &maze->room_line_count,
        &maze->room_line_capacity, line) == 84)
        return 84;
    return 0;
}

int parse_room(char *line, maze_t *maze)
{
    room_t room;
    int status;

    status = init_room(&room, line, maze);
    if (status != 0)
        return status;
    if (maze->next_is_start) {
        maze->start = room.id;
        maze->next_is_start = 0;
    }
    if (maze->next_is_end) {
        maze->end = room.id;
        maze->next_is_end = 0;
    }
    return store_room(maze, &room, line);
}
