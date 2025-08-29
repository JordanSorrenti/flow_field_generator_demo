#include "flow_field.hpp"
#include <cstdio>

#define GRID_DIST_NULL ((unsigned int)~(unsigned int)0)
#define GRID_DIST_UNVISITED (((unsigned int)~(unsigned int)0) - 1)
const unsigned char DIR_INVALID = 1 << 7; // leftmost bit set
const unsigned char DIR_VALUES[4] = {
    3 << 5, // left
    1 << 5, // right
    0,      // above
    2 << 5, // below
};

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

void generateFlowField(const unsigned int *dist_buffer, unsigned int width,
                       unsigned int height, unsigned char *out_buffer) {
  unsigned int idx_count = width * height;
  for (unsigned int idx = 0; idx < idx_count; idx++) {
    unsigned int dist = dist_buffer[idx];
    // early check that tile is valid (not null or no path)
    if (dist == GRID_DIST_NULL || dist == GRID_DIST_UNVISITED) {
      out_buffer[idx] = DIR_INVALID;
      continue;
    }
    unsigned char direction = DIR_INVALID;
    unsigned int neighbor_idxs[4] = {
        _idx_left(width, height, idx),
        _idx_right(width, height, idx),
        _idx_above(width, height, idx),
        _idx_below(width, height, idx),
    };
    for (int neighbor_dir = 0; neighbor_dir < 4; neighbor_dir++) {
      unsigned int neighbor_idx = neighbor_idxs[neighbor_dir];
      unsigned int neighbor_dist = dist_buffer[neighbor_idx];
      if (neighbor_dist < dist) {
        direction = DIR_VALUES[neighbor_dist];
        break; // might be faster to not break?
      }
    }
    out_buffer[idx] = direction;
  }
}

void debugPrintFlowField(unsigned char *flow_buffer, unsigned int width,
                         unsigned int height) {
  for (int row = height - 1; row >= 0; row--) {
    unsigned int row_start = row * width;
    unsigned int row_end = row_start + width;
    for (unsigned int idx = row_start; idx < row_end; idx++) {
      unsigned char flow_direction = flow_buffer[idx];
      // would've used switch case but won't work with constant array
      if (flow_direction == DIR_VALUES[0])
        printf("L");
      else if (flow_direction == DIR_VALUES[1])
        printf("R");
      else if (flow_direction == DIR_VALUES[2])
        printf("U");
      else if (flow_direction == DIR_VALUES[3])
        printf("D");
      else if (flow_direction == DIR_INVALID)
        printf("#");
      else
        printf("?");
    }
    printf("\n");
  }
}
