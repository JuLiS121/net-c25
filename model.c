// // SDL2 Demo by aurelien.esnard@u-bordeaux.fr

// #include "model.h"

// #include <SDL.h>
// #include <SDL_image.h>  // required to load transparent texture from PNG
// #include <SDL_ttf.h>    // required to use TTF fonts
// #include <stdbool.h>
// #include <stdio.h>
// #include <stdlib.h>

// #include "game.h"
// #include "game_aux.h"
// #include "game_ext.h"
// #include "game_struct.h"
// #include "game_tools.h"

// /* **************************************************************** */

// struct Env_t {
//   SDL_Texture *empty;
//   SDL_Texture *endpoint;
//   SDL_Texture *segment;
//   SDL_Texture *corner;
//   SDL_Texture *tee;
//   SDL_Texture *cross;
//   game *game;
// };

// /* **************************************************************** */

// Env *init(SDL_Window *win, SDL_Renderer *ren, int argc, char *argv[]) {
//   Env *env = malloc(sizeof(struct Env_t));

//   int w, h;
//   SDL_GetWindowSize(win, &w, &h);

//   /* init empty texture from PNG image */
//   env->empty = IMG_LoadTexture(ren, "res/empty.png");
//   if (!env->empty) ERROR("IMG_LoadTexture: %s\n", "res/empty.png");

//   return env;
// }

// /* **************************************************************** */

// void render(SDL_Window *win, SDL_Renderer *ren, Env *env) {
//   SDL_Rect rect;

//   int w, h;
//   SDL_GetWindowSize(win, &w, &h);

//   SDL_RenderCopy(ren, env->empty, NULL, NULL);
// }

// /* **************************************************************** */

// bool process(SDL_Window *win, SDL_Renderer *ren, Env *env, SDL_Event *e) {
//   if (e->type == SDL_QUIT) {
//     return true;
//   }

//   /* PUT YOUR CODE HERE TO PROCESS EVENTS */

//   return false;
// }

// /* **************************************************************** */

// void clean(SDL_Window *win, SDL_Renderer *ren, Env *env) {
//   SDL_DestroyTexture(env->endpoint);
//   SDL_DestroyTexture(env->empty);
//   SDL_DestroyTexture(env->segment);
//   SDL_DestroyTexture(env->corner);
//   SDL_DestroyTexture(env->tee);
//   SDL_DestroyTexture(env->cross);

//   free(env);
// }

// /* **************************************************************** */
