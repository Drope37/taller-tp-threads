#ifndef CLIENT_PROTOCOL_H_
#define CLIENT_PROTOCOL_H_

#include <cstdint>
#include <string>

#include "../common_src/common_socket.h"

struct GameEvent {
    enum Type { DEFEATED, SPAWNED } type;
    std::string player_name;  // solo para DEFEATED
    uint8_t npc_code;
};

class ClientProtocol {
private:
    Socket& skt;

public:
    explicit ClientProtocol(Socket& skt);

    void send_registration(const std::string& name);
    void send_defeat(uint8_t npc_code);
    GameEvent recv_event();
};

#endif  // CLIENT_PROTOCOL_H_
