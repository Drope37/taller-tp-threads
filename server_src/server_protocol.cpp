#include "server_protocol.h"

#include <algorithm>

#include <arpa/inet.h>

#include "../common_src/common_protocol_constants.h"

std::vector<uint8_t> Protocol::build_defeat_msg(const std::string& player_name, uint8_t npc_code) {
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
