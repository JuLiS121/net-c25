#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"

game wrapping_2_by_2_game(void) {
  shape shapes[2 * 2];
  direction orientation[2 * 2];
  shapes[0] = CORNER;
  orientation[0] = SOUTH;
  shapes[1] = ENDPOINT;
  orientation[1] = EAST;
  shapes[2] = CORNER;
  orientation[2] = WEST;
  shapes[3] = ENDPOINT;
  orientation[3] = EAST;
  game g = game_new_ext(2, 2, shapes, orientation, true);
  return g;
}

game wrapping_cross(void) {
  shape shapes[2 * 2];
  direction orientation[2 * 2];
  shapes[0] = CROSS;
  orientation[0] = SOUTH;
  shapes[1] = CROSS;
  orientation[1] = EAST;
  shapes[2] = CROSS;
  orientation[2] = WEST;
  shapes[3] = CROSS;
  orientation[3] = EAST;
  game g = game_new_ext(2, 2, shapes, orientation, true);
  return g;
}

game rectangle_2_by_4(void) {
  shape shapes[4 * 2];
  direction orientation[4 * 2];
  shapes[0] = CORNER;
  orientation[0] = EAST;
  shapes[1] = SEGMENT;
  orientation[1] = EAST;
  shapes[2] = SEGMENT;
  orientation[2] = EAST;
  shapes[3] = CORNER;
  orientation[3] = SOUTH;
  shapes[4] = CORNER;
  orientation[4] = NORTH;
  shapes[5] = SEGMENT;
  orientation[5] = EAST;
  shapes[6] = SEGMENT;
  orientation[6] = EAST;
  shapes[7] = CORNER;
  orientation[7] = WEST;
  game g = game_new_ext(2, 4, shapes, orientation, false);
  return g;
}

game rectangle_4_by_2(void) {
  shape shapes[4 * 2];
  direction orientation[4 * 2];
  shapes[0] = CORNER;
  orientation[0] = EAST;
  shapes[1] = CORNER;
  orientation[1] = SOUTH;
  shapes[2] = SEGMENT;
  orientation[2] = SOUTH;
  shapes[3] = SEGMENT;
  orientation[3] = SOUTH;
  shapes[4] = SEGMENT;
  orientation[4] = SOUTH;
  shapes[5] = SEGMENT;
  orientation[5] = SOUTH;
  shapes[6] = CORNER;
  orientation[6] = NORTH;
  shapes[7] = CORNER;
  orientation[7] = WEST;
  game g = game_new_ext(4, 2, shapes, orientation, false);
  return g;
}

bool test_dummy(void) { return true; }

bool test_new_empty(void) {
  game g = game_new_empty();
  for (int i = 0; i < game_nb_rows(g); i++) {
    for (int j = 0; j < game_nb_cols(g); j++) {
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
  for (int i = 0; i < game_nb_rows(g); i++) {
    for (int j = 0; j < game_nb_cols(g); j++) {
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
  game_delete(g);
  g = game_default();
  if (game_won(g)) {
    game_delete(g);
    return false;
  }
  game_delete(g);
  g = game_new_empty();
  if (!game_won(g)) {
    game_delete(g);
    return false;
  }
  game_delete(g);
  g = rectangle_2_by_4();
  if (!game_won(g)) {
    game_delete(g);
    return false;
  }
  game_delete(g);
  g = rectangle_4_by_2();
  if (!game_won(g)) {
    game_delete(g);
    return false;
  }
  game_delete(g);
  g = wrapping_2_by_2_game();
  if (!game_won(g)) {
    game_delete(g);
    return false;
  }
  game_delete(g);
  g = wrapping_cross();
  if (!game_won(g)) {
    game_delete(g);
    return false;
  }
  game_delete(g);
  return true;
}

bool test_has_half_edge(void) {
  game g = game_default();
  game_set_piece_shape(g, 1, 1, CROSS);
  for (int i = 0; i < game_nb_rows(g); i++) {
    for (int j = 0; j < game_nb_cols(g); j++) {
      if (game_get_piece_shape(g, i, j) == ENDPOINT) {
        direction d = game_get_piece_orientation(g, i, j);
        if (!game_has_half_edge(g, i, j, d)) {
          game_delete(g);
          return false;
        }
      } else if (game_get_piece_shape(g, i, j) == (SEGMENT || CORNER)) {
        int cpt = 0;
        for (direction d = 0; d < NB_DIRS; d++) {
          if (game_has_half_edge(g, i, j, d)) cpt++;
        }
        if (cpt != 2) {
          game_delete(g);
          return false;
        }
      } else if (game_get_piece_shape(g, i, j) == TEE) {
        int cpt = 0;
        for (direction d = 0; d < NB_DIRS; d++) {
          if (game_has_half_edge(g, i, j, d)) cpt++;
        }
        if (cpt != 3) {
          game_delete(g);
          return false;
        }
      } else if (game_get_piece_shape(g, i, j) == CROSS) {
        int cpt = 0;
        for (direction d = 0; d < NB_DIRS; d++) {
          if (game_has_half_edge(g, i, j, d)) cpt++;
        }
        if (cpt != 4) {
          game_delete(g);
          return false;
        }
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
  game_delete(g);
  g = game_default();
  if (game_is_well_paired(g)) {
    game_delete(g);
    return false;
  }
  game_delete(g);
  g = game_new_empty();
  if (!game_is_well_paired(g)) {
    game_delete(g);
    return false;
  }
  game_delete(g);
  g = rectangle_2_by_4();
  if (!game_is_well_paired(g)) {
    game_delete(g);
    return false;
  }
  game_delete(g);
  g = rectangle_4_by_2();
  if (!game_is_well_paired(g)) {
    game_delete(g);
    return false;
  }
  game_delete(g);
  g = wrapping_2_by_2_game();
  if (!game_is_well_paired(g)) {
    game_delete(g);
    return false;
  }
  game_delete(g);
  g = wrapping_cross();
  if (!game_is_well_paired(g)) {
    game_delete(g);
    return false;
  }
  game_set_piece_shape(g, 0, 0, EMPTY);
  if (game_is_well_paired(g)) {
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
  game_set_piece_shape(g, 0, 0, ENDPOINT);
  game_set_piece_shape(g, 1, 0, CORNER);
  game_set_piece_orientation(g, 0, 0, EAST);
  game_set_piece_orientation(g, 1, 0, EAST);
  if (game_is_connected(g)) {
    game_delete(g);
    return false;
  }
  game_delete(g);
  g = game_default();
  if (game_is_connected(g)) {
    game_delete(g);
    return false;
  }
  game_delete(g);
  g = game_new_empty();
  if (!game_is_connected(g)) {
    game_delete(g);
    return false;
  }
  game_delete(g);
  g = rectangle_2_by_4();
  if (!game_is_well_paired(g)) {
    game_delete(g);
    return false;
  }
  game_delete(g);
  g = rectangle_4_by_2();
  if (!game_is_well_paired(g)) {
    game_delete(g);
    return false;
  }
  game_delete(g);
  g = wrapping_2_by_2_game();
  if (!game_is_well_paired(g)) {
    game_delete(g);
    return false;
  }
  game_delete(g);
  g = wrapping_cross();
  if (!game_won(g)) {
    game_delete(g);
    return false;
  }
  game_delete(g);
  return true;
}

bool test_check_edge(void) {
  game g = game_default();
  uint i_ad, j_ad;
  for (int i = 0; i < game_nb_rows(g); i++) {
    for (int j = 0; j < game_nb_cols(g); j++) {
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