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

# 5. Raylib frontend
set(RAYLIB_VERSION 6.0)
find_package(raylib ${RAYLIB_VERSION} QUIET) # QUIET or REQUIRED
if (NOT raylib_FOUND) # If there's none, fetch and build raylib
  include(FetchContent)
  FetchContent_Declare(
    raylib
    DOWNLOAD_EXTRACT_TIMESTAMP OFF
    URL https://github.com/raysan5/raylib/archive/refs/tags/${RAYLIB_VERSION}.tar.gz
  )
  FetchContent_GetProperties(raylib)
  if (NOT raylib_POPULATED) # Have we downloaded raylib yet?
    set(FETCHCONTENT_QUIET NO)
    FetchContent_MakeAvailable(raylib)
  endif()
endif()

add_executable(rush_hour_raylib main_raylib.c)
target_link_libraries(rush_hour_raylib raylib rush_hour_lib)

# Web configurations
if (${PLATFORM} STREQUAL "Web")
    set_target_properties(rush_hour_raylib PROPERTIES SUFFIX ".html") # Tell Emscripten to build an example.html file.
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -s USE_GLFW=3 -s ASSERTIONS=1 -s WASM=1 -s ASYNCIFY -s GL_ENABLE_GET_PROC_ADDRESS=1")
endif()

# Checks if OSX and links appropriate frameworks (Only required on MacOS)
if (APPLE)
    target_link_libraries(rush_hour_raylib "-framework IOKit")
    target_link_libraries(rush_hour_raylib "-framework Cocoa")
    target_link_libraries(rush_hour_raylib "-framework OpenGL")
endif()
