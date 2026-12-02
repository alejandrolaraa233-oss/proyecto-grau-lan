#include "hook_gles.h"

#include <android/log.h>
#include <dlfcn.h>

#include <GLES2/gl2ext.h>

#include "dobby.h"
#include "render_cube.hpp"

#define LOG_TAG "GrauLAN-Hook"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)

static glDrawElements_t orig_glDrawElements = nullptr;
static bool hooked = false;

static void hooked_glDrawElements(GLenum mode, GLsizei count, GLenum type, const void* indices) {
    orig_glDrawElements(mode, count, type, indices);
    drawRemoteCubes(orig_glDrawElements);
}

void installGlDrawElementsHook() {
    if (hooked) return;

    void* addr = DobbySymbolResolver("libGLESv2.so", "glDrawElements");
    if (!addr) addr = DobbySymbolResolver("libGLESv3.so", "glDrawElements");
    if (!addr) addr = dlsym(RTLD_DEFAULT, "glDrawElements");
    if (!addr) addr = (void*)&glDrawElements;

    int ret = DobbyHook(addr, (void*)&hooked_glDrawElements, (void**)&orig_glDrawElements);
    hooked = (ret == 0);
    LOGI("glDrawElements hook=%d addr=%p", hooked, addr);
}
