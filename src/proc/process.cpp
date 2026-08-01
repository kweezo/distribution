#include "proc/process.hpp"

#include <cerrno>
#include <vector>
#include <print>
#include <unistd.h>

Process::Process():
 m_pid(0) {

}

Process::Process(std::string_view programPath, std::span<std::string_view> programArgs) {
    spawnProc(programPath, programArgs);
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

    //This will only ever get executed if there is an error
    exit(errno);
}