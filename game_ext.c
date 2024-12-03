#include "game_ext.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_aux.h"
#include "game_struct.h"

// Regarde si le jeu existe
void valid_game_v2(cgame g) {
  if (g == NULL) {
    fprintf(stderr, "Invalid game argument\n");
    exit(EXIT_FAILURE);
  }
}

struct game_s *create_game_v2(uint h, uint w) {
  struct game_s *state = malloc(sizeof(struct game_s));
  if (state == NULL) {
    fprintf(stderr, "Allocation error\n");
    exit(EXIT_FAILURE);
  }
  state->tab = malloc(h * sizeof(piece));
  if (state->tab == NULL) {
    fprintf(stderr, "Allocation error\n");
    exit(EXIT_FAILURE);
  }

  // Allocation mémoire du tableau en 2D
  for (uint i = 0; i < h; i++) {
    state->tab[i] = malloc(w * sizeof(piece));
    if (state->tab[i] == NULL) {
      fprintf(stderr, "Allocation error\n");
      exit(EXIT_FAILURE);
    }
  }
  state->height = h;
  state->width = w;
  return state;
}

game game_new_ext(uint nb_rows, uint nb_cols, shape *shapes,
                  direction *orientations, bool wrapping) {
  piece default_piece;
  uint index = 0;
  struct game_s *state = create_game_v2(nb_rows, nb_cols);

  for (uint i = 0; i < nb_rows; i++) {
    for (uint j = 0; j < nb_cols; j++) {
      // On calcul l'index qui permet d'aller chercher les paramètres que l'on
      // veut attribuer à nos cases
      index = i * nb_cols + j;
      if (orientations == NULL)
        default_piece.direction = NORTH;
      else
        default_piece.direction = orientations[index];
      if (shapes == NULL)
        default_piece.shape = EMPTY;
      else
        default_piece.shape = shapes[index];
      // Si l'orientation ou la forme est nulle, on atribue le
      // paramètre par défaut (NORTH et EMPTY), sinon on attribue l'élément dans
      // les tableaux qui correspond à la case grace à l'index
      state->tab[i][j] = default_piece;
    }
  }
  state->wrapping = wrapping;
  return state;
}

game game_new_empty_ext(uint nb_rows, uint nb_cols, bool wrapping) {
  piece default_piece;
  default_piece.shape = EMPTY;
  default_piece.direction = NORTH;  // Initialisation des pièces de game (ici
                                    // EMPTY et NORTH car game_new_empty)
  struct game_s *state = create_game_v2(nb_rows, nb_cols);

  for (uint i = 0; i < DEFAULT_SIZE; i++) {
    for (uint j = 0; j < DEFAULT_SIZE; j++) {
      state->tab[i][j] = default_piece;
      // Attribution de la direction et la forme de
      // chaque piece dans le tableau
    }
  }
  state->wrapping = wrapping;
  return state;
}

uint game_nb_rows(cgame g) {
  valid_game_v2(g);
  return g->height;
}

uint game_nb_cols(cgame g) {
  valid_game_v2(g);
  return g->width;
}

bool game_is_wrapping(cgame g) {
  valid_game_v2(g);
  return g->wrapping;
}

void game_undo(game g) {}

void game_redo(game g) {}