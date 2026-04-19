#include "common_thread.h"

Thread::Thread() {}

void Thread::start() {
    t = std::thread([this]() { this->run(); });
}

void Thread::join() {
    if (t.joinable()) {
        t.join();
    }
}

Thread::~Thread() { join(); }
