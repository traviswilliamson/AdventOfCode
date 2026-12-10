#include "6.hpp"
#include <charconv>
#include <iostream>
#include <string>
#include <utility>

constexpr std::size_t GRID_SIZE = 41;
constexpr std::size_t GRAPH_SIZE = GRID_SIZE * GRID_SIZE;

std::string day6::first(std::string& data) {
    // Read into Nx4 adjacency list
    short graph[GRAPH_SIZE][5] = {}; // First element is the current size, rest is the adjacency list. Index is the node.
    short grid[GRID_SIZE][GRID_SIZE] = {};

    std::string_view data_view = data;
    size_t line_start = 0;
    while (line_start < data.size()) {
        // Lines are "X-Y,A,B" and may end after Y or A
        size_t line_end = data.find('\n', line_start);
        std::string_view line = data_view.substr(line_start, line_end - line_start - 1); // Skip the \r at the end, accursed Windows
        short from_node;
        auto res = std::from_chars(line.data(), line.data() + line.size(), from_node);
        // One of the inputs is 2026, change that to 0
        if (from_node == 2026) from_node = 0;
        do {
            short to_node;
            res = std::from_chars(res.ptr + 1, line.data() + line.size(), to_node);
            // One of the nodes is '2026', change that to 0
            if (to_node == 2026) to_node = 0;
            // Put into graph
            graph[from_node][graph[from_node][0] + 1] = to_node;
            graph[from_node][0]++;
            graph[to_node][graph[to_node][0] + 1] = from_node;
            graph[to_node][0]++;
        } while(*(res.ptr) != '\r');
        line_start = line_end + 1;
    }

    // Find a corner
    short corner = 0;
    for(; corner < GRAPH_SIZE; corner++) {
        if(graph[corner][0] == 2) {
            grid[0][0] = corner;
            break;
        }
    }

    // Keep track of read values
    bool read[GRAPH_SIZE] = {};
    read[corner] = true;
    // Read into sqrt(N)*sqrt(N) grid
    // Iterate down to the right
    // Stop at filling out center diagonal, don't care about the rest
    for (short i = 0; i < GRID_SIZE - 1; i++) {
        // Find which of the top row's two unread friends is on the edge/corner
        for (short f = 0; f < graph[grid[0][i]][0]; f++) {
            short val = graph[grid[0][i]][f + 1];
            if(!read[val] && graph[val][0] < 4) {
                // Place it to the right
                grid[0][i + 1] = val;
                read[val] = true;
                break;
            }
        }

        // Place the rest of the unread friends below the i,j node
        for (short j = 0; j <= i; j++) {
            for (short f = 0; f < graph[grid[j][i - j]][0]; f++) {
                short val = graph[grid[j][i - j]][f + 1];
                if(!read[val]) {
                    // Place it below
                    grid[j + 1][i - j] = val;
                    read[val] = true;
                    break;
                }
            }
        }
    }

    // Return the center
    return std::to_string(grid[20][20]);
}

static void printGrid(short (&grid)[GRID_SIZE][GRID_SIZE]) {
    for (short i = 0; i < GRID_SIZE; i++) {
        std::string line = "";
        for(short j = 0; j < GRID_SIZE; j++) {
            if(grid[i][j] == 1 || grid[i][j] == 2 || grid[i][j] == 3 || grid[i][j] == 0) std::cout << "\033[36m";
            std::cout << std::format("{:<5}", grid[i][j]);
            if(grid[i][j] == 1 || grid[i][j] == 2 || grid[i][j] == 3 || grid[i][j] == 0) std::cout << "\033[0m";
        }
        std::cout << std::endl;
    }
}

template <typename T1, typename T2>
constexpr auto operator-(const std::pair<T1, T2>& lhs, const std::pair<T1, T2>& rhs) {
    return std::make_pair(lhs.first - rhs.first, lhs.second - rhs.second);
}

template <typename T1, typename T2>
constexpr auto operator+(const std::pair<T1, T2>& lhs, const std::pair<T1, T2>& rhs) {
    return std::make_pair(lhs.first + rhs.first, lhs.second + rhs.second);
}

static std::pair<short, short> rotate(std::pair<short, short> input, short numRotations) {
    switch(numRotations) {
        case 0:
            return input;
        case 1:
            return std::pair(GRID_SIZE - 1 - input.second, input.first);
        case 2:
            return std::pair(GRID_SIZE - 1 - input.first, GRID_SIZE - 1 - input.second);
        case 3:
            return std::pair(input.second, GRID_SIZE - 1 - input.first);
    }
    return input; // Don't get here
}

static std::pair<short, short> flip(std::pair<short, short> input, short numFlips) {
    if (numFlips > 0)
        return std::pair(input.second, input.first);
    return input;
}

std::string day6::second(std::string& data) {
    // Read into Nx4 adjacency list
    short graph[GRAPH_SIZE][5] = {}; // First element is the current size, rest is the adjacency list. Index is the node.
    short grid[GRID_SIZE][GRID_SIZE] = {};

    std::string_view data_view = data;
    size_t line_start = 0;
    while (line_start < data.size()) {
        // Lines are "X-Y,A,B" and may end after Y or A
        size_t line_end = data.find('\n', line_start);
        std::string_view line = data_view.substr(line_start, line_end - line_start - 1); // Skip the \r at the end, accursed Windows
        short from_node;
        auto res = std::from_chars(line.data(), line.data() + line.size(), from_node);
        // One of the inputs is 2026, change that to 0
        if (from_node == 2026) from_node = 0;
        do {
            short to_node;
            res = std::from_chars(res.ptr + 1, line.data() + line.size(), to_node);
            // One of the nodes is '2026', change that to 0
            if (to_node == 2026) to_node = 0;
            // Put into graph
            graph[from_node][graph[from_node][0] + 1] = to_node;
            graph[from_node][0]++;
            graph[to_node][graph[to_node][0] + 1] = from_node;
            graph[to_node][0]++;
        } while(*(res.ptr) != '\r');
        line_start = line_end + 1;
    }

    // Find a corner
    short corner = 0;
    for(; corner < GRAPH_SIZE; corner++) {
        if(graph[corner][0] == 2) {
            grid[0][0] = corner;
            break;
        }
    }

    // Keep track of these placements
    std::pair one_pos(0,0);
    std::pair two_pos(0,0);
    std::pair three_pos(0,0);
    std::pair target_pos(0,0);

    // Keep track of read values
    bool read[GRAPH_SIZE] = {};
    read[corner] = true;
    // Read into sqrt(N)*sqrt(N) grid
    // Iterate down to the right
    // First half
    for (short i = 0; i < GRID_SIZE - 1; i++) {
        // Find which of the top row's two unread friends is on the edge/corner
        for (short f = 0; f < graph[grid[0][i]][0]; f++) {
            short val = graph[grid[0][i]][f + 1];
            if(!read[val] && graph[val][0] < 4) {
                // Place it to the right
                grid[0][i + 1] = val;
                read[val] = true;
                switch(val) {
                    case 1:
                        one_pos = std::pair(0, i + 1);
                        break;
                    case 2:
                        two_pos = std::pair(0, i + 1);
                        break;
                    case 3:
                        three_pos = std::pair(0, i + 1);
                        break;
                    case 0:
                        target_pos = std::pair(0, i + 1);
                        break;
                    default:
                        break;
                }
                break;
            }
        }

        // Place the rest of the unread friends below the i,j node
        for (short j = 0; j <= i; j++) {
            for (short f = 0; f < graph[grid[j][i - j]][0]; f++) {
                short val = graph[grid[j][i - j]][f + 1];
                if(!read[val]) {
                    // Place it below
                    grid[j + 1][i - j] = val;
                    read[val] = true;
                    switch(val) {
                        case 1:
                            one_pos = std::pair(j + 1, i - j);
                            break;
                        case 2:
                            two_pos = std::pair(j + 1, i - j);
                            break;
                        case 3:
                            three_pos = std::pair(j + 1, i - j);
                            break;
                        case 0:
                            target_pos = std::pair(j + 1, i - j);
                            break;
                        default:
                            break;
                    }
                    break;
                }
            }
        }
    }

    // Place grid, second half
    for (short i = 0; i < GRID_SIZE - 1; i++) {
        // Place the rest of the unread friends below
        for (short j = GRID_SIZE - 1; j > i; j--) {
            for (short f = 0; f < graph[grid[i + GRID_SIZE - 1 - j][j]][0]; f++) {
                short val = graph[grid[i + GRID_SIZE - 1 - j][j]][f + 1];
                if(!read[val]) {
                    // Place it below
                    grid[i + GRID_SIZE - j][j] = val;
                    read[val] = true;
                    switch(val) {
                        case 1:
                            one_pos = std::pair(i + GRID_SIZE - j, j);
                            break;
                        case 2:
                            two_pos = std::pair(i + GRID_SIZE - j, j);
                            break;
                        case 3:
                            three_pos = std::pair(i + GRID_SIZE - j, j);
                            break;
                        case 0:
                            target_pos = std::pair(i + GRID_SIZE - j, j);
                            break;
                        default:
                            break;
                    }
                    break;
                }
            }
        }
    }

    // printGrid(grid);

    static constexpr auto ONE = std::pair<short, short>(47, 30);
    static constexpr auto TWO = std::pair<short, short>(29, 59);
    static constexpr auto THREE = std::pair<short, short>(56, 35);

    // Find the orientation that satisfies those vectors between those positions
    short rotations = 0;
    short flips = 0;
    auto offset = std::pair<short, short>(0,0);
    [&]() { // Nice way of getting out of nested for loop
        for (rotations = 0; rotations < 4; rotations++) {
            for (flips = 0 ; flips <= 1; flips++) {
                auto transformed_one = rotate(flip(one_pos, flips), rotations);
                auto transformed_two = rotate(flip(two_pos, flips), rotations);
                auto transformed_three = rotate(flip(three_pos, flips), rotations);
                if(transformed_two - transformed_one == TWO - ONE && transformed_three - transformed_one == THREE - ONE) {
                    offset = ONE - transformed_one;
                    return;
                }
            }
        }
    }();

    auto transformed_transposed_target = rotate(flip(target_pos, flips), rotations) + offset;

    // Return the center
    return std::format("{},{}", transformed_transposed_target.first, transformed_transposed_target.second);
}
