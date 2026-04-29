#ifndef SERVER_CLIENTHANDLER_H_
#define SERVER_CLIENTHANDLER_H_

#include <atomic>
#include <vector>

#include "../common_src/common_queue.h"
#include "../common_src/common_socket.h"

#include "server_clientsmonitor.h"
#include "server_gamecommand.h"
#include "server_receiver.h"
#include "server_sender.h"

class ClientHandler {
private:
    int id;
    Socket skt;
    Queue<std::vector<uint8_t>> send_queue;
    std::atomic<bool> receiver_done;
    Receiver receiver;
    Sender sender;

public:
    ClientHandler(Socket skt, Queue<GameCommand>& gameloop_queue, ClientsMonitor& monitor, int id);

    ClientHandler(const ClientHandler&) = delete;
    ClientHandler& operator=(const ClientHandler&) = delete;
    ClientHandler(ClientHandler&&) = delete;
    ClientHandler& operator=(ClientHandler&&) = delete;

    void start();
    void stop();
    void join();

    bool is_done() const;
};

#endif  // SERVER_CLIENTHANDLER_H_
