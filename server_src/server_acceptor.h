#ifndef SERVER_ACCEPTOR_H_
#define SERVER_ACCEPTOR_H_

#include <atomic>
#include <list>
#include <memory>

#include "../common_src/common_queue.h"
#include "../common_src/common_socket.h"
#include "../common_src/common_thread.h"

#include "server_clienthandler.h"
#include "server_clientsmonitor.h"
#include "server_gamecommand.h"

class Acceptor: public Thread {
private:
    Socket& listener;
    Queue<GameCommand>& gameloop_queue;
    ClientsMonitor& monitor;
    std::atomic<bool> running;
    int next_id;
    std::list<std::unique_ptr<ClientHandler>> handlers;

    void reap_dead_handlers();

protected:
    void run() override;

public:
    Acceptor(Socket& listener, Queue<GameCommand>& gameloop_queue, ClientsMonitor& monitor);

    void stop();
};

#endif  // SERVER_ACCEPTOR_H_
