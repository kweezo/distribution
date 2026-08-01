#include "proc/process.hpp"

#include <cerrno>
#include <print>
#include <stdexcept>
#include <vector>

#include <signal.h>
#include <unistd.h>
#include <sys/ptrace.h>
#include <sys/wait.h>

Process::Process():
 m_pid(0), m_wstatus(0) {

}

Process::Process(std::string_view programPath, std::span<std::string_view> programArgs):
 m_pid(0), m_wstatus(std::nullopt) {
    spawnProc(programPath, programArgs);
}

Process::Process(Process&& other) noexcept {
    m_pid = other.m_pid;
    m_wstatus = other.m_wstatus;

    other.m_pid = 0;
    other.m_wstatus = 0;
}

void Process::operator=(Process&& other) noexcept { 
    // I'd rather kill myself than violate DRY, so I just invoke the move constructor
    // instead of repeating the code haha, semantically probably the cleanest way too
    // although its ugly
    new(this) Process(std::forward<Process&&>(other));
}

Process::~Process() {
    if (!m_pid){
        return;
    }

    // The process should've ended gracefully earlier
    // if it hasn't, tough luck
    // we discard the value cause what are we gonna do, throw an exception?
    std::ignore = kill(m_pid, SIGKILL);
}

void Process::spawnProc(std::string_view programPath, std::span<std::string_view> programArgs) {
    // Fork returns 0 if the current process is the child process
    // And the appropriate pid if its the parent process
    m_pid = fork();
    
    if (m_pid == -1) [[unlikely]] {
        throw std::system_error(
            std::error_code(
                errno,
                std::system_category()),
            "Failed to fork parent process");
    }

    /*
    * This is the parent process.
    * We should exit immediately as the child process has been spawned
    * and will handle the rest.
    */
    if (m_pid)  {
        return;
    }

    // We need to convert std::string_view to raw pointers for execve
    std::vector<char*> programArgsRawPtr;
    programArgsRawPtr.reserve(programArgs.size() + 1);

    for (const auto& arg : programArgs) {
        programArgsRawPtr.push_back(
            // Completely safe since the only reason execve doesnt use const is for compatibility
            const_cast<char*>(arg.data())
        );
    }

    // execve requires the array to be "terminated" by a null pointer
    programArgsRawPtr.emplace_back(nullptr);

    // This is now being executed by the child process
    // The current process will be replaced by the target program
    // We don't care about the return value because it only exits with -1 on failure
    std::ignore =   execve(
                    programPath.data(),
                    programArgsRawPtr.data(),
                    nullptr);

    // We couldn't launch the target process, exit with the appropriate error
    // So the parent process can do the cleanup
    // This will only ever get executed if there is an error
    exit(errno);
}

void Process::updateState() {
    if (!m_pid) [[unlikely]] {
        throw std::runtime_error("Tried to get process status from uninitalised object");
    }

    int wstatus = 0;

    //wstatus contains the process status, WNOHANG ensures we return immediately
    const int ret = waitpid(m_pid, &wstatus, WNOHANG);
    if (ret == -1) [[unlikely]] {
        throw std::system_error(
            std::error_code(
                errno,
                std::system_category()),
            "Failed to get process status"
        );
    }

    // waitpid returns the target pid only when it does something,
    // so that's the only time we update
    if(ret) {
        m_wstatus = wstatus;
    }
}

std::optional<bool> Process::isRunning() {
    if (!m_pid) [[unlikely]] {
        throw std::runtime_error("Tried to get process status from uninitalised object");
    }

    updateState();

    if (m_wstatus.has_value()) {
        return !(WIFEXITED(m_wstatus.value()) || WIFSIGNALED(m_wstatus.value()));
    } else {
        return std::nullopt;
    }
}

pid_t Process::getPid() const noexcept{
    return m_pid;
}