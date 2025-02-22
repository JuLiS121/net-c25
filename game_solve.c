#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_tools.h"

void usage() {
    fprintf(stderr, "Usage: ./game_solve <option> <input> [<output>]\n");
    printf("Exemple ./game_solve -s game.txt solve.txt\n");
    exit(EXIT_FAILURE);
}

int main(int argc, char* argv[]) {
    if (argc < 3 || argc > 4) {
        usage();
    }

    char* option = argv[1];
    char* input = argv[2];
    char* output = (argc == 4) ? argv[3] : NULL;

    printf("Loading game from file: %s\n", input);
    game g = game_load(input);
    if (!g) {
        fprintf(stderr, "Error: Could not load game from file %s\n", input);
        return EXIT_FAILURE;
    }
    printf("Game loaded successfully.\n");

    if (strcmp(option, "-s") == 0) {
        printf("Solving the game...\n");
        bool solved = game_solve(g);
        printf("Solution search completed.\n");

        if (!solved) {
            fprintf(stderr, "No solution found.\n");
            game_delete(g);
            return EXIT_FAILURE;
        }

        if (output) {
            printf("Saving solution to file: %s\n", output);
            game_save(g, output);
            return EXIT_SUCCESS;
        } 
    }
    else if (strcmp(option, "-c") == 0) {
        printf("Counting solutions...\n");
        int solutions = game_nb_solutions(g);
        printf("Total solutions found: %d\n", solutions);

        if (output) {
            FILE* f = fopen(output, "w");
            if (!f) {
                fprintf(stderr, "Error: Could not open file %s for writing.\n", output);
                game_delete(g);
                return EXIT_FAILURE;
            }
            fprintf(f, "%d\n", solutions);
            fclose(f);
        } else {
            printf("%d\n", solutions);
        }
    }
    else {
        fprintf(stderr, "Error: Invalid option %s\n", option);
        game_delete(g);
        usage();
    }

    printf("Cleaning up resources...\n");
    game_delete(g);
    return EXIT_SUCCESS;
}
