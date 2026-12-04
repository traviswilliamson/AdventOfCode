#include "console.hpp"
#include <chrono>
#include <format>

struct Timer {
    std::chrono::steady_clock::time_point start;
    short runs;

    Timer(short runs) : start(std::chrono::steady_clock::now()), runs(runs) {}

    ~Timer() {
        auto end = std::chrono::steady_clock::now();
        console::logInfo(std::format("Elapsed time over {:d} runs: {:%T}", runs, (end - start) / runs));
    }
};
