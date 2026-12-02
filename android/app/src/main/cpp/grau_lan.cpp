#include "grau_lan.h"

#include <android/log.h>

#include "udp_client.hpp"
#include "hook_gles.h"

#define LOG_TAG "GrauLAN"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)

static UdpClient g_udp;
static uint32_t g_playerId = 0;
static PlayerPacket g_local {0, 0.f, 0.f, 0.f, 0.f};

void grauSetServerIp(const char* ip) {
    g_udp.setServerIp(ip ? ip : "127.0.0.1");
}

void grauSetPlayerId(uint32_t id) {
    g_playerId = id;
    g_local.id = id;
}

void grauConnect() {
    g_udp.start(g_playerId, kServerPort);
    installGlDrawElementsHook();
    LOGI("connected id=%u", g_playerId);
}

void grauDisconnect() {
    g_udp.stop();
}

void grauSetLocalState(float x, float y, float z, float rotation) {
    g_local.x = x;
    g_local.y = y;
    g_local.z = z;
    g_local.rotation = rotation;
    g_udp.setLocalState(g_local);
}

extern "C" {

JNIEXPORT void JNICALL Java_com_proyectograu_lan_MainActivity_nativeSetServerIp(JNIEnv* env, jobject, jstring ip) {
    const char* s = env->GetStringUTFChars(ip, nullptr);
    grauSetServerIp(s);
    env->ReleaseStringUTFChars(ip, s);
}

JNIEXPORT void JNICALL Java_com_proyectograu_lan_MainActivity_nativeSetPlayerId(JNIEnv*, jobject, jint id) {
    grauSetPlayerId((uint32_t)id);
}

JNIEXPORT void JNICALL Java_com_proyectograu_lan_MainActivity_nativeConnect(JNIEnv*, jobject) {
    grauConnect();
}

JNIEXPORT void JNICALL Java_com_proyectograu_lan_MainActivity_nativeDisconnect(JNIEnv*, jobject) {
    grauDisconnect();
}

JNIEXPORT void JNICALL Java_com_proyectograu_lan_MainActivity_nativeSetLocalState(JNIEnv*, jobject, jfloat x, jfloat y, jfloat z, jfloat rotation) {
    grauSetLocalState(x, y, z, rotation);
}

JNIEXPORT jint JNICALL JNI_OnLoad(JavaVM*, void*) {
    return JNI_VERSION_1_6;
}

} // extern "C"

std::vector<PlayerPacket> grauGetRemotePlayers() {
    return g_udp.getRemotePlayers();
}
