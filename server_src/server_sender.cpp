#include "server_sender.h"

Sender::Sender(Socket& skt, Queue<std::vector<uint8_t>>& send_queue):
        skt(skt), send_queue(send_queue) {}

void Sender::run() {
    try {
        std::vector<uint8_t> msg;
        while (send_queue.pop(msg)) {
            skt.sendall(msg.data(), msg.size());
        }
    } catch (...) {
        // error de red: salir limpiamente
    }
}
