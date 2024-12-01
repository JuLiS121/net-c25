#include "game.h"

#include <stdio.h>
#include <stdlib.h>

#include "game_aux.h"
#include "game_struct.h"

// Regarde si le jeu existe
bool valid_game(cgame g) {
  if (g == NULL) {
    return false;
  }
  return true;
}

// Regarde si les coordonnees sont corectes (superieur à 0, inférieur à la
// taille du jeu)
bool valid_coordinates(uint i, uint j) {
  if (i > DEFAULT_SIZE || j > DEFAULT_SIZE || i < 0 || j < 0) {
    return false;
  }
  return true;
}

// Créer un jeu où toutes les cases ont pour paramètres EMPTY et NORTH
game game_new_empty(void) {
  piece default_piece;
  default_piece.shape = EMPTY;
  default_piece.direction = NORTH;  // Initialisation des pièces de game (ici
                                    // EMPTY et NORTH car game_new_empty)
  struct game_s *state = malloc(sizeof(struct game_s));
  if (state == NULL) exit(EXIT_FAILURE);
  state->tab = malloc(DEFAULT_SIZE * sizeof(piece));
  if (state->tab == NULL) exit(EXIT_FAILURE);

  // Allocation mémoire du tableau en 2D
  for (uint i = 0; i < DEFAULT_SIZE; i++) {
    state->tab[i] = malloc(DEFAULT_SIZE * sizeof(piece));
    if (state->tab[i] == NULL) exit(EXIT_FAILURE);
  }

  for (uint i = 0; i < DEFAULT_SIZE; i++) {
    for (uint j = 0; j < DEFAULT_SIZE; j++) {
      state->tab[i][j] = default_piece;
      // Attribution de la direction et la forme de
      // chaque piece dans le tableau
    }
  }
  return state;
}

// Créer un jeu où les cases cherche leurs paramètres à partir des tableaux
// shapes et orientations (si ils sont vides, on utilise les paramètres par
// défaut NORTH et EMPTY)
game game_new(shape *shapes, direction *orientations) {
  piece default_piece;
  uint index = 0;
  struct game_s *state = malloc(sizeof(struct game_s));
  if (state == NULL) exit(EXIT_FAILURE);
  state->tab = malloc(DEFAULT_SIZE * sizeof(piece));
  if (state->tab == NULL) exit(EXIT_FAILURE);

  // Allocation mémoire du tableau en 2D
  for (uint i = 0; i < DEFAULT_SIZE; i++) {
    state->tab[i] = malloc(DEFAULT_SIZE * sizeof(piece));
    if (state->tab[i] == NULL) exit(EXIT_FAILURE);
  }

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
  return state;
}

// Duplique le jeu g dans un nouveau jeu
game game_copy(cgame g) {
  if (!valid_game(g)) exit(EXIT_FAILURE);
  shape s[DEFAULT_SIZE /*g->hauteur*/ * DEFAULT_SIZE /*g->largeur*/];
  direction d[DEFAULT_SIZE /*g->hauteur*/ * DEFAULT_SIZE /*g->largeur*/];
  int i = 0, k = 0;
  while (i < DEFAULT_SIZE /*g->hauteur*/) {
    int j = 0;
    while (j < DEFAULT_SIZE /*g->largeur*/) {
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

// Compare deux jeux g1 et g2 et retourne true si il sont égaux, false sinon
bool game_equal(cgame g1, cgame g2, bool ignore_orientation) {
  if (!valid_game(g1)) exit(EXIT_FAILURE);
  if (!valid_game(g2)) exit(EXIT_FAILURE);
  /*if (g1->largeur != g2->largeur || g1->hauteur != g2->hauteur) {
    return false;
  }*/
  if (!ignore_orientation) {
    int i = 0;
    while (i < DEFAULT_SIZE /*g1->hauteur*/) {
      int j = 0;
      while (j < DEFAULT_SIZE /*g1->largeur*/) {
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
    while (i < DEFAULT_SIZE /*g1->hauteur*/) {
      int j = 0;
      while (j < DEFAULT_SIZE /*g1->largeur*/) {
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

// Supprime le jeu j et libère sa mémoire
void game_delete(game g) {
  if (!valid_game(g)) exit(EXIT_FAILURE);
  int i = 0;
  while (i < DEFAULT_SIZE) {
    free(g->tab[i]);
    i++;
  }
  free(g->tab);
  free(g);
}

// Remplace la forme de la case aux coordonnées (i,j) par la forme s
void game_set_piece_shape(game g, uint i, uint j, shape s) {
  if (!valid_game(g)) exit(EXIT_FAILURE);
  if (!valid_coordinates(i, j)) exit(EXIT_FAILURE);
  g->tab[i][j].shape = s;
}

// Remplace la direction de la case aux coordonnées (i,j) par la direction o
void game_set_piece_orientation(game g, uint i, uint j, direction o) {
  if (!valid_game(g)) exit(EXIT_FAILURE);
  if (!valid_coordinates(i, j)) exit(EXIT_FAILURE);
  g->tab[i][j].direction = o;
  // Pour les fonctions set, on attribue les paramètres donnés (o ou s) à la
  // case située aux coordonnées (i,j)
}

// Retourne la forme de la case aux coordonnèes (i,j)
shape game_get_piece_shape(cgame g, uint i, uint j) {
  if (!valid_game(g)) exit(EXIT_FAILURE);
  if (!valid_coordinates(i, j)) exit(EXIT_FAILURE);
  return g->tab[i][j].shape;
}

// Retourne la direction de la case aux coordonnèes (i,j)
direction game_get_piece_orientation(cgame g, uint i, uint j) {
  if (!valid_game(g)) exit(EXIT_FAILURE);
  if (!valid_coordinates(i, j)) exit(EXIT_FAILURE);
  return g->tab[i][j].direction;
  // Pour les fonctions get, on retourne l'information demandée
  // de la case située aux coordonnées (i,j)
}

// Pivote de un quart de tour la case aux coordonnées (i,j) (dans le sens
// horaire si nb_quarter_turns est positif, anti-horaire si négatif)
void game_play_move(game g, uint i, uint j, int nb_quarter_turns) {
  if (!valid_game(g)) exit(EXIT_FAILURE);
  if (!valid_coordinates(i, j)) exit(EXIT_FAILURE);
  direction new_dir = g->tab[i][j].direction;
  // On teste si nb_quarter_turns est positif ou négatif pour connaitre le sens
  // de rotation
  if (nb_quarter_turns > 0) {
    // On fait une boucle for pour le nombre de quart de tour à faire
    for (int k = 0; k < nb_quarter_turns; k++) {
      new_dir = (new_dir + 1) % 4;
    }
    g->tab[i][j].direction = new_dir;
  } else if (nb_quarter_turns < 0) {
    // On transforme nb_quarter_turns en positif pour la boucle
    nb_quarter_turns = nb_quarter_turns * (-1);
    for (int k = 0; k < nb_quarter_turns; k++) {
      new_dir = (new_dir - 1) % 4;
    }
    g->tab[i][j].direction = new_dir;
  }
}

// Regarde si le jeu est gagnant, retourne true si c'est le cas, false sinon
bool game_won(cgame g) {
  if (!valid_game(g)) exit(EXIT_FAILURE);
  return game_is_connected(g) && game_is_well_paired(g);
}

// Transforme la direction de toutes les cases vers le nord
void game_reset_orientation(game g) {
  if (!valid_game(g)) exit(EXIT_FAILURE);
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      g->tab[i][j].direction = NORTH;
    }
  }
}

// Mélange les directions de toutes les cases aléatoirement
void game_shuffle_orientation(game g) {
  if (!valid_game(g)) exit(EXIT_FAILURE);
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      int rand_dir = rand() % 4;
      g->tab[i][j].direction = rand_dir;
    }
  }
}
