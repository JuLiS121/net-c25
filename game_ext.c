#include "game_ext.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_aux.h"
#include "game_struct.h"
#include "queue.c"
#include "queue.h"

// Regarde si le jeu existe
void valid_game_v2(cgame g) {
  if (g == NULL) {
    fprintf(stderr, "Invalid game argument\n");
    exit(EXIT_FAILURE);
  }
}

// Créer et alloue un jeu avec h lignes et w colonnes, is_wrapping indique si le
// jeu doit connecter les bords opposés
struct game_s *create_game_v2(uint h, uint w, bool is_wrapping) {
  struct game_s *state = malloc(sizeof(struct game_s));
  if (state == NULL) {
    fprintf(stderr, "Allocation error\n");
    exit(EXIT_FAILURE);
  }
  state->tab = malloc(h * sizeof(piece));
  if (state->tab == NULL) {
    free(state);
    fprintf(stderr, "Allocation error\n");
    exit(EXIT_FAILURE);
  }

  // Allocation mémoire du tableau en 2D
  for (uint i = 0; i < h; i++) {
    state->tab[i] = malloc(w * sizeof(piece));
    if (state->tab[i] == NULL) {
      for (uint j = 0; j < i; j++) free(state->tab[j]);
      free(state->tab);
      free(state);
      fprintf(stderr, "Allocation error\n");
      exit(EXIT_FAILURE);
    }
  }
  state->height = h;
  state->width = w;
  state->wrapping = is_wrapping;
  state->undo = queue_new();
  state->redo = queue_new();
  return state;
}

// Créer un jeu où les cases cherchent leurs paramètres à partir des tableaux
// shapes et orientations (si ils sont vides, on utilise les paramètres par
// défaut NORTH et EMPTY) en spécifiant le nombre de colonnes, de lignes et si
// le jeu est "wrapping"
game game_new_ext(uint nb_rows, uint nb_cols, shape *shapes,
                  direction *orientations, bool wrapping) {
  piece default_piece;
  uint index = 0;
  struct game_s *state = create_game_v2(nb_rows, nb_cols, wrapping);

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
  state->undo = queue_new();
  state->redo = queue_new();
  return state;
}

// Créer un jeu où toutes les cases ont pour paramètres EMPTY et NORTH en
// spécifiant le nombre de colonnes, de lignes et si le jeu et "wrapping"
game game_new_empty_ext(uint nb_rows, uint nb_cols, bool wrapping) {
  piece default_piece;
  default_piece.shape = EMPTY;
  default_piece.direction = NORTH;  // Initialisation des pièces de game (ici
                                    // EMPTY et NORTH car game_new_empty)
  struct game_s *state = create_game_v2(nb_rows, nb_cols, wrapping);

  for (uint i = 0; i < nb_rows; i++) {
    for (uint j = 0; j < nb_cols; j++) {
      state->tab[i][j] = default_piece;
      // Attribution de la direction et la forme de
      // chaque piece dans le tableau
    }
  }
  return state;
}

// Retourne le nombre de lignes du jeu g
uint game_nb_rows(cgame g) {
  valid_game_v2(g);
  return g->height;
}

// Retourne le nombre de colonnes du jeu g
uint game_nb_cols(cgame g) {
  valid_game_v2(g);
  return g->width;
}

// Vérifie si le jeu g est wrapping
bool game_is_wrapping(cgame g) {
  valid_game_v2(g);
  return g->wrapping;
}

// Annule les derniers coups joués
void game_undo(game g) {
  valid_game_v2(g);

  if (!queue_is_empty(g->undo)) {
    played_move *last_move = queue_peek_tail(g->undo);

    uint i = last_move->i;
    uint j = last_move->j;
    int reverse_move = last_move->nb_quarter_turns * (-1);
    direction dir = game_get_piece_orientation(g, i, j);

    if (reverse_move > 0)
      game_set_piece_orientation(g, i, j, (dir + 1) % 4);
    else
      game_set_piece_orientation(g, i, j, ((dir + NB_DIRS) - 1) % 4);

    queue_push_tail(g->redo, last_move);
    queue_pop_tail(g->undo);
  }
}

// Rejoue les derniers coups annulés
void game_redo(game g) {
  valid_game_v2(g);

  if (!queue_is_empty(g->redo)) {
    played_move *last_move = queue_peek_tail(g->redo);

    uint i = last_move->i;
    uint j = last_move->j;
    int redo_move = last_move->nb_quarter_turns * (-1);
    direction dir = game_get_piece_orientation(g, i, j);

    if (redo_move < 0)
      game_set_piece_orientation(g, i, j, (dir + 1) % 4);
    else
      game_set_piece_orientation(g, i, j, ((dir + NB_DIRS) - 1) % 4);

    queue_push_tail(g->undo, last_move);
    queue_pop_tail(g->redo);
  }
}
