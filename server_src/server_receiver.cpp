#include "server_receiver.h"

#include <string>

#include "server_protocol.h"

Receiver::Receiver(Socket& skt, Queue<GameCommand>& gameloop_queue,
                   Queue<std::vector<uint8_t>>& send_queue, ClientsMonitor& monitor, int id,
                   std::atomic<bool>& receiver_done):
        skt(skt),
        gameloop_queue(gameloop_queue),
        send_queue(send_queue),
        monitor(monitor),
        id(id),
        receiver_done(receiver_done) {}

void Receiver::run() {
    try {
        std::string player_name = Protocol::recv_name(skt);
        monitor.add(id, &send_queue);

        GameCommand cmd;
        while (Protocol::try_recv_command(skt, cmd)) {
            cmd.player_name = player_name;
            gameloop_queue.push(cmd);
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
