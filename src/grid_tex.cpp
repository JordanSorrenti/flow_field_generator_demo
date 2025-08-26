#include "grid_tex.hpp"
#include <glad/glad.h>

unsigned int newGridTexture(int width, int height, unsigned char *texels) {
  unsigned int tex;
  glGenTextures(1, &tex);
  glBindTexture(GL_TEXTURE_2D, tex);
  glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_R8, width, height, 0, GL_RED,
               GL_UNSIGNED_BYTE, texels);
  glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
  return tex;
}

void clearGridTexture(unsigned int tex, unsigned int framebuffer) {
  unsigned int tex_framebuffer;
  if (framebuffer == 0)
    glGenFramebuffers(1, &tex_framebuffer);
  else
    tex_framebuffer = framebuffer;

  glBindFramebuffer(GL_FRAMEBUFFER, tex_framebuffer);
  glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D,
                         tex, 0);
  glClearColor(0.0, 0.0, 0.0, 1.0);
  glClear(GL_COLOR_BUFFER_BIT);
  glBindFramebuffer(GL_FRAMEBUFFER, 0);

  if (framebuffer == 0)
    glDeleteFramebuffers(1, &tex_framebuffer);
}

void setGridTexel(unsigned int tex, int x, int y, unsigned char texel_data) {
  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, tex);
  glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
  glTexSubImage2D(GL_TEXTURE_2D, 0, x, y, 1, 1, GL_RED, GL_UNSIGNED_BYTE,
                  &texel_data);
  glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
}

void setGridTexelAll(unsigned int tex, int width, int height,
                     unsigned char *texels_data) {
  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, tex);
  glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
  glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, width, height, GL_RED,
                  GL_UNSIGNED_BYTE, texels_data);
  glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
}
