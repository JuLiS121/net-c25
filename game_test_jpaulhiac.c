#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"

bool test_dummy(void) { return true; }

bool test_new_empty(void) {
  game g = game_new_empty();
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      if (game_get_piece_orientation(g, i, j) != NORTH) return false;
      if (game_get_piece_shape(g, i, j) != EMPTY) return false;
    }
  }
  game_delete(g);
  return true;
}

bool test_equal(void) {
  game g1 = game_default();
  game g2 = game_default();
  if (!game_equal(g1, g2, false)) return false;
  if (!game_equal(g1, g2, true)) return false;
  game_play_move(g2, 0, 0, 2);
  if (game_equal(g1, g2, false)) return false;
  if (!game_equal(g1, g2, true)) return false;
  game_delete(g1);
  game_delete(g2);
  return true;
}

bool test_won(void) {
  game g = game_default_solution();
  if (!game_won(g)) {
    game_delete(g);
    return false;
  }
  if (!game_is_connected(g) && !game_is_well_paired(g)) {
    game_delete(g);
    return false;
  }
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      for (direction d = 0; d < NB_DIRS; d++) {
        if (game_check_edge(g, i, j, d) == MISMATCH) {
          game_delete(g);
          return false;
        }
      }
    }
  }
  game_set_piece_shape(g, 0, 0, ENDPOINT);
  game_set_piece_shape(g, 1, 0, CORNER);
  game_set_piece_orientation(g, 0, 0, EAST);
  game_set_piece_orientation(g, 1, 0, EAST);
  if (game_won(g)) {
    game_delete(g);
    return false;
  }
  g = game_default();
  if (game_won(g)) {
    game_delete(g);
    return false;
  }
  g = game_new_empty();
  if (!game_won(g)) {
    game_delete(g);
    return false;
  }
  game_delete(g);
  return true;
}

bool test_has_half_edge(void) {
  game g = game_default();
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      if (game_get_piece_shape(g, i, j) == ENDPOINT) {
        direction d = game_get_piece_orientation(g, i, j);
        if (!game_has_half_edge(g, i, j, d)) return false;
      } else if (game_get_piece_shape(g, i, j) == (SEGMENT || CORNER)) {
        int cpt = 0;
        for (direction d = 0; d < NB_DIRS; d++) {
          if (game_has_half_edge(g, i, j, d)) cpt++;
        }
        if (cpt != 2) return false;
      } else if (game_get_piece_shape(g, i, j) == TEE) {
        int cpt = 0;
        for (direction d = 0; d < NB_DIRS; d++) {
          if (game_has_half_edge(g, i, j, d)) cpt++;
        }
        if (cpt != 3) return false;
      }
    }
  }
  game_delete(g);
  return true;
}

bool test_is_well_paired(void) {
  game g = game_default_solution();
  if (!game_is_well_paired(g)) {
    game_delete(g);
    return false;
  }
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      for (direction d = 0; d < NB_DIRS; d++) {
        if (game_check_edge(g, i, j, d) == MISMATCH) {
          game_delete(g);
          return false;
        }
      }
    }
  }
  game_set_piece_shape(g, 0, 0, CORNER);  // Création d'une boucle
  game_set_piece_shape(g, 1, 0, CORNER);
  game_set_piece_shape(g, 0, 1, CORNER);
  game_set_piece_shape(g, 1, 1, CORNER);
  game_set_piece_shape(g, 1, 2, CORNER);
  game_set_piece_orientation(g, 0, 0, EAST);
  game_set_piece_orientation(g, 1, 0, NORTH);
  game_set_piece_orientation(g, 0, 1, SOUTH);
  game_set_piece_orientation(g, 1, 1, WEST);
  game_set_piece_orientation(g, 2, 0, EAST);
  game_set_piece_orientation(g, 2, 1, WEST);
  game_set_piece_orientation(g, 1, 2, EAST);
  if (!game_is_well_paired(g)) {
    game_delete(g);
    return false;
  }
  g = game_default();
  if (game_is_well_paired(g)) {
    game_delete(g);
    return false;
  }
  g = game_new_empty();
  if (!game_is_well_paired(g)) {
    game_delete(g);
    return false;
  }
  game_delete(g);
  return true;
}

bool test_is_connected(void) {
  game g = game_default_solution();
  if (!game_is_connected(g)) {
    game_delete(g);
    return false;
  }
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      if (game_get_piece_shape(g, i, j) != EMPTY) {
        for (direction d = 0; d < NB_DIRS; d++) {
          if (game_check_edge(g, i, j, d) == NOEDGE &&
              game_has_half_edge(g, i, j, d))
            {
              game_delete(g);
              return false;
            }
        }
      }
    }
  }
  game_set_piece_shape(g, 0, 0, ENDPOINT);
  game_set_piece_shape(g, 1, 0, CORNER);
  game_set_piece_orientation(g, 0, 0, EAST);
  game_set_piece_orientation(g, 1, 0, EAST);
  if (game_is_connected(g)) {
    game_delete(g);
    return false;
  }
  g = game_default();
  if (game_is_connected(g)) {
    game_delete(g);
    return false;
  }
  g = game_new_empty();
  if (!game_is_connected(g)) {
    game_delete(g);
    return false;
  }
  game_delete(g);
  return true;
}

bool test_check_edge(void) {
  game g = game_default();
  uint i_ad, j_ad;
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      for (direction d = 0; d < NB_DIRS; d++) {
        if (game_has_half_edge(g, i, j, d) &&
            game_get_ajacent_square(g, i, j, d, &i_ad, &j_ad)) {
          if (game_check_edge(g, i, j, d) == NOEDGE) {
            game_delete(g);
            return false;
          }
        } else if (game_has_half_edge(g, i, j, d) &&
                   !game_get_ajacent_square(g, i, j, d, &i_ad, &j_ad)) {
          if (game_check_edge(g, i, j, d) != MISMATCH) {
            game_delete(g);
            return false;
          }
        } else if (!game_has_half_edge(g, i, j, d) &&
                   game_get_ajacent_square(g, i, j, d, &i_ad, &j_ad)) {
          if (game_check_edge(g, i, j, d) == MATCH) {
            game_delete(g);
            return false;
          }
        } else if (!game_has_half_edge(g, i, j, d) &&
                   !game_get_ajacent_square(g, i, j, d, &i_ad, &j_ad)) {
          if (game_check_edge(g, i, j, d) != NOEDGE) {
            game_delete(g);
            return false;
          }
        }
      }
    }
  }
  game_delete(g);
  return true;
}

int main(int argc, char *argv[]) {
  if (argc == 1) {
    return EXIT_FAILURE;
  }

  bool ok = false;
  if (strcmp("dummy", argv[1]) == 0) {
    ok = test_dummy();
  } else if (strcmp("new_empty", argv[1]) == 0) {
    ok = test_new_empty();
  } else if (strcmp("equal", argv[1]) == 0) {
    ok = test_equal();
  } else if (strcmp("won", argv[1]) == 0) {
    ok = test_won();
  } else if (strcmp("has_half_edge", argv[1]) == 0) {
    ok = test_has_half_edge();
  } else if (strcmp("is_well_paired", argv[1]) == 0) {
    ok = test_is_well_paired();
  } else if (strcmp("is_connected", argv[1]) == 0) {
    ok = test_is_connected();
  } else if (strcmp("check_edge", argv[1]) == 0) {
    ok = test_check_edge();
  } else {
    exit(EXIT_FAILURE);
  }
  if (ok) {
    fprintf(stderr, "Test %s returned succes!\n", argv[1]);
    return EXIT_SUCCESS;
  } else {
    fprintf(stderr, "Test %s returned failure!\n", argv[1]);
    return EXIT_FAILURE;
  }
}