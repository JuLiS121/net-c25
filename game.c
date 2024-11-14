#include <stdio.h>
#include <stdlib.h>
#include "game.h"
#include "game_aux.h"
#include "game_struct.h"

shape new_shape = NULL;
direction new_dir = NULL; 
game g = NULL;
uint i = 0, j = 0;


game 	game_new_empty (void){
    return NULL;
}

 
game 	game_new (shape *shapes, direction *orientations){
    return NULL;
}

game 	game_copy (cgame g){
    return NULL;
}

 
bool 	game_equal (cgame g1, cgame g2, bool ignore_orientation){
    return true;
}

 
void 	game_delete (game g){

}

 
void 	game_set_piece_shape (game g, uint i, uint j, shape s){

}

 
void 	game_set_piece_orientation (game g, uint i, uint j, direction o){

}

 
shape 	game_get_piece_shape (cgame g, uint i, uint j){
    return NULL;
}

 
direction 	game_get_piece_orientation (cgame g, uint i, uint j){
    return NULL;
}

 
void 	game_play_move (game g, uint i, uint j, int nb_quarter_turns){

}

 
bool 	game_won (cgame g){
    return true;
}

 
void 	game_reset_orientation (game g){

}

void 	game_shuffle_orientation (game g){

}


int main(){

    return EXIT_SUCCESS;
}
