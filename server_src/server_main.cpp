#include <iostream>
#include <stdexcept>

#include "../common_src/common_queue.h"
#include "../common_src/common_socket.h"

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
    explicit Server(const char* port):
            listener(port),
            gameloop(gameloop_queue, monitor),
            acceptor(listener, gameloop_queue, monitor) {}

    Server(const Server&) = delete;
    Server& operator=(const Server&) = delete;

    void run() {
        gameloop.start();
        acceptor.start();

        char c;
        while (std::cin.get(c)) {
            if (c == 'q')
                break;
        }

        acceptor.stop();
        acceptor.join();
        gameloop.stop();
        gameloop.join();
    }
};

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <port>" << std::endl;
        return 1;
    }
    try {
        Server server(argv[1]);
        server.run();
    } catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
        return 1;
    }
    return 0;
}
