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

void usage(int argc, char* argv[]) {
  fprintf(stderr, "Usage: %s <testname> [<...>]\n", argv[0]);
  exit(EXIT_FAILURE);
}

bool test_new(void) {
  game g1 = game_new(NULL, NULL);
  game g2 = game_new_empty();
  if (!game_equal(g1, g2, false)) {
    {
      game_delete(g1);
      game_delete(g2);
      return false;
    }
  }
  int size = game_nb_cols(g1) * game_nb_cols(g1);
  shape shapes[size];
  for (int i = 0; i < size; i++) {
    shapes[i] = TEE;
  }
  game_delete(g1);
  g1 = game_new(shapes, NULL);
  for (int i = 0; i < game_nb_rows(g1); i++) {
    for (int j = 0; j < game_nb_cols(g1); j++) {
      if (game_get_piece_shape(g1, i, j) != TEE) {
        {
          game_delete(g1);
          game_delete(g2);
          return false;
        }
      }
    }
  }
  direction directions[size];
  for (int i = 0; i < size; i++) {
    directions[i] = WEST;
  }
  game_delete(g1);
  g1 = game_new(NULL, directions);
  for (int i = 0; i < game_nb_rows(g1); i++) {
    for (int j = 0; j < game_nb_cols(g1); j++) {
      if (game_get_piece_orientation(g1, i, j) != WEST) {
        {
          game_delete(g1);
          game_delete(g2);
          return false;
        }
      }
    }
  }
  game_delete(g1);
  g1 = game_new(shapes, directions);
  for (int i = 0; i < game_nb_rows(g1); i++) {
    for (int j = 0; j < game_nb_cols(g1); j++) {
      if (game_get_piece_orientation(g1, i, j) != WEST ||
          game_get_piece_shape(g1, i, j) != TEE) {
        {
          game_delete(g1);
          game_delete(g2);
          return false;
        }
      }
    }
  }
  game_delete(g1);
  game_delete(g2);
  return true;
}

bool test_copy(void) {
  game g1 = game_default();
  game g2 = game_copy(g1);

  bool res = game_equal(g1, g2, false);

  if (game_nb_rows(g1) != game_nb_rows(g2) ||
      game_nb_cols(g1) != game_nb_cols(g2)) {
    res = false;
  }

  for (uint i = 0; i < game_nb_rows(g1); i++) {
    for (uint j = 0; j < game_nb_cols(g1); j++) {
      if (game_get_piece_shape(g1, i, j) != game_get_piece_shape(g2, i, j) ||
          game_get_piece_orientation(g1, i, j) !=
              game_get_piece_orientation(g2, i, j)) {
        res = false;
      }
    }
  }

  game_play_move(g1, 0, 0, 1);
  if (game_equal(g1, g2, false)) {
    res = false;
  }

  game g3 = game_new_empty();
  game g4 = game_copy(g3);
  if (!game_equal(g3, g4, false)) {
    res = false;
  }

  game_delete(g1);
  game_delete(g2);
  game_delete(g3);
  game_delete(g4);

  g1 = wrapping_2_by_2_game();
  g2 = game_copy(g1);
  if (!game_equal(g1, g2, false)) res = false;
  game_play_move(g1, 0, 0, 1);
  if (game_equal(g1, g2, false) || !game_equal(g1, g2, true)) res = false;

  game_delete(g1);
  game_delete(g2);

  return res;
}

bool test_delete(void) {
  game g = game_default();
  game_delete(g);
  g = game_new_empty();
  game_delete(g);
  return true;
}

bool test_get_shape(void) {
  int size = DEFAULT_SIZE * DEFAULT_SIZE;
  shape shapes[size];
  for (int i = 0; i < size; i++) {
    shapes[i] = TEE;
  }
  shapes[DEFAULT_SIZE + 1] = CORNER;
  game g = game_new(shapes, NULL);
  bool res = game_get_piece_shape(g, 1, 1) == CORNER &&
             game_get_piece_shape(g, 0, 0) == TEE;
  game_delete(g);
  return res;
}

bool test_get_orientation(void) {
  int size = DEFAULT_SIZE * DEFAULT_SIZE;
  direction directions[size];
  for (int i = 0; i < size; i++) {
    directions[i] = EAST;
  }
  directions[DEFAULT_SIZE + 1] = SOUTH;
  game g = game_new(NULL, directions);
  bool res = game_get_piece_orientation(g, 1, 1) == SOUTH &&
             game_get_piece_orientation(g, 0, 0) == EAST;
  game_delete(g);
  return res;
}

bool test_play_move(void) {
  int size = DEFAULT_SIZE * DEFAULT_SIZE;
  direction directions[size];
  for (int i = 0; i < size; i++) {
    directions[i] = EAST;
  }
  game g = game_new(NULL, directions);
  game_play_move(g, 0, 0, 2);
  game_play_move(g, 1, 1, -3);
  bool res = game_get_piece_orientation(g, 0, 0) == WEST &&
             game_get_piece_orientation(g, 1, 1) == SOUTH;
  game_delete(g);
  return res;
}

bool test_game_default(void) {
  game g = game_default();
  bool res = g != NULL;
  game_delete(g);
  return res;
}

int main(int argc, char* argv[]) {
  if (argc == 1) {
    usage(argc, argv);
  }
  bool ok = false;
  if (strcmp("dummy", argv[1]) == 0) {
    ok = test_dummy();
  } else if (strcmp("new", argv[1]) == 0) {
    ok = test_new();
  } else if (strcmp("copy", argv[1]) == 0) {
    ok = test_copy();
  } else if (strcmp("get_shape", argv[1]) == 0) {
    ok = test_get_shape();
  } else if (strcmp("get_orientation", argv[1]) == 0) {
    ok = test_get_orientation();
  } else if (strcmp("delete", argv[1]) == 0) {
    ok = test_delete();
  } else if (strcmp("play_move", argv[1]) == 0) {
    ok = test_play_move();
  } else if (strcmp("game_default", argv[1]) == 0) {
    ok = test_game_default();
  }
  if (ok) {
    fprintf(stderr, "Test %s returned succes!\n", argv[1]);
    return EXIT_SUCCESS;
  } else {
    fprintf(stderr, "Test %s returned failure!\n", argv[1]);
    return EXIT_FAILURE;
  }
}