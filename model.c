// SDL2 Demo by aurelien.esnard@u-bordeaux.fr

#include "model.h"

#include <SDL.h>
#include <SDL_image.h>  // required to load transparent texture from PNG
#include <SDL_ttf.h>    // required to use TTF fonts
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"
#include "game_tools.h"

/* **************************************************************** */

struct Env_t {
  SDL_Texture *empty;
  SDL_Texture *endpoint;
  SDL_Texture *segment;
  SDL_Texture *corner;
  SDL_Texture *tee;
  SDL_Texture *cross;
  game *game;
};

/* **************************************************************** */

Env *init(SDL_Window *win, SDL_Renderer *ren, int argc, char *argv[]) {
  Env *env = malloc(sizeof(struct Env_t));

  int w, h;
  SDL_GetWindowSize(win, &w, &h);

  /* init empty texture from PNG image */
  env->empty = IMG_LoadTexture(ren, "res/empty.png");
  if (!env->empty) ERROR("IMG_LoadTexture: %s\n", "res/empty.png");

  /* init endpoint texture from PNG image */
  env->endpoint = IMG_LoadTexture(ren, "res/endpoint.png");
  if (!env->endpoint) ERROR("IMG_LoadTexture: %s\n", "res/endpoint.png");

  /* init segment texture from PNG image */
  env->segment = IMG_LoadTexture(ren, "res/segment.png");
  if (!env->segment) ERROR("IMG_LoadTexture: %s\n", "res/segment.png");

  /* init corner texture from PNG image */
  env->corner = IMG_LoadTexture(ren, "res/corner.png");
  if (!env->corner) ERROR("IMG_LoadTexture: %s\n", "res/corner.png");

  /* init tee texture from PNG image */
  env->tee = IMG_LoadTexture(ren, "res/tee.png");
  if (!env->tee) ERROR("IMG_LoadTexture: %s\n", "res/tee.png");

  /* init cross texture from PNG image */
  env->cross = IMG_LoadTexture(ren, "res/cross.png");
  if (!env->cross) ERROR("IMG_LoadTexture: %s\n", "res/cross.png");

  /*init game*/
  if (argc == 2) {
    env->game = game_load(argv[1]);
  } else {
    env->game = game_default();
  }

  return env;
}

/* **************************************************************** */

void render(SDL_Window *win, SDL_Renderer *ren, Env *env) {
  SDL_Rect rect;

  int w, h;
  SDL_GetWindowSize(win, &w, &h);

  SDL_RenderCopy(ren, env->empty, NULL, NULL);

  /*Render of the grid*/

  rect.h = h / game_nb_rows(env->game);
  rect.w = w / game_nb_cols(env->game);
  if (rect.h > rect.w) {
    rect.h = rect.w;
  } else {
    rect.w = rect.h;
  }

  int width = game_nb_cols(env->game);
  int height = game_nb_rows(env->game);

  SDL_QueryTexture(env->tee, NULL, NULL, NULL, NULL);
  rect.x = 0;
  rect.y = 0;
  SDL_RenderCopy(ren, env->tee, NULL, &rect);
}

/* **************************************************************** */

bool process(SDL_Window *win, SDL_Renderer *ren, Env *env, SDL_Event *e) {
  if (e->type == SDL_QUIT) {
    return true;
  }

  /* PUT YOUR CODE HERE TO PROCESS EVENTS */

  return false;
}

/* **************************************************************** */

void clean(SDL_Window *win, SDL_Renderer *ren, Env *env) {
  SDL_DestroyTexture(env->endpoint);
  SDL_DestroyTexture(env->empty);
  SDL_DestroyTexture(env->segment);
  SDL_DestroyTexture(env->corner);
  SDL_DestroyTexture(env->tee);
  SDL_DestroyTexture(env->cross);

  free(env);
}

/* **************************************************************** */
