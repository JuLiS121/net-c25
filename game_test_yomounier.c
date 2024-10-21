#include <stdio.h>
#include <stdlib.h>
#include"game.h"
#include"game_aux.h"

int test_dummy(void){
    return EXIT_SUCCESS;
}

void usage(int argc, char *argv[])
{
  fprintf(stderr, "Usage: %s <testname> [<...>]\n", argv[0]);
  exit(EXIT_FAILURE);
}

void test_game_new(shape* shapes, direction* orientations){

}

int main(int argc, char* argv[]){
    int ok = EXIT_FAILURE;
    if (argc == 1) {
        usage(argc, argv);
    }
    if (strcmp("dummy", argv[1]) == 0) {
        ok = test_dummy();
    }
    else {
        fprintf(stderr, "Error: test \"%s\" not found!\n", argv[1]);
        exit(EXIT_FAILURE);
    }
    return ok;
}