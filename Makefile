NAME := push_swap

CC := cc
CFLAGS := -Wall -Wextra -Werror
INCLUDES := -Iincludes -Ilibft

SRCS := src/main.c \
	src/parsing.c \
	src/parse_args.c \
	src/flags.c \
	src/node_utils.c \
	src/positions.c \
	src/disorder.c \
	src/sort_simple.c \
	src/sort_simple_utils.c \
	src/sort_complex.c \
	src/ops_swap_push.c \
	src/ops_rotate.c \
	src/ops_rev_rotate.c \
	src/list_utils.c \
	src/sort_medium.c \
	src/bench.c \
	src/bench_utils.c \
	src/sort_small.c \
	src/sort_adaptive.c

OBJS := $(SRCS:.c=.o)

all: $(NAME)

$(NAME): libft/libft.a $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) libft/libft.a -o $(NAME)

libft/libft.a:
	$(MAKE) -C libft

%.o: %.c includes/push_swap.h
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(OBJS)
	$(MAKE) -C libft clean

fclean: clean
	rm -f $(NAME)
	$(MAKE) -C libft fclean

re: fclean all

.PHONY: all clean fclean re
