##
## EPITECH PROJECT, 2024
## LibMy
## File description:
## Build and clean the LibMy
##

CFLAGS = -Wall -Wextra -I.
NAME = libhashtable.a
SRC = $(shell find . -name '*.c')
OBJ = $(SRC:.c=.o)
INCLUDE_PATH = $(shell find '../' -name 'include' -type d)
CFLAGS += $(INCLUDE_PATH:%=-I%)

all: $(NAME)

$(NAME): $(OBJ)
	@ar rc $(NAME) $(OBJ)
	cp ./$(NAME) ../

run: all
	@gcc main.c -L./ -lhashtable
	@./a.out
	@rm -f ./a.out
	@make --silent fclean

%.o: %.c
	@gcc $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ)

fclean: clean
	rm -rf $(NAME)

re: fclean all
