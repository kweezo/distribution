#pragma once

#include <optional>
#include <string>
#include <span>
#include <system_error>

class Process {
    public:
        Process();

        /**
         * @param programPath: path to the program you want to spawn
         * @param programArgs: program arguments
         * @param trace : whether the process should use ptrace
         */
        Process(std::string_view programPath, std::span<std::string_view> programArgs);

        Process(Process&) = delete;
        Process(Process&&) noexcept;

        void operator=(Process&&) noexcept;

        ~Process();
        
        // Uses wstatus to determine if process still running
        // Returns nullopt if there hasn't been an update yet
        std::optional<bool> isRunning();

        pid_t getPid() const noexcept;
    private:
        // Updates wstatus - process state
        // Returns whether an update was made
        void updateState();

        void spawnProc(std::string_view programPath, std::span<std::string_view> programArgs);

        pid_t m_pid;

        // We need this whole thing because WNOHANG returns immediately
        // without setting wstatus, but zeroed out wstatus means the process
        // exited, so we need a way to tell whether wstatus has been updated at all
        // so we only set it to something once waitpid actually does something
        std::optional<int> m_wstatus;
};