#ifndef SERVER_GAMELOOP_H
#define SERVER_GAMELOOP_H

#include <atomic>
#include <vector>

#include "../common_src/common_queue.h"
#include "../common_src/common_thread.h"
#include "server_gamecommand.h"
#include "server_npc.h"

class GameLoop : public Thread {
    private:
        Queue<GameCommand>& command_queue;
        std::vector<Npc> npcs;
        std::atomic<bool> running;

        void process_commands();
        void simulate_world();

    protected:
        void run() override;

    public:
        explicit GameLoop(Queue<GameCommand>& queue);

        void stop();
};

#endif