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
  SDL_Texture *text_won;
  SDL_Rect rect;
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

  /*init rect*/
  env->rect.h = 0;
  env->rect.w = 0;

  /* init text texture using Arial font */
  SDL_Color color = {255, 0, 0, 255}; /* red color in RGBA */
  TTF_Font *font = TTF_OpenFont("res/arial.ttf", 36);
  if (!font) ERROR("TTF_OpenFont: %s\n", "res/arial.ttf");
  TTF_SetFontStyle(font,
                   TTF_STYLE_BOLD);  // TTF_STYLE_ITALIC | TTF_STYLE_NORMAL
  SDL_Surface *surf = TTF_RenderText_Blended(
      font, "You won!", color);  // blended rendering for ultra nice text
  env->text_won = SDL_CreateTextureFromSurface(ren, surf);
  SDL_FreeSurface(surf);
  TTF_CloseFont(font);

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

  env->rect.h = rect.h;
  env->rect.w = rect.w;

  SDL_Texture *texture = env->empty;

  for (uint i = 0; i < height; i++) {
    for (uint j = 0; j < width; j++) {
      // render each texture based on the piece shape
      switch (game_get_piece_shape(env->game, i, j)) {
        case ENDPOINT:
          texture = env->endpoint;
          break;
        case SEGMENT:
          texture = env->segment;
          break;
        case EMPTY:
          texture = env->empty;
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

  /* render text texture */
  if (game_won(env->game)) {
    SDL_QueryTexture(env->text_won, NULL, NULL, &rect.w, &rect.h);
    rect.x = w / 2 - rect.w / 2;
    rect.y = h / 2 - rect.h / 2;
    SDL_RenderCopy(ren, env->text_won, NULL, &rect);
  }
}

/* **************************************************************** */

bool process(SDL_Window *win, SDL_Renderer *ren, Env *env, SDL_Event *e) {
  int w, h;
  SDL_GetWindowSize(win, &w, &h);

  if (e->type == SDL_QUIT) {
    return true;
  }

  else if (e->type == SDL_MOUSEBUTTONDOWN) {
    SDL_Point mouse;
    SDL_GetMouseState(&mouse.x, &mouse.y);
    int cell_width = env->rect.h;
    int cell_height = env->rect.w;
    int current_col = mouse.y / cell_width;
    int current_row = mouse.x / cell_height;

    if (current_col >= 0 && current_col < game_nb_cols(env->game) &&
        current_row >= 0 && current_row < game_nb_rows(env->game)) {
      switch (e->button.button) {
        case SDL_BUTTON_LEFT:
          game_play_move(env->game, current_col, current_row, 1);
          break;

        case SDL_BUTTON_RIGHT:
          game_play_move(env->game, current_col, current_row, -1);
          break;
      }
    }
  }

  else if (e->type == SDL_KEYDOWN) {
    switch (e->key.keysym.sym) {
      case SDLK_r:
        game_reset_orientation(env->game);
        break;

      case SDLK_u:
        game_shuffle_orientation(env->game);
        break;

      case SDLK_o:
        game_save(env->game, "saved_game.txt");
        break;

      case SDLK_ESCAPE:
        return true;
        break;

      case SDLK_z:
        game_undo(env->game);
        break;

      case SDLK_y:
        game_redo(env->game);
        break;

      case SDLK_s:
        game_solve(env->game);
        break;
    }
  }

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
