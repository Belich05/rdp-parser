cmake_minimum_required(VERSION 3.15)

SET(CMAKE_CXX_STANDARD 20)
SET(CMAKE_CXX_STANDARD_REQUIRED ON)

project(Calc LANGUAGES CXX)


enable_testing()

add_subdirectory(src)
add_subdirectory(app)
add_subdirectory(tests)
