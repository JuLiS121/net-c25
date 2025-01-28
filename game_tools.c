#include "game_tools.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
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
