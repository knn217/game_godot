#pragma once

// #include <atomic_queue.h>

#include <condition_variable> 
#include <functional> 
#include <mutex> 
#include <queue> 
#include <thread> 
#include <atomic>
#include <SDL3/SDL.h>


// typedef void (*FuncPtr)(void* data);

// struct Task
// {
//     FuncPtr mFunc{nullptr};
//     void* mData{nullptr};
//     Task(FuncPtr func, void* data) : mFunc(func), mData(data) {}
// };

// typedef Task* TaskPtr;

// TaskPtr constexpr NIL = static_cast<TaskPtr>(nullptr); // Atomic elements require a special value that cannot be pushed/popped.

// using AtomQueue = atomic_queue::AtomicQueueB<TaskPtr, std::allocator<TaskPtr>, NIL>; // Use heap-allocated buffer.


class ThreadManager
{
public:
    std::atomic<bool> mStop{ false }, mPause{ false };
private:
    using Task = std::function<void()>;  // Generic callable task type
    // Queue of tasks 
    //std::queue<std::function<void()>> mTasks{ std::queue<std::function<void()>>() };
    std::queue<Task> mTasks;
    // Vector to store worker threads 
    std::vector<std::thread> mPool;
    // Mutex to synchronize access to shared data 
    std::mutex mMutex{};
    // Condition variable to signal changes in the state of the tasks queue 
    std::condition_variable mConVar{};
    // Flag to indicate whether the thread pool should stop or not 
    
    inline auto waitForTask() -> void;
public:

    ThreadManager();
    ~ThreadManager(){};

    void poolThreads(std::uint8_t num_threads = std::thread::hardware_concurrency());
    void joinThreads();

    template <typename F, typename... Args>
    void submit(F&& f, Args&&... args)
    {
        Task task = [func = std::forward<F>(f), ...capturedArgs = std::forward<Args>(args)]() mutable {
            std::invoke(func, std::move(capturedArgs)...);
            return;
        };
        {
            std::unique_lock<std::mutex> lock(this->mMutex);
            this->mTasks.push(std::move(task));
        }
        this->mConVar.notify_one();
    }

    template <typename F>
    void submit_lambda(F&& f)
    {
        Task task = [func = std::forward<F>(f)]() mutable {
            std::invoke(func);  // safer, works for member pointers too
        };
        {
            std::unique_lock<std::mutex> lock(this->mMutex);
            this->mTasks.push(std::move(task));
        }
        this->mConVar.notify_one();
    }


//    friend auto logicThread() -> void;
//    friend auto renderThread3d(SDL_Renderer* renderer) -> void;
//    friend auto renderThread2d(SDL_Renderer* renderer) -> void;

};
