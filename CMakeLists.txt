cmake_minimum_required(VERSION 4.0)
project(MemProfiler)

set(CMAKE_CXX_STANDARD 20)

add_library(MemProfiler STATIC src/MemProfiler.cpp)
