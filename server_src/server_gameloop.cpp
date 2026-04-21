#include "server_gameloop.h"

#include <algorithm>
#include <chrono>
#include <iostream>
#include <string>
#include <thread>

#include <arpa/inet.h>

GameLoop::GameLoop(Queue<GameCommand>& queue, ClientsMonitor& monitor):
        command_queue(queue), monitor(monitor), running(false) {
    npcs.emplace_back("Orc", 0x01, 15);
    npcs.emplace_back("Wolf", 0x02, 10);
    npcs.emplace_back("Dragon", 0x03, 25);
    npcs.emplace_back("Skeleton", 0x04, 15);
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
    // 0x06 0x0C <name-len 2B BE> <name> <npc-code>
    std::vector<uint8_t> msg;
    msg.push_back(0x06);
    msg.push_back(0x0C);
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
    // 0x06 0x0D <npc-code>
    return {0x06, 0x0D, npc_code};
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
