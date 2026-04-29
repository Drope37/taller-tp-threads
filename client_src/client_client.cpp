#include "client_client.h"

#include <iostream>
#include <stdexcept>

const std::map<std::string, uint8_t> Client::NPC_CODES = {
        {"Orc", 1}, {"Wolf", 2}, {"Dragon", 3}, {"Skeleton", 4}};

const std::map<uint8_t, std::string> Client::NPC_NAMES = {
        {1, "Orc"}, {2, "Wolf"}, {3, "Dragon"}, {4, "Skeleton"}};

Client::Client(const char* host, const char* port): skt(host, port), protocol(skt) {}

void Client::handle_event(const GameEvent& event) {
    switch (event.type) {
        case GameEvent::DEFEATED:
            std::cout << event.player_name << " defeated " << NPC_NAMES.at(event.npc_code)
                      << std::endl;
            break;
        case GameEvent::SPAWNED:
            std::cout << "A new " << NPC_NAMES.at(event.npc_code) << " has appeared" << std::endl;
            break;
    }
}

void Client::run() {
    std::cout << "What is your name?" << std::endl;
    std::string name;
    std::getline(std::cin, name);
    protocol.send_registration(name);

    std::string line;
    while (std::getline(std::cin, line)) {
        if (line == "Exit") {
            break;
        } else if (line.substr(0, 7) == "Defeat ") {
            protocol.send_defeat(NPC_CODES.at(line.substr(7)));
        } else if (line.substr(0, 5) == "Read ") {
            int n = std::stoi(line.substr(5));
            for (int i = 0; i < n; ++i) {
                GameEvent event = protocol.recv_event();
                handle_event(event);
            }
        }
    }
    skt.shutdown(2);
}
