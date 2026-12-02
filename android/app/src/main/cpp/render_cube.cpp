#include "render_cube.hpp"

#include <GLES2/gl2.h>
#include <cstring>

#include "grau_lan.h"

namespace {

const char* kVertexShader = R"(#version 100
attribute vec3 aPos;
uniform mat4 uMvp;
void main() {
    gl_Position = uMvp * vec4(aPos, 1.0);
}
)";

const char* kFragmentShader = R"(#version 100
precision mediump float;
uniform vec3 uColor;
void main() {
    gl_FragColor = vec4(uColor, 1.0);
}
)";

GLuint compileShader(GLenum type, const char* src) {
    GLuint s = glCreateShader(type);
    glShaderSource(s, 1, &src, nullptr);
    glCompileShader(s);
    return s;
}

void initRenderer(GLuint& prog, GLuint& vbo, GLuint& ibo) {
    static bool inited = false;
    if (inited) return;
    inited = true;

    GLuint vs = compileShader(GL_VERTEX_SHADER, kVertexShader);
    GLuint fs = compileShader(GL_FRAGMENT_SHADER, kFragmentShader);
    prog = glCreateProgram();
    glAttachShader(prog, vs);
    glAttachShader(prog, fs);
    glLinkProgram(prog);
    glDeleteShader(vs);
    glDeleteShader(fs);

    const float c = 0.5f;
    const float verts[] = {
        -c,-c,-c,  c,-c,-c,  c, c,-c, -c, c,-c,
        -c,-c, c,  c,-c, c,  c, c, c, -c, c, c
    };
    const unsigned short idx[] = {
        0,1,2, 0,2,3, 4,6,5, 4,7,6, 0,4,1, 1,4,5,
        2,6,3, 3,6,7, 0,3,4, 3,7,4, 1,5,2, 2,5,6
    };

    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(verts), verts, GL_STATIC_DRAW);

    glGenBuffers(1, &ibo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ibo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(idx), idx, GL_STATIC_DRAW);
}

void drawCube(glDrawElements_t orig, GLuint prog, GLuint vbo, GLuint ibo,
              const PlayerPacket& p, const float color[3]) {
    glUseProgram(prog);
    GLint aPos = glGetAttribLocation(prog, "aPos");
    GLint uMvp = glGetUniformLocation(prog, "uMvp");
    GLint uColor = glGetUniformLocation(prog, "uColor");

    float mvp[16] = {
        1.f,0.f,0.f,0.f,
        0.f,1.f,0.f,0.f,
        0.f,0.f,1.f,0.f,
        p.x,p.y,p.z,1.f
    };

    glUniformMatrix4fv(uMvp, 1, GL_FALSE, mvp);
    glUniform3fv(uColor, 1, color);

    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ibo);
    glEnableVertexAttribArray(aPos);
    glVertexAttribPointer(aPos, 3, GL_FLOAT, GL_FALSE, 0, nullptr);
    orig(GL_TRIANGLES, 36, GL_UNSIGNED_SHORT, nullptr); // llama original, no re-hook
    glDisableVertexAttribArray(aPos);
}

} // namespace

void drawRemoteCubes(glDrawElements_t orig) {
    static GLuint prog = 0, vbo = 0, ibo = 0;
    initRenderer(prog, vbo, ibo);

    GLboolean depth = glIsEnabled(GL_DEPTH_TEST);
    glEnable(GL_DEPTH_TEST);

    const float color[3] = {1.f, 0.2f, 0.1f};
    auto players = grauGetRemotePlayers();
    for (const auto& p : players) drawCube(orig, prog, vbo, ibo, p, color);

    if (!depth) glDisable(GL_DEPTH_TEST);
}
