#ifndef GRID_DRAWER_H
#define GRID_DRAWER_H

struct GridDrawer final {
  unsigned int prog, vbo, vao;
  float alive_color[4], dead_color[4];

  GridDrawer();
  ~GridDrawer();
  void draw(unsigned int grid_texture) const;
};

#endif
