#ifndef SERVER_NPC_H
#define SERVER_NPC_H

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
        bool is_alive() const;

        bool defeat();

        bool tick();
};

#endif