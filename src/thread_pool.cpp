#include "thread_pool.h"
#include "logger.h"

ThreadPool::ThreadPool(size_t threadCount)
    : stop_(false) {
    if (threadCount == 0) {
        threadCount = 1;
    }

    for (size_t i = 0; i < threadCount; ++i) {
        workers_.emplace_back([this] {
            while (true) {
                std::function<void()> task;
                {
                    std::unique_lock<std::mutex> lock(mutex_);
                    condition_.wait(lock, [this] {
                        return stop_ || !tasks_.empty();
                    });
                    if (stop_ && tasks_.empty()) {
                        return;
                    }
                    task = std::move(tasks_.front());
                    tasks_.pop();
                }
                if (task) {
                    task();
                }
            }
        });
    }
    Logger::instance().info("ThreadPool initialized with " + std::to_string(threadCount) + " threads");
}

ThreadPool::~ThreadPool() {
    shutdown();
}

void ThreadPool::enqueue(std::function<void()> task) {
    if (!task) {
        return;
    }

    {
        std::lock_guard<std::mutex> lock(mutex_);
        if (stop_) {
            Logger::instance().warning("Cannot enqueue task after shutdown");
            return;
        }
        tasks_.push(std::move(task));
    }
    condition_.notify_one();
}

void ThreadPool::shutdown() {
    {
        std::lock_guard<std::mutex> lock(mutex_);
        if (stop_) {
            return;
        }
        stop_ = true;
    }
    condition_.notify_all();

    for (auto& worker : workers_) {
        if (worker.joinable()) {
            worker.join();
        }
    }
    workers_.clear();
    Logger::instance().info("ThreadPool shut down safely");
}
