#ifndef GRID_BUFFER_H
#define GRID_BUFFER_H

struct GridBuffer final {
  unsigned char *buffer;
  int width, height;

  GridBuffer(int width, int height, unsigned char initial_value = 0);
  ~GridBuffer();

  int getIdxForCoord(int x, int y) const;
  unsigned char getValue(int x, int y) const;
  void setValue(int x, int y, unsigned char value);
  void clear(unsigned char clear_value = 0);
  void clearRect(int offset_x, int offset_y, int width, int height,
                 unsigned char clear_value = 0);
  void copyToBuffer(unsigned char *out_buffer) const;
};

#endif
