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

bool test_dummy() { return true; }

bool test_game_print() {
  game g = game_new_empty();
  if (!g) return false;

  printf("Testing game_print on an empty game board:\n");
  game_print(g);

  game_delete(g);
  return true;
}

bool test_game_default_solution() {
  game g = game_default_solution();
  if (!g) return false;

  bool is_correct = true;

  if (!game_is_well_paired(g)) {
    is_correct = false;
    printf("Error: Solution is not well-paired.\n");
  }

  if (!game_is_connected(g)) {
    is_correct = false;
    printf("Error: Solution is not connected.\n");
  }

  if (!game_won(g)) {
    is_correct = false;
    printf("Error: Solution is not a winning state.\n");
  }

  game_delete(g);
  return is_correct;
}

bool test_game_shuffle_orientation() {
  game g = game_new_empty();
  if (!g) return false;

  game_set_piece_shape(g, 2, 2, TEE);
  game_set_piece_orientation(g, 2, 2, NORTH);

  direction orig_orientation = game_get_piece_orientation(g, 2, 2);

  bool orientation_changed = false;
  for (int i = 0; i < 5; i++) {
    game_shuffle_orientation(g);
    direction new_orientation = game_get_piece_orientation(g, 2, 2);

    if (new_orientation != orig_orientation) {
      orientation_changed = true;
      break;
    }
  }

  if (!orientation_changed) {
    fprintf(stderr,
            "Error: game_shuffle_orientation() seems deterministic "
            "(orientation didn't change).\n");
    game_delete(g);
    return false;
  }

  bool non_deterministic = false;
  direction last_orientation = game_get_piece_orientation(g, 2, 2);

  for (int i = 0; i < 10; i++) {
    game_shuffle_orientation(g);
    direction current_orientation = game_get_piece_orientation(g, 2, 2);

    if (current_orientation != last_orientation) {
      non_deterministic = true;
      break;
    }
  }

  if (!non_deterministic) {
    fprintf(
        stderr,
        "Error: game_shuffle_orientation() did not show enough randomness.\n");
    game_delete(g);
    return false;
  }

  game_delete(g);
  return true;
}

bool test_game_set_piece_orientation() {
  game g = game_new_empty();
  if (!g) return false;

  game_set_piece_shape(g, 2, 2, TEE);
  game_set_piece_orientation(g, 2, 2, NORTH);
  if (game_get_piece_orientation(g, 2, 2) != NORTH) {
    game_delete(g);
    return false;
  }

  game_set_piece_orientation(g, 2, 2, SOUTH);
  if (game_get_piece_orientation(g, 2, 2) != SOUTH) {
    game_delete(g);
    return false;
  }

  game_set_piece_orientation(g, 2, 2, EAST);
  if (game_get_piece_orientation(g, 2, 2) != EAST) {
    game_delete(g);
    return false;
  }

  game_set_piece_orientation(g, 2, 2, WEST);
  if (game_get_piece_orientation(g, 2, 2) != WEST) {
    game_delete(g);
    return false;
  }

  game_set_piece_orientation(g, 2, 2, NORTH);
  game_set_piece_orientation(g, 2, 2, EAST);
  game_set_piece_orientation(g, 2, 2, SOUTH);
  if (game_get_piece_orientation(g, 2, 2) != SOUTH) {
    game_delete(g);
    return false;
  }

  game_delete(g);
  return true;
}

bool test_game_reset_orientation() {
  game g = game_new_empty();
  if (!g) return false;

  for (int i = 0; i < game_nb_rows(g) * game_nb_cols(g); i++) {
    game_set_piece_orientation(g, i / game_nb_rows(g), i % game_nb_cols(g),
                               rand() % NB_DIRS);
  }

  game_reset_orientation(g);

  bool are_all_north = true;
  for (int i = 0; i < game_nb_rows(g) * game_nb_cols(g); i++) {
    if (game_get_piece_orientation(g, i / game_nb_rows(g),
                                   i % game_nb_cols(g)) != NORTH) {
      are_all_north = false;
      break;
    }
  }

  game_delete(g);
  return are_all_north;
}

bool test_game_set_piece_shape() {
  game g = game_new_empty();
  if (!g) return false;

  game_set_piece_shape(g, 1, 1, EMPTY);
  game_set_piece_shape(g, 1, 2, SEGMENT);
  game_set_piece_shape(g, 1, 3, CORNER);
  game_set_piece_shape(g, 2, 1, TEE);
  game_set_piece_shape(g, 2, 2, ENDPOINT);
  game_set_piece_shape(g, 2, 3, CROSS);

  if (game_get_piece_shape(g, 1, 1) != EMPTY) {
    game_delete(g);
    return false;
  }
  if (game_get_piece_shape(g, 1, 2) != SEGMENT) {
    game_delete(g);
    return false;
  }
  if (game_get_piece_shape(g, 1, 3) != CORNER) {
    game_delete(g);
    return false;
  }
  if (game_get_piece_shape(g, 2, 1) != TEE) {
    game_delete(g);
    return false;
  }
  if (game_get_piece_shape(g, 2, 2) != ENDPOINT) {
    game_delete(g);
    return false;
  }
  if (game_get_piece_shape(g, 2, 3) != CROSS) {
    game_delete(g);
    return false;
  }

  game_set_piece_shape(g, 0, 0, CORNER);
  game_set_piece_shape(g, 0, game_nb_cols(g) - 1, CORNER);
  game_set_piece_shape(g, game_nb_rows(g) - 1, 0, CORNER);
  game_set_piece_shape(g, game_nb_rows(g) - 1, game_nb_cols(g) - 1, CORNER);
  game_set_piece_shape(g, 2, 2, TEE);

  if (game_get_piece_shape(g, 0, 0) != CORNER) {
    game_delete(g);
    return false;
  }
  if (game_get_piece_shape(g, 0, game_nb_cols(g) - 1) != CORNER) {
    game_delete(g);
    return false;
  }
  if (game_get_piece_shape(g, game_nb_rows(g) - 1, 0) != CORNER) {
    game_delete(g);
    return false;
  }
  if (game_get_piece_shape(g, game_nb_rows(g) - 1, game_nb_cols(g) - 1) !=
      CORNER) {
    game_delete(g);
    return false;
  }
  if (game_get_piece_shape(g, 2, 2) != TEE) {
    game_delete(g);
    return false;
  }

  game_delete(g);
  return true;
}

bool test_game_get_ajacent_square() {
  game g = game_new_empty();
  if (!g) return false;

  uint i_next, j_next;
  if (game_get_ajacent_square(g, 0, 0, NORTH, &i_next, &j_next)) {
    game_delete(g);
    return false;
  }
  if (game_get_ajacent_square(g, 0, 0, WEST, &i_next, &j_next)) {
    game_delete(g);
    return false;
  }
  if (game_get_ajacent_square(g, 0, game_nb_cols(g) - 1, NORTH, &i_next,
                              &j_next)) {
    game_delete(g);
    return false;
  }
  if (game_get_ajacent_square(g, 0, game_nb_cols(g) - 1, EAST, &i_next,
                              &j_next)) {
    game_delete(g);
    return false;
  }
  if (game_get_ajacent_square(g, game_nb_rows(g) - 1, 0, SOUTH, &i_next,
                              &j_next)) {
    game_delete(g);
    return false;
  }
  if (game_get_ajacent_square(g, game_nb_rows(g) - 1, 0, WEST, &i_next,
                              &j_next)) {
    game_delete(g);
    return false;
  }
  if (game_get_ajacent_square(g, game_nb_rows(g) - 1, game_nb_cols(g) - 1,
                              SOUTH, &i_next, &j_next)) {
    game_delete(g);
    return false;
  }
  if (game_get_ajacent_square(g, game_nb_rows(g) - 1, game_nb_cols(g) - 1, EAST,
                              &i_next, &j_next)) {
    game_delete(g);
    return false;
  }

  if (!game_get_ajacent_square(g, 2, 2, NORTH, &i_next, &j_next) ||
      i_next != 1 || j_next != 2) {
    game_delete(g);
    return false;
  }
  if (!game_get_ajacent_square(g, 2, 2, SOUTH, &i_next, &j_next) ||
      i_next != 3 || j_next != 2) {
    game_delete(g);
    return false;
  }
  if (!game_get_ajacent_square(g, 2, 2, EAST, &i_next, &j_next) ||
      i_next != 2 || j_next != 3) {
    game_delete(g);
    return false;
  }
  if (!game_get_ajacent_square(g, 2, 2, WEST, &i_next, &j_next) ||
      i_next != 2 || j_next != 1) {
    game_delete(g);
    return false;
  }

  game_delete(g);
  g = wrapping_2_by_2_game();
  if (!game_get_ajacent_square(g, 0, 1, EAST, &i_next, &j_next) ||
      i_next != 0 || j_next != 0) {
    game_delete(g);
    return false;
  }
  if (!game_get_ajacent_square(g, 0, 1, NORTH, &i_next, &j_next) ||
      i_next != 1 || j_next != 1) {
    game_delete(g);
    return false;
  }
  game_delete(g);
  g = wrapping_cross();
  if (!game_get_ajacent_square(g, 0, 1, EAST, &i_next, &j_next) ||
      i_next != 0 || j_next != 0) {
    game_delete(g);
    return false;
  }
  if (!game_get_ajacent_square(g, 0, 1, NORTH, &i_next, &j_next) ||
      i_next != 1 || j_next != 1) {
    game_delete(g);
    return false;
  }
  game_delete(g);
  return true;
}

void usage(int argc, char *argv[]) {
  fprintf(stderr, "Usage: %s <testname> [<...>]\n", argv[0]);
  exit(EXIT_FAILURE);
}

int main(int argc, char *argv[]) {
  if (argc == 1) usage(argc, argv);

  // fprintf(stderr, "=> Start test \"%s\"\n", argv[1]);

  bool ok = false;

  if (strcmp(argv[1], "dummy") == 0) {
    ok = test_dummy();
  } else if (strcmp(argv[1], "game_print") == 0) {
    ok = test_game_print();
  } else if (strcmp(argv[1], "default_solution") == 0) {
    ok = test_game_default_solution();
  } else if (strcmp(argv[1], "shuffle_orientation") == 0) {
    ok = test_game_shuffle_orientation();
  } else if (strcmp(argv[1], "reset_orientation") == 0) {
    ok = test_game_reset_orientation();
  } else if (strcmp(argv[1], "set_piece_orientation") == 0) {
    ok = test_game_set_piece_orientation();
  } else if (strcmp(argv[1], "set_piece_shape") == 0) {
    ok = test_game_set_piece_shape();
  } else if (strcmp(argv[1], "get_ajacent_square") == 0) {
    ok = test_game_get_ajacent_square();
  } else {
    fprintf(stderr, "Error: test \"%s\" not found!\n", argv[1]);
    return EXIT_FAILURE;
  }

  if (ok) {
    fprintf(stderr, "Test \"%s\" finished: SUCCESS\n", argv[1]);
    return EXIT_SUCCESS;
  } else {
    fprintf(stderr, "Test \"%s\" finished: FAILURE\n", argv[1]);
    return EXIT_FAILURE;
  }
}
