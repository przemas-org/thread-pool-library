#ifndef THREAD_POOL_H
#define THREAD_POOL_H

#include <functional>
#include <thread>
#include <mutex>
#include <memory>
#include <condition_variable>
#include <vector>
#include <queue>
#include <atomic>
#include <tuple>

namespace multithreading {
    class TaskInterface {
    public:
        virtual ~TaskInterface() = default;
        virtual void execute() const = 0;
        virtual void operator()() const = 0;
    };

    template<typename... Args>
    class Task : public TaskInterface {
    public:
        explicit Task(std::function<void(Args...)> callback, Args... args);

        void execute() const override;
        void operator()() const override;

    private:
        std::function<void()> callback_ = nullptr;
    };

    template<typename... Args>
    Task<Args...>::Task(std::function<void(Args...)> callback, Args... args) {
        callback_ = [cb = std::move(callback), tup = std::make_tuple(std::move(args)...)]() {
            std::apply(cb, tup);
        };
    }

    template<typename... Args>
    void Task<Args...>::execute() const {
        callback_();
    }

    template<typename... Args>
    void Task<Args...>::operator()() const {
        execute();
    }

    template<typename... Args>
    auto make_task(std::function<void(Args...)> callback, Args... args) {
        return std::make_shared<Task<Args...>>(callback, std::move(args)...);
    }

    class ThreadRunner {
    public:
        explicit ThreadRunner(std::size_t num_threads);
        ~ThreadRunner();
        void run(std::shared_ptr<TaskInterface> task);
        void run(std::vector<std::shared_ptr<TaskInterface>> tasks);

    private:
        std::vector<std::thread> threads_;
        std::atomic<bool> canceled_ {false};
        std::mutex mutex_;
        std::condition_variable cv;
        std::queue<std::shared_ptr<TaskInterface>> tasks_;
    };
}
#endif // THREAD_POOL_H