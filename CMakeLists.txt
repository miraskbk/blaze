cmake_minimum_required(VERSION 3.23)
project(blaze)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(blaze
        src/tokenizer.hpp
        src/tokenizer.cpp
        src/generation.cpp
        src/generation.hpp
        src/parser.cpp
        src/parser.hpp)
target_sources(blaze
    PRIVATE
        src/main.cpp
)


