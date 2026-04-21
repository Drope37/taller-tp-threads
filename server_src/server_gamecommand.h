#ifndef SERVER_GAMECOMMAND_H_
#define SERVER_GAMECOMMAND_H_

#include <cstdint>
#include <string>

struct GameCommand {
    std::string player_name;
    uint8_t npc_code;
};

#endif  // SERVER_GAMECOMMAND_H_
