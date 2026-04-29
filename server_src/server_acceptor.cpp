#include "server_acceptor.h"

#include <memory>
#include <string>
#include <utility>

Acceptor::Acceptor(Socket& listener, Queue<GameCommand>& gameloop_queue, ClientsMonitor& monitor):
        listener(listener),
        gameloop_queue(gameloop_queue),
        monitor(monitor),
        running(false),
        next_id(0) {}

void Acceptor::reap_dead_handlers() {
    handlers.remove_if([](const std::unique_ptr<ClientHandler>& h) {
        if (h->is_done()) {
            h->join();
            return true;
        }
        return false;
    });
}

void Acceptor::run() {
    running = true;
    while (running) {
        try {
            Socket client_skt = listener.accept();
            reap_dead_handlers();

            auto handler = std::make_unique<ClientHandler>(std::move(client_skt), gameloop_queue,
                                                           monitor, next_id++);
            handler->start();
            handlers.push_back(std::move(handler));
        } catch (...) {
            break;
        }
    }
    for (auto& handler: handlers) {
        handler->stop();
        handler->join();
    }
    handlers.clear();
}

void Acceptor::stop() {
    running = false;
    try {
        listener.shutdown(2);
    } catch (...) {}
    try {
        listener.close();
    } catch (...) {}
}
