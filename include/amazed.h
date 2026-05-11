/*
** EPITECH PROJECT, 2026
** amazed
** File description:
** header file for project
*/
#ifndef AMAZED_H
    #define AMAZED_H

    #include <stdlib.h>
    #include <unistd.h>
    #include <stdio.h>

typedef struct room_s {
    char *name;
    int x;
    int y;
    int id;
} room_t;

typedef struct tunnel_s {
    int from;
    int to;
} tunnel_t;

typedef struct path_s {
    int rooms[10000];
    int len;
    int assigned;
    int started;
    int pos[10000];
} path_t;

typedef struct search_s {
    struct maze_s *maze;
    char *graph;
    int *visited;
    int *parent;
    int *blocked;
    int current;
    int queue[10000];
    int front;
    int back;
} search_t;

typedef struct sim_state_s {
    int next_robot;
    int finished;
    int first;
} sim_state_t;

typedef struct maze_s {
    int robots;

    room_t *rooms;
    int room_count;
    int room_capacity;

    tunnel_t *tunnels;
    int tunnel_count;
    int tunnel_capacity;

    int start;
    int end;

    int next_is_start;
    int next_is_end;
    int parsing_tunnels;
    char **room_lines;
    int room_line_count;
    int room_line_capacity;
    char **tunnel_lines;
    int tunnel_line_count;
    int tunnel_line_capacity;
} maze_t;

int parse_input(maze_t *maze);
int process_line(char *line, maze_t *maze);
int parse_room(char *line, maze_t *maze);
int handle_command(char *line, maze_t *maze);
int parse_tunnel(char *line, maze_t *maze);

int is_comment(char *line);
int is_command(char *line);
int is_room(char *line);
int is_tunnel(char *line);

int my_strlen(char *str);
int my_atoi(char *str);
char *my_strdup(char *src);
void print_error(void);
int save_line(char ***lines, int *count, int *capacity, char *line);
void write_number(int number);
void print_map(maze_t *maze);

int find_paths(maze_t *maze, path_t *paths, int *path_count);
void simulate_robots(maze_t *maze, path_t *paths, int path_count);

#endif
