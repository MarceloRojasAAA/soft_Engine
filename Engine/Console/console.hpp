#pragma once

#include <atomic>
#include <mutex>
#include <queue>
#include <string>
#include <thread>


class Console
{
public:

    Console() = default;

    ~Console();


    void Start();


    void Stop();


    bool HasCommand();


    std::string PopCommand();


private:

    void InputThread();


    std::atomic<bool>
        running{
            false
        };


    std::thread
        thread;


    std::mutex
        commandMutex;


    std::queue<std::string>
        commands;
};
