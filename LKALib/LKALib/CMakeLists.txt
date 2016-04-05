project(LKALib)
cmake_minimum_required(VERSION 2.8)

enable_language(CXX)

add_definitions(-D__WIN32__ -D_AFXDLL -DLKAPKO_DLL)
set(CMAKE_MFC_FLAG 1)
remove_definitions(-DUNICODE -D_UNICODE)

link_directories($ENV{VISA_HOME}/LIB/MSC ${Boost_LIBRARY_DIRS})

SET(SOURCES dbginfo.cpp DllMain.cpp Pko.cpp Pko_LKA2.cpp serial.cpp Tools.cpp)
SET(HEADERS dbginfo.h defs.h mail.h parts.h Pko.h serial.h symbolic.h Tools.h)

include_directories($ENV{VISA_HOME}/Include)
link_directories($ENV{VISA_HOME}/LIB/MSC ${Boost_LIBRARY_DIRS})

add_library(LKALib SHARED ${HEADERS} ${SOURCES})
target_link_libraries(LKALib Vtvm6068_32.lib)