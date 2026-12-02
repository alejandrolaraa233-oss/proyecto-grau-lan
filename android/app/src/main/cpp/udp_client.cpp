#include "udp_client.hpp"

#include <android/log.h>
#include <arpa/inet.h>
#include <chrono>
#include <cstring>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#define LOG_TAG "GrauLAN-UDP"
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

UdpClient::~UdpClient() { stop(); }

void UdpClient::setLocalState(const PlayerPacket& p) {
    std::lock_guard<std::mutex> lock(mutex_);
    local_ = p;
    local_.id = playerId_;
}

bool UdpClient::start(uint32_t playerId, uint16_t port) {
    stop();

    playerId_ = playerId;
    port_ = port;

    sock_ = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock_ < 0) { LOGE("socket failed"); return false; }

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port_);
    addr.sin_addr.s_addr = inet_addr(serverIp_.c_str());

    running_ = true;

    if (::connect(sock_, (sockaddr*)&addr, sizeof(addr)) < 0) {
        LOGE("udp connect failed; using sendto");
    }

    sendThread_ = std::thread(&UdpClient::sendLoop, this);
    recvThread_ = std::thread(&UdpClient::recvLoop, this);
    return true;
}

void UdpClient::stop() {
    running_ = false;
    if (sock_ >= 0) { ::shutdown(sock_, SHUT_RDWR); ::close(sock_); sock_ = -1; }
    if (sendThread_.joinable()) sendThread_.join();
    if (recvThread_.joinable()) recvThread_.join();

    std::lock_guard<std::mutex> lock(mutex_);
    remote_.clear();
}

void UdpClient::sendLoop() {
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port_);
    addr.sin_addr.s_addr = inet_addr(serverIp_.c_str());

    while (running_) {
        PlayerPacket p;
        {
            std::lock_guard<std::mutex> lock(mutex_);
            p = local_;
            p.id = playerId_;
        }

        ::sendto(sock_, &p, sizeof(PlayerPacket), 0, (sockaddr*)&addr, sizeof(addr));
        std::this_thread::sleep_for(std::chrono::milliseconds(kSendIntervalMs));
    }
}

void UdpClient::recvLoop() {
    char buf[64];
    while (running_) {
        ssize_t n = ::recv(sock_, buf, sizeof(buf), 0);
        if (n <= 0) continue;
        if ((size_t)n < sizeof(PlayerPacket)) continue;

        PlayerPacket p;
        std::memcpy(&p, buf, sizeof(PlayerPacket));
        if (p.id == playerId_) continue;

        std::lock_guard<std::mutex> lock(mutex_);
        remote_[p.id] = p;
    }
}

std::vector<PlayerPacket> UdpClient::getRemotePlayers() const {
    std::lock_guard<std::mutex> lock(mutex_);
    std::vector<PlayerPacket> out;
    out.reserve(remote_.size());
    for (const auto& kv : remote_) out.push_back(kv.second);
    return out;
}
