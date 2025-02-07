#include "game.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"
#include "queue.h"

// Regarde si le jeu existe
void valid_game(cgame g) {
  if (g == NULL) {
    fprintf(stderr, "Invalid game argument\n");
    exit(EXIT_FAILURE);
  }
}

// Regarde si les coordonnees sont corectes (superieur à 0, inférieur à la
// taille du jeu)
void valid_coordinates(cgame g, uint i, uint j) {
  if (i >= g->height || j >= g->width || i < 0 || j < 0) {
    fprintf(stderr, "Invalid coordinates\n");
    exit(EXIT_FAILURE);
  }
}

// Créer et alloue un nouveau jeu
struct game_s *create_game(void) {
  struct game_s *state = malloc(sizeof(struct game_s));
  if (state == NULL) {
    fprintf(stderr, "Allocation error\n");
    exit(EXIT_FAILURE);
  }
  state->height = DEFAULT_SIZE;
  state->width = DEFAULT_SIZE;
  state->undo = NULL;
  state->redo = NULL;
  state->wrapping = false;
  state->tab = malloc(DEFAULT_SIZE * sizeof(piece));
  if (state->tab == NULL) {
    free(state);
    fprintf(stderr, "Allocation error\n");
    exit(EXIT_FAILURE);
  }

  // Allocation mémoire du tableau en 2D
  for (uint i = 0; i < DEFAULT_SIZE; i++) {
    state->tab[i] = malloc(DEFAULT_SIZE * sizeof(piece));
    if (state->tab[i] == NULL) {
      for (uint j = 0; j < i; j++) free(state->tab[j]);
      free(state->tab);
      free(state);
      fprintf(stderr, "Allocation error\n");
      exit(EXIT_FAILURE);
    }
  }
  return state;
}

// Créer un jeu où toutes les cases ont pour paramètres EMPTY et NORTH
game game_new_empty(void) {
  piece default_piece;
  default_piece.shape = EMPTY;
  default_piece.direction = NORTH;  // Initialisation des pièces de game (ici
                                    // EMPTY et NORTH car game_new_empty)
  struct game_s *state = create_game();

  for (uint i = 0; i < DEFAULT_SIZE; i++) {
    for (uint j = 0; j < DEFAULT_SIZE; j++) {
      state->tab[i][j] = default_piece;
      // Attribution de la direction et la forme de
      // chaque piece dans le tableau
    }
  }
  state->height = DEFAULT_SIZE;
  state->width = DEFAULT_SIZE;
  return state;
}

// Créer un jeu où les cases cherchent leurs paramètres à partir des tableaux
// shapes et orientations (si ils sont vides, on utilise les paramètres par
// défaut NORTH et EMPTY)
game game_new(shape *shapes, direction *orientations) {
  piece default_piece;
  uint index = 0;
  struct game_s *state = create_game();

  for (uint i = 0; i < DEFAULT_SIZE; i++) {
    for (uint j = 0; j < DEFAULT_SIZE; j++) {
      // On calcul l'index qui permet d'aller chercher les paramètres que l'on
      // veut attribuer à nos cases
      index = i * DEFAULT_SIZE + j;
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
  state->height = DEFAULT_SIZE;
  state->width = DEFAULT_SIZE;
  return state;
}

// Duplique le jeu g dans un nouveau jeu
game game_copy(cgame g) {
  valid_game(g);

  game new_game = game_new_empty_ext(g->height, g->width, g->wrapping);

  for (uint i = 0; i < g->height; i++) {
    for (uint j = 0; j < g->width; j++) {
      new_game->tab[i][j].shape = g->tab[i][j].shape;
      new_game->tab[i][j].direction = g->tab[i][j].direction;
    }
  }

  return new_game;
}

// Compare deux jeux g1 et g2 et retourne true si ils sont égaux, false sinon
bool game_equal(cgame g1, cgame g2, bool ignore_orientation) {
  valid_game(g1);
  valid_game(g2);
  if (g1->width != g2->width || g1->height != g2->height ||
      g1->wrapping != g2->wrapping) {
    return false;
  }
  if (!ignore_orientation) {
    for (uint i = 0; i < g1->height; i++) {
      for (uint j = 0; j < g1->width; j++) {
        if (g1->tab[i][j].shape != g2->tab[i][j].shape ||
            g1->tab[i][j].direction != g2->tab[i][j].direction) {
          return false;
        }
      }
    }
  } else {
    for (uint i = 0; i < g1->height; i++) {
      for (uint j = 0; j < g1->width; j++) {
        if (g1->tab[i][j].shape != g2->tab[i][j].shape) {
          return false;
        }
      }
    }
  }
  return true;
}

// Supprime le jeu g et libère sa mémoire
void game_delete(game g) {
  assert(g != NULL);

  for (uint i = 0; i < g->height; i++) {
    free(g->tab[i]);
  }
  free(g->tab);

  if (g->undo) {
    queue_clear_full(g->undo, free);
    queue_free(g->undo);
  }

  if (g->redo) {
    queue_clear_full(g->redo, free);
    queue_free(g->redo);
  }

  free(g);
}

// Remplace la forme de la case aux coordonnées (i,j) par la forme s
void game_set_piece_shape(game g, uint i, uint j, shape s) {
  valid_game(g);
  valid_coordinates(g, i, j);
  g->tab[i][j].shape = s;
}

// Remplace la direction de la case aux coordonnées (i,j) par la direction o
void game_set_piece_orientation(game g, uint i, uint j, direction o) {
  valid_game(g);
  valid_coordinates(g, i, j);
  g->tab[i][j].direction = o;
}

// Retourne la forme de la case aux coordonnées (i,j)
shape game_get_piece_shape(cgame g, uint i, uint j) {
  valid_game(g);
  valid_coordinates(g, i, j);
  return g->tab[i][j].shape;
}

// Retourne la direction de la case aux coordonnées (i,j)
direction game_get_piece_orientation(cgame g, uint i, uint j) {
  valid_game(g);
  valid_coordinates(g, i, j);
  return g->tab[i][j].direction;
}

// Pivote de un quart de tour la case aux coordonnées (i,j) (dans le sens
// horaire si nb_quarter_turns est positif, anti-horaire si négatif)
void game_play_move(game g, uint i, uint j, int nb_quarter_turns) {
  valid_game(g);
  valid_coordinates(g, i, j);

  if (!g->undo) g->undo = queue_new();
  direction new_dir = g->tab[i][j].direction;

  if (!queue_is_empty(g->undo)) {
    played_move *undo_move = queue_peek_tail(g->undo);
    // On regarde si le coup joué est un coup annulé ou rejoué, si c'est le cas
    // alors on l'effectue et on termine la fonction
    if (i == undo_move->i && j == undo_move->j &&
        nb_quarter_turns == (undo_move->nb_quarter_turns * (-1))) {
      if (nb_quarter_turns > 0) {
        for (int k = 0; k < nb_quarter_turns; k++) {
          new_dir = (new_dir + 1) % 4;
        }
      } else if (nb_quarter_turns < 0) {
        nb_quarter_turns = nb_quarter_turns * (-1);
        for (int k = 0; k < nb_quarter_turns; k++) {
          new_dir = (new_dir - 1) % 4;
        }
      }
      g->tab[i][j].direction = new_dir;
      exit(EXIT_SUCCESS);
    }
  }
  played_move *data = malloc(sizeof(played_move));
  if (!data) exit(EXIT_FAILURE);
  data->i = i;
  data->j = j;
  data->nb_quarter_turns = nb_quarter_turns;

  queue_push_tail(g->undo, data);

  if (g->redo) {
    while (!queue_is_empty(g->redo)) {
      played_move *move = queue_pop_head(g->redo);
      free(move);
    }
    queue_free(g->redo);
    g->redo = NULL;
  }

  // On teste si nb_quarter_turns est positif ou négatif pour connaitre le sens
  // de rotation
  if (nb_quarter_turns > 0) {
    // On fait une boucle for pour le nombre de quart de tour à faire
    for (int k = 0; k < nb_quarter_turns; k++) {
      new_dir = (new_dir + 1) % 4;
    }
  } else if (nb_quarter_turns < 0) {
    // On transforme nb_quarter_turns en positif pour la boucle
    nb_quarter_turns = nb_quarter_turns * (-1);
    for (int k = 0; k < nb_quarter_turns; k++) {
      new_dir = (new_dir - 1) % 4;
    }
  }
  g->tab[i][j].direction = new_dir;
}

// Vérifie si le jeu est gagnant
bool game_won(cgame g) {
  valid_game(g);

  return game_is_connected(g) && game_is_well_paired(g);
}

// Transforme la direction de toutes les cases vers le nord
void game_reset_orientation(game g) {
  valid_game(g);
  for (int i = 0; i < g->height; i++) {
    for (int j = 0; j < g->width; j++) {
      g->tab[i][j].direction = NORTH;
    }
  }
  if (g->undo)
    queue_clear_full(g->undo, free);  // On supprime l'historique de undo (cf.
                                      // doc game_ext.c game_undo)
}

// Mélange les directions de toutes les cases aléatoirement
void game_shuffle_orientation(game g) {
  valid_game(g);
  for (int i = 0; i < g->height; i++) {
    for (int j = 0; j < g->width; j++) {
      int rand_dir = rand() % 4;
      g->tab[i][j].direction = rand_dir;
    }
  }
}
