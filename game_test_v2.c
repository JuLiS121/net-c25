#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_tools.h"

bool test_game(game g, uint i, uint j, bool is_wrapping) {
  if (!g) return false;
  if (game_nb_rows(g) != i || game_nb_cols(g) != j ||
      game_is_wrapping(g) != is_wrapping) {
    game_delete(g);
    return false;
  }
  return true;
}

bool test_game_load() {
  game g1 = game_default();
  game_save(g1, "default.txt");
  game g2 = game_load("default.txt");
  return game_equal(g1, g2, false);
}

bool test_game_save() {
  game g1 = game_default();
  game_save(g1, "g2.txt");
  game g2 = game_load("g2.txt");
  return game_equal(g1, g2, false);
}

bool test_game_new_ext() {
  game g1 = game_new_ext(2, 3, NULL, NULL, false);
  if (!test_game(g1, 2, 3, false)) return false;

  for (uint i = 0; i < 2; i++) {
    for (uint j = 0; j < 3; j++) {
      if (game_get_piece_shape(g1, i, j) != EMPTY ||
          game_get_piece_orientation(g1, i, j) != NORTH) {
        game_delete(g1);
        return false;
      }
    }
  }
  game_delete(g1);

  uint size = 2 * 3;
  shape shapes[size];
  direction directions[size];
  for (uint i = 0; i < size; i++) {
    shapes[i] = CORNER;
    directions[i] = SOUTH;
  }

  game g2 = game_new_ext(2, 3, shapes, directions, true);
  if (!test_game(g2, 2, 3, true)) return false;

  for (uint i = 0; i < 2; i++) {
    for (uint j = 0; j < 3; j++) {
      if (game_get_piece_shape(g2, i, j) != CORNER ||
          game_get_piece_orientation(g2, i, j) != SOUTH) {
        game_delete(g2);
        return false;
      }
    }
  }
  game_delete(g2);

  return true;
}

bool test_game_new_empty_ext() {
  game g1 = game_new_empty_ext(2, 3, false);
  if (!test_game(g1, 2, 3, false)) return false;

  for (uint i = 0; i < 2; i++) {
    for (uint j = 0; j < 3; j++) {
      if (game_get_piece_shape(g1, i, j) != EMPTY ||
          game_get_piece_orientation(g1, i, j) != NORTH) {
        game_delete(g1);
        return false;
      }
    }
  }

  game g2 = game_new_empty_ext(2, 3, true);
  if (!test_game(g2, 2, 3, true)) return false;

  for (uint i = 0; i < 2; i++) {
    for (uint j = 0; j < 3; j++) {
      if (game_get_piece_shape(g2, i, j) != EMPTY ||
          game_get_piece_orientation(g2, i, j) != NORTH) {
        game_delete(g1);
        game_delete(g2);
        return false;
      }
    }
  }

  game_delete(g1);
  game_delete(g2);
  return true;
}

bool test_nb_rows() {
  game g1 = game_new_ext(5, 7, NULL, NULL, false);
  if (!g1) return false;
  game g2 = game_new_ext(7, 1, NULL, NULL, false);
  if (!g2) {
    if (g1) game_delete(g1);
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
  if (!g1) return false;
  game g2 = game_new_ext(4, 6, NULL, NULL, false);
  if (!g2) {
    if (g1) game_delete(g1);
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
  if (!g1) return false;
  game g2 = game_new_ext(3, 3, NULL, NULL, false);
  if (!g2) {
    if (g1) game_delete(g1);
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

bool test_game_undo() {
  game g1 = game_new_empty_ext(4, 4, false);
  if (!test_game(g1, 4, 4, false)) return false;

  game_set_piece_shape(g1, 0, 0, CROSS);
  game_set_piece_orientation(g1, 0, 0, SOUTH);

  direction initial_orientation = game_get_piece_orientation(g1, 0, 0);
  game_play_move(g1, 0, 0, 1);

  if (game_get_piece_orientation(g1, 0, 0) == initial_orientation) {
    game_delete(g1);
    return false;
  }

  game_undo(g1);
  bool success = (game_get_piece_orientation(g1, 0, 0) == initial_orientation);

  game_delete(g1);
  if (!success) return false;

  game g2 = game_new_empty_ext(4, 4, true);
  if (!test_game(g2, 4, 4, true)) return false;

  game_set_piece_shape(g2, 0, 0, TEE);
  game_set_piece_orientation(g2, 0, 0, EAST);

  initial_orientation = game_get_piece_orientation(g2, 0, 0);
  game_play_move(g2, 0, 0, -1);

  if (game_get_piece_orientation(g2, 0, 0) == initial_orientation) {
    game_delete(g2);
    return false;
  }

  game_undo(g2);
  success = (game_get_piece_orientation(g2, 0, 0) == initial_orientation);

  game_delete(g2);
  return success;
}

bool test_game_redo() {
  game g1 = game_new_empty_ext(4, 4, false);
  if (!test_game(g1, 4, 4, false)) return false;

  game_set_piece_shape(g1, 0, 0, CROSS);
  game_set_piece_orientation(g1, 0, 0, SOUTH);

  direction initial_orientation = game_get_piece_orientation(g1, 0, 0);
  game_play_move(g1, 0, 0, 1);

  direction after_move = game_get_piece_orientation(g1, 0, 0);
  game_undo(g1);

  if (game_get_piece_orientation(g1, 0, 0) != initial_orientation) {
    game_delete(g1);
    return false;
  }

  game_redo(g1);
  bool success = (game_get_piece_orientation(g1, 0, 0) == after_move);

  game_delete(g1);
  if (!success) return false;

  game g2 = game_new_empty_ext(4, 4, true);
  if (!test_game(g2, 4, 4, true)) return false;

  game_set_piece_shape(g2, 0, 0, TEE);
  game_set_piece_orientation(g2, 0, 0, EAST);

  initial_orientation = game_get_piece_orientation(g2, 0, 0);
  game_play_move(g2, 0, 0, -1);

  after_move = game_get_piece_orientation(g2, 0, 0);
  game_undo(g2);

  if (game_get_piece_orientation(g2, 0, 0) != initial_orientation) {
    game_delete(g2);
    return false;
  }

  game_redo(g2);
  success = (game_get_piece_orientation(g2, 0, 0) == after_move);

  game_delete(g2);
  return success;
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
  if (strcmp(argv[1], "game_new_ext") == 0) {
    ok = test_game_new_ext();
  } else if (strcmp(argv[1], "game_new_empty_ext") == 0) {
    ok = test_game_new_empty_ext();
  } else if (strcmp(argv[1], "nb_rows") == 0) {
    ok = test_nb_rows();
  } else if (strcmp(argv[1], "nb_cols") == 0) {
    ok = test_nb_cols();
  } else if (strcmp(argv[1], "is_wrapping") == 0) {
    ok = test_is_wrapping();
  } else if (strcmp(argv[1], "game_undo") == 0) {
    ok = test_game_undo();
  } else if (strcmp(argv[1], "game_load") == 0) {
    ok = test_game_load();
  } else if (strcmp(argv[1], "game_save") == 0) {
    ok = test_game_save();
  } else if (strcmp(argv[1], "game_redo") == 0) {
    ok = test_game_redo();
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