#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "game.h"
#include "game_aux.h"

bool test_dummy(void){
    return true;
}

bool test_new_empty(void){
    game g = game_new_empty();
    for(int i=0; i<5; i++){
        for(int j=0; j<5; j++){
            if(game_get_piece_orientation(g,i,j) != NORTH) return false;
            if(game_get_piece_shape(g,i,j) != EMPTY) return false;
        }
    }
    game_delete(g);
    return true;
}

bool test_equal(void){
    game g1 = game_default();
    game g2 = game_default();
    if(!game_equal(g1,g2,false)) return false;
    game_delete(g1);
    game_delete(g2);
    return true;
}

bool test_won(void){
    
}

int main(int argc, char *argv[]){
    if(argc == 1){
        return EXIT_FAILURE;
    }

    bool ok = false;
    if(strcmp("dummy",argv[1]) == 0){
        ok = test_dummy();
    }else if(strcmp("new_empty",argv[1]) == 0){
        ok = test_new_empty();
    }else if(strcmp("new_empty",argv[1]) == 0){
        ok = test_equal();
    }else{
        exit(EXIT_FAILURE);
    }
    if(ok){
        fprintf(stderr, "Test %s returned succes!\n", argv[1]);
        return EXIT_SUCCESS;
    }else{
        fprintf(stderr, "Test %s returned failure!\n", argv[1]);
        return EXIT_FAILURE;
    }
}