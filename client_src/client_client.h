#ifndef CLIENT_CLIENT_H_
#define CLIENT_CLIENT_H_

#include <map>
#include <string>

#include "../common_src/common_socket.h"
#include "client_protocol.h"

class Client {
private:
    Socket skt;
    ClientProtocol protocol;

    static const std::map<std::string, uint8_t> NPC_CODES;
    static const std::map<uint8_t, std::string> NPC_NAMES;

    void handle_event(const GameEvent& event);

public:
    Client(const char* host, const char* port);

    Client(const Client&) = delete;
    Client& operator=(const Client&) = delete;

    void run();
};

#endif  // CLIENT_CLIENT_H_


