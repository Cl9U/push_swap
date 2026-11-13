NAME      = push_swap
BONUS     = checker
CC        = cc
CFLAGS    = -Wall -Wextra -Werror

LIBFT_DIR = libft
LIBFT     = $(LIBFT_DIR)/libft.a
INCLUDES  = -Iincludes -I$(LIBFT_DIR)
HEADER    = includes/push_swap.h

OBJ_DIR   = obj

SRCS      = srcs/main.c \
            srcs/bench/bench.c \
            srcs/bench/optimize.c \
            srcs/core/disorder.c \
            srcs/core/engine.c \
            srcs/core/ops_exec.c \
            srcs/core/rank.c \
            srcs/core/stack.c \
            srcs/parse/parse_args.c \
            srcs/parse/parse_flags.c \
            srcs/strategies/adaptive.c \
            srcs/strategies/complex.c \
            srcs/strategies/medium.c \
            srcs/strategies/simple.c \
            srcs/strategies/tiny_sort.c

BONUS_SRCS = $(filter-out srcs/main.c, $(SRCS)) \
             bonus/checker.c \
             bonus/checker_ops.c

OBJS       = $(SRCS:%.c=$(OBJ_DIR)/%.o)
BONUS_OBJS = $(BONUS_SRCS:%.c=$(OBJ_DIR)/%.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(MAKE) -C $(LIBFT_DIR)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -o $(NAME)

bonus: $(BONUS_OBJS)
	$(MAKE) -C $(LIBFT_DIR)
	$(CC) $(CFLAGS) $(BONUS_OBJS) $(LIBFT) -o $(BONUS)

$(OBJ_DIR)/%.o: %.c $(HEADER)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR)
	$(MAKE) -C $(LIBFT_DIR) clean

fclean: clean
	rm -f $(NAME) $(BONUS)
	$(MAKE) -C $(LIBFT_DIR) fclean

re: fclean all

.PHONY: all bonus clean fclean re