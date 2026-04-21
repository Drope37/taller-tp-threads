#ifndef SERVER_GAMELOOP_H_
#define SERVER_GAMELOOP_H_

#include <atomic>
#include <string>
#include <vector>

#include "../common_src/common_queue.h"
#include "../common_src/common_thread.h"

#include "server_clientsmonitor.h"
#include "server_gamecommand.h"
#include "server_npc.h"

class GameLoop: public Thread {
private:
    Queue<GameCommand>& command_queue;
    ClientsMonitor& monitor;
    std::atomic<bool> running;
    std::vector<Npc> npcs;

    void process_commands();
    void simulate_world();

    static std::vector<uint8_t> build_defeat_msg(const std::string& player_name, uint8_t npc_code);
    static std::vector<uint8_t> build_spawn_msg(uint8_t npc_code);

protected:
    void run() override;

public:
    GameLoop(Queue<GameCommand>& queue, ClientsMonitor& monitor);

    void stop();
};

#endif  // SERVER_GAMELOOP_H_
