cmake_minimum_required(VERSION 3.13)
set(CMAKE_BUILD_TYPE Debug)
set(CMAKE_CXX_FLAGS_DEBUG "-g -O0")
set(CMAKE_CXX_STANDARD 23) # Enable the C++23 standard

Include(FetchContent)

project(shell-starter-cpp)

file(GLOB_RECURSE SOURCE_FILES src/*.cpp src/*.hpp)


add_executable(shell ${SOURCE_FILES})

target_link_libraries(shell PRIVATE readline)
