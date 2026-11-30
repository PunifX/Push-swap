#include "../../include/push_swap.h"

void	freeing_memory(char **arr)
{
    int index;

    index = 0;
    while(arr[index])
    {
        free(arr[index]);
        index++;
    }
	free(arr);
}