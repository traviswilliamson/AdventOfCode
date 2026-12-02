#include "console.hpp"
#include "day.hpp"
#include "days/1.hpp"
#include "days/2.hpp"
#include "days/3.hpp"
#include "days/4.hpp"
#include "days/5.hpp"
#include "days/6.hpp"
#include "days/7.hpp"
#include "days/8.hpp"
#include "days/9.hpp"
#include "days/10.hpp"
#include "days/11.hpp"
#include "days/12.hpp"
#include "server.hpp"
#include "timer.hpp"
#include <string>

int main() {
    console::logSuccess("Alright alright alright, here we go");

    auto day = day::read();

    auto res = server::fetchData(day.day);
    if (!res.success) {
        return -1;
    }

    Timer timer; // On exit, will print elapsed time
    switch(day.day) {
        case 1:
            day.partOne ? day1::first(res.data) : day1::second(res.data);
            break;
        case 2:
            day.partOne ? day2::first(res.data) : day2::second(res.data);
            break;
        case 3:
            day.partOne ? day3::first(res.data) : day3::second(res.data);
            break;
        case 4:
            day.partOne ? day4::first(res.data) : day4::second(res.data);
            break;
        case 5:
            day.partOne ? day5::first(res.data) : day5::second(res.data);
            break;
        case 6:
            day.partOne ? day6::first(res.data) : day6::second(res.data);
            break;
        case 7:
            day.partOne ? day7::first(res.data) : day7::second(res.data);
            break;
        case 8:
            day.partOne ? day8::first(res.data) : day8::second(res.data);
            break;
        case 9:
            day.partOne ? day9::first(res.data) : day9::second(res.data);
            break;
        case 10:
            day.partOne ? day10::first(res.data) : day10::second(res.data);
            break;
        case 11:
            day.partOne ? day11::first(res.data) : day11::second(res.data);
            break;
        case 12:
            day.partOne ? day12::first(res.data) : day12::second(res.data);
            break;
        default:
            console::logErrorWithHighlight("Invalid day ", std::to_string(day.day), "");
            return -1;
    }
}
