#ifndef FLOW_DRAWER_H
#define FLOW_DRAWER_H

struct FlowDrawer final {
  unsigned int prog, vbo, vao, flow_tex, width, height;

  FlowDrawer();
  ~FlowDrawer();
  void updateFlowTexture(unsigned char *flow_buffer, unsigned int width,
                         unsigned int height);
  void draw() const;
};

#endif
