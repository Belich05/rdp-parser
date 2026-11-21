

set(LIB_NAME "calc")

add_library(${LIB_NAME} STATIC calculator.cpp calculator.h)

target_include_directories( ${LIB_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_compile_options(${LIB_NAME} PRIVATE -Wall -Wextra -Wconversion -Wsign-conversion -g)


target_compile_options(${LIB_NAME} PUBLIC
        -fsanitize=address,undefined)

target_link_options(${LIB_NAME} PUBLIC -fsanitize=address,undefined)
