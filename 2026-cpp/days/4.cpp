#include "4.hpp"
#include <cstddef>
#include <ranges>
#include <string>
#include "../console.hpp"

std::string day4::first(std::string& data) {
    std::string_view data_view = data;
    int total_instructions = 0;
    size_t line_start = 0;
    while (line_start < data.size()) {
        size_t line_end = data.find('\n', line_start);
        std::string_view line = data_view.substr(line_start, line_end - line_start - 1); // Skip the \r at the end

        size_t pattern_size = 1;
        for (pattern_size = 1; pattern_size < line.size(); pattern_size++) {
            std::string pattern = std::string(line.substr(0, pattern_size));
            // console::logWarning(pattern);
            std::size_t i;
            for (i = pattern_size; i < line.size(); i++) {
                char test = line[i];
                char pattern_match = pattern[i % pattern_size];
                if (test != '?' && pattern_match != '?' && test != pattern_match)
                    break; // Pattern failed, move on
                if (test != '?' && pattern_match == '?')
                    pattern[i % pattern_size] = test; // Update the pattern we're checking against
            }
            if (i == line.size())
                break; // Pattern succeeded!
        }
        // console::logInfo(std::string(line));
        // console::logQuestion(std::to_string(pattern_size));
        total_instructions += pattern_size;
        line_start = line_end + 1;
    }
    return std::to_string(total_instructions);
}

std::string day4::second(std::string& data) {
    // TODO
    return "";
}
