project(ukp_converter)
cmake_minimum_required(VERSION 2.8)

enable_language(CXX)

file(TO_NATIVE_PATH "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}" COMMON_BIN_DIR)
file(TO_NATIVE_PATH "${PROJECT_SOURCE_DIR}" COMMON_PR_DIR)


find_package (Qt5Core)
find_package (Qt5Widgets)

#include (${QT_USE_FILE})

SET(FAST_SOURCES ukp_converter.cpp)

add_executable(ukp_converter ${FAST_SOURCES})
target_link_libraries (ukp_converter ${QT_LIBRARIES})
qt5_use_modules(ukp_converter Core Widgets)