project(ASN_Serv)
cmake_minimum_required(VERSION 2.8)

enable_language(CXX)
set (PROJECT ASN_Serv)

set(SOURCES_ASN main.cpp asn_application.cpp MASNServ.cpp common.cpp)
set(HEADERS_ASN asn_application.h MASNServ.h common.h)

set_source_files_properties(common.h common.cpp PROPERTIES GENERATED TRUE)

find_package (Qt5 COMPONENTS REQUIRED Core Gui AxServer AxContainer )
#include (${QT_USE_FILE})

find_package (Qt5Core)
find_package (Qt5Widgets)
find_package (Qt5Network)
find_package (Qt5AxContainer)
find_package (Qt5AxServer)

include ("../../recurse_source_find.txt")

#include (${QT_USE_FILE})


ADD_KPA_COMPONENTS(OmniBus omnibus_lib MKO FOI PUOP FOI CRC ZAPROS KPI PUPS733 Settings Generated_tables)
include_directories(${KPA_COMPONENTS_INCLUDE} ${PROJECT_SOURCE_DIR})



include(ComponentModify.txt)
remove_impl(FOI FOIModule.cpp)


qt5_wrap_cpp (MOC_SOURCES ${HEADERS_ASN} ${KPA_COMPONENTS_SOURCES})

link_directories($ENV{VISA_HOME}/LIB/MSC $ENV{OMNIBUS_HOME}/lib ${SPO_BUILD_PATH}/lib)

add_executable(ASN_Serv WIN32 
			  ${SOURCES_ASN} 
			  ${HEADERS_ASN}
			  ${MOC_SOURCES}
			  ${KPA_COMPONENTS_SOURCES})
target_link_libraries (ASN_Serv qtservice.lib BTI1553.LIB BTICARD.LIB unfoi_32.lib Visa32.lib unols_32.lib)


file(TO_NATIVE_PATH "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}" ASNSRV_BIN_DIR)
file(TO_NATIVE_PATH "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}" COMMON_BIN_DIR)
file(TO_NATIVE_PATH "${PROJECT_SOURCE_DIR}" COMMON_PR_DIR) 

SET(CMAKE_AUTOMOC ON)

set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} /SAFESEH:NO")
set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} /SAFESEH:NO")
set(CMAKE_MODULE_LINKER_FLAGS "${CMAKE_MODULE_LINKER_FLAGS} /SAFESEH:NO")

ADD_CUSTOM_COMMAND(TARGET ASN_Serv
									 POST_BUILD
									 COMMAND idc.exe ARGS  		${ASNSRV_BIN_DIR}\\ASN_serv.exe /idl ${ASNSRV_BIN_DIR}\\asn_serv.idl
									 COMMAND midl.exe ARGS 		${ASNSRV_BIN_DIR}\\asn_serv.idl /tlb ${ASNSRV_BIN_DIR}\\asn_serv.tlb
									 COMMAND dumpcpp.exe ARGS ${ASNSRV_BIN_DIR}\\asn_serv.tlb -o ${ASNSRV_BIN_DIR}\\asn_server)
									 
add_custom_command(OUTPUT ${COMMON_PR_DIR}/common.cpp ${COMMON_PR_DIR}/common.h
									 COMMAND copy ARGS ${COMMON_BIN_DIR}\\common.cpp 		${COMMON_PR_DIR}\\common.cpp /Y
									 COMMAND copy ARGS ${COMMON_BIN_DIR}\\common.h 			${COMMON_PR_DIR}\\common.h /Y) 
QT5_USE_MODULES(ASN_Serv Widgets Core Gui AxServer AxContainer)
									 