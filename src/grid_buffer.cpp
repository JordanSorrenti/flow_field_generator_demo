#include "grid_buffer.hpp"
#include <stdlib.h>

GridBuffer::GridBuffer(int width, int height, unsigned char clear_value) {
  buffer = (unsigned char *)malloc(width * height);
  this->width = width;
  this->height = height;
  clear(clear_value);
}
GridBuffer::~GridBuffer() { free(buffer); }

int GridBuffer::getIdxForCoord(int x, int y) const { return y * width + x; }

unsigned char GridBuffer::getValue(int x, int y) const {
  return buffer[getIdxForCoord(x, y)];
}

void GridBuffer::setValue(int x, int y, unsigned char value) {
  buffer[getIdxForCoord(x, y)] = value;
}

void GridBuffer::clear(unsigned char clear_value) {
  int elem_count = width * height;
  for (int i = 0; i < elem_count; i++) {
    buffer[i] = clear_value;
  }
}

void GridBuffer::clearRect(int offset_x, int offset_y, int rect_width,
                           int rect_height, unsigned char clear_value) {
#if 1
  int idx = getIdxForCoord(offset_x, offset_y);
  int stride_after_line = width - rect_width;
  int bound_y = idx + (width * rect_height);
  for (; idx < bound_y; idx += stride_after_line) {
    int bound_x = idx + rect_width;
    for (; idx < bound_x; idx++) {
      buffer[idx] = clear_value;
    }
  }
#else
  int max_y = offset_y + height;
  for (int y = offset_y; y < max_y; y++) {
    int idx = getIdxForCoord(offset_x, y);
    int max_idx = idx + width;
    for (; idx < max_idx; idx++) {
      buffer[idx] = clear_value;
    }
  }
#endif
}

void GridBuffer::copyToBuffer(unsigned char *out_buffer) const {
  int elem_count = width * height;
  for (int i = 0; i < elem_count; i++) {
    out_buffer[i] = buffer[i];
  }
}
