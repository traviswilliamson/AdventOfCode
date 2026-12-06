#include "5.hpp"
#include <algorithm>
#include <functional>
#include <string>
#include <unordered_set>

constexpr int to_oct(int val) {
    int ret = 0;
    int place = 1;
    while(val != 0) {
        int rem = val % 8;
        ret += place * rem;
        val /= 8;
        place *= 10;
    }
    return ret;
}

constexpr int replace_digit(int val, int old_digit, int new_digit) {
    if (val == 0 && old_digit == 0) return new_digit;
    int ret = 0;
    int place = 1;
    while(val != 0) {
        int rem = val % 10;
        if (rem == old_digit) rem = new_digit;
        ret += place * rem;
        val /= 10;
        place *= 10;
    }
    return ret;
}

constexpr int append(int val, int digit) {
    return (val * 10) + digit;
}

std::string day5::first(std::string& data) {
    // Encode each operation
    // Working set, start as { 0 }
    // Three times, do all ops on working set, add to results & working set
    // If already part of results, don't add to working set
    std::unordered_set<int> to_process { 0 };
    std::unordered_set<int> todo_next;
    std::unordered_set<int> results { 0 };

    for (std::size_t i = 0; i < 3; i++) {
        for (auto val : to_process) {
            int new_val;
            // Dec -> Oct
            new_val = to_oct(val);
            if(results.insert(new_val).second) todo_next.insert(new_val);

            // Replace 1 w/ 9
            new_val = replace_digit(val, 1, 9);
            if(results.insert(new_val).second) todo_next.insert(new_val);

            // Multiply by 9
            new_val = val * 9;
            if(results.insert(new_val).second) todo_next.insert(new_val);

            // Multiply by 5
            new_val = val * 5;
            if(results.insert(new_val).second) todo_next.insert(new_val);

            // Divide by 3
            new_val = val / 3;
            if(results.insert(new_val).second) todo_next.insert(new_val);

            // Append 6
            new_val = append(val, 6);
            if(results.insert(new_val).second) todo_next.insert(new_val);

            // Backspace (mod 10)
            new_val = val % 10;
            if(results.insert(new_val).second) todo_next.insert(new_val);

            // Append 9
            new_val = append(val, 9);
            if(results.insert(new_val).second) todo_next.insert(new_val);

            // Replace 0 w/ 2
            new_val = replace_digit(val, 0, 2);
            if(results.insert(new_val).second) todo_next.insert(new_val);
        }
        to_process = todo_next;
        todo_next.clear();
    }

    return std::to_string(std::ranges::fold_left_first(results, std::plus<>{}).value());
}

std::string day5::second(std::string& data) {
    // Encode each operation
    // Working set, start as { 0 }
    // Do all ops on working set, add to results & working set
    // If already part of results, don't add to working set
    // Until no new values to process
    std::unordered_set<int> to_process { 0 };
    std::unordered_set<int> todo_next;
    std::unordered_set<int> results { 0 };

    do {
        for (auto val : to_process) {
            int new_val;
            // Dec -> Oct
            new_val = to_oct(val);
            if(new_val < 10000 && results.insert(new_val).second) todo_next.insert(new_val);

            // Replace 1 w/ 9
            new_val = replace_digit(val, 1, 9);
            if(results.insert(new_val).second) todo_next.insert(new_val);

            // Multiply by 9
            new_val = val * 9;
            if(new_val < 10000 && results.insert(new_val).second) todo_next.insert(new_val);

            // Multiply by 5
            new_val = val * 5;
            if(new_val < 10000 && results.insert(new_val).second) todo_next.insert(new_val);

            // Divide by 3
            new_val = val / 3;
            if(results.insert(new_val).second) todo_next.insert(new_val);

            // Append 6
            new_val = append(val, 6);
            if(new_val < 10000 && results.insert(new_val).second) todo_next.insert(new_val);

            // Backspace (mod 10)
            new_val = val % 10;
            if(results.insert(new_val).second) todo_next.insert(new_val);

            // Append 9
            new_val = append(val, 9);
            if(new_val < 10000 && results.insert(new_val).second) todo_next.insert(new_val);

            // Replace 0 w/ 2
            new_val = replace_digit(val, 0, 2);
            if(results.insert(new_val).second) todo_next.insert(new_val);
        }
        to_process = todo_next;
        todo_next.clear();
    } while (!to_process.empty());

    return std::to_string(std::ranges::fold_left_first(results, std::plus<>{}).value());
}
