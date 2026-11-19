NAME = push_swap
SRC = ft_printf.c ft_putchar.c ft_putnmbr.c ft_putstr.c ft_putnmbr_base.c \
	ft_push_swap.c ft_atoi.c ft_split.c ft_strcmp.c
OBJS = $(SRC:.c=.o)
AR = ar rcs
CC = cc
FLAGS = -Wall -Wextra -Werror
MAIN = main.c
OUT = a.out

all: $(OUT)
	-./a.out
	clean
$(OUT) : $(NAME) $(MAIN)
	$(CC) $(NAME) $(MAIN)
$(NAME):$(OBJS)
	$(AR) $(NAME) $(OBJS)
%.o:%.c ft_printf.h push_swap.h
	$(CC) $(FLAGS) -c $< -o $@
clean:
	rm -f $(OBJS)
fclean:clean
	rm -f $(NAME) $(OUT) 
re:fclean all

.PHONY:clean