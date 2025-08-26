#ifndef GRID_TEX_H
#define GRID_TEX_H
#include <stdlib.h>

struct GridTexture final {
  unsigned int texture;
  int width, height;

  // Texels can be null, but not automatically cleared
  GridTexture(int width, int height, unsigned char *texels = NULL);
  ~GridTexture();

  void clear(float clear_r = 0.0, float clear_g = 0.0, float clear_b = 0.0,
             float clear_a = 0.0);

  unsigned char getTexel(int x, int y) const;
  void setTexel(int x, int y, unsigned char texel_data);

  void getTexelsToBuffer(unsigned char *out_texels) const;
  void setTexelAll(unsigned char *texels_data);
};

#endif
