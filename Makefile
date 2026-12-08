NAME		= push_swap
NAME_BONUS	= checker

CC			= cc
CFLAGS		= -Wall -Wextra -Werror

HEADER		= include/push_swap.h
HEADER_B	= bonus/include/push_swap_bonus.h

SRC			= src/push_swap.c \
			  src/init_struct/init_error.c \
			  src/init_struct/init_flags.c \
			  src/init_struct/init_ops.c \
			  src/main_utils/bench.c \
			  src/main_utils/parse_input.c \
			  src/main_utils/run_sort.c \
			  src/metrics/compute_disorder.c \
			  src/operations/op.swap.c \
			  src/operations/op_push.c \
			  src/operations/op_rev_rotate.c \
			  src/operations/op_rotate.c \
			  src/parsing/parse_args.c \
			  src/parsing/validate_input.c \
			  src/parsing/validate_parameter.c \
			  src/sort_utils/complex_sort_utils/rank_assignment.c \
			  src/sort_utils/simple_sort_utils/find_smallest_value_stack_a.c \
			  src/sort_utils/simple_sort_utils/find_target_index_stack_a.c \
			  src/sort_utils/simple_sort_utils/find_target_index_stack_b.c \
			  src/sort_utils/simple_sort_utils/handle_ops.c \
			  src/sort_utils/simple_sort_utils/sort_three.c \
			  src/sorting/sort_complex.c \
			  src/sorting/sort_medium.c \
			  src/sorting/sort_simple.c \
			  src/stack/create_node.c \
			  src/stack/insert_at_tail.c \
			  src/stack/stack_clear.c \
			  src/stack/stack_setup.c \
			  src/utils/ft_atoi.c \
			  src/utils/ft_clear_split.c \
			  src/utils/ft_dprintf.c \
			  src/utils/ft_putchar.c \
			  src/utils/ft_putnmbr.c \
			  src/utils/ft_putstr.c \
			  src/utils/ft_split.c \
			  src/utils/ft_strcmp.c \
			  src/utils/ft_strlcpy.c \
			  src/main_utils/disorder_zero.c \
			  src/sort_utils/simple_sort_utils/sort_five.c

SRC_BONUS	= bonus/src/push_swap_bonus.c \
			  bonus/src/error/ft_clearall_bonus.c \
			  bonus/src/metrics/compute_disorder_bonus.c \
			  bonus/src/operations/op.swap_bonus.c \
			  bonus/src/operations/op_push_bonus.c \
			  bonus/src/operations/op_rev_rotate_bonus.c \
			  bonus/src/operations/op_rotate_bonus.c \
			  bonus/src/parsing/parse_args_bonus.c \
			  bonus/src/parsing/validate_input_bonus.c \
			  bonus/src/parsing/validate_parameter_bonus.c \
			  bonus/src/sort/sort_bonus.c \
			  bonus/src/stack/create_node_bonus.c \
			  bonus/src/stack/ft_clear_split_bonus.c \
			  bonus/src/stack/insert_at_tail_bonus.c \
			  bonus/src/stack/stack_clear_bonus.c \
			  bonus/src/stack/stack_setup_bonus.c \
			  bonus/src/utils/ft_atoi_bonus.c \
			  bonus/src/utils/ft_printf_bonus.c \
			  bonus/src/utils/ft_putchar_bonus.c \
			  bonus/src/utils/ft_putnmbr_bonus.c \
			  bonus/src/utils/ft_putstr_bonus.c \
			  bonus/src/utils/ft_split_bonus.c \
			  bonus/src/utils/ft_strcmp_bonus.c \
			  bonus/src/utils/ft_strlcpy_bonus.c \
			  bonus/src/utils/get_next_line_bonus.c \
			  bonus/src/utils/get_next_line_utils_bonus.c

OBJ			= $(SRC:.c=.o)
OBJ_BONUS	= $(SRC_BONUS:.c=.o)

all: $(NAME)

bonus: $(NAME_BONUS)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

$(NAME_BONUS): $(OBJ_BONUS)
	$(CC) $(CFLAGS) $(OBJ_BONUS) -o $(NAME_BONUS)

$(OBJ): %.o: %.c $(HEADER)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_BONUS): %.o: %.c $(HEADER_B)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(OBJ_BONUS)

fclean: clean
	rm -f $(NAME) $(NAME_BONUS)

re: fclean all

.PHONY: clean