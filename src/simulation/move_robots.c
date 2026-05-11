/*
** EPITECH PROJECT, 2026
** move_robot
** File description:
** now multi-path robot movement
*/
#include "amazed.h"

static void print_move(int robot, char *room, int *first)
{
    if (!*first)
        write(1, " ", 1);
    *first = 0;
    write(1, "P", 1);
    write_number(robot);
    write(1, "-", 1);
    write(1, room, my_strlen(room));
}

static int get_best_path(path_t *paths, int count)
{
    int i = 1;
    int best = 0;

    while (i < count) {
        if (paths[i].len + paths[i].assigned <
            paths[best].len + paths[best].assigned)
            best = i;
        i++;
    }
    return best;
}

static void assign_robots(maze_t *maze, path_t *paths, int count)
{
    int i = 0;
    int best;

    while (i < maze->robots) {
        best = get_best_path(paths, count);
        paths[best].assigned++;
        i++;
    }
}

static int finish_move(path_t *path, int index)
{
    if (index != path->len - 1)
        return 0;
    path->pos[index] = 0;
    return 1;
}

static int move_on_path(maze_t *maze, path_t *path, int *first)
{
    int i = path->len - 1;
    int finished = 0;

    while (i > 1) {
        if (path->pos[i - 1] != 0 && (i == path->len - 1 || !path->pos[i])) {
            path->pos[i] = path->pos[i - 1];
            path->pos[i - 1] = 0;
            print_move(path->pos[i], maze->rooms[path->rooms[i]].name, first);
            finished += finish_move(path, i);
        }
        i--;
    }
    return finished;
}

static int spawn_direct(maze_t *maze, path_t *path, int *robot, int *first)
{
    int sent = 0;

    while (path->started < path->assigned) {
        print_move(*robot, maze->rooms[path->rooms[1]].name, first);
        path->started++;
        (*robot)++;
        sent++;
    }
    return sent;
}

static int spawn_on_path(maze_t *maze, path_t *path, int *robot, int *first)
{
    if (path->len == 2)
        return spawn_direct(maze, path, robot, first);
    if (path->started == path->assigned || path->pos[1] != 0)
        return 0;
    path->pos[1] = *robot;
    print_move(*robot, maze->rooms[path->rooms[1]].name, first);
    path->started++;
    (*robot)++;
    return 0;
}

static void move_all(maze_t *maze, path_t *paths, int count,
    sim_state_t *state)
{
    int i;

    i = 0;
    while (i < count) {
        state->finished += move_on_path(maze, &paths[i], &state->first);
        i++;
    }
}

static void spawn_all(maze_t *maze, path_t *paths, int count,
    sim_state_t *state)
{
    int i = 0;
    int sent = 0;

    while (i < count) {
        sent = spawn_on_path(maze, &paths[i], &state->next_robot,
            &state->first);
        state->finished += sent;
        i++;
    }
}

void simulate_robots(maze_t *maze, path_t *paths, int path_count)
{
    sim_state_t state = {1, 0, 1};

    assign_robots(maze, paths, path_count);
    while (state.finished < maze->robots) {
        state.first = 1;
        move_all(maze, paths, path_count, &state);
        spawn_all(maze, paths, path_count, &state);
        write(1, "\n", 1);
    }
}
