#ifndef SERVER_PROTOCOL_H_
#define SERVER_PROTOCOL_H_

#include <cstdint>
#include <string>
#include <vector>

#include "../common_src/common_socket.h"
#include "server_gamecommand.h"

class Protocol {
public:
    static std::vector<uint8_t> build_defeat_msg(const std::string& player_name,
                                                   uint8_t npc_code);
    static std::vector<uint8_t> build_spawn_msg(uint8_t npc_code);

    static std::string recv_name(Socket& skt);
    static bool try_recv_command(Socket& skt, GameCommand& cmd);
};

#endif  // SERVER_PROTOCOL_H_
