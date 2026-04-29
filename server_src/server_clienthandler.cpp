#include "server_clienthandler.h"

#include <utility>

ClientHandler::ClientHandler(Socket skt, Queue<GameCommand>& gameloop_queue,
                             ClientsMonitor& monitor, int id):
        id(id),
        skt(std::move(skt)),
        send_queue(),
        receiver_done(false),
        receiver(this->skt, gameloop_queue, send_queue, monitor, id, receiver_done),
        sender(this->skt, send_queue) {}

void ClientHandler::start() {
    receiver.start();
    sender.start();
}

void ClientHandler::stop() {
    try {
        skt.shutdown(2);
    } catch (...) {}
    send_queue.close();
}

void ClientHandler::join() {
    receiver.join();
    sender.join();
}

bool ClientHandler::is_done() const { return receiver_done; }
