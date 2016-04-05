project(LKALoader)
cmake_minimum_required(VERSION 2.8)

enable_language(CXX)

add_definitions(-D__WIN32__ -DUNICODE -D_UNICODE)
#set(CMAKE_MFC_FLAG 1)
link_directories(${Boost_LIBRARY_DIRS})

SET(SOURCES stdafx.cpp RomOp.cpp lka_test.cpp)
SET(HEADERS LKA_Defs.h mail.h RomOp.h stdafx.h targetver.h )

#include_directories($ENV{VISA_HOME}/Include)
#link_directories($ENV{VISA_HOME}/LIB/MSC ${Boost_LIBRARY_DIRS} ${CMAKE_LIBRARY_OUTPUT_DIRECTORY})
link_directories(${Boost_LIBRARY_DIRS} ${CMAKE_LIBRARY_OUTPUT_DIRECTORY})

add_executable(LKALoader ${HEADERS} ${SOURCES})
#target_link_libraries(LKALoader LKALib.lib Vtvm6068_32.lib)
target_link_libraries(LKALoader LKALib.lib)