#ifndef SERVER_RECEIVER_H_
#define SERVER_RECEIVER_H_

#include <atomic>
#include <cstdint>
#include <vector>

#include "../common_src/common_queue.h"
#include "../common_src/common_socket.h"
#include "../common_src/common_thread.h"

#include "server_clientsmonitor.h"
#include "server_gamecommand.h"

class Receiver: public Thread {
private:
    Socket& skt;
    Queue<GameCommand>& gameloop_queue;
    Queue<std::vector<uint8_t>>& send_queue;
    ClientsMonitor& monitor;
    int id;
    std::atomic<bool>& receiver_done;

protected:
    void run() override;

public:
    Receiver(Socket& skt, Queue<GameCommand>& gameloop_queue,
             Queue<std::vector<uint8_t>>& send_queue, ClientsMonitor& monitor, int id,
             std::atomic<bool>& receiver_done);
};

#endif  // SERVER_RECEIVER_H_
