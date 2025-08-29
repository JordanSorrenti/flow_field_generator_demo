#ifndef FLOW_FIELD_H
#define FLOW_FIELD_H

void generateFlowField(const unsigned int *dist_buffer, unsigned int width,
                       unsigned int height, unsigned char *out_buffer);

void debugPrintFlowField(unsigned char *flow_buffer, unsigned int width,
                         unsigned int height);
#endif
