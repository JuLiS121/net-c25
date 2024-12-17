#ifndef __GAME_STRUCT_H__
#define __GAME_STRUCT_H__

#include "game.h"
#include "queue.h"

/*structure contenent la forme et l'orientation d'une piece*/
typedef struct piece_t {
  shape shape;
  direction direction;
} piece;

/*structure contenent la grille de jeu et ses dimention*/
struct game_s {
  piece **tab;  // Tableau contenent chaque ligne de la grille de jeu sous forme
                // de tableau
  int height;   // Hauteur de la grille
  int width;    // Largeur de la grille
  bool wrapping;  // Booléen indiquant si le jeu est en wrapping ou non
  queue *undo;
  queue *redo;
};

typedef struct played_move {
  uint i;
  uint j;
  int nb_quarter_turns;
} played_move;

#endif /*__GAME_STRUCT_H__*/