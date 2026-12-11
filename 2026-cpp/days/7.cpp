#include "7.hpp"
#include <charconv>
#include <format>
#include <string_view>
#include <unordered_map>
#include <utility>

constexpr auto INPUT_SIZE = 800;

struct field {
    enum {location, offset, between} type;
    std::pair<int, int> val;
    std::string_view term1, term2;
};

static auto parse_pair(std::string_view& input) -> std::pair<int, int> {
    int x;
    int y;
    if(input.front() == '+') input.remove_prefix(1);
    auto res = std::from_chars(input.data(), input.data() + input.size(), x);
    input.remove_prefix(res.ptr - input.data() + 1);
    if(input.front() == '+') input.remove_prefix(1);
    res = std::from_chars(input.data(), input.data() + input.size(), y);
    input.remove_prefix(res.ptr - input.data());
    return std::pair(x, y);
}

template <typename T1, typename T2>
constexpr auto operator+(const std::pair<T1, T2>& lhs, const std::pair<T1, T2>& rhs) {
    return std::make_pair(lhs.first + rhs.first, lhs.second + rhs.second);
}

template <typename T1, typename T2, typename S>
auto operator/(const std::pair<T1, T2>& p, const S& scalar) {
    return std::pair{p.first / scalar, p.second / scalar};
}

static auto get_val(std::unordered_map<std::string_view, field>& terms, std::string_view key) -> std::pair<int, int>{
    auto& base = terms.at(key);
    switch(base.type) {
        case field::location:
            // Nothing to do
            break;
        case field::offset:
            base.val = get_val(terms, base.term1) + base.val;
            break;
        case field::between:
            base.val = (get_val(terms, base.term1) + get_val(terms, base.term2)) / 2;
            break;
    }
    return base.val;
}

std::string day7::first(std::string& data) {
    std::unordered_map<std::string_view, field> terms;
    terms.reserve(INPUT_SIZE);

    // Parse input
    std::string_view data_view = data;
     while(!data_view.empty()) {
        auto line_end = data_view.find('\n');
        auto line = data_view.substr(0, line_end - 1); // Handle \r, accursed Windows
        data_view.remove_prefix(line_end + 1);

        size_t pos = line.find(' ');
        auto id = line.substr(0, pos);
        line.remove_prefix(pos + 4); // Advance past " is "

        field parsed_field;
        switch(line.front()) {
            case 'a': // "at" in "A is at 10606,13707"
                line.remove_prefix(3);
                parsed_field.val = parse_pair(line);
                parsed_field.type = field::location;
                break;
            case 'b': // "between" in "SHOVEL is between F and C"
                line.remove_prefix(8);
                pos = line.find(' ');
                parsed_field.term1 = line.substr(0, pos);
                parsed_field.term2 = line.substr(pos + 5); // Advance past " and "
                parsed_field.type = field::between;
                break;
            default: // "+17,-161" in "B is +17,-161 from A"
                parsed_field.val = parse_pair(line);
                parsed_field.term1 = line.substr(6); // Advance past " from "
                parsed_field.type = field::offset;
                break;
        }
        terms.insert_or_assign(id, parsed_field);
    }

    return std::format("{}", get_val(terms, "SHOVEL"));
}

std::string day7::second(std::string& data) {
    // TODO: Make system of equations, Gaussian reduce
    std::unordered_map<std::string_view, field> terms;
    terms.reserve(INPUT_SIZE);

    // TODO: BE WARNED, IDs CAN BE DEFINED MULTIPLE TIMES. Pretty sure there's substitution going on

    // Parse input
    std::string_view data_view = data;
    while(!data_view.empty()) {
        auto line_end = data_view.find('\n');
        auto line = data_view.substr(0, line_end - 1); // Handle \r, accursed Windows
        data_view.remove_prefix(line_end + 1);

        size_t pos = line.find(' ');
        auto id = line.substr(0, pos);
        line.remove_prefix(pos + 4); // Advance past " is "

        field parsed_field;
        switch(line.front()) {
            case 'a': // "at" in "A is at 10606,13707"
                line.remove_prefix(3);
                parsed_field.val = parse_pair(line);
                parsed_field.type = field::location;
                break;
            case 'b': // "between" in "SHOVEL is between F and C"
                line.remove_prefix(8);
                pos = line.find(' ');
                parsed_field.term1 = line.substr(0, pos);
                parsed_field.term2 = line.substr(pos + 5); // Advance past " and "
                parsed_field.type = field::between;
                break;
            default: // "+17,-161" in "B is +17,-161 from A"
                parsed_field.val = parse_pair(line);
                parsed_field.term1 = line.substr(6); // Advance past " from "
                parsed_field.type = field::offset;
                break;
        }
        terms.insert_or_assign(id, parsed_field);
    }

    return std::format("{}", get_val(terms, "X"));
}
