#include "game.h"

#include <stdio.h>
#include <stdlib.h>

#include "game_aux.h"
#include "game_struct.h"

game game_new_empty(void) {
  piece default_piece;
  default_piece.shape = EMPTY;
  default_piece.direction = NORTH;  // Initialisation des pièces de game (ici
                                    // EMPTY et NORTH car game_new_empty)
  struct game_s *state = malloc(sizeof(struct game_s));
  state->tab = malloc(DEFAULT_SIZE * sizeof(piece));
  for (uint i = 0; i < DEFAULT_SIZE; i++) {
    state->tab[i] = malloc(
        DEFAULT_SIZE * sizeof(piece));  // Allocation mémoire du tableau en 2D
  }

  for (uint i = 0; i < DEFAULT_SIZE; i++) {
    for (uint j = 0; j < DEFAULT_SIZE; j++) {
      state->tab[i][j] =
          default_piece;  // Attribution de la direction et la forme de
                          // chaque piece dans le tableau
    }
  }
  return state;
}

game game_new(shape *shapes, direction *orientations) {
  piece default_piece;
  uint array;
  struct game_s *state = malloc(sizeof(struct game_s));
  state->tab = malloc(DEFAULT_SIZE * sizeof(piece));
  for (uint i = 0; i < DEFAULT_SIZE; i++) {
    state->tab[i] = malloc(
        DEFAULT_SIZE * sizeof(piece));  // Allocation mémoire du tableau en 2D
  }

  for (uint i = 0; i < DEFAULT_SIZE; i++) {
    for (uint j = 0; j < DEFAULT_SIZE; j++) {
      default_piece.direction = orientations[array];
      default_piece.shape = shapes[array];
      state->tab[i][j] =
          default_piece;  // Attribution de la direction et la forme de
                          // chaque piece dans le tableau
    }
  }
  return state;
}

game game_copy(cgame g) {
  if (g == NULL) {
    exit(EXIT_FAILURE);
  }
  shape s[g->hauteur * g->largeur];
  direction d[g->hauteur * g->largeur];
  int i = 0, k = 0;
  while (i < g->hauteur) {
    int j = 0;
    while (j < g->largeur) {
      s[k] = g->tab[i][j].shape;
      d[k] = g->tab[i][j].direction;
      j++;
      k++;
    }
    i++;
  }
  game g2 = game_new(s, d);
  return g2;
}

bool game_equal(cgame g1, cgame g2, bool ignore_orientation) {
  if (g1 == NULL || g2 == NULL) {
    exit(EXIT_FAILURE);
  }
  if (g1->largeur != g2->largeur || g1->hauteur != g2->hauteur) {
    return false;
  }
  if (!ignore_orientation) {
    int i = 0;
    while (i < g1->hauteur) {
      int j = 0;
      while (j < g1->largeur) {
        if (g1->tab[i][j].shape != g2->tab[i][j].shape ||
            g1->tab[i][j].direction != g2->tab[i][j].direction) {
          return false;
        }
        j++;
      }
      i++;
    }
  } else {
    int i = 0;
    while (i < g1->hauteur) {
      int j = 0;
      while (j < g1->largeur) {
        if (g1->tab[i][j].shape != g2->tab[i][j].shape) {
          return false;
        }
        j++;
      }
      i++;
    }
  }
  return true;
}

void game_delete(game g) {
  if (g == NULL) {
    exit(EXIT_FAILURE);
  }
  int i = 0;
  while (i < g->hauteur) {
    free(g->tab[i]);
    i++;
  }
  free(g->tab);
  free(g);
}

void game_set_piece_shape(game g, uint i, uint j, shape s) {
  if (g == NULL) {
    exit(EXIT_FAILURE);
  }
  g->tab[i][j].shape = s;
}

void game_set_piece_orientation(game g, uint i, uint j, direction o) {
  if (g == NULL) {
    exit(EXIT_FAILURE);
  }
  g->tab[i][j].direction = o;
}

shape game_get_piece_shape(cgame g, uint i, uint j) {
  if (g == NULL) {
    exit(EXIT_FAILURE);
  }
  return g->tab[i][j].shape;
}

direction game_get_piece_orientation(cgame g, uint i, uint j) {
  if (g == NULL) {
    exit(EXIT_FAILURE);
  }
  return g->tab[i][j].direction;
}

void game_play_move(game g, uint i, uint j, int nb_quarter_turns) {
  if (g == NULL) {
    exit(EXIT_FAILURE);
  }
  if (nb_quarter_turns >
      0) {  // Test pour savoir si nb_quarter_turns est positif ou négatif
    for (int k = 0; k < nb_quarter_turns;
         k++) {  // Boucle pour faire le nombre de quart de tour nécessaire
      if (g->tab[i][j].direction ==
          WEST)  // Gestion de "WEST" car dernière direction de "direction" et
                 // "NORTH" est la première
        g->tab[i][j].direction = NORTH;
      else
        g->tab[i][j].direction = g->tab[i][j].direction++;
    }
  } else {
    for (int k = 0; k > nb_quarter_turns;
         k--) {  // Boucle pour faire le nombre de quart de tour nécessaire dans
                 // le sens inverse
      if (g->tab[i][j].direction ==
          NORTH)  // Gestion de "NORTH" car première direction de "direction" et
                  // "WEST" est la dernière
        g->tab[i][j].direction = WEST;
      else
        g->tab[i][j].direction = g->tab[i][j].direction--;
    }
  }
}

bool game_won(cgame g) { return true; }

void game_reset_orientation(game g) {}

void game_shuffle_orientation(game g) {}
