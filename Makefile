NAME      = push_swap
BONUS     = checker
CC        = cc
CFLAGS    = -Wall -Wextra -Werror

LIBFT_DIR = Tools/libft
LIBFT     = $(LIBFT_DIR)/libft.a
INCLUDES  = -Iincludes -I$(LIBFT_DIR) -ITools/ft_printf -ITools/get_next_line
HEADER    = includes/push_swap.h $(LIBFT_DIR)/libft.h \
            Tools/ft_printf/ft_printf.h \
            Tools/get_next_line/get_next_line.h

OBJ_DIR   = obj

SRCS      = srcs/main.c \
            srcs/bench/bench.c \
            srcs/bench/optimize.c \
            srcs/core/disorder.c \
            srcs/core/engine.c \
            srcs/core/ops_exec.c \
			srcs/core/ops_basic.c \
            srcs/core/rank.c \
            srcs/core/stack.c \
            srcs/parse/parse_args.c \
            srcs/parse/parse_flags.c \
            srcs/strategies/adaptive.c \
            srcs/strategies/complex.c \
            srcs/strategies/medium.c \
            srcs/strategies/simple.c \
            srcs/strategies/tiny_sort.c \
            srcs/utils/m_utils.c \
            srcs/utils/s_utils.c

BONUS_SRCS = $(filter-out srcs/main.c, $(SRCS)) \
             bonus/checker_bonus.c \
             bonus/checker_ops_bonus.c

OBJS       = $(SRCS:%.c=$(OBJ_DIR)/%.o)
BONUS_OBJS = $(BONUS_SRCS:%.c=$(OBJ_DIR)/%.o)

# ---------- Battlefield colors ----------
RESET  = \033[0m
BOLD   = \033[1m
GREY   = \033[90m
RED    = \033[91m
GREEN  = \033[92m
YELLOW = \033[93m
BLUE   = \033[94m
CYAN   = \033[96m

TAG    = $(GREY)[$(YELLOW)NOSS NOSS$(GREY)]$(RESET)

all: $(NAME)

$(NAME): $(OBJS)
	@$(MAKE) -s -C $(LIBFT_DIR) --no-print-directory
	@printf "$(TAG) $(CYAN)libft$(RESET) deployed as reinforcements\n"
	@$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -o $(NAME)
	@printf "$(TAG) $(BOLD)$(GREEN)VICTORY$(RESET) - $(BOLD)$(NAME)$(RESET) is ready for battle\n"

bonus: $(BONUS)

$(BONUS): $(BONUS_OBJS)
	@$(MAKE) -s -C $(LIBFT_DIR) --no-print-directory
	@$(CC) $(CFLAGS) $(BONUS_OBJS) $(LIBFT) -o $(BONUS)
	@printf "$(TAG) $(BOLD)$(BLUE)SUPPORT CLASS$(RESET) - $(BOLD)$(BONUS)$(RESET) joined the squad\n"

$(OBJ_DIR)/%.o: %.c $(HEADER)
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@
	@printf "$(TAG) $(GREEN)+ $(BOLD)%s$(RESET)$(GREEN) joined the game$(RESET)\n" "$<"

clean:
	@for f in $(sort $(OBJS) $(BONUS_OBJS)); do \
		if [ -f $$f ]; then \
			printf "$(TAG) $(YELLOW)make$(RESET) [$(RED)AK-47$(RESET)] $(RED)%s$(RESET)\n" "$$f"; \
		fi; \
	done
	@rm -rf $(OBJ_DIR)
	@$(MAKE) -s -C $(LIBFT_DIR) clean --no-print-directory

fclean: clean
	@for f in $(NAME) $(BONUS) $(LIBFT); do \
		if [ -f $$f ]; then \
			printf "$(TAG) $(YELLOW)make$(RESET) [$(RED)HEADSHOT$(RESET)] $(BOLD)$(RED)%s$(RESET)\n" "$$f"; \
		fi; \
	done
	@rm -f $(NAME) $(BONUS)
	@$(MAKE) -s -C $(LIBFT_DIR) fclean --no-print-directory

re: fclean
	@printf "$(TAG) $(BOLD)$(CYAN)ROUND RESTART$(RESET)\n"
	@$(MAKE) --no-print-directory all

.PHONY: all bonus clean fclean re
