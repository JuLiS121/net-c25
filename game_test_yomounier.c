#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "game.h"
#include "game_aux.h"


int test_dummy(void){
    return EXIT_SUCCESS;
}

void usage(int argc, char *argv[])
{
  fprintf(stderr, "Usage: %s <testname> [<...>]\n", argv[0]);
  exit(EXIT_FAILURE);
}

bool test_game_new(void){
    game g1 = game_new(NULL,NULL);
    game g2 = game_new_empty();
    if (game_equal(g1, g2,false)) {
        return false;
    }
    int size = DEFAULT_SIZE * DEFAULT_SIZE;
    shape shapes[size];
    for (int i = 0; i < size; i++) {
        shapes[i] = TEE;
    }
    g1 = game_new(shapes,NULL);
    for (int i = 0; i < DEFAULT_SIZE; i++) {
        for (int j = 0; j < DEFAULT_SIZE; j++) {
            if (game_get_piece_shape(g1, i, j) != TEE) {
                return false;
            }
        }
        
    }
    direction directions[size];
    for (int i = 0; i < size; i++) {
        directions[i] = WEST;
    }
    g1 = game_new(NULL,directions);
    for (int i = 0; i < DEFAULT_SIZE; i++) {
        for (int j = 0; j < DEFAULT_SIZE; j++) {
            if (game_get_piece_orientation(g1, i, j) != WEST) {
                return false;
            }
        }
        
    }
    g1 = game_new(shapes,directions);
    for (int i = 0; i < DEFAULT_SIZE; i++) {
        for (int j = 0; j < DEFAULT_SIZE; j++) {
            if (game_get_piece_orientation(g1, i, j) != WEST || game_get_piece_shape(g1, i, j) != TEE) {
                return false;
            }
        }
        
    }
    game_delete(g1);
    game_delete(g2);
    return true;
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
        fprintf(stderr, "Error: test %s not found!\n", argv[1]);
        exit(EXIT_FAILURE);
    }
    return ok;
}