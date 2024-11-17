#include <stdio.h>
#include <stdlib.h>
#include "game.h"
#include "game_aux.h"
#include "game_struct.h"



void 	game_print (cgame g){

}

 
game 	game_default (void){
    game g;
    struct game_s_t *state = malloc(sizeof(struct game_s_t));
    state->tab = malloc(DEFAULT_SIZE * sizeof(piece));
    for(uint i = 0; i < DEFAULT_SIZE; i++){
        state->tab[i] = malloc(DEFAULT_SIZE * sizeof(piece)); // Allocation mémoire du tableau en 2D
    }

    state->tab[0][0].direction = WEST;
    state->tab[0][0].shape = CORNER;
    state->tab[0][1].direction = NORTH;
    state->tab[0][1].shape = ENDPOINT;
    state->tab[0][2].direction = WEST;
    state->tab[0][2].shape = ENDPOINT;
    state->tab[0][3].direction = NORTH;
    state->tab[0][3].shape = CORNER;
    state->tab[0][4].direction = SOUTH;
    state->tab[0][4].shape = ENDPOINT;
    state->tab[1][0].direction = SOUTH;
    state->tab[1][0].shape = TEE;
    state->tab[1][1].direction = WEST;
    state->tab[1][1].shape = TEE;
    state->tab[1][2].direction = NORTH;
    state->tab[1][2].shape = TEE;
    state->tab[1][3].direction = EAST;
    state->tab[1][3].shape = TEE;
    state->tab[1][4].direction = EAST;
    state->tab[1][4].shape = TEE;
    state->tab[2][0].direction = EAST;
    state->tab[2][0].shape = ENDPOINT;
    state->tab[2][1].direction = NORTH;
    state->tab[2][1].shape = ENDPOINT;
    state->tab[2][2].direction = WEST;
    state->tab[2][2].shape = TEE;
    state->tab[2][3].direction = WEST;
    state->tab[2][3].shape = ENDPOINT;
    state->tab[2][4].direction = WEST;
    state->tab[2][4].shape = SEGMENT;
    state->tab[3][0].direction = SOUTH;
    state->tab[3][0].shape = ENDPOINT;
    state->tab[3][1].direction = SOUTH;
    state->tab[3][1].shape = TEE;
    state->tab[3][2].direction = NORTH;
    state->tab[3][2].shape = TEE;
    state->tab[3][3].direction = WEST;
    state->tab[3][3].shape = CORNER;
    state->tab[3][4].direction = NORTH;
    state->tab[3][4].shape = SEGMENT;
    state->tab[4][0].direction = EAST;
    state->tab[4][0].shape = ENDPOINT;
    state->tab[4][1].direction = NORTH;
    state->tab[4][1].shape = TEE;
    state->tab[4][2].direction = WEST;
    state->tab[4][2].shape = ENDPOINT;
    state->tab[4][3].direction = NORTH;
    state->tab[4][3].shape = ENDPOINT;
    state->tab[4][4].direction = NORTH;
    state->tab[4][4].shape = ENDPOINT; // Attribution de chaque direction et forme pour chaque case
    // Comment passer de state->tab à g?
    return g;
}

 
game 	game_default_solution (void){
    return NULL;
}

 
bool 	game_get_ajacent_square (cgame g, uint i, uint j, direction d, uint *pi_next, uint *pj_next){
    return true;
}

 
bool 	game_has_half_edge (cgame g, uint i, uint j, direction d){
    return true;
}

edge_status 	game_check_edge (cgame g, uint i, uint j, direction d){
    return NOEDGE;
}
 
bool 	game_is_well_paired (cgame g){
    return true;
}

 
bool 	game_is_connected (cgame g){
    return true;
}

