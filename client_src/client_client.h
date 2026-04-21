#ifndef CLIENT_CLIENT_H_
#define CLIENT_CLIENT_H_

#include <cstdint>
#include <string>

#include "../common_src/common_socket.h"

class Client {
private:
    Socket skt;

    void send_registration(const std::string& name);
    void send_defeat(uint8_t npc_code);
    void recv_and_print();

public:
    Client(const char* host, const char* port);

    Client(const Client&) = delete;
    Client& operator=(const Client&) = delete;

    void run();
};

#endif  // CLIENT_CLIENT_H_
