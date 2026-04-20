#include "server_gameloop.h"

#include <chrono>
#include <iostream>
#include <thread>

GameLoop::GameLoop(Queue<GameCommand>& queue) : command_queue(queue), running(false) {
    npcs.emplace_back("Orc",        0x01, 15);
    npcs.emplace_back("Wolf",       0x02, 10);
    npcs.emplace_back("Dragon",     0x03, 25);
    npcs.emplace_back("Skeleton",   0x04, 15);
}

void GameLoop::process_commands() {
    GameCommand cmd;
    while (command_queue.try_pop(cmd)) {
        for (Npc& npc : npcs) {
            if (npc.get_code() == cmd.npc_code) {
                if (npc.defeat()) {
                    std::cout << cmd.player_name << " defeated " << npc.get_name() << std::endl;
                }
            }
        }
    }
}

void GameLoop::simulate_world() {
    for (Npc& npc : npcs) {
        if (npc.tick()) {
            std::cout << "A new " << npc.get_name() << " has appeared" << std::endl;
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
