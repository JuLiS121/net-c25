#include <stdio.h>
#include <stdlib.h>
#include "game.h"
#include "game_aux.h"

void print(void)
{
    printf("press 'c <i, j>' to rotate piece clockwise in square (i,j)\n");
    printf("press 'a <i, j>' to rotate piece anti-clockwise in square (i,j)\n");
    printf("press 'q' to quit the game\n");
    printf("press 'r' to restart\n");
}

int main(void)
{
    game g = game_default();
    game_print(g);

    char command;
    int i, j;

    while (!game_won(g))
    {
        printf("h pour aider\n");
        scanf(" %c", &command);

        if (command == 'h')
        {
            printf("action: help\n");
            print();
            game_print(g);
            continue;
        }
        else if (command == 'r')
        {
            printf("action: restart\n");

            game_delete(g);
            g = game_default();
            game_print(g);
            continue;
        }
        else if (command == 'q')
        {
            printf("action: quit\n");

            printf("shame\n");
            game_delete(g);
            return EXIT_SUCCESS;
        }
        else if (command == 'c' || command == 'a')
        {
            scanf("%d %d", &i, &j);
            if (command == 'c')
            {
                printf("action: play move 'c' into square %d %d\n", i, j);

                game_play_move(g, i, j, 1);
                game_print(g);
                continue;
            }
            else if (command == 'a')
            {
                printf("action: play move 'a' into square %d %d\n", i, j);
                game_play_move(g, i, j, -1);
                game_print(g);
                continue;
            }
        }

        else
        {
            printf("Invalid command\n");
            continue;
        }
    }
    printf("congratulations\n");
    return EXIT_SUCCESS;
}