#include "8.hpp"
#include <charconv>

std::string day8::first(std::string& data) {
    // Parse input
    std::string_view data_view = data;
    auto line_end = data_view.find('\n');
    auto line = data_view.substr(0, line_end - 1); // Handle \r, accursed Windows
    data_view.remove_prefix(line_end + 1);

    size_t pos = line.find(' ');
    auto seed = line.substr(pos + 1, line.size() - pos - 1);

    line_end = data_view.find('\n');
    line = data_view.substr(0, line_end - 1); // Handle \r, accursed Windows
    data_view.remove_prefix(line_end + 1);
    pos = line.find(':');
    short start;
    std::from_chars(line.data() + pos + 2, line.end()._Unwrapped(), start);

    pos = data_view.find(':');
    short length;
    std::from_chars(data_view.data() + pos + 2, data_view.end()._Unwrapped(), length);

    // Generate password
    auto password = std::string(seed);
    for(int i = 1; password.size() < start + length; i++) {
        password += std::string(password.rbegin() + (password.size() - ((i - 1) * 2) - 1), password.rend() - i + 1);
    }

    return password.substr(start - 1, length);
}

std::string day8::second(std::string& data) {
    // Parse input
    std::string_view data_view = data;
    auto line_end = data_view.find('\n');
    auto line = data_view.substr(0, line_end - 1); // Handle \r, accursed Windows
    data_view.remove_prefix(line_end + 1);

    size_t pos = line.find(' ');
    auto seed = line.substr(pos + 1, line.size() - pos - 1);

    line_end = data_view.find('\n');
    line = data_view.substr(0, line_end - 1); // Handle \r, accursed Windows
    data_view.remove_prefix(line_end + 1);
    pos = line.find(':');
    unsigned long long start;
    std::from_chars(line.data() + pos + 2, line.end()._Unwrapped(), start);
    // start += 100000000000000; // Hmm. That's a lot of bytes. Don't do that.

    pos = data_view.find(':');
    unsigned long long length;
    std::from_chars(data_view.data() + pos + 2, data_view.end()._Unwrapped(), length);

    // Generate password
    // TODO: Do math, not this
    auto password = std::string(seed);
    // for(int i = 1; password.size() < start + length; i++) {
    //     password += std::string(password.rbegin() + (password.size() - ((i - 1) * 2) - 1), password.rend() - i + 1);
    // }

    return password.substr(start - 1, length);
}
