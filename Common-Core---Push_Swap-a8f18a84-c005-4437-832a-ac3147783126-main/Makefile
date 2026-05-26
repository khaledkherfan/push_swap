NAME		= push_swap
CC		= gcc
CFLAGS		= -Wall -Wextra -Werror
RM		= rm -f

# Directories
OBJ_DIR		= obj

# Source files (in root directory)
SRCS		= benchmark.c operations_revers_rotate.c parse_split.c sort_simple_utils.c disorder.c operations_rotate.c parse_strategy.c sort_adaptive.c stack_utils1.c main.c operations_swap.c parse_utils.c sort_complex.c stack_utils2.c parse_arg.c Print.c sort_medium.c stack_utils3.c operations_push.c  parse_int.c push_swap.h sort_simple.c

# Object files
OBJS		= $(SRCS:%.c=$(OBJ_DIR)/%.o)

# Header file
HEADER		= push_swap.h

# Colors
GREEN		= \033[0;32m
RED		= \033[0;31m
RESET		= \033[0m

# Rules
all: $(NAME)

$(NAME): $(OBJS)
	@$(CC) $(CFLAGS) $(OBJS) -o $(NAME)
	@echo "$(GREEN)✓ push_swap compiled successfully!$(RESET)"

$(OBJ_DIR)/%.o: %.c $(HEADER)
	@mkdir -p $(OBJ_DIR)
	@$(CC) $(CFLAGS) -c $< -o $@
	@echo "$(GREEN)✓ Compiled: $<$(RESET)"

clean:
	@$(RM) -r $(OBJ_DIR)
	@echo "$(RED)✗ Object files removed$(RESET)"

fclean: clean
	@$(RM) $(NAME)
	@echo "$(RED)✗ push_swap removed$(RESET)"

re: fclean all

.PHONY: all clean fclean re
