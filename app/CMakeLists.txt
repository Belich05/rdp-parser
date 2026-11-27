
set(APP_NAME "calculator_app")
add_executable(${APP_NAME} main.cpp)

target_link_libraries(${APP_NAME} PRIVATE calc)
target_link_libraries(${APP_NAME} PUBLIC magic_enum::magic_enum)