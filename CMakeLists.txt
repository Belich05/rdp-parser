cmake_minimum_required(VERSION 3.15)
project(Calc LANGUAGES CXX)

add_executable(calc calculator.cpp)
target_compile_features(calc PRIVATE cxx_std_20)
target_compile_options(calc PRIVATE -Wall -Wextra -Wconversion -Wsign-conversion
                                    -fsanitize=address,undefined -g)
target_link_options(calc PRIVATE -fsanitize=address,undefined)
