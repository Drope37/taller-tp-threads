#include "server_gameloop.h"

#include <chrono>
#include <iostream>
#include <string>
#include <thread>

#include "../common_src/common_protocol_constants.h"

#include "server_protocol.h"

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
                    std::vector<uint8_t> msg =
                            Protocol::build_defeat_msg(cmd.player_name, npc.get_code());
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
            std::vector<uint8_t> msg = Protocol::build_spawn_msg(npc.get_code());
            monitor.broadcast(msg);
        }
    }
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
