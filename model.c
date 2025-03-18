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
  game game;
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

  int width = game_nb_cols(env->game);
  int height = game_nb_rows(env->game);

  rect.w = w / width;
  rect.h = h / height;

  SDL_Texture *texture = env->empty;

  for (uint i = 0; i < width; i++) {
    for (uint j = 0; j < height; j++) {
      // render each texture based on the piece shape
      switch (game_get_piece_shape(env->game, i, j)) {
        case ENDPOINT:
          texture = env->endpoint;
          break;
        case SEGMENT:
          texture = env->segment;
          break;
        case CORNER:
          texture = env->corner;
          break;
        case TEE:
          texture = env->tee;
          break;
        case CROSS:
          texture = env->cross;
          break;

        default:
          break;
      }

      // angle to rotate the square based on the orientation
      double angle = 0.0;
      switch (game_get_piece_orientation(env->game, i, j)) {
        case EAST:
          angle = 90;
          break;

        case SOUTH:
          angle = 180;
          break;

        case WEST:
          angle = 270;
          break;

        default:
          break;
      }

      // adjust width & height based on rotation
      if (angle == 90 || angle == 270) {  // Swap width & height
        rect.w = h / height;
        rect.h = w / width;
      } else {
        rect.w = w / width;
        rect.h = h / height;
      }
      rect.x = j * (int)(rect.w);
      rect.y = i * (int)(rect.h);

      // Center after swap
      rect.x = j * (w / width) + ((w / width) - rect.w) / 2;
      rect.y = i * (h / height) + ((h / height) - rect.h) / 2;

      // Render the rotated texture inside the adjusted rectangle
      SDL_RenderCopyEx(ren, texture, NULL, &rect, angle, NULL, SDL_FLIP_NONE);
    }
  }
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
