# **************************************************************************** #
#                                   MAKEFILE                                   #
# **************************************************************************** #

# Compiler and flags
CC      = gcc
CFLAGS  = -Wall -Wextra -Werror -pthread

# Directories and file names
NAME    = philo
SRCS    = $(wildcard *.c)
OBJS    = $(SRCS:.c=.o)

# Colors
GREEN   = \033[0;32m
RESET   = \033[0m

# Rules
all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)
	@echo "$(GREEN)[OK] Compiled $(NAME)$(RESET)"

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
