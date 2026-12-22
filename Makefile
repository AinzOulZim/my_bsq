NAME = my_bsq
CC = gcc
CFLAGS = -Wall -Wextra -Werror -O2 -fno-builtin -fno-stack-protector \
         -fno-tree-loop-distribute-patterns -U_FORTIFY_SOURCE
SRC = main.c
OBJ = $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJ)

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
