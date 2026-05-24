cmake_minimum_required(VERSION 3.10)

project(SplitEngine)

set(CMAKE_CXX_STANDARD 17)

include_directories(include)

add_executable(
    split_engine

    src/main.cpp
    src/ExpenseCalculator.cpp
    src/SettlementCalculator.cpp
)