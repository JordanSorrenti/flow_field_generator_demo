
#include "dist_field.hpp"
#include "flow_drawer.hpp"
#include "flow_field.hpp"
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
#include <cassert>
#include <cstdio>
#include <glad/glad.h>
#include <stdlib.h>

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#else
#include <SDL3/SDL_main.h>
#endif

const int MIN_GRID_DIMENSION = 16;
#ifdef __EMSCRIPTEN__
const int MAX_GRID_DIMENSION = 2048;
#else
const int MAX_GRID_DIMENSION = 4096;
#endif

enum app_state {
  APP_STATE_CREATE_GRID,
  APP_STATE_VIEW_GRID,
};

enum toolbar_state {
  TOOLBAR_STATE_SET_FILLED,
  TOOLBAR_STATE_SET_UNFILLED,
  TOOLBAR_STATE_SET_GOAL,
};

int size[2] = {16, 16};
int goal[2] = {15, 15};
enum app_state current_app_state = APP_STATE_CREATE_GRID;
enum toolbar_state current_toolbar_state = TOOLBAR_STATE_SET_FILLED;
GridBuffer *grid_buffer;
GridBuffer *dist_grid_buffer;
GridBuffer *flow_grid_buffer;
GridTexture *grid_texture;
GridTexture *dist_grid_texture;
unsigned int *dist_field;
FlowDrawer *flow_drawer;
bool show_dist_field = true;
bool show_flow_field = true;
bool update_grid_required;
bool camera_updated = false;
float zoom[2] = {1.0, 1.0};
float offset[2] = {0.0, 0.0};

void app_update_grid() {
  generateDistField(grid_buffer->buffer, size[0], size[1], goal[0], goal[1],
                    dist_field);
  unsigned int highest_dist = 0;
  for (unsigned int i = 0; i < (size[0] * size[1]); i++) {
    unsigned int dist = dist_field[i];
    if (dist != GRID_DIST_NULL && dist != GRID_DIST_UNVISITED) {
      if (dist > highest_dist)
        highest_dist = dist;
    }
  }
  distFieldToByteGrid(dist_field, size[0], size[1], dist_grid_buffer->buffer,
                      highest_dist);
  generateFlowField(dist_field, size[0], size[1], flow_grid_buffer->buffer);
  flow_drawer->updateFlowTexture(flow_grid_buffer->buffer, size[0], size[1]);
  grid_texture->setTexelAll(grid_buffer->buffer);
  dist_grid_texture->setTexelAll(dist_grid_buffer->buffer);
  update_grid_required = false;
}

void app_create_grid() {
  assert(current_app_state == APP_STATE_CREATE_GRID);
  grid_buffer = new GridBuffer(size[0], size[1]);
  dist_grid_buffer = new GridBuffer(size[0], size[1]);
  flow_grid_buffer = new GridBuffer(size[0], size[1]);
  dist_field = (unsigned int *)malloc(sizeof(unsigned int) * size[0] * size[1]);
  // if (goal[0] >= size[0])
  goal[0] = size[0] - 1;
  // if (goal[1] >= size[1])
  goal[1] = size[1] - 1;

  // fill in centre tiles (might change later)
  grid_buffer->clearRect(1, 1, size[0] - 2, size[1] - 2, 255);
  generateDistField(grid_buffer->buffer, size[0], size[1], goal[0], goal[1],
                    dist_field);
  unsigned int highest_dist = 0;
  for (unsigned int i = 0; i < (size[0] * size[1]); i++) {
    unsigned int dist = dist_field[i];
    if (dist != GRID_DIST_NULL && dist != GRID_DIST_UNVISITED) {
      if (dist > highest_dist)
        highest_dist = dist;
    }
  }
  distFieldToByteGrid(dist_field, size[0], size[1], dist_grid_buffer->buffer,
                      highest_dist);
  generateFlowField(dist_field, size[0], size[1], flow_grid_buffer->buffer);
  flow_drawer->updateFlowTexture(flow_grid_buffer->buffer, size[0], size[1]);
  grid_texture = new GridTexture(size[0], size[1], grid_buffer->buffer);
  dist_grid_texture =
      new GridTexture(size[0], size[1], dist_grid_buffer->buffer);

  update_grid_required = false;
  current_app_state = APP_STATE_VIEW_GRID;
}

void app_destroy_grid() {
  assert(current_app_state == APP_STATE_VIEW_GRID);

  delete grid_buffer;
  delete dist_grid_buffer;
  delete flow_grid_buffer;
  delete grid_texture;
  delete dist_grid_texture;
  free(dist_field);

  current_app_state = APP_STATE_CREATE_GRID;
}

void imgui_create_window() {
  if (!ImGui::Begin("Create window")) {
    ImGui::End();
    return;
  }
  if (ImGui::InputInt2("width, height", size)) {
    for (int i = 0; i < 2; i++) {
      if (size[i] < MIN_GRID_DIMENSION)
        size[i] = MIN_GRID_DIMENSION;
      else if (size[i] > MAX_GRID_DIMENSION)
        size[i] = MAX_GRID_DIMENSION;
    }
  }
  if (ImGui::Button("Create")) {
    app_create_grid();
  }
  ImGui::End();
}

void imgui_view_toolbar() {
  if (!ImGui::Begin("View toolbar")) {
    ImGui::End();
    return;
  }
  ImGui::RadioButton("set filled", (int *)&current_toolbar_state,
                     TOOLBAR_STATE_SET_FILLED);
  ImGui::RadioButton("set unfilled", (int *)&current_toolbar_state,
                     TOOLBAR_STATE_SET_UNFILLED);
  ImGui::RadioButton("set goal", (int *)&current_toolbar_state,
                     TOOLBAR_STATE_SET_GOAL);
  ImGui::End();
}

void imgui_view_window() {
  imgui_view_toolbar();
  if (!ImGui::Begin("View window")) {
    ImGui::End();
    return;
  }
  ImGui::Checkbox("show dist field", &show_dist_field);
  ImGui::Checkbox("show flow field", &show_flow_field);
  if (ImGui::InputFloat2("zoom", zoom)) {
    camera_updated = true;
  }
  if (ImGui::InputFloat2("offset", offset)) {
    camera_updated = true;
  }
  if (ImGui::Button("Exit")) {
    app_destroy_grid();
  }
  ImGui::End();
}

void imgui_app_state() {
  switch (current_app_state) {
  case APP_STATE_CREATE_GRID:
    imgui_create_window();
    break;
  case APP_STATE_VIEW_GRID:
    imgui_view_window();
    break;
  }
}

void handle_grid_click(int x, int y) {
  if (current_app_state != APP_STATE_VIEW_GRID)
    return;
  switch (current_toolbar_state) {
  case TOOLBAR_STATE_SET_FILLED:
    grid_buffer->setValue(x, y, 255);
    update_grid_required = true;
    break;
  case TOOLBAR_STATE_SET_UNFILLED:
    grid_buffer->setValue(x, y, 0);
    update_grid_required = true;
    break;
  case TOOLBAR_STATE_SET_GOAL:
    goal[0] = x;
    goal[1] = y;
    update_grid_required = true;
    break;
  };
  printf("Clicked pos [%d, %d]\n", x, y);
}

int screen_width = 720, screen_height = 480;
SDL_Window *window;
SDL_GLContext glcontext;
GridDrawer *gdraw;
int should_quit;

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

  flow_drawer = new FlowDrawer();
  {
    unsigned char flow_buffer[16] = {
        DIR_VALUES[0], DIR_VALUES[1], DIR_VALUES[2], DIR_VALUES[3],
        DIR_INVALID,   DIR_INVALID,   DIR_INVALID,   DIR_INVALID,
        DIR_VALUES[0], DIR_VALUES[1], DIR_VALUES[2], DIR_VALUES[3],
        DIR_INVALID,   DIR_INVALID,   DIR_INVALID,   DIR_INVALID,
    };
    flow_drawer->updateFlowTexture(flow_buffer, 3, 3);
  }

  /*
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
        */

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
    case SDL_EVENT_MOUSE_BUTTON_DOWN:
      if (ImGui::GetIO().WantCaptureMouse)
        ;
      else if (current_app_state == APP_STATE_VIEW_GRID) {
        if (event.button.button & SDL_BUTTON_LMASK) {
          // convert screen coord to camera coord
          // to unorm
          float cam_x = event.button.x / screen_width;
          float cam_y = event.button.y / screen_height;
          // y from sdl is pos-down, we want pos-up
          cam_y = 1.0 - cam_y;

          // apply offset
          cam_x -= offset[0];
          cam_y -= offset[1];

          // to snorm
          cam_x = 2.0 * cam_x - 1.0;
          cam_y = 2.0 * cam_y - 1.0;

          // scale
          cam_x *= zoom[0];
          cam_y *= zoom[1];

          // back to unorm
          cam_x += zoom[0];
          cam_y += zoom[1];

          // convert screen coord to grid
          int x = cam_x * size[0];
          int y = cam_y * size[1];
          // y is upside down, flip
          // y = size[1] - y - 1;
          handle_grid_click(x, y);
        }
      }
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
  imgui_app_state();

  if (current_app_state == APP_STATE_VIEW_GRID) {
    if (update_grid_required) {
      app_update_grid();
    }
    if (camera_updated) {
      gdraw->changeCamera(zoom, offset);
      flow_drawer->updateCamera(zoom, offset);
    }
  }
  glViewport(0, 0, screen_width, screen_height);
  ImGui::Render();
  glClearColor(1.0, 0.0, 0.0, 1.0);
  glClear(GL_COLOR_BUFFER_BIT);
  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
  if (current_app_state == APP_STATE_VIEW_GRID) {
    if (grid_texture != 0) {
      gdraw->changeColors(0.0, 0.0, 0.0, 1.0, 0.8, 0.8, 0.8, 1.0);
      gdraw->draw(grid_texture->texture);
    }
    if (show_dist_field && dist_grid_texture != 0) {
      gdraw->changeColors(1.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, 0.0);
      gdraw->draw(dist_grid_texture->texture);
    }
    if (show_flow_field && flow_drawer->width != 0) {
      flow_drawer->draw();
    }
  }
  ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
  SDL_GL_SwapWindow(window);
}
