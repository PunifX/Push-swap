
#include "../../include/push_swap.h"

int     ft_strcmp(char  *src,char   *dest)
{
    size_t  index;
    
    if(!src || !dest)
        return  (-1);
    index = 0;
    while(src[index])
    {
        if(src[index] != dest[index])
            return (-1);
        index++;
    }
    return 1;
}