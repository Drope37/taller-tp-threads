#include "server_server.h"

#include <iostream>

Server::Server(const char* port):
        listener(port),
        gameloop(gameloop_queue, monitor),
        acceptor(listener, gameloop_queue, monitor) {}

void Server::run() {
    gameloop.start();
    acceptor.start();

    char c = '\0';
    while (std::cin.get(c) && c != 'q') {}

    acceptor.stop();
    acceptor.join();
    gameloop.stop();
    gameloop.join();
}
