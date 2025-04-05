##
## EPITECH PROJECT, 2025
## Makefile
## File description:
## Makefile for wolf3D project
##

SRC_DIR     	=	src
LIB_DIR     	=	lib
TESTS_DIR		=	tests
BUILD_DIR   	=	build
BUILD_DEBUG 	=	build-debug
BUILD_TESTS 	=	build-tests
INCLUDE_DIRS	=	include include/wolf3D include/wolf3D/engine \
					include/my_vec include/my_lib include/my_hashtable \
					include/my_array

SRC          	=	$(shell find $(SRC_DIR) -name "*.c")
TESTS        	=	$(shell find . -name "*.c" ! -name "main.c")
LIB_SRC      	=	$(shell find $(LIB_DIR) -name "*.c")

OBJ          	= 	$(SRC:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)
LIB_OBJ      	= 	$(LIB_SRC:$(LIB_DIR)/%.c=$(BUILD_DIR)/lib/%.o)
OBJ_DEBUG    	= 	$(SRC:$(SRC_DIR)/%.c=$(BUILD_DEBUG)/%.o)
OBJ_TESTS    	= 	$(TESTS:$(TESTS_DIR)/%.c=$(BUILD_TESTS)/%.o)

CC           	= 	gcc
INCLUDE      	= 	$(INCLUDE_DIRS:%=-I%)
CFLAGS       	= 	-Wall -Wextra -lm $(INCLUDE) -lcsfml-audio \
					-lcsfml-graphics -lcsfml-window -lcsfml-network \
					-lcsfml-system
DEBUG_FLAGS  	= 	-fsanitize=address -g3 $(CFLAGS)
TEST_FLAGS   	= 	$(CFLAGS) --coverage -lgcov -lcriterion

NAME         	= 	wolf3D
DEBUG_NAME   	= 	debug
TESTS_NAME   	= 	tests_wolf3D

all: $(NAME)

$(BUILD_DIR)/lib/%.o: $(LIB_DIR)/%.c
	@mkdir -p $(dir $@)
	@echo "\033[31mBuilding library object $<\033[0m"
	@$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	@echo "\033[31mBuilding $<\033[0m"
	@$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DEBUG)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	@echo "\033[31mBuilding $< for debugging\033[0m"
	@$(CC) $(DEBUG_FLAGS) -c $< -o $@

$(BUILD_TESTS)/%.o: tests/%.c
	@mkdir -p $(dir $@)
	@echo "\033[31mBuilding $< for testing\033[0m"
	@$(CC) $(TEST_FLAGS) -c $< -o $@

$(NAME): $(OBJ) $(LIB_OBJ)
	@echo "\033[31mLinking $(NAME)\033[0m"
	@$(CC) -o $(NAME) $(OBJ) $(LIB_OBJ) $(CFLAGS)
	@echo "\033[32mProject built successfully!\033[0m"

$(DEBUG_NAME): $(OBJ_DEBUG) $(LIB_OBJ)
	@echo "\033[31mLinking $(DEBUG_NAME)\033[0m"
	@$(CC) -o $(DEBUG_NAME) $(OBJ_DEBUG) $(LIB_OBJ) $(DEBUG_FLAGS)
	@echo "\033[32mDebug build completed!\033[0m"

$(TESTS_NAME): $(OBJ_TESTS)
	@echo "\033[31mLinking $(TESTS_NAME)\033[0m"
	@$(CC) -o $(TESTS_NAME) $(OBJ_TESTS) $(TEST_FLAGS)
	@echo "\033[32mTests build completed!\033[0m"

tests_run: $(TESTS_NAME)
	@echo "\033[31mRunning tests...\033[0m"
	@./$(TESTS_NAME)

show_test: tests_run
	@mkdir -p coverage
	@gcovr -r . --html --html-details -o coverage/index.html
	@firefox coverage/index.html

clean:
	@$(RM) wolf3D debug tests_wolf3D
	@echo "\033[32mObject files cleaned!\033[0m"

fclean: clean
	@$(RM) $(NAME) $(DEBUG_NAME) $(TESTS_NAME)
	@$(RM) -r $(BUILD_DIR) $(BUILD_DEBUG) $(BUILD_TESTS)
	@$(RM) *.gcda
	@$(RM) *.gcno
	@echo "\033[32mProject cleaned!\033[0m"

re: fclean all

.PHONY: all clean fclean re tests_run show_test
