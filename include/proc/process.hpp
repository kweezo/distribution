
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
        
        //Uses wstatus to determine if process still runing
        bool isRunning();
    private:
        //Updates wstatus - process state
        void updateState();

        void spawnProc(std::string_view programPath, std::span<std::string_view> programArgs);

        pid_t m_pid;
        int m_wstatus;
};