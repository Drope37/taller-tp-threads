#ifndef SERVER_SENDER_H_
#define SERVER_SENDER_H_

#include <vector>

#include "../common_src/common_queue.h"
#include "../common_src/common_socket.h"
#include "../common_src/common_thread.h"

class Sender: public Thread {
private:
    Socket& skt;
    Queue<std::vector<uint8_t>>& send_queue;

protected:
    void run() override;

public:
    Sender(Socket& skt, Queue<std::vector<uint8_t>>& send_queue);
};

#endif  // SERVER_SENDER_H_
