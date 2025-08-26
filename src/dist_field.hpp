#ifndef DIST_FIELD_H
#define DIST_FIELD_H

void generateDistField(const unsigned char *buffer, unsigned int width,
                       unsigned int height, unsigned int goal_x,
                       unsigned int goal_y, unsigned int *out_buffer);

void distFieldToByteGrid(const unsigned int *dist_field, int width, int height,
                         unsigned char *out_byte_grid,
                         unsigned int max_dist = 255);
#endif
