#include "server_protocol.h"

#include <algorithm>
#include <stdexcept>

#include <arpa/inet.h>

#include "../common_src/common_protocol_constants.h"

std::vector<uint8_t> Protocol::build_defeat_msg(const std::string& player_name,
                                                  uint8_t npc_code) {
    std::vector<uint8_t> msg;
    msg.push_back(MSG_EVENT);
    msg.push_back(MSG_DEFEATED);
    uint16_t len = htons(static_cast<uint16_t>(player_name.size()));
    uint8_t* len_ptr = reinterpret_cast<uint8_t*>(&len);
    msg.push_back(len_ptr[0]);
    msg.push_back(len_ptr[1]);
    std::transform(player_name.begin(), player_name.end(), std::back_inserter(msg),
                   [](char c) { return static_cast<uint8_t>(c); });
    msg.push_back(npc_code);
    return msg;
}

std::vector<uint8_t> Protocol::build_spawn_msg(uint8_t npc_code) {
    return {MSG_EVENT, MSG_SPAWNED, npc_code};
}

std::string Protocol::recv_name(Socket& skt) {
    uint8_t msg_type;
    skt.recvall(&msg_type, 1);

    uint16_t name_len;
    skt.recvall(&name_len, 2);
    name_len = ntohs(name_len);

    std::string name(name_len, '\0');
    skt.recvall(&name[0], name_len);
    return name;
}

bool Protocol::try_recv_command(Socket& skt, GameCommand& cmd) {
    uint8_t msg_type;
    uint8_t npc_code;

    if (skt.recvall(&msg_type, 1) == 0 || skt.recvall(&npc_code, 1) == 0)
        return false;

    if (msg_type != MSG_DEFEAT)
        throw std::runtime_error("invalid message type from client");

    cmd.npc_code = npc_code;
    return true;
}
