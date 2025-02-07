#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_tools.h"

void usage() {
  fprintf(stderr,
          "Usage: ./game_random <nb_rows> <nb_cols> <wrapping> <nb_empty> "
          "<nb_extra> <shuffle> [<filename>]\n");
  printf("Exemple ./game_random 4 4 0 0 0 0 random.txt\n");
  exit(EXIT_FAILURE);
}

void print(int rows, int cols, int wrapping, int empty, int extra,
           int shuffle) {
  printf("nb_rows=%d ", rows);
  printf("nb_cols=%d ", cols);
  printf("nb_wrapping=%d\n", wrapping);
  printf("nb_empty=%d ", empty);
  printf("nb_extra=%d ", extra);
  printf("shuffle=%d\n ", shuffle);
}

int main(int argc, char* argv[]) {
  if (argc < 7 || argc > 8) {
    usage();
  }
  srand(time(NULL));
  int rows = atoi(argv[1]);
  int cols = atoi(argv[2]);
  int wrapping = atoi(argv[3]);
  int empty = atoi(argv[4]);
  int extra = atoi(argv[5]);
  int shuffle = atoi(argv[6]);
  char* filename = NULL;
  if (argc == 8) filename = argv[7];

  print(rows, cols, wrapping, empty, extra, shuffle);

  game g = game_random(rows, cols, (bool)wrapping, empty, extra);
  if ((bool)shuffle) game_shuffle_orientation(g);
  game_print(g);

  if (filename) {
    game_save(g, filename);
  }

  game_delete(g);
  return EXIT_SUCCESS;
}