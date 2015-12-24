project(qtservice)
cmake_minimum_required(VERSION 2.8)

if (NOT DEFINED SPO_BUILD_PATH)
	SET(SPO_BUILD_PATH ${PROJECT_BINARY_DIR})
endif()

add_definitions(-DUNICODE -D_UNICODE -DWIN32 -D_SCL_SECURE_NO_WARNINGS -D_CRT_SECURE_NO_WARNINGS)

#set(CMAKE_AUTOMOC ON)
set(CMAKE_INCLUDE_CURRENT_DIR ON)

SET (CMAKE_RUNTIME_OUTPUT_DIRECTORY ${SPO_BUILD_PATH}/bin) 
SET (CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${SPO_BUILD_PATH}/lib)
SET (CMAKE_LIBRARY_OUTPUT_DIRECTORY ${SPO_BUILD_PATH}/lib)

find_package (Qt5Core)
find_package (Qt5Gui)
find_package (Qt5AxServer)

include_directories(${Qt5Core_INCLUDES})
include_directories(${Qt5Gui_INCLUDES})

add_definitions(${Qt5Core_DEFINITIONS})

#include (${QT_USE_FILE})

set(CMAKE_CXX_FLAGS "${Qt5Widgets_EXECUTABLE_COMPILE_FLAGS}")
set(CMAKE_CXX_FLAGS "${Qt5Core_EXECUTABLE_COMPILE_FLAGS}")
set(CMAKE_CXX_FLAGS "/EHa /Zc:wchar_t-")

set(SOURCES qtservice.cpp qtservice_win.cpp)

set(HEADERS qtservice.h	qtservice_p.h)

QT5_GENERATE_MOC(qtservice.cpp qtservice.moc)
QT5_GENERATE_MOC(qtservice_win.cpp qtservice_win.moc)

include_directories(${PROJECT_BINARY_DIR})

add_library(qtservice STATIC ${SOURCES} ${HEADERS} qtservice.moc qtservice_win.moc)
set_target_properties(qtservice PROPERTIES COMPILE_FLAGS "/MP /EHa /Zc:wchar_t- /wd\"4503\"" )
target_link_libraries (qtservice ${QT_LIBRARIES})



qt5_use_modules(qtservice Core Gui AxServer)