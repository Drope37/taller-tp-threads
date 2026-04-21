#ifndef SERVER_CLIENTSMONITOR_H_
#define SERVER_CLIENTSMONITOR_H_

#include <cstdint>
#include <map>
#include <mutex>
#include <vector>

#include "../common_src/common_queue.h"

class ClientsMonitor {
private:
    std::map<int, Queue<std::vector<uint8_t>>*> queues;
    std::mutex mtx;

public:
    ClientsMonitor() = default;

    ClientsMonitor(const ClientsMonitor&) = delete;
    ClientsMonitor& operator=(const ClientsMonitor&) = delete;

    void add(int id, Queue<std::vector<uint8_t>>* q);
    void remove(int id);
    void broadcast(const std::vector<uint8_t>& msg);
};

#endif  // SERVER_CLIENTSMONITOR_H_
