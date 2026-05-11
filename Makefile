##
## EPITECH PROJECT, 2026
## Makefile
## File description:
## A Makefile to compile the library.
##
NAME = amazed

SRC =	src/main.c \
		src/parsing/parse_input.c \
		src/parsing/process_line.c \
		src/parsing/detect_line.c \
		src/parsing/rooms.c \
		src/parsing/tunnels.c \
		src/pathfinding/bfs.c \
		src/simulation/move_robots.c \
		src/utils/utils.c \
		src/utils/output.c \
		src/utils/commands.c

OBJ = $(SRC:.c=.o)

CFLAGS = -Wall -Wextra -Iinclude

CC = clang

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) -o $(NAME) $(OBJ)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
