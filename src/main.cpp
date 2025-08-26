
#include "dist_field.hpp"
#include "grid_buffer.hpp"
#include "grid_drawer.hpp"
#include "grid_tex.hpp"
#include "imgui.h"
#include "imgui_impl_opengl3.h"
#include "imgui_impl_sdl3.h"
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_timer.h>
#include <SDL3/SDL_video.h>
#include <cstdio>
#include <glad/glad.h>
#include <stdlib.h>

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#else
#include <SDL3/SDL_main.h>
#endif

int size[2] = {64, 64};

const int MIN_GRID_DIMENSION = 16;
#ifdef __EMSCRIPTEN__
const int MAX_GRID_DIMENSION = 2048;
#else
const int MAX_GRID_DIMENSION = 4096;
#endif

int screen_width = 720, screen_height = 480;
SDL_Window *window;
SDL_GLContext glcontext;
GridDrawer *gdraw;
int should_quit;
GridBuffer *grid_buffer;
GridBuffer *dist_grid_buffer;
GridTexture *grid_texture;
GridTexture *dist_grid_texture;

void main_loop();

int main() {
  SDL_Init(SDL_INIT_VIDEO);

  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);

  window =
      SDL_CreateWindow("sdl3_dist_flow_field_gen", screen_width, screen_height,
                       SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);
  glcontext = SDL_GL_CreateContext(window);

  gladLoadGLLoader((void *(*)(const char *))SDL_GL_GetProcAddress);

  ImGui::CreateContext();

  ImGui_ImplSDL3_InitForOpenGL(window, glcontext);
  ImGui_ImplOpenGL3_Init();

  gdraw = new GridDrawer();

  grid_buffer = new GridBuffer(16, 16);
  grid_buffer->clearRect(1, 1, 14, 14, 255);
  grid_buffer->setValue(14, 3, 0);
  grid_buffer->setValue(13, 3, 0);
  grid_buffer->setValue(12, 3, 0);
  grid_buffer->setValue(11, 3, 0);

  grid_texture = new GridTexture(grid_buffer->width, grid_buffer->height,
                                 grid_buffer->buffer);
  {
    unsigned char texel1 = grid_texture->getTexel(0, 0);
    unsigned char texel2 = grid_texture->getTexel(1, 1);
    printf("texel 0,0: %u\n", texel1);
    printf("texel 1,1: %u\n", texel2);
  }

  {
    unsigned int *dist_field = (unsigned int *)malloc(
        sizeof(unsigned int) * grid_buffer->width * grid_buffer->height);
    generateDistField(grid_buffer->buffer, grid_buffer->width,
                      grid_buffer->height, 0, 0, dist_field);
    dist_grid_buffer = new GridBuffer(grid_buffer->width, grid_buffer->height);
    distFieldToByteGrid(dist_field, grid_buffer->width, grid_buffer->height,
                        dist_grid_buffer->buffer, 30);
    dist_grid_texture =
        new GridTexture(dist_grid_buffer->width, dist_grid_buffer->height,
                        dist_grid_buffer->buffer);

    // debug draw
    const char dist_chars[] =
        "0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const char invalid_char[] = "#";
    unsigned int dist_char_amount = sizeof(dist_chars) - 1;
    for (int y = grid_buffer->height - 1; y >= 0; y--) {
      for (int x = 0; x < grid_buffer->width; x++) {
        unsigned int dist = dist_field[grid_buffer->getIdxForCoord(x, y)];
        if (dist == ((unsigned int)~(unsigned int)0)) {
          printf(invalid_char);
        } else {
          if (dist > dist_char_amount)
            dist = dist_char_amount - 1;
          printf("%c", dist_chars[dist]);
        }
      }
      printf("\n");
    }
    free(dist_field);
  }

#ifdef __EMSCRIPTEN__
  emscripten_set_main_loop(main_loop, 0, 1);
#else
  should_quit = 0;
  while (!should_quit) {
    main_loop();
  }
#endif

  return 0;
}

void main_loop() {
  SDL_Event event;
  while (SDL_PollEvent(&event)) {
    ImGui_ImplSDL3_ProcessEvent(&event);
    switch (event.type) {
    case SDL_EVENT_WINDOW_RESIZED:
      screen_width = event.window.data1;
      screen_height = event.window.data2;
      break;
    case SDL_EVENT_QUIT:
#ifdef __EMSCRIPTEN__
      emscripten_cancel_main_loop(); /* this should "kill" the app. */
#else
      should_quit = 1;
#endif
      break;
    }
  }

  ImGui_ImplOpenGL3_NewFrame();
  ImGui_ImplSDL3_NewFrame();
  ImGui::NewFrame();

  ImGui::ShowDemoWindow();

  glViewport(0, 0, screen_width, screen_height);
  ImGui::Render();
  glClearColor(1.0, 0.0, 0.0, 1.0);
  glClear(GL_COLOR_BUFFER_BIT);
  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
  if (grid_texture != 0) {
    gdraw->changeColors(0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 1.0);
    gdraw->draw(grid_texture->texture);
  }
  if (grid_texture != 0) {
    gdraw->changeColors(0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 1.0);
    gdraw->draw(grid_texture->texture);
  }
  if (dist_grid_texture != 0) {
    gdraw->changeColors(1.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, 0.0);
    gdraw->draw(dist_grid_texture->texture);
  }
  ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
  SDL_GL_SwapWindow(window);
}
