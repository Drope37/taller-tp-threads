#include "client_client.h"

#include <cstdint>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>

#include <arpa/inet.h>

#include "../common_src/common_protocol_constants.h"

static const std::map<std::string, uint8_t> NPC_CODES = {
        {"Orc", NPC_ORC}, {"Wolf", NPC_WOLF}, {"Dragon", NPC_DRAGON}, {"Skeleton", NPC_SKELETON}};

static const std::map<uint8_t, std::string> NPC_NAMES = {
        {NPC_ORC, "Orc"}, {NPC_WOLF, "Wolf"}, {NPC_DRAGON, "Dragon"}, {NPC_SKELETON, "Skeleton"}};

Client::Client(const char* host, const char* port): skt(host, port) {}

void Client::send_registration(const std::string& name) {
    uint8_t type = MSG_REGISTER;
    skt.sendall(&type, 1);

    uint16_t name_len = htons(name.size());
    skt.sendall(&name_len, 2);

    skt.sendall(name.data(), name.size());
}

void Client::send_defeat(uint8_t npc_code) {
    uint8_t type = MSG_DEFEAT;
    skt.sendall(&type, 1);
    skt.sendall(&npc_code, 1);
}

void Client::recv_and_print() {
    uint8_t event_type;
    uint8_t msg_type;
    skt.recvall(&event_type, 1);
    skt.recvall(&msg_type, 1);

    if (event_type != MSG_EVENT)
        throw std::runtime_error("unexpected event type");

    switch (msg_type) {
        case MSG_DEFEATED: {
            uint16_t name_len;
            skt.recvall(&name_len, 2);
            name_len = ntohs(name_len);

            std::string name(name_len, '\0');
            skt.recvall(&name[0], name_len);

            uint8_t npc_code;
            skt.recvall(&npc_code, 1);

            std::cout << name << " defeated " << NPC_NAMES.at(npc_code) << std::endl;
            break;
        }
        case MSG_SPAWNED: {
            uint8_t npc_code;
            skt.recvall(&npc_code, 1);

            std::cout << "A new " << NPC_NAMES.at(npc_code) << " has appeared" << std::endl;
            break;
        }
    }
}

void Client::run() {
    std::cout << "What is your name?" << std::endl;
    std::string name;
    std::getline(std::cin, name);
    send_registration(name);

    std::string line;
    while (std::getline(std::cin, line)) {
        if (line == "Exit") {
            break;
        } else if (line.substr(0, 7) == "Defeat ") {
            send_defeat(NPC_CODES.at(line.substr(7)));
        } else if (line.substr(0, 5) == "Read ") {
            int n = std::stoi(line.substr(5));
            for (int i = 0; i < n; ++i) recv_and_print();
        }
    }
    skt.shutdown(2);
}
