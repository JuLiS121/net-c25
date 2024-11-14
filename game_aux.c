#include <stdio.h>
#include <stdlib.h>
#include "game.h"
#include "game_aux.h"
#include "game_struct.h"

shape new_shape = NULL;
direction new_dir = NULL; 
game g = NULL;
uint i = 0, j = 0;


void 	game_print (cgame g){

}

 
game 	game_default (void){
    return NULL;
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
    return NULL;
}
 
bool 	game_is_well_paired (cgame g){
    return true;
}

 
bool 	game_is_connected (cgame g){
    return true;
}

int main(){

    return EXIT_SUCCESS;
}
