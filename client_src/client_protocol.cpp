#include "client_protocol.h"

#include <stdexcept>

#include <arpa/inet.h>

#include "../common_src/common_protocol_constants.h"

ClientProtocol::ClientProtocol(Socket& skt): skt(skt) {}

void ClientProtocol::send_registration(const std::string& name) {
    uint8_t type = MSG_REGISTER;
    skt.sendall(&type, 1);

    uint16_t name_len = htons(name.size());
    skt.sendall(&name_len, 2);

    skt.sendall(name.data(), name.size());
}

void ClientProtocol::send_defeat(uint8_t npc_code) {
    uint8_t type = MSG_DEFEAT;
    skt.sendall(&type, 1);
    skt.sendall(&npc_code, 1);
}

GameEvent ClientProtocol::recv_event() {
    uint8_t event_type;
    uint8_t msg_type;
    skt.recvall(&event_type, 1);
    skt.recvall(&msg_type, 1);

    if (event_type != MSG_EVENT)
        throw std::runtime_error("unexpected event type");

    GameEvent event;
    switch (msg_type) {
        case MSG_DEFEATED: {
            uint16_t name_len;
            skt.recvall(&name_len, 2);
            name_len = ntohs(name_len);

            event.player_name.resize(name_len);
            skt.recvall(&event.player_name[0], name_len);

            uint8_t npc_code;
            skt.recvall(&npc_code, 1);

            event.type = GameEvent::DEFEATED;
            event.npc_code = npc_code;
            break;
        }
        case MSG_SPAWNED: {
            uint8_t npc_code;
            skt.recvall(&npc_code, 1);

            event.type = GameEvent::SPAWNED;
            event.npc_code = npc_code;
            break;
        }
        default:
            throw std::runtime_error("unknown message type");
    }

    return event;
}
