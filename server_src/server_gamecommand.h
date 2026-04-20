#ifndef SERVER_GAMECOMMAND_H
#define SERVER_GAMECOMMAND_H

#include <cstdint>
#include <string>

struct GameCommand {
    std::string player_name;
    uint8_t npc_code;
};

#endif
