#ifndef GRID_DRAWER_H
#define GRID_DRAWER_H

struct GridDrawer final {
  unsigned int prog, vbo, vao;
  float alive_color[4], dead_color[4];
  float zoom[2], offset[2];

  GridDrawer();
  ~GridDrawer();
  void changeColors(float alive_r, float alive_g, float alive_b, float alive_a,
                    float dead_r, float dead_g, float dead_b, float dead_a);
  void changeCamera(float zoom[2], float offset[2]);
  void draw(unsigned int grid_texture) const;
};

#endif
