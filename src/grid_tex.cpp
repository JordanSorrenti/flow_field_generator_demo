#include "grid_tex.hpp"
#include <glad/glad.h>

GridTexture::GridTexture(int width, int height, unsigned char *texels) {
  glGenTextures(1, &texture);
  glBindTexture(GL_TEXTURE_2D, texture);
  glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_R8, width, height, 0, GL_RED,
               GL_UNSIGNED_BYTE, texels);
  glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
  this->width = width;
  this->height = height;
}

GridTexture::~GridTexture() { glDeleteTextures(1, &texture); }

void GridTexture::clear(float clear_r, float clear_g, float clear_b,
                        float clear_a) {
  unsigned int tex_framebuffer;
  glGenFramebuffers(1, &tex_framebuffer);

  glBindFramebuffer(GL_FRAMEBUFFER, tex_framebuffer);
  glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D,
                         texture, 0);
  glClearColor(clear_r, clear_g, clear_b, clear_a);
  glClear(GL_COLOR_BUFFER_BIT);
  glBindFramebuffer(GL_FRAMEBUFFER, 0);

  glDeleteFramebuffers(1, &tex_framebuffer);
}

unsigned char GridTexture::getTexel(int x, int y) const {
  unsigned int tex_framebuffer;
  unsigned char texel;
  glGenFramebuffers(1, &tex_framebuffer);

  glBindFramebuffer(GL_FRAMEBUFFER, tex_framebuffer);
  glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D,
                         texture, 0);

  glReadBuffer(GL_COLOR_ATTACHMENT0);
  glReadPixels(x, y, 1, 1, GL_RED, GL_UNSIGNED_BYTE, (void *)&texel);

  glReadBuffer(GL_BACK);
  glBindFramebuffer(GL_FRAMEBUFFER, 0);
  glDeleteFramebuffers(1, &tex_framebuffer);
  return texel;
}
void GridTexture::setTexel(int x, int y, unsigned char texel_data) {
  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, texture);
  glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
  glTexSubImage2D(GL_TEXTURE_2D, 0, x, y, 1, 1, GL_RED, GL_UNSIGNED_BYTE,
                  &texel_data);
  glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
}

void GridTexture::getTexelsToBuffer(unsigned char *out_texels) const {
  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, texture);
  glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
  glGetTexImage(GL_TEXTURE_2D, 0, GL_RED, GL_UNSIGNED_BYTE, (void *)out_texels);
  glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
}
void GridTexture::setTexelAll(unsigned char *texels_data) {
  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, texture);
  glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
  glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, width, height, GL_RED,
                  GL_UNSIGNED_BYTE, texels_data);
  glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
}
