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
  fprintf(stderr, "Usage: ./game_solve <option> <input> [<output>]\n");
  printf("Exemple ./game_solve -s game.txt solve.txt\n");
  exit(EXIT_FAILURE);
}

void print(char* option, char* input) {
  printf("option=%s ", option);
  printf("input=%s\n", input);
}

int main(int argc, char* argv[]) {
  if (argc < 3 || argc > 4) {
    usage();
  }
  char* option = argv[1];
  char* input = argv[2];
  char* filename = NULL;
  if (argc == 4) filename = argv[3];

  print(option, input);

  game g = game_load(input);
  game_print(g);
  game_solve(g);
  int nb_sol = game_nb_solutions(g);

  if (filename) {
    game_save(g, filename);
  }
  if (option == "-c") printf("Nombre de solutions = %d", nb_sol);
  game_delete(g);
  return EXIT_SUCCESS;
}