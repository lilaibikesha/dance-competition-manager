cmake_minimum_required(VERSION 3.24)
project(dance_competition_manager LANGUAGES CXX)

# Use C++20 for everything in this project.
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Ask the compiler to warn us about likely mistakes.
add_compile_options(-Wall -Wextra)

# Turn this on to stop the program when it uses memory the wrong way.
option(SANITIZE "Check for memory mistakes while running" OFF)
if(SANITIZE)
  add_compile_options(-fsanitize=address,undefined -fno-sanitize-recover=all)
  add_link_options(-fsanitize=address,undefined)
endif()

# The scoring code is a small library, so the program, the page, and the tests share it.
add_library(scorer src/Scorer.cpp src/FinalReader.cpp)
target_include_directories(scorer PUBLIC src)

# The web version. This part only runs when building with Emscripten,
# which turns C++ into WebAssembly so it can run in a browser. See build-web.sh.
if(EMSCRIPTEN)
  add_executable(scorer_web src/web.cpp)
  target_link_libraries(scorer_web PRIVATE scorer)
  target_link_options(scorer_web PRIVATE
    -lembind                     # Lets JavaScript call our C++ function.
    -sMODULARIZE                 # Wraps everything in one function,
    -sEXPORT_NAME=createScorer   # with this name.
    -sENVIRONMENT=web,node       # The browser, and Node for the test.
  )
  set_target_properties(scorer_web PROPERTIES OUTPUT_NAME scorer)
  return()
endif()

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
add_executable(scorer_tests
  tests/test_scorer.cpp
  tests/test_final_reader.cpp
  tests/test_official_results.cpp
)
target_link_libraries(scorer_tests PRIVATE scorer Catch2::Catch2WithMain)
target_compile_definitions(scorer_tests PRIVATE
  OFFICIAL_RESULTS="${CMAKE_SOURCE_DIR}/tests/official_results.txt")

list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)
include(Catch)
catch_discover_tests(scorer_tests)
