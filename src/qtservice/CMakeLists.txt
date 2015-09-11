project(qtservice)
cmake_minimum_required(VERSION 2.8)

if (NOT DEFINED SPO_BUILD_PATH)
	SET(SPO_BUILD_PATH ${PROJECT_BINARY_DIR})
endif()

SET (CMAKE_RUNTIME_OUTPUT_DIRECTORY ${SPO_BUILD_PATH}/bin) 
SET (CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${SPO_BUILD_PATH}/lib)
SET (CMAKE_LIBRARY_OUTPUT_DIRECTORY ${SPO_BUILD_PATH}/lib)

find_package (Qt4 COMPONENTS QtCore QtGui QAxServer REQUIRED)
include (${QT_USE_FILE})
set(SOURCES qtservice.cpp
						qtservice_win.cpp)

set(HEADERS qtservice.h
						qtservice_p.h)

QT4_GENERATE_MOC(qtservice.cpp qtservice.moc)
QT4_GENERATE_MOC(qtservice_win.cpp qtservice_win.moc)

include_directories(${PROJECT_BINARY_DIR})

add_library(qtservice STATIC ${SOURCES} ${HEADERS} qtservice.moc qtservice_win.moc)
target_link_libraries (qtservice ${QT_LIBRARIES})