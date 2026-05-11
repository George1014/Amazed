/*
** EPITECH PROJECT, 2026
** bfs
** File description:
** finds several shortest paths if possible
*/
#include "amazed.h"

static void init_arrays(int *visited, int *parent, int size)
{
    int i = 0;

    while (i < size) {
        visited[i] = 0;
        parent[i] = -1;
        i++;
    }
}

static int can_enqueue(search_t *search, int room)
{
    int size = search->maze->room_count;
    int index = search->current * size + room;

    if (search->visited[room])
        return 0;
    if (room != search->maze->start && room != search->maze->end &&
        search->blocked[room])
        return 0;
    return search->graph[index];
}

static void enqueue_room(search_t *search, int room)
{
    search->visited[room] = 1;
    search->parent[room] = search->current;
    search->queue[search->back] = room;
    search->back++;
}

static void scan_neighbors(search_t *search)
{
    int i = 0;

    search->current = search->queue[search->front];
    while (i < search->maze->room_count) {
        if (can_enqueue(search, i))
            enqueue_room(search, i);
        i++;
    }
}

static void bfs_search(search_t *search)
{
    search->queue[0] = search->maze->start;
    search->visited[search->maze->start] = 1;
    while (search->front < search->back) {
        scan_neighbors(search);
        search->front++;
    }
}

static void build_path(maze_t *maze, int *parent, path_t *path)
{
    int current = maze->end;
    int i = 0;
    int temp;

    path->len = 0;
    while (current != -1) {
        path->rooms[path->len] = current;
        path->len++;
        current = parent[current];
    }
    while (i < path->len / 2) {
        temp = path->rooms[i];
        path->rooms[i] = path->rooms[path->len - i - 1];
        path->rooms[path->len - i - 1] = temp;
        i++;
    }
}

static int find_path(maze_t *maze, path_t *path, int *blocked, char *graph)
{
    int visited[10000];
    int parent[10000];
    int i = 0;
    search_t search = {maze, graph, visited, parent, blocked, 0, {0}, 0, 1};

    init_arrays(visited, parent, maze->room_count);
    bfs_search(&search);
    if (!visited[maze->end])
        return 1;
    build_path(maze, parent, path);
    path->assigned = 0;
    path->started = 0;
    while (i < 10000) {
        path->pos[i] = 0;
        i++;
    }
    return 0;
}

static void block_path(int *blocked, path_t *path)
{
    int i = 1;

    while (i < path->len - 1) {
        blocked[path->rooms[i]] = 1;
        i++;
    }
}

static int init_graph(maze_t *maze, char *graph, int *blocked)
{
    int i = 0;
    int size = maze->room_count;

    while (i < size * size) {
        graph[i] = 0;
        i++;
    }
    i = 0;
    while (i < maze->tunnel_count) {
        graph[maze->tunnels[i].from * size + maze->tunnels[i].to] = 1;
        graph[maze->tunnels[i].to * size + maze->tunnels[i].from] = 1;
        i++;
    }
    i = 0;
    while (i < maze->room_count) {
        blocked[i] = 0;
        i++;
    }
    return 0;
}

int find_paths(maze_t *maze, path_t *paths, int *path_count)
{
    int blocked[10000];
    int size = maze->room_count;
    char *graph = NULL;

    if (maze->room_count > 10000)
        return 84;
    graph = malloc(size * size);
    if (!graph)
        return 84;
    init_graph(maze, graph, blocked);
    *path_count = 0;
    while (*path_count < maze->room_count && *path_count < maze->robots) {
        if (find_path(maze, &paths[*path_count], blocked, graph) != 0)
            break;
        block_path(blocked, &paths[*path_count]);
        (*path_count)++;
    }
    free(graph);
    return (*path_count > 0) ? 0 : 84;
}
