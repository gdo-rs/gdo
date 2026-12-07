#include "task_scheduler.h"
#include <iostream>

namespace gdo::core::scheduler {

TaskScheduler& TaskScheduler::instance() {
    static TaskScheduler instance;
    return instance;
}

void TaskScheduler::init(size_t thread_count) {
    if (running_) return;
    if (thread_count == 0) thread_count = std::thread::hardware_concurrency();
    thread_count_ = thread_count;
    running_ = true;
    for (size_t i = 0; i < thread_count_; ++i) {
        workers_.emplace_back(&TaskScheduler::worker_loop, this);
    }
}

void TaskScheduler::shutdown() {
    running_ = false;
    cv_.notify_all();
    for (auto& t : workers_) {
        if (t.joinable()) t.join();
    }
    workers_.clear();
}

void TaskScheduler::submit(std::function<void()> task) {
    {
        std::lock_guard lock(mutex_);
        tasks_.push(std::move(task));
    }
    cv_.notify_one();
}

void TaskScheduler::submit_delayed(std::function<void()> task, int delay_ms) {
    std::thread([this, task = std::move(task), delay_ms]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(delay_ms));
        submit(task);
    }).detach();
}

size_t TaskScheduler::pending_count() const {
    std::lock_guard lock(mutex_);
    return tasks_.size();
}

void TaskScheduler::worker_loop() {
    while (running_) {
        std::function<void()> task;
        {
            std::unique_lock lock(mutex_);
            cv_.wait(lock, [this] { return !tasks_.empty() || !running_; });
            if (!running_ && tasks_.empty()) return;
            if (tasks_.empty()) continue;
            task = std::move(tasks_.front());
            tasks_.pop();
        }
        try { task(); }
        catch (...) { /* log error */ }
    }
}

} // namespace gdo::core::scheduler
