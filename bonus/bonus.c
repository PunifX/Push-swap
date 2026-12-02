#include "include/bonus.h"

int  main(int argc, char **argv)
{
    int i;

    i = 0;
    if (argc <= 1)   //copies the same behavior of the checker
        return 0;
    while(argv[i])
    {
        i++;
    }
    return (1);
}
