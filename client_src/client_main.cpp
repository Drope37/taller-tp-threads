#include <cstdint>
#include <iostream>
#include <map>
#include <sstream>
#include <string>

#include <arpa/inet.h>

#include "../common_src/common_socket.h"

// Tabla npc nombre -> codigo
static const std::map<std::string, uint8_t> NPC_CODES = {
        {"Orc", 0x01}, {"Wold", 0x02}, {"Dragon", 0x03}, {"Skeleton", 0x04}};

// Tabla npc codigo -> nombre
static const std::map<uint8_t, std::string> NPC_NAMES = {
        {0x01, "Orc"}, {0x02, "Wold"}, {0x03, "Dragon"}, {0x04, "Skeleton"}};

static void send_registration(Socket& skt, const std::string& name) {
    uint8_t type = 0x10;
    skt.sendall(&type, 1);

    uint16_t name_len = htons(name.size());
    skt.sendall(&name_len, 2);

    skt.sendall(name.data(), name.size());
}

static void send_defeat(Socket& skt, uint8_t npc_code) {
    uint8_t type = 0x0A;
    skt.sendall(&type, 1);
    skt.sendall(&npc_code, 1);
}

static void recv_and_print(Socket& skt) {
    uint8_t header[2];
    skt.recvall(header, 2);

    // header[0] siempre es 0x06
    // header[1] distingue el tipo

    switch (header[1]) {
        case 0x0C: {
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
        case 0x0D: {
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
