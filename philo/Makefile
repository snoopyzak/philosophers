NAME	=	philo
CC		=	cc
CFLAGS	=	-Wall -Wextra -Werror # -std=c99
DEBUG	=	-g3
FSAN	=	-fsanitize=thread
INCLUDE	=	-I include/
RM		=	rm -f
SOURCES	=	src/main.c			\
			src/utils.c			\
			src/parser.c		\
			src/actions.c		\
			src/initializer.c	\
			src/routines.c
OBJECTS	=	$(SOURCES:.c=.o)
LIB		=	-lpthread

all: $(NAME)

$(NAME): $(OBJECTS)
	$(CC) $(CFLAGS) $(DEBUG) $(FSAN) $(INCLUDE) $(LIB) $^ -o $@

%.o: %.c
	$(CC) $(CFLAGS) $(DEBUG) $(FSAN) $(INCLUDE) -c $< -o $@

clean:
	$(RM) $(OBJECTS)

fclean: clean
	$(RM) $(NAME)

re: fclean all
