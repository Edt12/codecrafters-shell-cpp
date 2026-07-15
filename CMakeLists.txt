cmake_minimum_required(VERSION 3.13)
set(CMAKE_BUILD_TYPE Debug)
set(CMAKE_CXX_FLAGS_DEBUG "-g -O0")
set(CMAKE_CXX_STANDARD 23) # Enable the C++23 standard

Include(FetchContent)

FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG        v3.8.1 # or a later release
)

FetchContent_MakeAvailable(Catch2)


file(GLOB_RECURSE TEST_FILES src/Testing/*.cpp src/Testing/*.hpp)
add_executable(tests ${TEST_FILES})

target_link_libraries(tests PRIVATE Catch2::Catch2WithMain)


project(shell-starter-cpp)

file(GLOB_RECURSE SOURCE_FILES src/*.cpp src/*.hpp)


add_executable(shell ${SOURCE_FILES})

target_link_libraries(shell PRIVATE readline)
