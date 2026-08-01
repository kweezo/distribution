#include <cstring>
#include <print>
#include <vector>

#include "proc/process.hpp"

int main(int argc, const char** argv) {
    std::vector<std::string_view> runArgs;
    runArgs.reserve(argc - 1);

    for(size_t i = 2; i < runArgs.capacity(); i++) {
        runArgs.emplace_back(
            argv[i]
        );
    }

    Process process = Process();

    try {
        process = {
                std::string_view(argv[1]),
                std::span<std::string_view>(runArgs),
                true};
    } catch (std::system_error& e) {
        std::println(stderr, "{}", e.what());
        return -1;
    }

    while(process.isRunning());

    return 0;
}