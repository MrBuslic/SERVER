project(LKA)
cmake_minimum_required(VERSION 2.8)

enable_language(CXX)

include_directories(Include)

add_subdirectory(LKALib)
add_subdirectory(LKALoader)

add_dependencies(LKALoader LKA Lib)