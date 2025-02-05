#include "game_tools.h"

#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"

// Fonction pour transformer un code ASCII en direction et shape
void decode_ASCII(char* code, direction* d, shape* s) {
  if (strcmp(code, "NN") == 0) {
    *d = NORTH;
    *s = ENDPOINT;
  } else if (strcmp(code, "NS") == 0) {
    *d = SOUTH;
    *s = ENDPOINT;
  } else if (strcmp(code, "NE") == 0) {
    *d = EAST;
    *s = ENDPOINT;
  } else if (strcmp(code, "NW") == 0) {
    *d = WEST;
    *s = ENDPOINT;
  } else if (strcmp(code, "SN") == 0) {
    *d = NORTH;
    *s = SEGMENT;
  } else if (strcmp(code, "SS") == 0) {
    *d = SOUTH;
    *s = SEGMENT;
  } else if (strcmp(code, "SE") == 0) {
    *d = EAST;
    *s = SEGMENT;
  } else if (strcmp(code, "SW") == 0) {
    *d = WEST;
    *s = SEGMENT;
  } else if (strcmp(code, "CN") == 0) {
    *d = NORTH;
    *s = CORNER;
  } else if (strcmp(code, "CS") == 0) {
    *d = SOUTH;
    *s = CORNER;
  } else if (strcmp(code, "CE") == 0) {
    *d = EAST;
    *s = CORNER;
  } else if (strcmp(code, "CW") == 0) {
    *d = WEST;
    *s = CORNER;
  } else if (strcmp(code, "TN") == 0) {
    *d = NORTH;
    *s = TEE;
  } else if (strcmp(code, "TS") == 0) {
    *d = SOUTH;
    *s = TEE;
  } else if (strcmp(code, "TE") == 0) {
    *d = EAST;
    *s = TEE;
  } else if (strcmp(code, "TW") == 0) {
    *d = WEST;
    *s = TEE;
  } else if (strcmp(code, "XN") == 0) {
    *d = NORTH;
    *s = CROSS;
  } else if (strcmp(code, "XS") == 0) {
    *d = SOUTH;
    *s = CROSS;
  } else if (strcmp(code, "XE") == 0) {
    *d = EAST;
    *s = CROSS;
  } else if (strcmp(code, "XW") == 0) {
    *d = WEST;
    *s = CROSS;
  } else if (strcmp(code, "EN") == 0) {
    *d = NORTH;
    *s = EMPTY;
  } else if (strcmp(code, "ES") == 0) {
    *d = SOUTH;
    *s = EMPTY;
  } else if (strcmp(code, "EE") == 0) {
    *d = EAST;
    *s = EMPTY;
  } else if (strcmp(code, "EW") == 0) {
    *d = WEST;
    *s = EMPTY;
  } else {
    *d = -1;
    *s = -1;
  }
}

game game_load(char* filename) {
  FILE* file = fopen(filename, "r");
  if (!file) exit(EXIT_FAILURE);

  // Lecture des dimensions
  uint rows, cols, is_wrapping;
  if (fscanf(file, "%d %d %d", &rows, &cols, &is_wrapping) != 3) {
    fclose(file);
    exit(EXIT_FAILURE);
  }
  is_wrapping = (bool)is_wrapping;

  // Allocation des tableaux shapes et directions
  shape* shapes = malloc(rows * cols * sizeof(shape));
  if (!shapes) {
    fclose(file);
    exit(EXIT_FAILURE);
  }
  direction* directions = malloc(rows * cols * sizeof(direction));
  if (!directions) {
    free(shapes);
    fclose(file);
    exit(EXIT_FAILURE);
  }

  // Lecture de chaque ligne du fichier et stockage dans les tableaux shapes et
  // directions
  char ascii_code[3];  // Pour stocker un code ASCII comme "NN"
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      if (fscanf(file, "%s", ascii_code) != 1) {
        free(shapes);
        free(directions);
        fclose(file);
        exit(EXIT_FAILURE);
      }

      // Décoder le code ASCII en direction et forme
      direction d;
      shape s;
      decode_ASCII(ascii_code, &d, &s);

      int index = i * cols + j;
      shapes[index] = s;
      directions[index] = d;
    }
  }

  struct game_s* g = game_new_ext(rows, cols, shapes, directions, is_wrapping);

  free(shapes);
  free(directions);

  fclose(file);
  return g;
}

// Cette fonction prend la direction et la forme d'une case et renvoie le
// résultat en ASCII pour game_save()
char* get_ASCII_char(direction d, shape s) {
  char* res = " ";
  if (s == ENDPOINT) {
    if (d == NORTH)
      res = "NN";
    else if (d == SOUTH)
      res = "NS";
    else if (d == EAST)
      res = "NE";
    else if (d == WEST)
      res = "NW";
  } else if (s == SEGMENT) {
    if (d == NORTH)
      res = "SN";
    else if (d == SOUTH)
      res = "SS";
    else if (d == EAST)
      res = "SE";
    else if (d == WEST)
      res = "SW";
  } else if (s == CORNER) {
    if (d == NORTH)
      res = "CN";
    else if (d == SOUTH)
      res = "CS";
    else if (d == EAST)
      res = "CE";
    else if (d == WEST)
      res = "CW";
  } else if (s == TEE) {
    if (d == NORTH)
      res = "TN";
    else if (d == SOUTH)
      res = "TS";
    else if (d == EAST)
      res = "TE";
    else if (d == WEST)
      res = "TW";
  } else if (s == CROSS) {
    if (d == NORTH)
      res = "XN";
    else if (d == SOUTH)
      res = "XS";
    else if (d == EAST)
      res = "XE";
    else if (d == WEST)
      res = "XW";
  } else if (s == EMPTY) {
    if (d == NORTH)
      res = "EN";
    else if (d == SOUTH)
      res = "ES";
    else if (d == EAST)
      res = "EE";
    else if (d == WEST)
      res = "EW";
  }
  return res;
}

void game_save(cgame g, char* filename) {
  FILE* f = fopen(filename, "w");  // Le fichier est créé dans build
  if (f == NULL) exit(EXIT_FAILURE);

  fprintf(f, "%d %d %d\n", g->height, g->width, g->wrapping);
  for (uint i = 0; i < g->height; i++) {
    for (uint j = 0; j < g->width; j++) {
      fprintf(f, "%s ",
              get_ASCII_char(game_get_piece_orientation(g, i, j),
                             game_get_piece_shape(g, i, j)));
    }
    fprintf(f, "\n");
  }
  fclose(f);
}

// @copyright University of Bordeaux. All rights reserved, 2024.

/* ************************************************************************** */

/** @brief Hard-coding of pieces (shape & orientation) in an integer array.
 * @details The 4 least significant bits encode the presence of an half-edge in
 * the N-E-S-W directions (in that order). Thus, binary coding 1100 represents
 * the piece "└" (a corner in north orientation).
 */
static uint _code[NB_SHAPES][NB_DIRS] = {
    {0b0000, 0b0000, 0b0000, 0b0000},  // EMPTY {" ", " ", " ", " "}
    {0b1000, 0b0100, 0b0010, 0b0001},  // ENDPOINT {"^", ">", "v", "<"},
    {0b1010, 0b0101, 0b1010, 0b0101},  // SEGMENT {"|", "-", "|", "-"},
    {0b1100, 0b0110, 0b0011, 0b1001},  // CORNER {"└", "┌", "┐", "┘"}
    {0b1101, 0b1110, 0b0111, 0b1011},  // TEE {"┴", "├", "┬", "┤"}
    {0b1111, 0b1111, 0b1111, 0b1111}   // CROSS {"+", "+", "+", "+"}
};

/* ************************************************************************** */

/** encode a shape and an orientation into an integer code */
static uint _encode_shape(shape s, direction o) { return _code[s][o]; }

/* ************************************************************************** */

/** decode an integer code into a shape and an orientation */
static bool _decode_shape(uint code, shape* s, direction* o) {
  assert(code >= 0 && code < 16);
  assert(s);
  assert(o);
  for (int i = 0; i < NB_SHAPES; i++)
    for (int j = 0; j < NB_DIRS; j++)
      if (code == _code[i][j]) {
        *s = i;
        *o = j;
        return true;
      }
  return false;
}

/* ************************************************************************** */

/** add an half-edge in the direction d */
static void _add_half_edge(game g, uint i, uint j, direction d) {
  assert(g);
  assert(i < game_nb_rows(g));
  assert(j < game_nb_cols(g));
  assert(d < NB_DIRS);

  shape s = game_get_piece_shape(g, i, j);
  direction o = game_get_piece_orientation(g, i, j);
  uint code = _encode_shape(s, o);
  uint mask = 0b1000 >> d;     // mask with half-edge in the direction d
  assert((code & mask) == 0);  // check there is no half-edge in the direction d
  uint newcode = code | mask;  // add the half-edge in the direction d
  shape news;
  direction newo;
  bool ok = _decode_shape(newcode, &news, &newo);
  assert(ok);
  game_set_piece_shape(g, i, j, news);
  game_set_piece_orientation(g, i, j, newo);
}

/* ************************************************************************** */

#define OPPOSITE_DIR(d) ((d + 2) % NB_DIRS)

/* ************************************************************************** */

/**
 * @brief Add an edge between two adjacent squares.
 * @details This is done by modifying the pieces of the two adjacent squares.
 * More precisely, we add an half-edge to each adjacent square, so as to build
 * an edge between these two squares.
 * @param g the game
 * @param i row index
 * @param j column index
 * @param d the direction of the adjacent square
 * @pre @p g must be a valid pointer toward a game structure.
 * @pre @p i < game height
 * @pre @p j < game width
 * @return true if an edge can be added, false otherwise
 */
static bool _add_edge(game g, uint i, uint j, direction d) {
  assert(g);
  assert(i < game_nb_rows(g));
  assert(j < game_nb_cols(g));
  assert(d < NB_DIRS);

  uint nexti, nextj;
  bool next = game_get_ajacent_square(g, i, j, d, &nexti, &nextj);
  if (!next) return false;

  // check if the two half-edges are free
  bool he = game_has_half_edge(g, i, j, d);
  if (he) return false;
  bool next_he = game_has_half_edge(g, nexti, nextj, OPPOSITE_DIR(d));
  if (next_he) return false;

  _add_half_edge(g, i, j, d);
  _add_half_edge(g, nexti, nextj, OPPOSITE_DIR(d));

  return true;
}

/* ************************************************************************** */

uint get_candidate(game g, uint i, uint j, uint d) {
  i = (((double)rand() * g->height) / RAND_MAX);
  j = (((double)rand() * g->width) / RAND_MAX);
  d = (((double)rand() * NB_DIRS) / RAND_MAX);
  uint pi_next, pj_next;
  game_get_ajacent_square(g, i, j, d, &pi_next, &pj_next);
  while (game_get_piece_shape(g, i, j) == EMPTY &&
         game_get_piece_shape(g, pi_next, pj_next) != EMPTY) {
  }
}

game game_random(uint nb_rows, uint nb_cols, bool wrapping, uint nb_empty,
                 uint nb_extra) {
  srand(time(NULL));
  game g = game_new_empty_ext(nb_rows, nb_cols, wrapping);

  int direction_offsets[4][2] = {
      {-1, 0},  // UP
      {1, 0},   // DOWN
      {0, -1},  // LEFT
      {0, 1}    // RIGHT
  };

  uint i = (((double)rand() * nb_rows) / RAND_MAX);
  uint j = (((double)rand() * nb_cols) / RAND_MAX);
  uint d = (((double)rand() * NB_DIRS) / RAND_MAX);

  // Initialiser toutes les cellules comme vides avec des orientations
  // aleatoires
  for (uint i = 0; i < nb_rows; i++) {
    for (uint j = 0; j < nb_cols; j++) {
      game_set_piece_orientation(g, i, j, d);
      game_set_piece_shape(g, i, j, EMPTY);
    }
  }

  // Placer la piece initiale avec une forme et une orientation aleatoire
  uint x = (((double)rand() * nb_rows) / RAND_MAX);
  uint y = (((double)rand() * nb_cols) / RAND_MAX);
  shape initial_shape = (rand() % (CROSS - ENDPOINT + 1)) + ENDPOINT;
  game_set_piece_shape(g, x, y, initial_shape);
  d = (((double)rand() * NB_DIRS) / RAND_MAX);
  game_set_piece_orientation(g, x, y, d);

  uint placed_pieces = 1;
  while (placed_pieces < (nb_rows * nb_cols - nb_empty)) {
    uint i = (((double)rand() * nb_rows) / RAND_MAX);
    uint j = (((double)rand() * nb_cols) / RAND_MAX);

    if (game_get_piece_shape(g, i, j) != EMPTY) {
      d = (((double)rand() * NB_DIRS) / RAND_MAX);
      int ni = i + direction_offsets[d][0];
      int nj = j + direction_offsets[d][1];

      if (ni >= 0 && ni < nb_rows && nj >= 0 && nj < nb_cols &&
          game_get_piece_shape(g, ni, nj) == EMPTY) {
        shape new_shape = (rand() % (CROSS - ENDPOINT + 1)) + ENDPOINT;
        d = (((double)rand() * NB_DIRS) / RAND_MAX);
        game_set_piece_shape(g, ni, nj, new_shape);
        game_set_piece_orientation(g, ni, nj, d);
        _add_edge(g, i, j, d);
        placed_pieces++;
      }
    }
  }

  // Ajoutez des connexions aleatoires supplementaires avec des orientations
  // aleatoires
  for (uint i = 0; i < nb_extra; i++) {
    uint i1 = (((double)rand() * nb_rows) / RAND_MAX);
    uint j1 = (((double)rand() * nb_cols) / RAND_MAX);
    d = (((double)rand() * NB_DIRS) / RAND_MAX);
    int i2 = i1 + direction_offsets[d][0];
    int j2 = j1 + direction_offsets[d][1];

    if (i2 >= 0 && i2 < nb_rows && j2 >= 0 && j2 < nb_cols &&
        game_get_piece_shape(g, i2, j2) != EMPTY) {
      d = (((double)rand() * NB_DIRS) / RAND_MAX);
      game_set_piece_orientation(g, i1, j1, d);
      _add_edge(g, i1, j1, d);
    }
  }

  return g;
}

game extra(game g, int nb_extra, int nb_rows, int nb_cols) {
  uint i, j, d;
  while (nb_extra > 0) {
    i = (((double)rand() * nb_rows) / RAND_MAX);
    j = (((double)rand() * nb_cols) / RAND_MAX);
    d = (((double)rand() * NB_DIRS) / RAND_MAX);
    if (_add_edge(g, i, j, d)) {
      nb_extra -= 1;
    }
  }
  return g;
}