#include "console.hpp"

#include <iostream>


Console::~Console()
{
    Stop();
}


// ============================================================
// Start
// ============================================================

void Console::Start()
{
    if (
        running
    )
    {
        return;
    }


    running =
        true;


    thread =
        std::thread(
            &Console::InputThread,
            this
        );
}


// ============================================================
// Stop
// ============================================================

void Console::Stop()
{
    if (
        !running
    )
    {
        return;
    }


    running =
        false;


    if (
        thread.joinable()
    )
    {
        thread.detach();
    }
}


// ============================================================
// Input thread
// ============================================================

void Console::InputThread()
{
    std::string command;


    while (
        running
    )
    {
        if (
            std::getline(
                std::cin,
                command
            )
        )
        {
            std::lock_guard<std::mutex>
                lock(
                    commandMutex
                );


            commands.push(
                command
            );
        }
    }
}


// ============================================================
// Has command
// ============================================================

bool Console::HasCommand()
{
    std::lock_guard<std::mutex>
        lock(
            commandMutex
        );


    return
        !commands.empty();
}


// ============================================================
// Pop command
// ============================================================

std::string Console::PopCommand()
{
    std::lock_guard<std::mutex>
        lock(
            commandMutex
        );


    if (
        commands.empty()
    )
    {
        return {};
    }


    std::string command =
        commands.front();


    commands.pop();


    return command;
}
