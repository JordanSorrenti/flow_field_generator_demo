#include "dist_field.hpp"

#define MAX_GRID_DIM 4096
#define GRID_DIST_NULL ((unsigned int)~(unsigned int)0)
#define GRID_DIST_UNVISITED (((unsigned int)~(unsigned int)0) - 1)

#ifndef IDX_FUNCS
#define IDX_FUNCS
// functions return idx if the same (should not affect output if ignored
static unsigned int _idx_above(unsigned int width, unsigned int height,
                               unsigned int idx) {
  if ((idx / width) != (height - 1)) {
    return idx + height;
  } else {
    return idx;
  }
}
static unsigned int _idx_below(unsigned int width, unsigned int height,
                               unsigned int idx) {
  if ((idx / width) != 0) {
    return idx - width;
  } else {
    return idx;
  }
}
static unsigned int _idx_left(unsigned int width, unsigned int height,
                              unsigned int idx) {
  if ((idx % width) != 0) {
    return idx - 1;
  } else {
    return idx;
  }
}
static unsigned int _idx_right(unsigned int width, unsigned int height,
                               unsigned int idx) {
  if ((idx % width) != (width - 1)) {
    return idx + 1;
  } else {
    return idx;
  }
}
#endif

void generateDistField(const unsigned char *buffer, unsigned int width,
                       unsigned int height, unsigned int goal_x,
                       unsigned int goal_y, unsigned int *out_buffer) {
  // worst case scenario for frontier size in bfs would be diamond, which is
  // dimension * 2
  const unsigned int idx_queue_size = MAX_GRID_DIM * 2;
  unsigned int idx_queue[idx_queue_size];
  unsigned int coord_front_idx = 0;
  unsigned int coord_back_idx = 0;

  unsigned int goal_idx = goal_y * width + goal_x;
  idx_queue[coord_back_idx++] = goal_idx;

  for (unsigned int i = 0; i < width * height; i++) {
    if (buffer[i] == 255)
      out_buffer[i] = GRID_DIST_NULL;
    else
      out_buffer[i] = GRID_DIST_UNVISITED;
  }
  out_buffer[goal_idx] = 0;

  for (; coord_front_idx != coord_back_idx;
       coord_front_idx = (coord_front_idx + 1) % idx_queue_size) {
    unsigned int curr_idx = idx_queue[coord_front_idx];
    unsigned int curr_val = out_buffer[curr_idx];
    unsigned int next_val = curr_val + 1;
    unsigned int neighbor_idxs[4] = {
        _idx_left(width, height, curr_idx),
        _idx_right(width, height, curr_idx),
        _idx_above(width, height, curr_idx),
        _idx_below(width, height, curr_idx),
    };

    for (int i = 0; i < 4; i++) {
      unsigned int neighbor_idx = neighbor_idxs[i];
      unsigned int neighbor_val = out_buffer[neighbor_idx];
      if (neighbor_val != GRID_DIST_NULL && neighbor_val > next_val) {
        out_buffer[neighbor_idx] = next_val;
        idx_queue[coord_back_idx] = neighbor_idx;
        coord_back_idx = (coord_back_idx + 1) % idx_queue_size;
      }
    }
  }
}

void distFieldToByteGrid(const unsigned int *dist_field, int width, int height,
                         unsigned char *out_byte_grid, unsigned int max_dist) {
  unsigned int idx_count = width * height;
  for (unsigned int i = 0; i < idx_count; i++) {
    unsigned int raw_dist = dist_field[i];
    float dist;
    if (raw_dist > max_dist)
      dist = max_dist;
    else
      dist = raw_dist;
    dist /= max_dist;
    dist *= 255;
    unsigned char texel_val = dist;
    // flip distance so 0 is max dist
    texel_val = ~(unsigned char)texel_val;
    out_byte_grid[i] = texel_val;
  }
}
