#ifndef BONUS_H
# define BONUS_H

# include <limits.h>
# include <stdarg.h>
# include <stdlib.h>
# include <unistd.h>

typedef struct s_ops
{
	int	pa;
	int	pb;
	int	sa;
	int	sb;
	int	ss;
	int	ra;
	int	rb;
	int	rr;
	int	rra;
	int	rrb;
	int	rrr;

}	t_ops;

typedef struct s_node
{
	struct s_node	*next;
	struct s_node	*previous;
	int		value;
}	t_node;

typedef struct s_stack
{
	t_node	*head;
	int		size;
}	t_stack;

int	main(int argc, char **argv);
int	ft_printf(const char *format, ...);
int	ft_putchar(char Char);
int	ft_putnmbr(long number, char Char);
int	ft_putstr(char *String);
void    ft_setup(t_stack *stack);
void    ft_add_to_list(int value);

#endif
