cmake_minimum_required(VERSION 3.24)
project(dance_competition_manager LANGUAGES CXX)

# Use C++20 for everything in this project.
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Ask the compiler to warn us about likely mistakes.
add_compile_options(-Wall -Wextra)

# The scoring code is a small library, so the program and the tests can share it.
add_library(scorer src/Scorer.cpp)
target_include_directories(scorer PUBLIC src)

# The program you run.
add_executable(dance_manager src/main.cpp)
target_link_libraries(dance_manager PRIVATE scorer)

# Download Catch2, the test library. The version is fixed so builds stay the same.
include(FetchContent)
FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG v3.16.1
  GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(Catch2)

# The tests. Run them with: ctest --test-dir build --output-on-failure
enable_testing()
add_executable(scorer_tests tests/test_scorer.cpp)
target_link_libraries(scorer_tests PRIVATE scorer Catch2::Catch2WithMain)

list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)
include(Catch)
catch_discover_tests(scorer_tests)
