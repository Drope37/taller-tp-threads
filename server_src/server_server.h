#ifndef SERVER_SERVER_H_
#define SERVER_SERVER_H_

#include "server_acceptor.h"
#include "server_clientsmonitor.h"
#include "server_gamecommand.h"
#include "server_gameloop.h"

class Server {
private:
    Socket listener;
    Queue<GameCommand> gameloop_queue;
    ClientsMonitor monitor;
    GameLoop gameloop;
    Acceptor acceptor;

public:
    explicit Server(const char* port);

    Server(const Server&) = delete;
    Server& operator=(const Server&) = delete;

    void run();
};

#endif  // SERVER_SERVER_H_
