#ifndef SERVER_NPC_H_
#define SERVER_NPC_H_

#include <cstdint>
#include <string>

class Npc {
private:
    std::string name;
    uint8_t code;
    int respawn_ticks;
    bool alive;
    int ticks_remaining;

public:
    Npc(const std::string& name, uint8_t code, int respawn_ticks);

    const std::string& get_name() const;
    uint8_t get_code() const;

    bool defeat();

    bool tick();
};

#endif  // SERVER_NPC_H_
