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
                std::span<std::string_view>(runArgs)};
    } catch (std::system_error& e) {
        std::println(stderr, "{}", e.what());
        return -1;
    }

    // Only returns none when subprocess status is unknown
    // so we assume its running or we should've encountered
    // an error sooner
    std::optional<bool> status = std::nullopt;
    while(!status.has_value() || status.value()) {
        status = process.isRunning();
    }

    return 0;
}