#ifndef GRID_TEX_H
#define GRID_TEX_H

// Texels can be null, but not automatically cleared
unsigned int newGridTexture(int width, int height, unsigned char *texels);

// Requires framebuffer to attach texture to, framebuffer=0 will automatically
// create and destroy it
void clearGridTexture(unsigned int tex, unsigned int framebuffer = 0);

void setGridTexel(unsigned int tex, int x, int y, unsigned char texel_data);

void setGridTexelAll(unsigned int tex, int width, int height,
                     unsigned char *texels_data);

#endif
