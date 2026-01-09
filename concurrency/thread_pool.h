#pragma once
#include <functional>

class ThreadPool {
public:
    explicit ThreadPool(size_t num_threads);

    void enqueue(std::function<void()> task);
    void shutdown();
};