#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_ext.h"
#include "game_struct.h"

game game_load(char* filename) { return NULL; }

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
