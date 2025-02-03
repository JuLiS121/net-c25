#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_tools.h"

#define CHAR_MAX 100

void print(void) {
  printf("press 'c <i, j>' to rotate piece clockwise in square (i,j)\n");
  printf("press 'a <i, j>' to rotate piece anti-clockwise in square (i,j)\n");
  printf("press 'q' to quit the game\n");
  printf("press 's <save_name.txt>' to save the game\n");
  printf("press 'r' to restart\n");
  printf("press 'z' to undo a move\n");
  printf("press 'y' to redo an undone move\n");
}

int main(int argc, char* argv[]) {
  game g;

  if (argc == 2) {
    g = game_load(argv[1]);
  } else {
    g = game_default();
  }

  char command;
  int i, j;
  char file_name[CHAR_MAX];

  while (!game_won(g)) {
    game_print(g);
    printf("press h to get help\n");
    scanf(" %c", &command);

    if (command == 'h') {
      printf("action: help\n");
      print();
      continue;
    } else if (command == 'r') {
      printf("action: restart\n");
      game_delete(g);
      g = game_default();
      continue;
    } else if (command == 'q') {
      printf("action: quit\n");
      printf("shame\n");
      game_delete(g);
      return EXIT_SUCCESS;
    } else if (command == 'c' || command == 'a') {
      scanf("%d %d", &i, &j);
      if (command == 'c') {
        printf("action: play move 'c' into square %d %d\n", i, j);
        game_play_move(g, i, j, 1);
        continue;
      } else if (command == 'a') {
        printf("action: play move 'a' into square %d %d\n", i, j);
        game_play_move(g, i, j, -1);
        continue;
      }
    } else if (command == 'y') {
      printf("action: redo\n");
      game_redo(g);
      continue;

    } else if (command == 's') {
      scanf("%s", file_name);
      game_save(g, file_name);
      printf("game saved\n");
      continue;

    } else if (command == 'z') {
      printf("action: undo\n");
      game_undo(g);
      continue;
    }

    else {
      printf("Invalid command\n");
      continue;
    }
  }
  game_print(g);
  printf("congratulations\n");
  game_delete(g);
  return EXIT_SUCCESS;
}