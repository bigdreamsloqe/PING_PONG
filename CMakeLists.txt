cmake_minimum_required(VERSION 4.4)
project(Phantom)
set(CMAKE_CXX_STANDARD 20)
include(FetchContent)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
        raylib
        URL https://github.com/raysan5/raylib/archive/refs/tags/6.0.tar.gz
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(raylib)
add_executable(Phantom main.cpp)
target_link_libraries(Phantom raylib)
