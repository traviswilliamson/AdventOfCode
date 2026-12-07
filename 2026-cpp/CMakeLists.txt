cmake_minimum_required(VERSION 3.10)

project(AdventOfCode)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(cpr CONFIG REQUIRED)

add_executable(AdventOfCode)

target_sources(AdventOfCode PRIVATE
  main.cpp
  server.cpp
  days/1.cpp
  days/2.cpp
  days/3.cpp
  days/4.cpp
  days/5.cpp
  days/6.cpp
  days/7.cpp
  days/8.cpp
  days/9.cpp
  days/10.cpp
  days/11.cpp
  days/12.cpp)

target_link_libraries(AdventOfCode PRIVATE cpr::cpr)

target_compile_options(AdventOfCode PRIVATE -fconstexpr-steps=5000000)
