// A tester

/*// Le paramètre "all" permet de savoir si l'on veut s'arrêter à la 1ère
solution
// trouvée ou si l'on veut toutes les trouver.
uint find_sol(uint i, uint j, uint size, game g, uint nb_sol, bool all) {
  if (game_won(g)) {
    if (!all) return nb_sol;
    nb_sol++;
  }
  if ((i + 1) * (j + 1) == size) return nb_sol;
  if (j == g->width) {
    j = 0;
    i++;
  }
  if (j >= g->width || i >= g->height) return EXIT_FAILURE;

  game_set_piece_orientation(g, i, j, NORTH);
  if (game_get_piece_shape(g, i, j) == CROSS) j++;
  find_sol(i, j + 1, size, g, nb_sol, all);

  game_set_piece_orientation(g, i, j, EAST);
  if (game_get_piece_shape(g, i, j) == SEGMENT) j++;
  find_sol(i, j + 1, size, g, nb_sol, all);

  game_set_piece_orientation(g, i, j, SOUTH);
  find_sol(i, j + 1, size, g, nb_sol, all);

  game_set_piece_orientation(g, i, j, WEST);
  find_sol(i, j + 1, size, g, nb_sol, all);
}

bool game_solve(game g) {
  uint size = g->height * g->width;
  direction word_game[size];
  uint nb_sol = 0;

  game_reset_orientation(g);

  nb_sol = find_sol(0, 0, size, g, nb_sol, false);
  if (nb_sol > 0) return true;
  return EXIT_FAILURE;
}

uint game_nb_solutions(cgame g) {
  uint size = g->height * g->width;
  direction word_game[size];
  uint nb_sol = 0;

  game_reset_orientation(g);

  nb_sol = find_sol(0, 0, size, g, nb_sol, true);
  return nb_sol;
}*/