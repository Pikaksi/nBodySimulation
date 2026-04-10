cmake_minimum_required(VERSION 3.10)
project(MyRaylibProject)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_subdirectory(raylib)

file(GLOB source_files "src/*.cpp")
add_executable(a ${source_files})

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O3 -march=x86-64-v4 -Ofast")

target_link_libraries(a raylib)
