#include "grid_drawer.hpp"
#include <glad/glad.h>
#include <stdlib.h>

static void setup_grid_gl(unsigned int &prog, unsigned int &vbo,
                          unsigned int &vao) {

  const char *vert_str = ""
#ifdef __EMSCRIPTEN__
                         "#version 300 es\n"
#else
                         "#version 330 core\n"
#endif

                         "in vec2 vert_uv;\n"
                         "out vec2 uv;\n"
                         "uniform vec2 zoom;\n"
                         "uniform vec2 offset;\n"
                         "void main(){\n"
                         "\tuv = vert_uv;\n"
                         "\tvec2 pos = vert_uv - offset;\n"
                         "\tvec2 snorm_pos = pos * vec2(2.0) - vec2(1.0);\n"
                         "\tvec2 zoomed_snorm_pos = snorm_pos * zoom;\n"
                         "\tgl_Position = vec4(zoomed_snorm_pos, 0.0, 1.0);\n"
                         "}\n";

  const char *frag_str =
      ""
#ifdef __EMSCRIPTEN__
      "#version 300 es\n"
      "precision highp float;\n"
#else
      "#version 330 core\n"
#endif
      "in vec2 uv;\n"
      "out vec4 frag_color;\n"
      "uniform sampler2D grid_tex;\n"
      "uniform vec4 alive_color;\n"
      "uniform vec4 dead_color;\n"
      "void main(){\n"
      "\tfloat aliveness = texture(grid_tex, uv).r;\n"
      "\tfrag_color = mix(dead_color, alive_color, aliveness);\n"
      "}\n";

  {
    unsigned int vshad = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vshad, 1, &vert_str, NULL);
    glCompileShader(vshad);

    unsigned int fshad = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fshad, 1, &frag_str, NULL);
    glCompileShader(fshad);

    prog = glCreateProgram();
    glAttachShader(prog, vshad);
    glAttachShader(prog, fshad);
    glLinkProgram(prog);
    glUseProgram(prog);
    glDeleteShader(vshad);
    glDeleteShader(fshad);
    glUniform1i(glGetUniformLocation(prog, "grid_tex"), 0);
  }

  glGenVertexArrays(1, &vao);
  glBindVertexArray(vao);

  {
    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    int uv_idx = glGetAttribLocation(prog, "vert_uv");
    glEnableVertexAttribArray(uv_idx);
    glVertexAttribPointer(uv_idx, 2, GL_FLOAT, GL_FALSE, sizeof(float) * 2,
                          NULL);
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 6 * 2,
                 (float[6][2]){{0, 0}, {1, 0}, {0, 1}, {0, 1}, {1, 0}, {1, 1}},
                 GL_STATIC_DRAW);
  }
}

GridDrawer::GridDrawer() {
  setup_grid_gl(prog, vbo, vao);
  glUseProgram(prog);
  alive_color[0] = 1.0;
  alive_color[1] = 1.0;
  alive_color[2] = 1.0;
  alive_color[3] = 1.0;
  glUniform4f(glGetUniformLocation(prog, "alive_color"), alive_color[0],
              alive_color[1], alive_color[2], alive_color[3]);
  dead_color[0] = 0.0;
  dead_color[1] = 0.0;
  dead_color[2] = 0.0;
  dead_color[3] = 1.0;
  glUniform4f(glGetUniformLocation(prog, "dead_color"), dead_color[0],
              dead_color[1], dead_color[2], dead_color[3]);
  zoom[0] = 1.0;
  zoom[1] = 1.0;
  offset[0] = 0.0;
  offset[1] = 0.0;
  glUniform2f(glGetUniformLocation(prog, "zoom"), zoom[0], zoom[1]);
  glUniform2f(glGetUniformLocation(prog, "offset"), offset[0], offset[1]);
}

GridDrawer::~GridDrawer() {
  glDeleteProgram(prog);
  glDeleteVertexArrays(1, &vao);
  glDeleteBuffers(1, &vbo);
}

void GridDrawer::changeCamera(float zoom[2], float offset[2]) {
  glUseProgram(prog);
  glUniform2f(glGetUniformLocation(prog, "zoom"), zoom[0], zoom[1]);
  glUniform2f(glGetUniformLocation(prog, "offset"), offset[0], offset[1]);
  this->zoom[0] = zoom[0];
  this->zoom[1] = zoom[1];
  this->offset[0] = offset[0];
  this->offset[1] = offset[1];
}
void GridDrawer::changeColors(float alive_r, float alive_g, float alive_b,
                              float alive_a, float dead_r, float dead_g,
                              float dead_b, float dead_a) {
  // wrapped in check because changing gl state is costly
  if (alive_r != alive_color[0] || alive_g != alive_color[1] ||
      alive_b != alive_color[2] || alive_a != alive_color[3] ||
      dead_r != dead_color[0] || dead_g != dead_color[1] ||
      dead_b != dead_color[2] || dead_a != dead_color[3]) {
    glUseProgram(prog);
    alive_color[0] = alive_r;
    alive_color[1] = alive_g;
    alive_color[2] = alive_b;
    alive_color[3] = alive_a;
    glUniform4f(glGetUniformLocation(prog, "alive_color"), alive_color[0],
                alive_color[1], alive_color[2], alive_color[3]);
    dead_color[0] = dead_r;
    dead_color[1] = dead_g;
    dead_color[2] = dead_b;
    dead_color[3] = dead_a;
    glUniform4f(glGetUniformLocation(prog, "dead_color"), dead_color[0],
                dead_color[1], dead_color[2], dead_color[3]);
  }
}

void GridDrawer::draw(unsigned int grid_texture) const {
  glUseProgram(prog);
  glBindVertexArray(vao);
  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, grid_texture);
  glDrawArrays(GL_TRIANGLES, 0, 6);
}
