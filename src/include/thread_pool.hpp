#pragma once

#include <vector>
#include <functional>
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>

class ThreadPool {
private:
    std::queue<std::function<void()>> tasks;
    std::vector<std::thread> workers;
    std::mutex mtx;
    std::condition_variable cv;
    std::condition_variable when_all_cv;
    size_t pending_tasks = 0;
public:
    size_t threads_count;

    ThreadPool(size_t thread_count) {
        this->threads_count = threads_count;
        for (size_t i = 0; i < thread_count; i++)
        {
            workers.emplace_back([this]() {
                while(true) {
                    // Reserve the task variable
                    std::function<void()> task;

                    // Lock mtx, get the task, unlock
                    {
                        std::unique_lock<std::mutex> lock(mtx);
                        cv.wait(lock, [this]() {
                            return !tasks.empty();
                        });

                        if (tasks.empty()) return;

                        // What happens without std::move
                        task = std::move(tasks.front());
                        tasks.pop();
                    }

                    // Done the task
                    task();

                    // Updating the counter
                    {
                        std::lock_guard<std::mutex> lock(mtx);

                        pending_tasks--;

                        if (pending_tasks == 0) {
                            when_all_cv.notify_all();
                        }
                    }
                }
            });
        }
    }

    void enqueue(std::function<void()> task) {
        // Check what happens if remove curly bracs
        {
            std::lock_guard<std::mutex> lock(mtx);
            // Check what happens when we adding task
            // without std::move
            tasks.push(std::move(task));
            pending_tasks++;
        }
        cv.notify_one();
    }

    void when_all() {
        std::unique_lock<std::mutex> lock(mtx);

        when_all_cv.wait(lock, [this]() {
            return pending_tasks == 0;
        });
    }
};