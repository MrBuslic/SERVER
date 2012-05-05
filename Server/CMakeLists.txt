project(Server)
cmake_minimum_required(VERSION 2.8)

enable_language(CXX)

add_definitions(-D__WIN32__)

file(TO_NATIVE_PATH "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}" COMMON_BIN_DIR)
file(TO_NATIVE_PATH "${PROJECT_SOURCE_DIR}" COMMON_PR_DIR)

find_package (Qt4 COMPONENTS QtNetwork QAxContainer QAxServer REQUIRED)
include (${QT_USE_FILE})

SET(SERV_SOURCES main.cpp application.cpp STUFFModule.cpp)
SET(SERV_HEADERS application.h STUFFModule.h)

link_directories($ENV{VISA_HOME}/LIB/MSC $ENV{OMNIBUS_HOME}/lib ${Boost_LIBRARY_DIRS})

SET(SOURCES common.cpp)
SET(HEADERS common.h)

set_source_files_properties(common.h common.cpp
														PROPERTIES GENERATED TRUE)

ADD_KPA_COMPONENTS(PUOP Interfaces Impl PowerSource KP50 FOI VVK IS4 KPRD KPRM GSCH OLS ADS KPI OmniBus omnibus_lib MKO MFSK24 MBASE MDS MN8 MN3 RS422 MS OSC5 CBKTest RFSK MBKOI 
									 RFSW OKs LKA kpi_lib CRC RRC101 RBStd serial_port)

qt4_wrap_cpp (MOC_SOURCES ${HEADERS} ${KPA_COMPONENTS_SOURCES} ${SERV_HEADERS})

include_directories(${KPA_COMPONENTS_INCLUDE} ${PROJECT_BINARY_DIR}	${PROJECT_SOURCE_DIR})
link_directories($ENV{VISA_HOME}/LIB/MSC $ENV{OMNIBUS_HOME}/lib ${Boost_LIBRARY_DIRS})

add_executable(comapp1 WIN32 ${SOURCES} ${HEADERS} ${MOC_SOURCES} ${KPA_COMPONENTS_SOURCES} ${SERV_SOURCES} ${SERV_HEADERS})
target_link_libraries (comapp1 ${QT_LIBRARIES} ${Boost_LIBRARIES} qtservice.lib 
											 unkp50_32.lib unmosc5_32.lib unfoi_32.lib unvvk4.lib unis4.lib 
											 unols_32.lib unmbase_32.lib unmds32_32.lib unmn8i_32.lib unmn3i_32.lib 
											 unmfsk24_32.lib Vtvm6068_32.lib unrfsw_32.lib unads128_32.lib unms_32.lib 
											 BTICARD.lib BTI1553.lib VISA32.lib Winmm.lib unmkprm_32.lib unmbkoi_32.lib
											 cbk_pkodll.lib CBKFlash.lib unrbstd_32.lib)

add_custom_command(OUTPUT ${COMMON_PR_DIR}\\common.cpp ${COMMON_PR_DIR}\\common.h
									 COMMAND copy ARGS ${COMMON_BIN_DIR}\\common.cpp 		${COMMON_PR_DIR}\\common.cpp
									 COMMAND copy ARGS ${COMMON_BIN_DIR}\\common.h 			${COMMON_PR_DIR}\\common.h)


add_executable(comapp2 WIN32 ${SOURCES} ${HEADERS} ${MOC_SOURCES} ${KPA_COMPONENTS_SOURCES} ${SERV_SOURCES} ${SERV_HEADERS})
target_link_libraries (comapp2 ${QT_LIBRARIES} ${Boost_LIBRARIES} qtservice.lib 
											 unkp50_32.lib unmosc5_32.lib unfoi_32.lib unvvk4.lib unis4.lib 
											 unols_32.lib unmbase_32.lib unmds32_32.lib unmn8i_32.lib unmn3i_32.lib 
											 unmfsk24_32.lib Vtvm6068_32.lib unrfsw_32.lib unads128_32.lib unms_32.lib 
											 BTICARD.lib BTI1553.lib VISA32.lib Winmm.lib unmkprm_32.lib unmbkoi_32.lib
											 cbk_pkodll.lib CBKFlash.lib unrbstd_32.lib)

set_target_properties(comapp2 PROPERTIES COMPILE_FLAGS -DSECOND_SERVER)

ADD_CUSTOM_COMMAND(TARGET comapp1
									 POST_BUILD
									 COMMAND idc.exe ARGS  		${COMMON_BIN_DIR}\\comapp1.exe /idl ${COMMON_BIN_DIR}\\comapp1.idl
									 COMMAND midl.exe ARGS 		${COMMON_BIN_DIR}\\comapp1.idl /tlb ${COMMON_BIN_DIR}\\comapp1.tlb)

ADD_CUSTOM_COMMAND(TARGET comapp2
									 POST_BUILD
									 COMMAND idc.exe ARGS  		${COMMON_BIN_DIR}\\comapp2.exe /idl ${COMMON_BIN_DIR}\\comapp2.idl
									 COMMAND midl.exe ARGS 		${COMMON_BIN_DIR}\\comapp2.idl /tlb ${COMMON_BIN_DIR}\\comapp2.tlb)