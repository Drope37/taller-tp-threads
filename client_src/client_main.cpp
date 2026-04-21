#include <cstdint>
#include <iostream>
#include <map>
#include <sstream>
#include <string>

#include <arpa/inet.h>

#include "../common_src/common_protocol_constants.h"
#include "../common_src/common_socket.h"

// Tabla npc nombre -> codigo
static const std::map<std::string, uint8_t> NPC_CODES = {
        {"Orc", NPC_ORC}, {"Wolf", NPC_WOLF}, {"Dragon", NPC_DRAGON}, {"Skeleton", NPC_SKELETON}};

// Tabla npc codigo -> nombre
static const std::map<uint8_t, std::string> NPC_NAMES = {
        {NPC_ORC, "Orc"}, {NPC_WOLF, "Wolf"}, {NPC_DRAGON, "Dragon"}, {NPC_SKELETON, "Skeleton"}};

static void send_registration(Socket& skt, const std::string& name) {
    uint8_t type = MSG_REGISTER;
    skt.sendall(&type, 1);

    uint16_t name_len = htons(name.size());
    skt.sendall(&name_len, 2);

    skt.sendall(name.data(), name.size());
}

static void send_defeat(Socket& skt, uint8_t npc_code) {
    uint8_t type = MSG_DEFEAT;
    skt.sendall(&type, 1);
    skt.sendall(&npc_code, 1);
}

static void recv_and_print(Socket& skt) {
    uint8_t header[2];
    skt.recvall(header, 2);

    // header[0] siempre es 0x06
    // header[1] distingue el tipo

    switch (header[1]) {
        case MSG_DEFEATED: {
            // Jugador derrotó a un npc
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
            // NPC apareció
            uint8_t npc_code;
            skt.recvall(&npc_code, 1);

            std::cout << "A new " << NPC_NAMES.at(npc_code) << " has appeared" << std::endl;
            break;
        }
    }
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Usage: " << argv[0] << " <host> <port>" << std::endl;
        return 1;
    }

    try {
        Socket skt(argv[1], argv[2]);

        std::cout << "What is your name?" << std::endl;
        std::string name;
        std::getline(std::cin, name);
        send_registration(skt, name);

        std::string linea;
        while (std::getline(std::cin, linea)) {
            if (linea == "Exit") {
                break;
            } else if (linea.substr(0, 7) == "Defeat ") {
                std::string npc_name = linea.substr(7);
                send_defeat(skt, NPC_CODES.at(npc_name));
            } else if (linea.substr(0, 5) == "Read ") {
                int n = std::stoi(linea.substr(5));
                for (int i = 0; i < n; ++i) recv_and_print(skt);
            }
        }
        skt.shutdown(2);
    } catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
        return 1;
    }

    return 0;
}
