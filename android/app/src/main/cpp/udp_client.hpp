#pragma once

#include "grau_lan.h"

#include <atomic>
#include <mutex>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>

class UdpClient {
public:
    UdpClient() = default;
    ~UdpClient();

    void setServerIp(const std::string& ip) { serverIp_ = ip; }
    void setLocalState(const PlayerPacket& p);
    bool start(uint32_t playerId, uint16_t port);
    void stop();

    std::vector<PlayerPacket> getRemotePlayers() const;

private:
    void sendLoop();
    void recvLoop();

    int sock_ = -1;
    uint16_t port_ = kServerPort;
    uint32_t playerId_ = 0;
    std::string serverIp_ = "127.0.0.1";

    std::atomic<bool> running_{false};
    std::thread sendThread_;
    std::thread recvThread_;

    mutable std::mutex mutex_;
    PlayerPacket local_{0, 0.f, 0.f, 0.f, 0.f};
    std::unordered_map<uint32_t, PlayerPacket> remote_;
};
