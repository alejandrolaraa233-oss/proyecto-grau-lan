#pragma once

#include <GLES2/gl2.h>

using glDrawElements_t = void (*)(GLenum, GLsizei, GLenum, const void*);

void installGlDrawElementsHook();
void drawRemoteCubes(glDrawElements_t orig);
