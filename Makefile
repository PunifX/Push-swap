NAME    = push_swap
NAME_BONUS  = checker

CC      = cc
CFLAGS  = -Wall -Wextra -Werror 

SRC     = src/main.c \
          src/metrics/compute_disorder.c \
          src/operations/op.swap.c \
          src/operations/op_push.c \
          src/operations/op_rev_rotate.c \
          src/operations/op_rotate.c \
          src/parsing/parse_args.c \
          src/parsing/validate_input.c \
          src/sort_utils/find_smallest_value_stack_a.c \
          src/sort_utils/find_target_index_stack_a.c \
          src/sort_utils/find_target_index_stack_b.c \
          src/sort_utils/sort_three.c \
          src/sorting/sort_simple.c \
          src/stack/create_node.c \
          src/stack/insert_at_head.c \
          src/stack/insert_at_tail.c \
		  src/stack/stack_clear.c \
          src/stack/stack_setup.c \
          src/utils/ft_atoi.c \
          src/utils/ft_printf.c \
          src/utils/ft_putchar.c \
          src/utils/ft_putnmbr.c \
          src/utils/ft_putstr.c \
          src/utils/ft_split.c \
          src/utils/ft_strcmp.c \
          src/utils/ft_strlcpy.c \
		  src/parsing/validate_parameter.c \
		  src/utils/ft_clear_split.c \
          src/sort_utils/rank_assignment.c \
          src/sorting/sort_complex.c \
          src/sort_utils/merge_a.c \
          src/sort_utils/merge_b.c \
          src/sorting/sort_medium.c \
          src/sort_utils/sort_a.c \
          src/sort_utils/sort_b.c


<<<<<<< HEAD
SRC_BONUS   = bonus/bonus.c \
	      bonus/src/ft_printf.c \
	      bonus/src/ft_putchar.c \
	      bonus/src/ft_putnmbr.c \
	      bonus/src/ft_putstr.c \
          bonus/stack/stack_setup.c \
          bonus/stack/add_to_list.c \
=======
SRC_BONUS   = bonus/src/bonus.c \
	      bonus/src/ft_printf.c \
	      bonus/src/ft_putchar.c \
	      bonus/src/ft_putnmbr.c \
	      bonus/src/ft_putstr.c
>>>>>>> origin/main

OBJ_BONUS = $(SRC_BONUS:.c=.o)
OBJ     = $(SRC:.c=.o)

all: $(NAME)

bonus: $(NAME_BONUS)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME)
	rm -rf $(OBJ)

$(NAME_BONUS): $(OBJ_BONUS)
	$(CC) $(CFLAGS) $(OBJ_BONUS) -o $(NAME_BONUS)
	rm -rf $(OBJ_BONUS)

$(OBJ): %.o: %.c include/push_swap.h
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_BONUS): %.o: %.c bonus/include/bonus.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(OBJ_BONUS)

fclean: clean
	rm -f $(NAME) $(NAME_BONUS)

re: fclean all bonus clean

.PHONY: clean
