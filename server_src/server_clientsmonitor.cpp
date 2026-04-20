#include "server_clientsmonitor.h"

#include <vector>

void ClientsMonitor::add(int id, Queue<std::vector<uint8_t>>* q) {
    std::unique_lock<std::mutex> lock(mtx);
    queues[id] = q;
}

void ClientsMonitor::remove(int id) {
    std::unique_lock<std::mutex> lock(mtx);
    queues.erase(id);
}

void ClientsMonitor::broadcast(const std::vector<uint8_t>& msg) {
    // TODO: iterar queues, hacer push en cada una
    // Si lanza ClosedQueue, marcarla para eliminar
    std::unique_lock<std::mutex> lock(mtx);
    std::vector<int> to_remove;

    for (auto& [id, q]: queues) {
        try {
            q->push(msg);
        } catch (const ClosedQueue&) {
            to_remove.push_back(id);
        }
    }

    for (int id: to_remove) {
        queues.erase(id);
    }
}
