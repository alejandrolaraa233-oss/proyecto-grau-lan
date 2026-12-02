#include "hook_gles.h"

#include <android/log.h>
#include <dlfcn.h>

#include <GLES2/gl2ext.h>

#include "render_cube.hpp"

#define LOG_TAG "GrauLAN-Hook"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)

static glDrawElements_t orig_glDrawElements = nullptr;
static bool hooked = false;

static void* resolveOriginalGlDrawElements() {
    void* addr = nullptr;

    void* handle = dlopen("libGLESv2.so", RTLD_NOW);
    if (handle) addr = dlsym(handle, "glDrawElements");

    if (!addr) {
        handle = dlopen("libGLESv3.so", RTLD_NOW);
        if (handle) addr = dlsym(handle, "glDrawElements");
    }
    if (!addr) addr = dlsym(RTLD_DEFAULT, "glDrawElements");

    // Evitar autollamada si el linker resuelve nuestra propia interposición.
    if (addr == (void*)&glDrawElements) addr = nullptr;
    return addr;
}

// Interposición no-root: si el linker resuelve esta función antes que libGLESv2,
// ejecuta el render original y dibuja cubos remotos.
extern "C" void glDrawElements(GLenum mode, GLsizei count, GLenum type, const void* indices) {
    if (!orig_glDrawElements) orig_glDrawElements = (glDrawElements_t)resolveOriginalGlDrawElements();

    if (orig_glDrawElements) orig_glDrawElements(mode, count, type, indices);
    if (orig_glDrawElements) drawRemoteCubes(orig_glDrawElements);
}

void installGlDrawElementsHook() {
    if (hooked) return;

    orig_glDrawElements = (glDrawElements_t)resolveOriginalGlDrawElements();
    hooked = true;
    LOGI("glDrawElements interposition ready orig=%p", (void*)orig_glDrawElements);
}
