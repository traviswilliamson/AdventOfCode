#include "1.hpp"
#include <algorithm>
#include <functional>
#include <ranges>
#include <string>
#include <string_view>
#include <charconv>
#include <unordered_map>
#include "../console.hpp"

void day1::first(std::string &data) {
    std::unordered_map<short, short> map;
    for (const auto& val : data
        | std::views::split('\n')
        | std::views::filter([](auto&& r) { return !r.empty(); })
        | std::views::transform([](auto&& range) {
            std::string_view view(range.begin(), range.end());
            short ret = 0;
            std::from_chars(view.data(), view.data() + view.size(), ret);
            return ret;
        })) {
        map[val]++;
    }

    // Find the biggest 3
    std::pair<short, short> vec[3];
    std::ranges::partial_sort_copy(
        map, vec, std::ranges::greater{},
        &decltype(map)::value_type::second, &std::pair<short, short>::second);

    console::logSuccess(std::to_string(std::ranges::fold_left_first(vec | std::views::transform(&std::pair<short, short>::first), std::multiplies<>{}).value()));
}

void day1::second(std::string &data) {
    std::unordered_map<short, short> map;
    for (const auto& val : data
        | std::views::split('\n')
        | std::views::filter([](auto&& r) { return !r.empty(); })
        | std::views::transform([](auto&& range) {
            std::string_view view(range.begin(), range.end());
            short ret = 0;
            std::from_chars(view.data(), view.data() + view.size(), ret);
            return ret;
        })) {
        map[val]++;
    }

    // Find the smallest 3
    std::pair<short, short> vec[3];
    std::ranges::partial_sort_copy(
        map, vec, std::ranges::less{},
        &decltype(map)::value_type::second, &std::pair<short, short>::second);

    console::logSuccess(std::to_string(std::ranges::fold_left_first(vec | std::views::transform(&std::pair<short, short>::first), std::multiplies<>{}).value()));
}
