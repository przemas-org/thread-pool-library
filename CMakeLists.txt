cmake_minimum_required(VERSION 3.15)
project(thread_lib CXX)

add_library(${PROJECT_NAME} src/mylib.cpp)
target_include_directories(${PROJECT_NAME} PUBLIC include)

set_target_properties(${PROJECT_NAME} PROPERTIES PUBLIC_HEADER "include/mylib.h")
install(TARGETS ${PROJECT_NAME})
