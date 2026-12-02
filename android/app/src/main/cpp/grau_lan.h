#pragma once

#include <jni.h>

#include <cstdint>
#include <string>
#include <vector>

#pragma pack(push, 1)
struct PlayerPacket {
    uint32_t id;      // ID_Jugador
    float x;          // X
    float y;          // Y
    float z;          // Z
    float rotation;   // Rotación
};
#pragma pack(pop)

static_assert(sizeof(PlayerPacket) == 20, "PlayerPacket debe ser 20 bytes");

constexpr uint16_t kServerPort = 7777;
constexpr int kSendIntervalMs = 50;

extern "C" {

JNIEXPORT void JNICALL Java_com_proyectograu_lan_MainActivity_nativeSetServerIp(JNIEnv*, jobject, jstring);
JNIEXPORT void JNICALL Java_com_proyectograu_lan_MainActivity_nativeSetPlayerId(JNIEnv*, jobject, jint);
JNIEXPORT void JNICALL Java_com_proyectograu_lan_MainActivity_nativeConnect(JNIEnv*, jobject);
JNIEXPORT void JNICALL Java_com_proyectograu_lan_MainActivity_nativeDisconnect(JNIEnv*, jobject);
JNIEXPORT void JNICALL Java_com_proyectograu_lan_MainActivity_nativeSetLocalState(JNIEnv*, jobject, jfloat, jfloat, jfloat, jfloat);

void grauSetServerIp(const char* ip);
void grauSetPlayerId(uint32_t id);
void grauConnect();
void grauDisconnect();
void grauSetLocalState(float x, float y, float z, float rotation);

} // extern "C"

std::vector<PlayerPacket> grauGetRemotePlayers();
