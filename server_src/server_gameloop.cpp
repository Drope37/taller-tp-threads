#include "server_gameloop.h"

#include <algorithm>
#include <chrono>
#include <iostream>
#include <string>
#include <thread>

#include <arpa/inet.h>

#include "../common_src/common_protocol_constants.h"

GameLoop::GameLoop(Queue<GameCommand>& queue, ClientsMonitor& monitor):
        command_queue(queue), monitor(monitor), running(false) {
    npcs.emplace_back("Orc", NPC_ORC, 15);
    npcs.emplace_back("Wolf", NPC_WOLF, 10);
    npcs.emplace_back("Dragon", NPC_DRAGON, 25);
    npcs.emplace_back("Skeleton", NPC_SKELETON, 15);
}

void GameLoop::process_commands() {
    GameCommand cmd;
    while (command_queue.try_pop(cmd)) {
        for (Npc& npc: npcs) {
            if (npc.get_code() == cmd.npc_code) {
                if (npc.defeat()) {
                    std::cout << cmd.player_name << " defeated " << npc.get_name() << std::endl;
                    std::vector<uint8_t> msg = build_defeat_msg(cmd.player_name, npc.get_code());
                    monitor.broadcast(msg);
                }
            }
        }
    }
}

void GameLoop::simulate_world() {
    for (Npc& npc: npcs) {
        if (npc.tick()) {
            std::cout << "A new " << npc.get_name() << " has appeared" << std::endl;
            std::vector<uint8_t> msg = build_spawn_msg(npc.get_code());
            monitor.broadcast(msg);
        }
    }
}

std::vector<uint8_t> GameLoop::build_defeat_msg(const std::string& player_name, uint8_t npc_code) {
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

std::vector<uint8_t> GameLoop::build_spawn_msg(uint8_t npc_code) {
    return {MSG_EVENT, MSG_SPAWNED, npc_code};
}

void GameLoop::run() {
    running = true;
    while (running) {
        process_commands();
        simulate_world();
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }
}

void GameLoop::stop() {
    running = false;
    command_queue.close();
}
