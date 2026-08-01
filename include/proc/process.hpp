
#include <string>
#include <span>
#include <system_error>

class Process {
    public:
        Process();
        Process(std::string_view programPath, std::span<std::string_view> programArgs);
        
        void spawnProc(std::string_view programPath, std::span<std::string_view> programArgs);
    private:

        pid_t m_pid;
};