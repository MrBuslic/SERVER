project(qtservice)
cmake_minimum_required(VERSION 2.8)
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