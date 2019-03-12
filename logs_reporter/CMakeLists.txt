project("logs_reporter")
cmake_minimum_required(VERSION 2.8)

#SET(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/lib)
#SET(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/lib)
#SET(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin)

add_definitions(-DUNICODE -D_UNICODE -D_CRT_SECURE_NO_WARNINGS )

#set(CMAKE_FIND_LIBRARY_PREFIXES "lib")

set(CMAKE_INCLUDE_CURRENT_DIR ON)
set(CMAKE_AUTOMOC ON)

find_package (Qt5 COMPONENTS REQUIRED Core Gui )


#include_directories(${Boost_INCLUDE_DIRS} ${CMAKE_CURRENT_SOURCE_DIR}/../../vendor/breakpad/src)


#include_directories(${PROJECT_SOURCE_DIR}/../../vendor/zlib/include)

#link_directories(${CMAKE_CURRENT_SOURCE_DIR}/../../vendor/breakpad/src/client/windows/${CMAKE_BUILD_TYPE}/lib ${CMAKE_LIBRARY_OUTPUT_DIRECTORY})
#link_directories(${PROJECT_SOURCE_DIR}/vendors/zlib/lib)

SET(REPORTER_SOURCES main.cpp MainWidget.cpp zip.cpp)
SET(REPORTER_HEADERS MainWidget.h zip.h)
#SET(EXAMPLE_SOURCES test/iLib.cpp test/test_breakpad_n.rc)
#SET(EXAMPLE_HEADERS test/resource.h)



if(MSVC)
   SET(SWIN32 WIN32)
endif(MSVC)

add_executable(logs_reporter ${SWIN32} ${REPORTER_HEADERS} ${REPORTER_SOURCES})
target_link_libraries(logs_reporter ${Boost_LIBRARIES} Wininet.lib)
set_target_properties(logs_reporter PROPERTIES COMPILE_FLAGS "/Zc:wchar_t")
QT5_USE_MODULES(logs_reporter Widgets Core Gui )
