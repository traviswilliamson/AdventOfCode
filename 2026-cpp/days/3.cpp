#include "3.hpp"
#include <string>

std::string day3::first(std::string& data) {
    unsigned short row = 0;
    unsigned short column = 0;
    unsigned int tree_squares = 0;
    bool trees[150][150] = {};
    for (const char& c : data) {
        switch (c) {
            case '\n': // New row
                row++;
                column = 0;
                break;
            case '\r': // Accursed Windows
                break;
            case '.': // Empty
                column++;
                break;
            case '#': // Tree
                for (unsigned short walk = 1; walk <= std::min(row, column); walk++) {
                    // Walk up, check for squares
                    if(trees[row - walk][column]
                        && trees[row][column - walk]
                        && trees[row - walk][column - walk]) {
                        tree_squares++;
                    }
                }
                // Add to set
                trees[row][column] = true;
                column++;
                break;
        }
    }
    return std::to_string(tree_squares);
}

std::string day3::second(std::string& data) {
    unsigned short row = 0;
    unsigned short column = 0;
    unsigned int tree_squares = 0;
    bool trees[150][150] = {};
    for (const char& c : data) {
        switch (c) {
            case '\n': // New row
                row++;
                column = 0;
                break;
            case '\r': // Accursed Windows
                break;
            case '.': // Empty
                column++;
                break;
            case '#': // Tree
                for (unsigned short walk = 1; walk <= std::min(row, column); walk++) {
                    for(unsigned short sidestep = 0; sidestep <= std::min(row - walk, 149 - column); sidestep++) {
                        // Walk up, check for squares
                        if(trees[row - walk][column + sidestep]
                            && trees[row - sidestep][column - walk]
                            && trees[row - walk - sidestep][column - walk + sidestep]) {
                            tree_squares++;
                        }
                    }
                }
                // Add to set
                trees[row][column] = true;
                column++;
                break;
        }
    }
    return std::to_string(tree_squares);
}
