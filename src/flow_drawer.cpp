#include "flow_drawer.hpp"
#include <glad/glad.h>
#include <stdlib.h>

// unsigned int prog, vbo, vao, flow_tex, width, height;

static void setup_flow_gl(unsigned int &prog, unsigned int &vbo,
                          unsigned int &vao) {

  const char *vert_str =
      ""
#ifdef __EMSCRIPTEN__
      "#version 300 es\n"
#else
      "#version 330 core\n"
#endif

      "in vec2 vert_pos;\n"
      //"const float rotation = -0.25;\n"
      "uniform float scale;\n"
      "uniform sampler2D flow_tex;\n"
      "uniform int dimension;\n"
      "uniform vec2 zoom;\n"
      "uniform vec2 offset;\n"
      "vec2 rotate_vert_pos(in vec2 vert_pos, in float rotate_percent){\n"
      "\tfloat rot_rad = rotate_percent * -6.28;\n"
      "\tmat2 rot_mat;\n"
      "\trot_mat[0] = vec2(cos(rot_rad), sin(rot_rad));\n"
      "\trot_mat[1] = vec2(-sin(rot_rad), cos(rot_rad));\n"
      "\tvec2 rotated_vert_pos = rot_mat * vert_pos;\n"
      "\t return rotated_vert_pos;\n"
      "}\n"
      "\n"
      "vec2 centre_of_tile(in float scale, in ivec2 tile_pos){\n"
      // 1 / scale is width/height
      "\tfloat x = scale * float(tile_pos.x) * 2.0 - 1.0 + (1.0 * scale);\n"
      "\tfloat y = scale * float(tile_pos.y) * 2.0 - 1.0 + (1.0 * scale);\n"
      "\treturn vec2(x, y);\n"
      "}\n"
      "\n"
      "void main(){\n"
      "\tint tile_x = gl_InstanceID % dimension;\n"
      "\tint tile_y = gl_InstanceID / dimension;\n"
      "\tivec2 tile_pos = ivec2(tile_x, tile_y);\n"
      "\tfloat rotation = texelFetch(flow_tex, tile_pos, 0).r;\n"
      "\tif (rotation < 0.0){\n"
      "\t\tgl_Position = vec4(0.0);\n"
      "\t} else {\n"
      "\t\tvec2 rotated_vert_pos = rotate_vert_pos(vert_pos, rotation);\n"
      "\t\tvec2 scaled_vert_pos = rotated_vert_pos * vec2(scale);\n"
      "\t\tvec2 translated_vert_pos = scaled_vert_pos + centre_of_tile(scale, "
      "tile_pos) - (offset * 2);\n"
      "\t\tgl_Position = vec4(translated_vert_pos * zoom, 0.0, 1.0);\n"
      "\t}\n"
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
    glUniform1i(glGetUniformLocation(prog, "flow_tex"), 0);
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

FlowDrawer::FlowDrawer() {
  setup_flow_gl(prog, vbo, vao);
  glGenTextures(1, &flow_tex);
  width = 0;
  height = 0;
  zoom[0] = 1.0;
  zoom[1] = 1.0;
  glUniform2f(glGetUniformLocation(prog, "zoom"), zoom[0], zoom[1]);
  glUniform2f(glGetUniformLocation(prog, "offset"), offset[0], offset[1]);
}

FlowDrawer::~FlowDrawer() {}

void FlowDrawer::updateCamera(float zoom[2], float offset[2]) {
  glUseProgram(prog);
  glUniform2f(glGetUniformLocation(prog, "zoom"), zoom[0], zoom[1]);
  glUniform2f(glGetUniformLocation(prog, "offset"), offset[0], offset[1]);
  this->zoom[0] = zoom[0];
  this->zoom[1] = zoom[1];
  this->offset[0] = offset[0];
  this->offset[1] = offset[1];
}

void FlowDrawer::updateFlowTexture(unsigned char *flow_buffer,
                                   unsigned int width, unsigned int height) {
  // assume that invalid direction is negative, all valid values are positive
  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, flow_tex);
  glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
  // glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, width, height, GL_RED, GL_BYTE,
  //                 flow_buffer);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_R8_SNORM, width, height, 0, GL_RED, GL_BYTE,
               flow_buffer);
  glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
  this->width = width;
  this->height = height;
  glUseProgram(prog);
  glUniform1i(glGetUniformLocation(prog, "dimension"), width);
  glUniform1f(glGetUniformLocation(prog, "scale"), 1.0 / width);
}

void FlowDrawer::draw() const {
  glUseProgram(prog);
  glBindVertexArray(vao);
  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, flow_tex);
  glDrawArraysInstanced(GL_TRIANGLES, 0, 9, width * height);
}
