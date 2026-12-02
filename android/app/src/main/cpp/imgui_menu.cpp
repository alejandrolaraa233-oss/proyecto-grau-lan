// Menú ImGui simple: campo IP + botón Conectar.
// Enlazar con backend Android/GLES2 (imgui_impl_opengl3 + imgui_impl_android)
// y llamar grauImGuiMenu() desde el render loop con contexto GL actual.

#include "imgui.h"

namespace {

char g_serverIp[64] = "192.168.1.50";

} // namespace

void grauImGuiMenu() {
    if (!ImGui::Begin("Grau LAN", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::End();
        return;
    }

    ImGui::InputText("IP servidor", g_serverIp, sizeof(g_serverIp));
    if (ImGui::Button("Conectar")) {
        // grauSetServerIp(g_serverIp); grauConnect();
    }

    ImGui::End();
}
