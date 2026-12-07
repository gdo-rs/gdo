#pragma once
#include <thread>
#include <queue>
#include <functional>
#include <mutex>
#include <condition_variable>
#include <atomic>

namespace gdo::core::scheduler {

class TaskScheduler {
public:
    static TaskScheduler& instance();

    void init(size_t thread_count = 0);
    void shutdown();

    void submit(std::function<void()> task);
    void submit_delayed(std::function<void()> task, int delay_ms);

    size_t pending_count() const;
    size_t thread_count() const { return thread_count_; }

private:
    TaskScheduler() = default;
    ~TaskScheduler() { shutdown(); }

    void worker_loop();

    std::vector<std::thread> workers_;
    std::queue<std::function<void()>> tasks_;
    mutable std::mutex mutex_;
    std::condition_variable cv_;
    std::atomic<bool> running_{false};
    size_t thread_count_ = 0;
};

} // namespace gdo::core::scheduler
