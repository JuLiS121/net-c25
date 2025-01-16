#include "game_aux.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_struct.h"

// Regarde si le jeu existe
void valid_game_aux(cgame g) {
  if (g == NULL) {
    fprintf(stderr, "Invalid game argument\n");
    exit(EXIT_FAILURE);
  }
}

// Regarde si les coordonnees sont corectes (superieur à 0, inférieur à la
// taille du jeu)
void valid_coordinates_aux(cgame g, uint i, uint j) {
  if (i > g->height || j > g->width || i < 0 || j < 0) {
    fprintf(stderr, "Invalid coordinates\n");
    exit(EXIT_FAILURE);
  }
}

// Créer et alloue un nouveau jeu
struct game_s *create_game_aux(void) {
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
      for (uint j = 0; j < i; j++) {
        free(state->tab[j]);
      }
      free(state->tab);
      free(state);
      fprintf(stderr, "Allocation error\n");
      exit(EXIT_FAILURE);
    }
  }
  return state;
}

// Permet d'obtenir le caractère qui représente une forme (exemple: NORTH +
// ENDPOINT -> "^"), "d" représente la direction de la forme et "s" la forme que
// l'on veut
char *shape_to_char(direction d, shape s) {
  char *res = " ";
  if (s == ENDPOINT) {
    if (d == NORTH)
      res = "^";
    else if (d == SOUTH)
      res = "v";
    else if (d == EAST)
      res = ">";
    else if (d == WEST)
      res = "<";
  } else if (s == SEGMENT) {
    if (d == NORTH || d == SOUTH)
      res = "|";
    else if (d == EAST || d == WEST)
      res = "-";
  } else if (s == CORNER) {
    if (d == NORTH)
      res = "└";
    else if (d == SOUTH)
      res = "┐";
    else if (d == EAST)
      res = "┌";
    else if (d == WEST)
      res = "┘";
  } else if (s == TEE) {
    if (d == NORTH)
      res = "┴";
    else if (d == SOUTH)
      res = "├";
    else if (d == EAST)
      res = "┬";
    else if (d == WEST)
      res = "┤";
  } else if (s == CROSS)
    res = "+";
  return res;
}

// Affiche le jeu
void game_print(cgame g) {
  valid_game_aux(g);

  // Nombre de colonne
  printf("   ");
  for (uint i = 0; i < g->width; i++) {
    printf("%d ", i);
  }
  printf("\n");

  printf("   ");
  for (uint i = 0; i < g->width; i++) {
    printf("--");
  }
  printf("\n");

  char *tile;
  for (uint i = 0; i < g->height; i++) {
    printf("%d |", i);
    for (uint j = 0; j < g->width; j++) {
      tile = shape_to_char(game_get_piece_orientation(g, i, j),
                           game_get_piece_shape(g, i, j));
      printf("%s ", tile);
    }
    printf("|\n");
  }
  printf("   ");
  for (uint i = 0; i < g->width; i++) {
    printf("--");
  }
  printf("\n");
}

// Créer un jeu avec les paramètres de "default_game" (cf Documentation Net)
game game_default(void) {
  struct game_s *state = create_game_aux();

  state->tab[0][0].direction = WEST;
  state->tab[0][0].shape = CORNER;
  state->tab[0][1].direction = NORTH;
  state->tab[0][1].shape = ENDPOINT;
  state->tab[0][2].direction = WEST;
  state->tab[0][2].shape = ENDPOINT;
  state->tab[0][3].direction = NORTH;
  state->tab[0][3].shape = CORNER;
  state->tab[0][4].direction = SOUTH;
  state->tab[0][4].shape = ENDPOINT;
  state->tab[1][0].direction = SOUTH;
  state->tab[1][0].shape = TEE;
  state->tab[1][1].direction = WEST;
  state->tab[1][1].shape = TEE;
  state->tab[1][2].direction = NORTH;
  state->tab[1][2].shape = TEE;
  state->tab[1][3].direction = EAST;
  state->tab[1][3].shape = TEE;
  state->tab[1][4].direction = EAST;
  state->tab[1][4].shape = TEE;
  state->tab[2][0].direction = EAST;
  state->tab[2][0].shape = ENDPOINT;
  state->tab[2][1].direction = NORTH;
  state->tab[2][1].shape = ENDPOINT;
  state->tab[2][2].direction = WEST;
  state->tab[2][2].shape = TEE;
  state->tab[2][3].direction = WEST;
  state->tab[2][3].shape = ENDPOINT;
  state->tab[2][4].direction = WEST;
  state->tab[2][4].shape = SEGMENT;
  state->tab[3][0].direction = SOUTH;
  state->tab[3][0].shape = ENDPOINT;
  state->tab[3][1].direction = SOUTH;
  state->tab[3][1].shape = TEE;
  state->tab[3][2].direction = NORTH;
  state->tab[3][2].shape = TEE;
  state->tab[3][3].direction = WEST;
  state->tab[3][3].shape = CORNER;
  state->tab[3][4].direction = NORTH;
  state->tab[3][4].shape = SEGMENT;
  state->tab[4][0].direction = EAST;
  state->tab[4][0].shape = ENDPOINT;
  state->tab[4][1].direction = WEST;
  state->tab[4][1].shape = TEE;
  state->tab[4][2].direction = SOUTH;
  state->tab[4][2].shape = ENDPOINT;
  state->tab[4][3].direction = EAST;
  state->tab[4][3].shape = ENDPOINT;
  state->tab[4][4].direction = SOUTH;
  state->tab[4][4].shape = ENDPOINT;
  // Attribution de chaque direction et forme pour chaque case
  state->height = DEFAULT_SIZE;
  state->width = DEFAULT_SIZE;
  return state;
}

// Créer un jeu avec la solution de "default_game" (cf Documentation Net)
game game_default_solution(void) {
  struct game_s *state = create_game_aux();

  state->tab[0][0].direction = EAST;
  state->tab[0][0].shape = CORNER;
  state->tab[0][1].direction = WEST;
  state->tab[0][1].shape = ENDPOINT;
  state->tab[0][2].direction = EAST;
  state->tab[0][2].shape = ENDPOINT;
  state->tab[0][3].direction = SOUTH;
  state->tab[0][3].shape = CORNER;
  state->tab[0][4].direction = SOUTH;
  state->tab[0][4].shape = ENDPOINT;
  state->tab[1][0].direction = EAST;
  state->tab[1][0].shape = TEE;
  state->tab[1][1].direction = SOUTH;
  state->tab[1][1].shape = TEE;
  state->tab[1][2].direction = SOUTH;
  state->tab[1][2].shape = TEE;
  state->tab[1][3].direction = NORTH;
  state->tab[1][3].shape = TEE;
  state->tab[1][4].direction = WEST;
  state->tab[1][4].shape = TEE;
  state->tab[2][0].direction = NORTH;
  state->tab[2][0].shape = ENDPOINT;
  state->tab[2][1].direction = NORTH;
  state->tab[2][1].shape = ENDPOINT;
  state->tab[2][2].direction = EAST;
  state->tab[2][2].shape = TEE;
  state->tab[2][3].direction = WEST;
  state->tab[2][3].shape = ENDPOINT;
  state->tab[2][4].direction = NORTH;
  state->tab[2][4].shape = SEGMENT;
  state->tab[3][0].direction = EAST;
  state->tab[3][0].shape = ENDPOINT;
  state->tab[3][1].direction = SOUTH;
  state->tab[3][1].shape = TEE;
  state->tab[3][2].direction = NORTH;
  state->tab[3][2].shape = TEE;
  state->tab[3][3].direction = SOUTH;
  state->tab[3][3].shape = CORNER;
  state->tab[3][4].direction = NORTH;
  state->tab[3][4].shape = SEGMENT;
  state->tab[4][0].direction = EAST;
  state->tab[4][0].shape = ENDPOINT;
  state->tab[4][1].direction = NORTH;
  state->tab[4][1].shape = TEE;
  state->tab[4][2].direction = WEST;
  state->tab[4][2].shape = ENDPOINT;
  state->tab[4][3].direction = NORTH;
  state->tab[4][3].shape = ENDPOINT;
  state->tab[4][4].direction = NORTH;
  state->tab[4][4].shape = ENDPOINT;
  // Attribution de chaque direction et forme pour chaque case
  state->height = DEFAULT_SIZE;
  state->width = DEFAULT_SIZE;
  return state;
}

// Obtient les coordonnées de la case adjacente à la case (i,j) dans la
// direction d et stock ces coordonnées dans pi_next et pj_next
// Retourne true si la case adjacente existe et false sinon
bool game_get_ajacent_square(cgame g, uint i, uint j, direction d,
                             uint *pi_next, uint *pj_next) {
  valid_game_aux(g);
  valid_coordinates_aux(g, i, j);
  if (d == NORTH) {
    *pi_next = i - 1;
    *pj_next = j;
  } else if (d == SOUTH) {
    *pi_next = i + 1;
    *pj_next = j;
  } else if (d == EAST) {
    *pi_next = i;
    *pj_next = j + 1;
  } else if (d == WEST) {
    *pi_next = i;
    *pj_next = j - 1;
  }
  if (g->wrapping == false) {
    return (*pi_next < g->height && *pj_next < g->width && *pi_next >= 0 &&
            *pj_next >= 0);
  } else {
    if (i == 0 && d == NORTH)
      *pi_next = g->height - 1;
    else if (i + 1 == g->height && d == SOUTH)
      *pi_next = 0;
    if (j == 0 && d == WEST)
      *pj_next = g->width - 1;
    else if (j + 1 == g->width && d == EAST)
      *pj_next = 0;
  }
  return true;
}

// Vérifie si la case (i,j) possède un half edge dans la direction d
bool game_has_half_edge(cgame g, uint i, uint j, direction d) {
  valid_game_aux(g);
  valid_coordinates_aux(g, i, j);
  shape piece_shape = game_get_piece_shape(g, i, j);
  direction piece_dir = game_get_piece_orientation(g, i, j);

  if (piece_shape == EMPTY) {
    return false;
  } else if (piece_shape == ENDPOINT) {
    return d == piece_dir;
  } else if (piece_shape == SEGMENT) {
    return (d == piece_dir || d == (piece_dir + 2) % 4);
  } else if (piece_shape == CORNER) {
    return (d == piece_dir || d == (piece_dir + 1) % 4);
  } else if (piece_shape == TEE) {
    return (d == piece_dir || d == (piece_dir + 1) % 4 ||
            d == (piece_dir + 3) % 4);
  } else if (piece_shape == CROSS) {
    return true;
  }

  return false;
}

// Retourne l'état des half edges entre deux cases en admettant que la case
// actuelle à un half edge
edge_status edge_connection(shape adjacent_shape, direction adjacent_direction,
                            direction current_direction) {
  if (adjacent_shape == ENDPOINT) {
    if (current_direction == (adjacent_direction + 2) % 4)
      return MATCH;
    else
      return MISMATCH;
  }
  if (adjacent_shape == SEGMENT) {
    if (current_direction == (adjacent_direction + 2) % 4 ||
        current_direction == adjacent_direction)
      return MATCH;
    else
      return MISMATCH;
  }
  if (adjacent_shape == CORNER) {
    if (current_direction == (adjacent_direction + 2) % 4 ||
        current_direction == (adjacent_direction + 3) % 4)
      return MATCH;
    else
      return MISMATCH;
  }
  if (adjacent_shape == TEE) {
    if (current_direction == (adjacent_direction + 2) % 4 ||
        current_direction == (adjacent_direction + 1) % 4 ||
        current_direction == (adjacent_direction + 3) % 4)
      return MATCH;
    else
      return MISMATCH;
  }
  if (adjacent_shape == CROSS) {
    return MATCH;
  }
  if (adjacent_shape == EMPTY) {
    return MISMATCH;
  }
  return MISMATCH;
}

// Retourne l'état du half edge de la case (i,j) dans la direction d
edge_status game_check_edge(cgame g, uint i, uint j, direction d) {
  valid_game_aux(g);
  valid_coordinates_aux(g, i, j);
  uint i_next, j_next;

  if (!game_get_ajacent_square(g, i, j, d, &i_next, &j_next) &&
      !game_has_half_edge(g, i, j, d)) {
    return NOEDGE;
  }
  if (!game_get_ajacent_square(g, i, j, d, &i_next, &j_next) &&
      game_has_half_edge(g, i, j, d)) {
    return MISMATCH;
  }  // On gère les cas où il n'y a pas de case adjacente en premier pour éviter
     // les erreurs de coordonnées en dehors du tableau

  shape current_shape = game_get_piece_shape(g, i, j);
  direction current_orientation = d;

  shape adjacent_shape = game_get_piece_shape(g, i_next, j_next);
  direction adjacent_orientation =
      game_get_piece_orientation(g, i_next, j_next);

  if (current_shape == EMPTY) {
    return NOEDGE;
  }
  // On regarde si la case possède un half edge dans la direction donnée
  if (game_has_half_edge(g, i, j, d)) {
    return edge_connection(adjacent_shape, adjacent_orientation,
                           current_orientation);
  }
  if (!game_has_half_edge(g, i, j, d)) {
    if (edge_connection(adjacent_shape, adjacent_orientation,
                        current_orientation) == MATCH)
      return MISMATCH;
    else if (edge_connection(adjacent_shape, adjacent_orientation,
                             current_orientation) == MISMATCH)
      return NOEDGE;
  }
  return NOEDGE;
}

// Vérifie que tous les half edges du jeu g sont bien connectés (il n'y a pas de
// half_edges MISMATCH)
bool game_is_well_paired(cgame g) {
  valid_game_aux(g);
  // On fait une triple boucle for pour observer chaque direction de chaque case
  // du tableau
  for (uint i = 0; i < g->height; i++) {
    for (uint j = 0; j < g->width; j++) {
      for (direction d = NORTH; d < NB_DIRS; d++) {
        if (game_check_edge(g, i, j, d) == MISMATCH)
          return false;  // On vérifie que aucun half edges ne soit des
                         // MISMATCH, si c'est le cas, la fonction renvoie false
      }
    }
  }
  return true;
}

// Vérifie que toutes les cases du jeu g sont connectées entre elles
bool game_is_connected(cgame g) {
  valid_game_aux(g);
  if (!game_is_well_paired(g)) return false;
  bool **connected = (bool **)malloc(g->height * sizeof(bool *));
  if (connected == NULL) {
    fprintf(stderr, "Allocation error\n");
    exit(EXIT_FAILURE);
  }
  for (uint i = 0; i < g->height; i++) {
    connected[i] = (bool *)malloc(g->width * sizeof(bool));
    if (connected[i] == NULL) {
      for (uint k = 0; k < i; k++) {
        free(connected[k]);
      }
      free(connected);
      fprintf(stderr, "Allocation error\n");
      exit(EXIT_FAILURE);
    }
    for (uint j = 0; j < g->width; j++) {
      connected[i][j] = false;
    }
  }
  // On créer un tableau de booléen en 2D qui va nous servir pour savoir si une
  // case est connectée au reste du jeu
  for (uint i = 0; i < g->height; i++) {
    for (uint j = 0; j < g->width; j++) {
      if (g->tab[i][j].shape != EMPTY) {
        connected[i][j] = true;
        // On trouve la 1ère pièce du jeu qui n'est pas "EMPTY"
        i = g->height;
        j = g->width;
      }
    }
  }
  bool search = true;  // Cette variable sert à gerer la boucle while
  uint i_next, j_next;

  while (search == true) {
    // La boucle while contient une triple boucle for qui sert à parcourir le
    // jeu, si on trouve une case connectée on regarde si un de ses voisins
    // n'est pas connecté, si c'est le cas alors on le connecte est on
    // recommence la boucle
    search = false;
    for (uint i = 0; i < g->height; i++) {
      for (uint j = 0; j < g->width; j++) {
        if (connected[i][j] == true) {
          for (direction d = NORTH; d < NB_DIRS; d++) {
            if (game_get_ajacent_square(g, i, j, d, &i_next, &j_next) &&
                connected[i_next][j_next] == false &&
                game_check_edge(g, i, j, d) == MATCH) {
              connected[i_next][j_next] = true;
              search = true;
            }
          }
        }
      }
    }
  }
  // La boucle s'arrête lorsque elle ne trouve plus de case à connectée, on
  // regarde alors toutes les cases avec une double boucle for et si une case
  // non-vide n'est pas connecté c'est que le jeu n'est pas connecté et la
  // fonction renvoie false
  bool res = true;
  for (uint i = 0; i < g->height; i++) {
    for (uint j = 0; j < g->width; j++) {
      if (game_get_piece_shape(g, i, j) != EMPTY && connected[i][j] == false)
        res = false;
    }
  }
  for (uint i = 0; i < g->height; i++) {
    free(connected[i]);
  }
  free(connected);
  return res;
}
