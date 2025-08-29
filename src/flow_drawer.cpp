#include "flow_drawer.hpp"
#include <glad/glad.h>
#include <stdlib.h>

// unsigned int prog, vbo, vao, flow_tex, width, height;

static void setup_flow_gl(unsigned int &prog, unsigned int &vbo,
                          unsigned int &vao) {

  const char *vert_str = ""
#ifdef __EMSCRIPTEN__
                         "#version 300 es\n"
#else
                         "#version 330 core\n"
#endif

                         "in vec2 vert_pos;\n"
                         //"out vec2 uv;\n"
                         "void main(){\n"
                         //"\tuv = vert_uv;\n"
                         /*
 "\tgl_Position = vec4((vert_uv * "
 "vec2(2.0,2.0))-vec2(1.0,1.0), 0.0, 1.0);\n"
                         */
                         "\tgl_Position = vec4(vert_pos, 0.0, 1.0);\n"
                         "}\n";

  const char *frag_str =
      ""
#ifdef __EMSCRIPTEN__
      "#version 300 es\n"
      "precision highp float;\n"
#else
      "#version 330 core\n"
#endif
      //"in vec2 uv;\n"
      "out vec4 frag_color;\n"
      //"uniform sampler2D grid_tex;\n"
      //"uniform vec4 alive_color;\n"
      //"uniform vec4 dead_color;\n"
      "void main(){\n"
      //"\tfloat aliveness = texture(grid_tex, uv).r;\n"
      //"\tfrag_color = mix(dead_color, alive_color, aliveness);\n"
      "\tfrag_color = vec4(1.0, 1.0, 1.0, 1.0);\n"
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
    // glUniform1i(glGetUniformLocation(prog, "grid_tex"), 0);
  }

  glGenVertexArrays(1, &vao);
  glBindVertexArray(vao);

  {
    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    int uv_idx = glGetAttribLocation(prog, "vert_pos");
    glEnableVertexAttribArray(uv_idx);
    glVertexAttribPointer(uv_idx, 2, GL_FLOAT, GL_FALSE, sizeof(float) * 2,
                          NULL);
    float mesh[][2] = {
        {-0.375, -0.75}, {0.375, -0.75},  {0.375, 0},
        {0.375, 0},      {-0.375, -0.75}, {-0.375, 0},
        {-0.75, 0},      {0.75, 0},       {0, 0.75},
    };
    glBufferData(GL_ARRAY_BUFFER, sizeof(mesh), mesh, GL_STATIC_DRAW);
  }
}

FlowDrawer::FlowDrawer() { setup_flow_gl(prog, vbo, vao); }

FlowDrawer::~FlowDrawer() {}
void FlowDrawer::updateFlowTexture(unsigned char *flow_buffer,
                                   unsigned int width, unsigned int height) {}
void FlowDrawer::draw() const {
  glUseProgram(prog);
  glBindVertexArray(vao);
  glDrawArrays(GL_TRIANGLES, 0, 9);
}
