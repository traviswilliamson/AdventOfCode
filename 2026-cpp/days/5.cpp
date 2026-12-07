#include "5.hpp"
#include <algorithm>
#include <functional>
#include <string>
#include <unordered_set>
#include <array>

constexpr int to_oct(int val) {
    int ret = 0, place = 1;
    while(val != 0) {
        ret += place * (val % 8);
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

            // Backspace (/ 10)
            new_val = val / 10;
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

constexpr int LIMIT = 10000;

constexpr int solve() {
    std::array<bool, LIMIT> seen{};
    std::array<int, LIMIT> stack{};   // each value is pushed at most once
    int top = 0;
    int sum = 0;

    auto visit = [&](int v) {
        if (v < LIMIT && !seen[v]) {
            seen[v] = true;
            sum += v;
            stack[top++] = v;
        }
    };

    visit(0);
    while (top > 0) {
        const int val = stack[--top];
        visit(to_oct(val));
        visit(replace_digit(val, 1, 9));
        visit(val * 9);
        visit(val * 5);
        visit(val / 3);
        visit(val * 10 + 6);
        visit(val / 10);
        visit(val * 10 + 9);
        visit(replace_digit(val, 0, 2));
    }
    return sum;
}

template <auto Value>
constexpr void print_value() {
    static_assert(sizeof(Value) == 0, "Inspect Value in the error output below");
}

std::string day5::second(std::string& data) {
    static constexpr int answer = solve();
    // print_value<answer>(); // Uncomment for compile-time output
    return std::to_string(answer);
}
