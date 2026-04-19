#include "server_npc.h"

Npc::Npc(const std::string& name, uint8_t code, int respawn_ticks)
    : name(name), code(code), respawn_ticks(respawn_ticks), alive(true), ticks_remaining(0) {}

const std::string& Npc::get_name() const {
    return name;
}

uint8_t Npc::get_code() const {
    return code;
}

bool Npc::is_alive() const {
    return alive;
}

bool Npc::defeat() {
    if (!alive)
        return false;
    alive = false;
    ticks_remaining = respawn_ticks;
    return true;
}

bool Npc::tick() {
    if (!alive) {
        if (ticks_remaining > 0) {
            --ticks_remaining;
        }
        if (ticks_remaining == 0) {
            alive = true;
            return true;
        }
    }
    return false;
}
