project(test_lib)
cmake_minimum_required(VERSION 2.8)

enable_language(C)

include_directories(E:/BUSBOX/API/INCLUDE)

set(MON_SOURCES main_test.cpp
				../omnibus.cpp)
set(EXECUTABLE_OUTPUT_PATH debug)

link_directories(E:/BUSBOX/API/LIB)

add_executable(test_lib ${MON_SOURCES})
target_link_libraries(test_lib BTI1553 BTICARD)
