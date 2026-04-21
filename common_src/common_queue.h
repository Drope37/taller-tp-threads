#ifndef COMMON_QUEUE_H
#define COMMON_QUEUE_H

#include <condition_variable>
#include <mutex>
#include <queue>
#include <utility>

class ClosedQueue: public std::exception {
public:
    const char* what() const noexcept override { return "Queue is closed"; }
};

template <typename T>
class Queue {
private:
    std::queue<T> q;
    std::mutex mtx;
    std::condition_variable cv;
    bool closed;

public:
    Queue(): closed(false) {}

    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    void push(T item) {
        std::unique_lock<std::mutex> lock(mtx);
        if (closed)
            throw ClosedQueue{};
        q.push(std::move(item));
        cv.notify_all();
    }

    bool pop(T& item) {
        std::unique_lock<std::mutex> lock(mtx);
        while (q.empty()) {
            if (closed)
                return false;
            cv.wait(lock);
        }
        item = std::move(q.front());
        q.pop();
        return true;
    }

    bool try_pop(T& item) {
        std::unique_lock<std::mutex> lock(mtx);
        if (q.empty())
            return false;
        item = std::move(q.front());
        q.pop();
        return true;
    }

    void close() {
        std::unique_lock<std::mutex> lock(mtx);
        closed = true;
        cv.notify_all();
    }
};

#endif  // COMMON_QUEUE_H
