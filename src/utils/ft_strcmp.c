#include "../../include/push_swap.h"

int ft_strcmp(const char *string1, const char *string2)
{
    size_t  i;

    i = 0;
    while (string1[i] && string1[i] == string2[i])
        i++;
    return ((unsigned char)string1[i] - (unsigned char)string2[i]);
}