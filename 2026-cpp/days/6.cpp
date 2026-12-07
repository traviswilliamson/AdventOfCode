#include "6.hpp"
#include <charconv>
#include <string>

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
        for (short f = 0; f < graph[grid[i][0]][0]; f++) {
            short val = graph[grid[i][0]][f + 1];
            if(!read[val] && graph[val][0] < 4) {
                // Place it to the right
                grid[i + 1][0] = val;
                read[val] = true;
                break;
            }
        }

        // Place the rest of the unread friends below the i,j node
        for (short j = 0; j <= i; j++) {
            for (short f = 0; f < graph[grid[i - j][j]][0]; f++) {
                short val = graph[grid[i - j][j]][f + 1];
                if(!read[val]) {
                    // Place it below
                    grid[i - j][j + 1] = val;
                    read[val] = true;
                    break;
                }
            }
        }
    }

    // Return the center
    return std::to_string(grid[20][20]);
}

std::string day6::second(std::string& data) {
    // TODO: Repeat part 1, but place the whole grid
    // Do that for each corner, and each of it's two neighbors (8 orientations)
    // Check conditions along the way
    // Keep track of where 2026 (0) was placed
    // If grid placement is valid, return 2026 location
    return "";
}
