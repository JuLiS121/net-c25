#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void test_dummy()
{
    return EXIT_SUCCESS;
}

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        return EXIT_FAILURE;
    }

    if (strcmp(argv[1], "dummy") == 0)
    {
        test_dummy();
    }
    else
    {
        return EXIT_FAILURE;
    }
}
