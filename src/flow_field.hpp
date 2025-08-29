#ifndef FLOW_FIELD_H
#define FLOW_FIELD_H

#define GRID_DIST_NULL ((unsigned int)~(unsigned int)0)
#define GRID_DIST_UNVISITED (((unsigned int)~(unsigned int)0) - 1)
static const unsigned char DIR_INVALID = 1 << 7; // leftmost bit set
static const unsigned char DIR_VALUES[4] = {
    (3 << 5) - 0, // left
    (1 << 5) - 0, // right
    0,            // above
    (2 << 5) - 0, // below
};

void generateFlowField(const unsigned int *dist_buffer, unsigned int width,
                       unsigned int height, unsigned char *out_buffer);

void debugPrintFlowField(unsigned char *flow_buffer, unsigned int width,
                         unsigned int height);
#endif
