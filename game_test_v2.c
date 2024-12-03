#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"

bool test_nb_rows() {
  game g1 = game_new_ext(5, 7, NULL, NULL, false);
  if(!g1)return false;
  game g2 = game_new_ext(7, 1, NULL, NULL, false);
  if(!g2){
    if(g1)game_delete(g1);
    return false;
  }
  
  
  if (game_nb_rows(g1) != 5 || game_nb_rows(g2) != 7) {
    game_delete(g1);
    game_delete(g2);
    return false;
  }
  
  game_delete(g1);
  game_delete(g2);
  return true;
}

bool test_nb_cols() {
  game g1 = game_new_ext(3, 2, NULL, NULL, false);
  if(!g1)return false;
  game g2 = game_new_ext(4, 6, NULL, NULL, false);
  if(!g2){
    if(g1)game_delete(g1);
    return false;
  }
  
  if (game_nb_cols(g1) != 2 || game_nb_cols(g2) != 6) {
    game_delete(g1);
    game_delete(g2);
    return false;
  }
  
  game_delete(g1);
  game_delete(g2);
  return true;
}


bool test_is_wrapping() {
  game g1 = game_new_ext(3, 3, NULL, NULL, true);
  if(!g1)return false;
  game g2 = game_new_ext(3, 3, NULL, NULL, false);
  if(!g2){
    if(g1)game_delete(g1);
    return false;
  }
  
  if (!game_is_wrapping(g1) || game_is_wrapping(g2)) {
    game_delete(g1);
    game_delete(g2);
    return false;
  }
  
  game_delete(g1);
  game_delete(g2);
  return true;
}


void usage(int argc, char* argv[]) {
  fprintf(stderr, "Usage: %s <testname> [<...>]\n", argv[0]);
  exit(EXIT_FAILURE);
}

int main(int argc, char* argv[]) {
  if (argc == 1) {
    usage(argc, argv);
  }
  bool ok = false;
  if(strcmp(argv[1] , "nb_rows") == 0){
    ok = test_nb_rows();
  }
  if(strcmp(argv[1] , "nb_cols") == 0){
    ok = test_nb_cols();
  }
  else if (strcmp(argv[1] , "is_wrapping") == 0) {
    ok = test_is_wrapping();
  } 
  if (ok) {
    fprintf(stderr, "Test %s returned succes!\n", argv[1]);
    return EXIT_SUCCESS;
  } else {
    fprintf(stderr, "Test %s returned failure!\n", argv[1]);
    return EXIT_FAILURE;
  }
  return EXIT_SUCCESS;
}