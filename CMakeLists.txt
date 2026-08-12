cmake_minimum_required(VERSION 3.16)

project(matching_engine VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(match-engine-test src/main.cpp)
target_include_directories(match-engine-test PRIVATE include)

#benchmark

