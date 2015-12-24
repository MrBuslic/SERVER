project("crash_service")
cmake_minimum_required(VERSION 2.8)

#SET(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/lib)
#SET(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/lib)
#SET(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin)

add_definitions(-DUNICODE -D_UNICODE -D_CRT_SECURE_NO_WARNINGS)

set (Boost_USE_STATIC_LIBS ON)
set (Boost_USE_MULTITHREADED ON)
set(CMAKE_INCLUDE_CURRENT_DIR ON)
set(CMAKE_AUTOMOC ON)


find_package (Qt5Core)
find_package (Qt5Widgets)

#include (${QT_USE_FILE})

find_package (Boost) # 1.47 COMPONENTS system filesystem REQUIRED
include_directories(${Boost_INCLUDE_DIRS} ${CMAKE_CURRENT_SOURCE_DIR}/../../vendor/breakpad/src)


#include_directories(${PROJECT_SOURCE_DIR}/../../vendor/zlib/include)

link_directories(${CMAKE_CURRENT_SOURCE_DIR}/../../vendor/breakpad/src/client/windows/${CMAKE_BUILD_TYPE}/lib)
#link_directories(${PROJECT_SOURCE_DIR}/vendors/zlib/lib)

SET(SERVICE_SOURCES main.cpp graphic_msg.cpp zip.cpp)
SET(SERVICE_HEADERS graphic_msg.h zip.h)
#SET(EXAMPLE_SOURCES test/iLib.cpp test/test_breakpad_n.rc)
#SET(EXAMPLE_HEADERS test/resource.h)



if(MSVC)
   SET(SWIN32 WIN32)
endif(MSVC)

add_executable(crash_service ${SWIN32} ${SERVICE_HEADERS} ${SERVICE_SOURCES})
target_link_libraries(crash_service ${QT_LIBRARIES} ${Boost_LIBRARIES} common.lib crash_generation_server.lib crash_report_sender.lib Wininet.lib)
set_target_properties(crash_service PROPERTIES COMPILE_FLAGS "/Zc:wchar_t-")

qt5_use_modules(crash_service Core Widgets)

#add_executable(crasher WIN32 ${EXAMPLE_SOURCES} ${EXAMPLE_HEADERS})
#target_link_libraries(crasher ${Boost_LIBRARIES} common.lib crash_generation_client.lib exception_handler.lib)