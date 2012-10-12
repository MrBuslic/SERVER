project(mbk02)
cmake_minimum_required(VERSION 2.8)

enable_language(CXX)

add_definitions(-D__WIN32__)

file(TO_NATIVE_PATH "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}" COMMON_BIN_DIR)
file(TO_NATIVE_PATH "${PROJECT_SOURCE_DIR}" COMMON_PR_DIR)

find_package (Qt4 COMPONENTS QtCore QtGui QtNetwork QAxContainer QAxServer REQUIRED)
include (${QT_USE_FILE})

SET(SERV_SOURCES main.cpp application.cpp Settings.cpp)
SET(SERV_HEADERS application.h Settings.h)

link_directories($ENV{VISA_HOME}/LIB/MSC $ENV{OMNIBUS_HOME}/lib ${Boost_LIBRARY_DIRS})

SET(SOURCES common.cpp)
SET(HEADERS common.h)

ADD_KPA_COMPONENTS(PUOP Interfaces MBK02Impl PowerSource KP50 FOI KPRD OLS ZAPROS KPI OmniBus omnibus_lib MKO MFSK24 MBASE MBK02 kpi_lib CRC)

include_directories(${KPA_COMPONENTS_INCLUDE} ${PROJECT_BINARY_DIR}	${PROJECT_SOURCE_DIR})
link_directories($ENV{VISA_HOME}/LIB/MSC $ENV{OMNIBUS_HOME}/lib ${Boost_LIBRARY_DIRS})

qt4_wrap_cpp (MOC_SOURCES  ${KPA_COMPONENTS_SOURCES} ${SERV_HEADERS})

add_executable(mbk02 WIN32 ${SOURCES} ${HEADERS} ${MOC_SOURCES} ${KPA_COMPONENTS_SOURCES} ${SERV_SOURCES} ${SERV_HEADERS})
target_link_libraries (mbk02 ${QT_LIBRARIES} ${Boost_LIBRARIES} qtservice.lib 
											 unkp50_32.lib unfoi_32.lib unols_32.lib unmbase_32.lib 
											 unmfsk24_32.lib BTICARD.lib BTI1553.lib VISA32.lib Winmm.lib)

ADD_CUSTOM_COMMAND(TARGET comapp1
									 POST_BUILD
									 COMMAND idc.exe ARGS  		${COMMON_BIN_DIR}\\mbk02.exe /idl ${COMMON_BIN_DIR}\\mbk02.idl
									 COMMAND midl.exe ARGS 		${COMMON_BIN_DIR}\\mbk02.idl /tlb ${COMMON_BIN_DIR}\\mbk02.tlb
									 COMMAND dir ${COMMON_BIN_DIR}\\..\\..\\TLB || mkdir ${COMMON_BIN_DIR}\\..\\..\\TLB
                   COMMAND copy ${COMMON_BIN_DIR}\\mbk02.tlb ${COMMON_BIN_DIR}\\..\\..\\TLB\\mbk02.tlb /Y)

set_source_files_properties(common.h common.cpp PROPERTIES GENERATED TRUE)

add_custom_command(OUTPUT ${COMMON_PR_DIR}\\common.cpp ${COMMON_PR_DIR}\\common.h
									 COMMAND copy ARGS ${COMMON_BIN_DIR}\\common.cpp 		${COMMON_PR_DIR}\\common.cpp /Y
									 COMMAND copy ARGS ${COMMON_BIN_DIR}\\common.h 			${COMMON_PR_DIR}\\common.h /Y)
