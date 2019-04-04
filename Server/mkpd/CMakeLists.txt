project(mkpd)
cmake_minimum_required(VERSION 2.8)

set(CMAKE_AUTOMOC ON)
enable_language(CXX)

add_definitions(-DMKPD_SERVER)
add_definitions(-D__WIN32__)

file(TO_NATIVE_PATH "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}" COMMON_BIN_DIR)
file(TO_NATIVE_PATH "${PROJECT_SOURCE_DIR}" COMMON_PR_DIR)

SET(MKPD_SOURCES main.cpp application.cpp STUFFModule.cpp MainWidget.cpp SearchBox.cpp)
SET(MKPD_HEADERS application.h STUFFModule.h MainWidget.h SearchBox.h startimage.h)
SET(RESOURCES mkpd.qrc)
QT5_ADD_RESOURCES(RESOURCES mkpd.qrc)

link_directories($ENV{VISA_HOME}/LIB/MSC ${Boost_LIBRARY_DIRS} ${SPO_BUILD_PATH}/lib ${PROJECT_BINARY_DIR}/lib)

include (../../recurse_source_find.txt)
include(../ComponentModify.txt)

ADD_KPA_COMPONENTS(PUOP MFSK24 PSH3620 MBASE COMModule Settings Tools)

#TODO - Возможно нужно потом убрать:
#include(ComponentModify.txt)

#Реализованы в клиенте
#SET (INTERFACES_DIR ${PROJECT_SOURCE_DIR}/../../src/Operators/Interfaces)

#SET(GEN_INTERFACES ${INTERFACES_DIR}/Operatory_upravleniya_RM_MBK04_impl.cpp)

include_directories(${KPA_COMPONENTS_INCLUDE} ${PROJECT_BINARY_DIR}	${PROJECT_SOURCE_DIR} ${INTERFACES_DIR} ${PROJECT_SOURCE_DIR}/../../../lib/socket_rpc/include)

SET(DEVICES)
SET(DEVICES_MISC)

SET(RPC_SOURCES		${PROJECT_SOURCE_DIR}/../../COMMonitor/monitor_rpc.h
                    ${PROJECT_SOURCE_DIR}/../../COMMonitor/monitor_rpc.cpp
)

add_executable(mkpd WIN32 ${KPA_COMPONENTS_SOURCES} ${RPC_SOURCES} ${MKPD_SOURCES} ${MKPD_HEADERS} ${RESOURCES})
target_link_libraries (mkpd ${QT_LIBRARIES}  socket_rpc #${Boost_LIBRARIES}
												unols_32.lib unmbase_32.lib unmfsk24_32.lib VISA32.lib)


set_target_properties(mkpd PROPERTIES COMPILE_FLAGS "/MP /EHa /Zc:wchar_t /wd4503 /wd4251" )

#set_source_files_properties(${GEN_INTERFACES} PROPERTIES GENERATED TRUE)
#set_source_files_properties(${RPC_SOURCES} PROPERTIES GENERATED TRUE)

set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} /SAFESEH:NO")
set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} /SAFESEH:NO")
set(CMAKE_MODULE_LINKER_FLAGS "${CMAKE_MODULE_LINKER_FLAGS} /SAFESEH:NO")

#ADD_CUSTOM_COMMAND(TARGET mkpd PRE_BUILD COMMAND ${PROJECT_SOURCE_DIR}/application.h ${PROJECT_SOURCE_DIR} mkpd)

if(WIN32)
	qt5_use_modules(mkpd Core Widgets Gui Network SerialPort)
endif()

