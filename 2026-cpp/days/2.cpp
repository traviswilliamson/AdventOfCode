#include "2.hpp"
#include <cctype>
#include <cstdint>
#include <string>
#include <unordered_map>
#include <ranges>
#include "../console.hpp"

std::unordered_map<char, int_fast8_t> map {
    { 'r', 0 },
    { 'o', 1 },
    { 'y', 2 },
    { 'g', 3 },
    { 'b', 4 },
    { 'v', 5 }
};

void day2::first(std::string &data) {
    int_fast8_t current = 0;
    int_fast16_t dist = 0;
    for ( short v : data
        | std::views::filter([](char c) { return std::isalpha(c); })
        | std::views::transform([](char c) { return map[c]; })
    ) {
        if (current == v)
            dist += 6;
        else {
            int_fast8_t r = (v - current) % 6;
            dist += r < 0 ? r + 6 : r;
            current = v;
        }
    }
    console::logSuccess(std::to_string(dist));
}

void day2::second(std::string &data) {
    // Naive first pass
    // std::unordered_map<char, int_fast16_t> counts;
    // for ( char c : data | std::views::filter([](char c) { return std::isalpha(c); })) {
    //     counts[c]++;
    // }
    // console::logSuccess(std::to_string(std::ranges::fold_left_first(counts
    //     | std::views::transform([](auto kv) {
    //         return kv.second * 6;
    //     }), std::plus{}).value() - 5));

    // Smarter second pass
    // Windows machine, assume \n\r at the end
    console::logSuccess(std::to_string((data.size() - 2) * 6 - 5));
}
