cmake_minimum_required(VERSION 3.15)
project(LLBase64 VERSION 1.0 LANGUAGES CXX)

# Require C++11 for std::uint64_t and standard vectors
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 1. Create a library out of your implementation
add_library(ll_base64
    base64.cpp
    base64.h
)