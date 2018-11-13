project(TEST1003srv)
cmake_minimum_required(VERSION 2.8)

set(CMAKE_AUTOMOC ON)
enable_language(CXX)

add_definitions(-D__WIN32__)

SET (GLOBAL_INCLUDE ${PROJECT_SOURCE_DIR})

file(TO_NATIVE_PATH "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}" COMMON_BIN_DIR)
file(TO_NATIVE_PATH "${PROJECT_SOURCE_DIR}" COMMON_PR_DIR)

find_package(Qt5Core)
find_package(Qt5Widgets)
find_package (Qt5Network)
find_package (Qt5AxContainer)
find_package (Qt5AxServer)

#find_package (Qt4 COMPONENTS QtCore QtGui QtNetwork QAxContainer QAxServer REQUIRED)
#include (${QT_USE_FILE})


include_directories(${Qt5Core_INCLUDES})
include_directories(${Qt5Gui_INCLUDES})
include_directories(${Qt5Widgets_INCLUDES})
include_directories(${Boost_INCLUDE_DIRS})
include_directories($ENV{LOKI_HOME}/include)
include_directories(${PROJECT_SOURCE_DIR}/../../../lib/socket_rpc/include)

include (../../recurse_source_find.txt)
build_project_recursively("*.h;*.hpp;*.cpp;*.c" ${GLOBAL_INCLUDE})

add_definitions(${Qt5Core_DEFINITIONS})
add_definitions(${Qt5Widgets_DEFINITIONS})
add_definitions(-DLOKI_CLASS_LEVEL_THREADING)
#include(ComponentModify.txt)

set(CMAKE_CXX_FLAGS "${Qt5Widgets_EXECUTABLE_COMPILE_FLAGS}")
set(CMAKE_CXX_FLAGS "${Qt5Core_EXECUTABLE_COMPILE_FLAGS}")
set(CMAKE_CXX_FLAGS "/EHa /Zc:wchar_t-")

SET(SOURCES main.cpp application.cpp)
SET(HEADERS application.h)

link_directories($ENV{VISA_HOME}/LIB/MSC ${Boost_LIBRARY_DIRS} ${SPO_BUILD_PATH}/lib)

ADD_KPA_COMPONENTS(TEST1003_Operators TEST1003_Device Settings PUOP src)


include_directories(${KPA_COMPONENTS_INCLUDE} ${PROJECT_BINARY_DIR}	${PROJECT_SOURCE_DIR})
link_directories($ENV{VISA_HOME}/LIB/MSC ${Boost_LIBRARY_DIRS})

#qt5_wrap_cpp (MOC_SOURCES  ${KPA_COMPONENTS_SOURCES} ${HEADERS})

SET(RPC_SOURCES 		${PROJECT_SOURCE_DIR}/test1003srv_socket_rpc.h
					${PROJECT_SOURCE_DIR}/test1003srv_socket_rpc.cpp
					${PROJECT_SOURCE_DIR}/../../COMMonitor/monitor_rpc.h
                    ${PROJECT_SOURCE_DIR}/../../COMMonitor/monitor_rpc.cpp
					)

#set_source_files_properties(${RPC_SOURCES} PROPERTIES GENERATED TRUE)
add_executable(test1003srv WIN32 ${SOURCES} ${HEADERS} ${RPC_SOURCES} ${KPA_COMPONENTS_SOURCES})

set_target_properties(test1003srv PROPERTIES COMPILE_FLAGS "/EHa /Zc:wchar_t- /wd4503 /wd4251" )
target_link_libraries (test1003srv ${QT_LIBRARIES} ${Boost_LIBRARIES} VISA32.lib test1003.lib socket_rpc)

qt5_use_modules(test1003srv Core Widgets Gui Network SerialPort)

set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} /SAFESEH:NO")
set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} /SAFESEH:NO")
set(CMAKE_MODULE_LINKER_FLAGS "${CMAKE_MODULE_LINKER_FLAGS} /SAFESEH:NO")

#set_target_properties(test1003srv PROPERTIES COMPILE_FLAGS "/EHa /Zc:wchar_t- /wd4503 /wd4251" )

ADD_CUSTOM_COMMAND(TARGET test1003srv
	PRE_BUILD
	COMMAND rpc_parser ${PROJECT_SOURCE_DIR}/application.h ${PROJECT_SOURCE_DIR} test1003srv
)