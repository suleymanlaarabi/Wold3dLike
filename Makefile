##
## EPITECH PROJECT, 2024
## mysh
## File description:
## Build and clean the mysh
##

CFLAGS = -Wextra -Wall
CFLAGS += -lcsfml-audio -lcsfml-graphics -lcsfml-system -lcsfml-window -lm
CFLAGS += -larray -lvec
CFLAGS += -lhashtable -lmy
CFLAGS += -L./lib/
SRC = $(shell find src -name '*.c') main.c
NAME = my_world
INCLUDE_PATH = $(shell find . -name 'include' -type d)
CFLAGS += $(INCLUDE_PATH:%=-I%)
LDEPTH = -maxdepth 1 -name 'my_*' -type d

all: lib_needed
	gcc $(SRC) $(CFLAGS) -o $(NAME)

lib_needed:
	find lib $(LDEPTH) -exec bash -c "make -C \"{}\"" \;

all_debug: lib_needed
	gcc -g3 -fsanitize=address $(SRC) $(CFLAGS) -o $(NAME)

run: all
	./$(NAME)
	rm -f $(NAME)

re: clean all

clean:
	rm -f $(shell find . -name '*.o')
	rm -f *.log
	rm -f $(shell find . -name '*.a')

fclean: clean
	rm -f $(NAME)

debug: all_debug
	./$(NAME)
