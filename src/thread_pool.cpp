#include "thread_pool.h"

#include <iostream>

#ifdef WITH_TRACY
#include <tracy/Tracy.hpp>
#else
#define ZoneScopedN(x)
#endif

namespace multithreading {

    ThreadRunner::ThreadRunner(std::size_t num_threads)
        : threads_(num_threads) {
        for (auto& thread : threads_) {
            thread = std::thread([this]() {
                while (!canceled_) {
                    ZoneScopedN("Thread loop iteration");
                    std::unique_lock lock {mutex_};

                    cv.wait(lock);
                    if (canceled_) {
                        return;
                    }
                    while (!tasks_.empty()) {
                        const auto task = tasks_.front();
                        tasks_.pop();
                        lock.unlock();
                        ZoneScopedN("Processing task");
                        task->execute();
                        lock.lock();
                    }
                }
            });
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    }

    ThreadRunner::~ThreadRunner() {
        canceled_ = true;
        cv.notify_all();
        for (auto& thread : threads_) {
            thread.join();
        }
    }

    void ThreadRunner::run(std::shared_ptr<TaskInterface> task) {
        std::unique_lock lock {mutex_};
        tasks_.emplace(std::move(task));
        cv.notify_one();
    }

    void ThreadRunner::run(std::vector<std::shared_ptr<TaskInterface>> tasks) {
        std::lock_guard lock {mutex_};
        for (auto& task : tasks) {
            tasks_.emplace(std::move(task));
        }
        cv.notify_all();
    }
}
