#include "game.h"

typedef struct piece_t {
    shape shape;
    direction direction;
} piece;

typedef struct game_s_t {
    piece **tab; 
} game_s;