NAME = pipex

CC = cc
CFLAGS = -Wall -Wextra -Werror -g

OBJS_DIR = objects

SRCS = checkers.c main.c strers.c readers.c freers.c makers.c split.c starters.c

OBJS = $(addprefix $(OBJS_DIR)/, $(SRCS:.c=.o))


all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) -g $(OBJS) -o $(NAME)

$(OBJS_DIR)/%.o: %.c
	@mkdir -p $(OBJS_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

bonus: all

clean:
	rm -rf $(OBJS_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all bonus clean fclean re
