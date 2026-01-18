// Local headers
#include "thread_manager.h"

//-------------------------------------------------------------------
ThreadManager::ThreadManager() :
    mStop(false)
{}
//-------------------------------------------------------------------
void ThreadManager::joinThreads()
{
    {
        // Lock the queue to update the stop flag safely 
        std::unique_lock<std::mutex> lock(this->mMutex);
        this->mStop.store(true);
    }
    // Notify all threads 
    this->mConVar.notify_all();
    // Joining all worker threads to ensure they have completed their tasks 
    for (auto& thread : this->mPool)
    {
        if (thread.joinable())
        {
            thread.join();
        }
    }
}
//-------------------------------------------------------------------
void ThreadManager::poolThreads(std::uint8_t num_threads)
{
    for (size_t i = 0; i < num_threads; ++i)
    {
        this->mPool.emplace_back(&ThreadManager::waitForTask, this);
    }
}
//-------------------------------------------------------------------
void ThreadManager::waitForTask()
{
    //std::mutex new_mutex = std::mutex();
    Task task;
    while (!(this->mStop.load()))
    {
        // queue can be paused
        if (this->mPause.load() || !this->mStop.load() || (0 == this->mTasks.size()))
        {
            std::unique_lock<std::mutex> lock(this->mMutex);
            // waiting until unpaused
            this->mConVar.wait(lock, [this] { return !(this->mPause.load() || (0 == this->mTasks.size())) || this->mStop.load(); });
            if (this->mStop.load()){
                break;
            }
        }
        // get and pop the next value from the queue
        task = std::move(this->mTasks.front());
        this->mTasks.pop();

        // call function ptr
        task();
    }

    return;
}
