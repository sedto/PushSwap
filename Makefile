NAME = push_swap
CC = cc
CFLAGS = -Wall -Wextra -Werror

SRCS = \
	main.c \
	errors.c \
	list_init.c \
	list_utils.c \
	push.c \
	rev_rotate.c \
	rotate.c \
	split.c \
	swap.c \
	tiny_sort.c \
	big_destroyer_command.c \
	big_destroyer_init.c \
	handle_five.c

OBJS = $(SRCS:.c=.o)
DEPS = push_swap.h

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c $(DEPS)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
