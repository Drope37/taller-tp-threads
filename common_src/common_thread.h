#ifndef COMMON_THREAD_H
#define COMMON_THREAD_H

#include <thread>

class Thread {
private:
    std::thread t;

protected:
    virtual void run() = 0;

public:
    Thread();

    Thread(const Thread&) = delete;
    Thread& operator=(const Thread&) = delete;

    Thread(Thread&&) = delete;
    Thread& operator=(Thread&&) = delete;

    void start();
    void join();

    virtual ~Thread();
};

#endif  // COMMON_THREAD_H
