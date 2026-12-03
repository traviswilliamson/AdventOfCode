#include "3.hpp"

std::string day3::first(std::string &data) {
    unsigned short row = 0;
    unsigned short column = 0;
    // TODO: set
    for (char& c : data) {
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
                // TODO
                for (unsigned short walk = 0; walk <= min(row, column); walk++) {
                    // Walk up, check for squares
                }
                // Add to set
                column++;
                break;
        }
    }
    return "";
}

std::string day3::second(std::string &data) {
    // TODO
    return "";
}
