cmake_minimum_required(VERSION 3.24)
project(bund_risk_engine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Write build/compile_commands.json so the editor uses the same flags as the build
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Library
add_library(bund_core cpp/src/curve.cpp cpp/src/bond.cpp)
target_include_directories(bund_core PUBLIC cpp/include)
target_compile_options(bund_core PRIVATE -Wall -Wextra)


# Catch2 for testing
include(FetchContent)
FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG v3.8.1
)
FetchContent_MakeAvailable(Catch2)

# Test program
add_executable(test_curve cpp/tests/test_curve.cpp cpp/tests/test_bond.cpp)
target_link_libraries(test_curve PRIVATE bund_core Catch2::Catch2WithMain)

# Register with CTest
enable_testing()
list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)
include(Catch)
catch_discover_tests(test_curve)