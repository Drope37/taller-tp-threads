#include "server_clienthandler.h"

#include <cstdint>
#include <string>
#include <utility>
#include <vector>

#include <arpa/inet.h>

// ----------- Receiver -------------

Receiver::Receiver(Socket& skt, Queue<GameCommand>& gameloop_queue,
                   Queue<std::vector<uint8_t>>& send_queue, ClientsMonitor& monitor, int id,
                   bool& receiver_done):
        skt(skt),
        gameloop_queue(gameloop_queue),
        send_queue(send_queue),
        monitor(monitor),
        id(id),
        receiver_done(receiver_done) {}

std::string Receiver::recv_name() {
    // Protocolo: 0x10 <name-len 2B BE> <name>
    uint8_t type;
    skt.recvall(&type, 1);

    uint16_t name_len;
    skt.recvall(&name_len, 2);
    name_len = ntohs(name_len);

    std::string name(name_len, '\0');
    skt.recvall(&name[0], name_len);
    return name;
}

void Receiver::run() {
    try {
        std::string player_name = recv_name();
        monitor.add(id, &send_queue);

        while (true) {
            // Protocolo: 0x0A <npc-code>
            uint8_t type;
            if (skt.recvall(&type, 1) == 0)
                break;

            uint8_t npc_code;
            if (skt.recvall(&npc_code, 1) == 0)
                break;

            gameloop_queue.push({player_name, npc_code});
        }
    } catch (const ClosedQueue&) {
        // servidor cerrando: salir limpiamente
    } catch (...) {
        // socket cerrado o error de red: salir limpiamente
    }
    monitor.remove(id);
    send_queue.close();
    receiver_done = true;
}

// ----------- Sender ------------

Sender::Sender(Socket& skt, Queue<std::vector<uint8_t>>& send_queue):
        skt(skt), send_queue(send_queue) {}

void Sender::run() {
    try {
        while (true) {
            std::vector<uint8_t> msg = send_queue.pop();
            skt.sendall(msg.data(), msg.size());
        }
    } catch (const ClosedQueue&) {
        // queue cerrada: salir limpiamente
    } catch (...) {
        // error de red: salir limpiamente
    }
}

// ------------ ClientHandler --------------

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
