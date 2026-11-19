NAME       = push_swap
BONUS      = checker
CC         = cc
CFLAGS     = -Wall -Wextra -Werror

LIBFT_DIR  = libft
LIBFT      = $(LIBFT_DIR)/libft.a
INCLUDES   = -Iincludes -I$(LIBFT_DIR)
HEADER     = includes/push_swap.h includes/checker_bonus.h

OBJ_DIR    = obj

SRCS       = srcs/main.c \
             srcs/bench/bench.c \
             srcs/bench/opt_emit.c \
             srcs/bench/opt_rot.c \
             srcs/bench/optimize.c \
             srcs/core/disorder.c \
             srcs/core/engine.c \
             srcs/core/ops_basic.c \
             srcs/core/ops_exec.c \
             srcs/core/output.c \
             srcs/core/rank.c \
             srcs/parse/parse_args.c \
             srcs/parse/parse_flags.c \
             srcs/strategies/adaptive.c \
             srcs/strategies/complex.c \
             srcs/strategies/lis_mark.c \
             srcs/strategies/lis_sort.c \
             srcs/strategies/medium.c \
             srcs/strategies/rotate.c \
             srcs/strategies/simple.c \
             srcs/strategies/small_sort.c \
             srcs/strategies/tiny_sort.c \
             srcs/utils/m_utils.c \
             srcs/utils/s_utils.c

BONUS_SRCS = bonus/checker_bonus.c \
             bonus/checker_ops_bonus.c \
             srcs/core/ops_basic.c \
             srcs/core/ops_exec.c \
             srcs/parse/parse_args.c \
             srcs/utils/m_utils.c \
             srcs/utils/s_utils.c

OBJS       = $(SRCS:%.c=$(OBJ_DIR)/%.o)
BONUS_OBJS = $(BONUS_SRCS:%.c=$(OBJ_DIR)/%.o)

all: libft $(NAME)

libft:
	@$(MAKE) --no-print-directory -C $(LIBFT_DIR)

$(NAME): $(OBJS) $(LIBFT)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -o $(NAME)

bonus: libft $(BONUS)

$(BONUS): $(BONUS_OBJS) $(LIBFT)
	$(CC) $(CFLAGS) $(BONUS_OBJS) $(LIBFT) -o $(BONUS)

$(OBJ_DIR)/%.o: %.c $(HEADER)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR)
	@$(MAKE) --no-print-directory -C $(LIBFT_DIR) clean

fclean: clean
	rm -f $(NAME) $(BONUS)
	@$(MAKE) --no-print-directory -C $(LIBFT_DIR) fclean

re: fclean all

.PHONY: all bonus clean fclean re libft
