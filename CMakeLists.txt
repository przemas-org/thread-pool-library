cmake_minimum_required(VERSION 3.15)
project(thread_lib CXX)

add_library(${PROJECT_NAME} src/thread_pool.cpp)
target_include_directories(${PROJECT_NAME} PUBLIC include)

if (WITH_TRACY)
    message(STATUS "Tracy enabled")
    find_package(Tracy REQUIRED)
    target_link_libraries(${PROJECT_NAME} PUBLIC Tracy::TracyClient )
    target_compile_definitions(${PROJECT_NAME} PRIVATE WITH_TRACY)
else()
    message(STATUS "Tracy disabled")
endif()

set_target_properties(${PROJECT_NAME} PROPERTIES PUBLIC_HEADER "include/thread_pool.h")
install(TARGETS ${PROJECT_NAME})
