#ifndef __GAME_STRUCT_H__
#define __GAME_STRUCT_H__

#include "game.h"

#include "game.h"

typedef struct piece_t {
    shape shape;
    direction direction;
} piece;

struct game_s_t {
    piece **tab; 
};

#endif /*__GAME_STRUCT_H__*/