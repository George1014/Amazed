# amazed

A maze pathfinding and robot simulation engine written in C.

Given a map of rooms and tunnels, **amazed** finds the optimal set of non-overlapping shortest paths from a start room to an end room, then simulates a fleet of robots racing through the maze in parallel — printing every move, step by step.

---

## How It Works

The program runs in three stages:

**1. Parse** — reads the maze description from standard input: the number of robots, a list of rooms (each with a name and coordinates), and the tunnels connecting them. Special `##start` and `##end` commands mark the entry and exit points.

**2. Pathfind** — runs repeated BFS (Breadth-First Search) to discover multiple vertex-disjoint shortest paths. Each new search blocks the intermediate rooms used by previously found paths, ensuring robots never collide mid-tunnel. The solver finds as many paths as there are robots, or as many as the maze allows.

**3. Simulate** — assigns robots to paths using a greedy strategy (shortest path + fewest robots already on it), then advances every robot one step per turn and prints the moves until all robots have reached the end.

---

## Input Format

The input is read from `stdin` and must follow this structure:

```
<number_of_robots>
##start
<start_room>  <x>  <y>
<room_name>   <x>  <y>
...
##end
<end_room>    <x>  <y>
<room1>-<room2>
<room3>-<room4>
...
```

### Rules
- The first non-comment, non-blank line must be a positive integer — the number of robots.
- Rooms are defined as `name x y` (name must not contain spaces or dashes).
- `##start` and `##end` must each appear exactly once, immediately before the room they mark.
- Tunnels are written as `roomA-roomB` (undirected).
- Lines beginning with a single `#` (not `##`) are treated as comments and ignored.

### Example input file

```
10
##start
0 71 27
1 46 4
2 41 33
3 64 58
4 79 45
5 14 29
##end
6 67 63
7 0 44
0-4
0-7
1-0
1-4
2-4
3-4
4-3
4-7
5-1
5-4
6-5
7-6
```

---

## Output Format

The program echoes the parsed map back (with section headers) and then prints every simulation turn under `#moves`:

```
#number_of_robots
10
#rooms
0 71 27
1 46 4
...
#tunnels
0-4
0-7
...
#moves
P1-4 P2-1
P1-7 P2-4 P3-1
...
```

Each move line lists every robot that moved that turn. A robot is identified as `P<number>` and its move is written as `P<number>-<room_name>`.

---

## Building

Requires **clang** and **make**.

```bash
# Build the binary
make

# Remove object files
make clean

# Remove object files and the binary
make fclean

# Full rebuild
make re
```

The compiled binary is placed in the project root as `./amazed`.

---

## Usage

```bash
./amazed < input_file
```

Or pipe input directly:

```bash
echo "3
##start
A 0 0
B 1 0
##end
C 2 0
A-B
B-C" | ./amazed
```

If the input is invalid or no path exists between start and end, the program prints `Error` to stderr and exits with code `84`.

---

## Project Structure

```
amazed/
├── include/
│   └── amazed.h          # All structs and function declarations
├── src/
│   ├── main.c            # Entry point — orchestrates parse, solve, simulate
│   ├── parsing/
│   │   ├── parse_input.c # Top-level stdin reader
│   │   ├── process_line.c
│   │   ├── detect_line.c # Classifies each line (room, tunnel, command, comment)
│   │   ├── rooms.c       # Room parsing and storage
│   │   └── tunnels.c     # Tunnel parsing and storage
│   ├── pathfinding/
│   │   └── bfs.c         # Multi-path BFS solver
│   ├── simulation/
│   │   └── move_robots.c # Robot assignment and step-by-step movement
│   └── utils/
│       ├── utils.c       # String helpers (strlen, atoi, strdup)
│       ├── output.c      # Map printer and error writer
│       └── commands.c    # ##start / ##end command handler
└── Makefile
```

---

## Error Handling

The program exits with code `84` and prints `Error` to stderr when:
- The robot count is missing, zero, or negative.
- `##start` or `##end` is missing.
- No rooms are defined.
- No path exists between start and end.
- A memory allocation fails.

---

*Epitech Project — 2026*
