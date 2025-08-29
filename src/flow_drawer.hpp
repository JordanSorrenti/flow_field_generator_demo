#ifndef FLOW_DRAWER_H
#define FLOW_DRAWER_H

struct FlowDrawer final {
  unsigned int prog, vbo, vao, flow_tex, width, height;
  float zoom[2], offset[2];

  FlowDrawer();
  ~FlowDrawer();
  void updateFlowTexture(unsigned char *flow_buffer, unsigned int width,
                         unsigned int height);
  void updateCamera(float zoom[2], float offset[2]);
  void draw() const;
};

#endif
