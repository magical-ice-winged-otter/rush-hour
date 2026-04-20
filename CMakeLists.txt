cmake_minimum_required(VERSION 3.14)
# Enable both C and CXX (C++) since GTest needs C++
project(rush_hour_project C CXX)

# 1. Standards Configuration
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17) # GTest requires at least C++17
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# 2. Dependency: GoogleTest (FetchContent)
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)
# For Windows compatibility
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# 3. Project Configuration
# We create a library for your logic so it's easy to reuse in the app and the tests
add_library(rush_hour_lib rush-hour.c)
target_include_directories(rush_hour_lib PUBLIC include)

# Create the main executable
add_executable(rush_hour_app main.c)
target_link_libraries(rush_hour_app PRIVATE rush_hour_lib)

# 4. Create the Test Suite
enable_testing()

add_executable(rush_hour_test rush-hour_test.cc) 
target_link_libraries(rush_hour_test PRIVATE rush_hour_lib gtest_main gmock_main)

include(GoogleTest)
gtest_discover_tests(rush_hour_test)
