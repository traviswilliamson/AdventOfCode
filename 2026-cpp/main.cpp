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

#ifdef NDEBUG
short runs = 5;
#else
short runs = 1;
#endif

int main() {
    console::logSuccess("Alright alright alright, here we go");

    auto day = day::read();

    auto res = server::fetchData(day.day);
    if (!res.success) {
        return -1;
    }

    std::string result;
    {
        Timer timer(runs); // On exit, will print elapsed time
        for (short i = 0; i < runs; i++) {
            result = [&]() -> std::string
            {
                switch(day.day) {
                    case 1: return day.partOne ? day1::first(res.data) : day1::second(res.data);
                    case 2: return day.partOne ? day2::first(res.data) : day2::second(res.data);
                    case 3: return day.partOne ? day3::first(res.data) : day3::second(res.data);
                    case 4: return day.partOne ? day4::first(res.data) : day4::second(res.data);
                    case 5: return day.partOne ? day5::first(res.data) : day5::second(res.data);
                    case 6: return day.partOne ? day6::first(res.data) : day6::second(res.data);
                    case 7: return day.partOne ? day7::first(res.data) : day7::second(res.data);
                    case 8: return day.partOne ? day8::first(res.data) : day8::second(res.data);
                    case 9: return day.partOne ? day9::first(res.data) : day9::second(res.data);
                    case 10: return day.partOne ? day10::first(res.data) : day10::second(res.data);
                    case 11: return day.partOne ? day11::first(res.data) : day11::second(res.data);
                    case 12: return day.partOne ? day12::first(res.data) : day12::second(res.data);
                    default:
                        console::logErrorWithHighlight("Invalid day ", std::to_string(day.day), "");
                        exit(-1);
                }
            }();
        }
    }
    console::logSuccess(result);
}
