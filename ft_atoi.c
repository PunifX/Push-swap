
#include "push_swap.h"

int     ft_atoi(char    *str)
{
    long    number;
    size_t  index;
    int     sign;

    index = 0;
    sign = 1;
    number = 0;
    if (!str)
        return 0;
    while(str[index] == ' ' || (str[index] >= 9 && str[index] <= 13))
        index++;
    if(str[index] == '+' || str[index] == '-')
    {
        if(str[index] == '-')
            sign = -1;
        index++;
    }
    while(str[index] >= '0' && str[index] <= '9')
    {
        if(number > 922337203685477580
            || (number == 922337203685477580 && (str[index]) - '0' > 7))
        {
            if (sign == 1)
                return (-1);
            else
                return (0);
        }
        number = number * 10 + (str[index] - '0');
        index++;
    }
    return((int)number * sign);
}