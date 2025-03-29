// SDL2 Demo by aurelien.esnard@u-bordeaux.fr

#include "model.h"

#include <SDL.h>
#include <SDL_image.h>  // required to load transparent texture from PNG
#include <SDL_ttf.h>    // required to use TTF fonts
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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
  SDL_Texture *text;
  SDL_Texture *text_won;
  SDL_Texture *button_textures[7];
  SDL_Rect buttons[7];
  SDL_Rect rect;
  int offset_x, offset_y;
  bool showPopup;
  game game;
};

/* **************************************************************** */

Env *init(SDL_Window *win, SDL_Renderer *ren, int argc, char *argv[]) {
  Env *env = malloc(sizeof(struct Env_t));

  int w, h;
  SDL_GetWindowSize(win, &w, &h);
  srand(time(NULL));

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

  /*init offset*/
  env->offset_x = 0;
  env->offset_y = 0;

  /*init popup*/
  env->showPopup = false;

  /* init text texture using Arial font */
  SDL_Color color = {255, 0, 0, 255}; /* red color in RGBA */
  TTF_Font *font = TTF_OpenFont("res/arial.ttf", 36);
  if (!font) ERROR("TTF_OpenFont: %s\n", "res/arial.ttf");
  TTF_SetFontStyle(font,
                   TTF_STYLE_BOLD);  // TTF_STYLE_ITALIC | TTF_STYLE_NORMAL
  SDL_Surface *surf = TTF_RenderText_Blended(
      font, "You won!", color);  // blended rendering for ultra nice text
  env->text_won = SDL_CreateTextureFromSurface(ren, surf);
  SDL_Surface *text_surf =
      TTF_RenderText_Blended(font, "Press [h] for help", color);
  env->text = SDL_CreateTextureFromSurface(ren, text_surf);
  SDL_FreeSurface(surf);
  SDL_FreeSurface(text_surf);

  TTF_CloseFont(font);

  return env;
}

void renderPopup(SDL_Window *win, SDL_Renderer *ren, Env *env) {
  int w, h;
  SDL_GetWindowSize(win, &w, &h);
  SDL_Rect popup = {w / 2 - 350 / 2, h / 2 - 370 / 2, 350, 370};

  // Fill the background of the popup
  SDL_SetRenderDrawColor(ren, 30, 30, 30, 255);
  SDL_RenderFillRect(ren, &popup);

  // Adjust text positions inside the pop-up
  int text_x = popup.x + 20;
  int text_y = popup.y + 30;

  const char *button_labels[9] = {"Use the left and right click to play",
                                  "[r] Restart",
                                  "[o] Solve",
                                  "[c] Change Game",
                                  "[u] Shuffle",
                                  "[z] Undo",
                                  "[y] Redo",
                                  "[s] Save ",
                                  "[q] Quit Popup"};

  SDL_Color color = {255, 0, 0, 255};

  TTF_Font *font = TTF_OpenFont("res/arial.ttf", 22);
  if (!font) {
    SDL_Log("Failed to load font: %s", TTF_GetError());
    return;
  }

  TTF_SetFontStyle(font, TTF_STYLE_BOLD);

  // Render each label as text
  for (int i = 0; i < 9; i++) {
    SDL_Surface *text_surf =
        TTF_RenderText_Blended(font, button_labels[i], color);
    if (!text_surf) {
      SDL_Log("Failed to render text: %s", TTF_GetError());
      continue;
    }

    // Create texture from the surface
    SDL_Texture *text_texture = SDL_CreateTextureFromSurface(ren, text_surf);

    // Get the width and height of the text
    int text_w = text_surf->w;
    int text_h = text_surf->h;

    SDL_FreeSurface(text_surf);

    // Set the position for the text
    SDL_Rect text_rect = {text_x, text_y + i * (text_h + 10), text_w, text_h};

    // Render the text
    SDL_RenderCopy(ren, text_texture, NULL, &text_rect);
    SDL_DestroyTexture(text_texture);
  }

  TTF_CloseFont(font);
}

/* **************************************************************** */

void render(SDL_Window *win, SDL_Renderer *ren, Env *env) {
  SDL_Rect rect;
  int w, h;
  SDL_GetWindowSize(win, &w, &h);

  /* Define maximum game size (80% of window size) */
  int max_game_width = 0.8 * w;
  int max_game_height = 0.8 * h;

  /* Get game grid dimensions */
  int width = game_nb_cols(env->game);
  int height = game_nb_rows(env->game);

  /* Determine square size (ensuring a perfect square) */
  int square_size = (max_game_width / width < max_game_height / height)
                        ? (max_game_width / width)
                        : (max_game_height / height);

  /* Calculate actual game size */
  int game_width = square_size * width;
  int game_height = square_size * height;

  /* Center the game grid */
  env->offset_x = (w - game_width) / 2;
  env->offset_y = (h - game_height) / 2;

  /* Store square size */
  env->rect.w = square_size;
  env->rect.h = square_size;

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

      rect.x = env->offset_x + j * square_size;
      rect.y = env->offset_y + i * square_size;
      rect.w = square_size;
      rect.h = square_size;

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

  /* Render popup if enabled, help text if not */
  if (env->showPopup) {
    renderPopup(win, ren, env);
  } else {
    SDL_QueryTexture(env->text, NULL, NULL, &rect.w, &rect.h);
    rect.x = w / 2 - rect.w / 2;
    rect.y = h - h / 12;
    SDL_RenderCopy(ren, env->text, NULL, &rect);
  }
}

/* **************************************************************** */

bool process(SDL_Window *win, SDL_Renderer *ren, Env *env, SDL_Event *e) {
  int w, h;
  SDL_GetWindowSize(win, &w, &h);

  if (e->type == SDL_QUIT) {
    return true;
  }

  else if (env->showPopup) {
    if (e->type == SDL_KEYDOWN) {
      switch (e->key.keysym.sym) {
        case SDLK_q:
          env->showPopup = false;  // Hide popup when 'q' is pressed
          break;
      }
    }
    return false;
  }

  else if (e->type == SDL_MOUSEBUTTONDOWN) {
    SDL_Point mouse;
    SDL_GetMouseState(&mouse.x, &mouse.y);
    int cell_width = env->rect.w;
    int cell_height = env->rect.h;
    int current_col = (mouse.y - env->offset_y) / cell_width;
    int current_row = (mouse.x - env->offset_x) / cell_height;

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
      case SDLK_h:
        env->showPopup = true;  // Show pop-up
        break;

      case SDLK_q:
        env->showPopup = false;  // Hide pop-up
        break;

      case SDLK_r:
        game_reset_orientation(env->game);
        break;

      case SDLK_u:
        game_shuffle_orientation(env->game);
        break;

      case SDLK_s:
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

      case SDLK_o:
        game_solve(env->game);
        break;

      case SDLK_c:
        uint rows = rand() % 10 + 1;
        uint cols = rand() % 10 + 1;
        uint wrapping = rand() % 2;
        game_delete(env->game);
        env->game = game_random(rows, cols, wrapping, 0, 0);
        game_shuffle_orientation(env->game);
        int w, h;
        SDL_GetWindowSize(win, &w, &h);
        int game_size = (w < h) ? (w) : h;
        env->rect.w = game_size / cols;
        env->rect.h = game_size / rows;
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
  SDL_DestroyTexture(env->text_won);

  for (int i = 0; i < 7; i++) {
    SDL_DestroyTexture(env->button_textures[i]);
  }

  game_delete(env->game);

  free(env);
}

/* **************************************************************** */
