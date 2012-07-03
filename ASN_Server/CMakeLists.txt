project(ASN_Server)
cmake_minimum_required(VERSION 2.8)

enable_language(CXX)
set (PROJECT ASNService)

set(SOURCES main.cpp asn_application.cpp MASNServ.cpp common.cpp)
set(HEADERS asn_application.h MASNServ.h common.h)

find_package (Qt4 COMPONENTS QAxServer QAxContainer REQUIRED)
include (${QT_USE_FILE})

ADD_KPA_COMPONENTS(OmniBus omnibus_lib MKO FOI PUOP FOI CRC KPI kpi_lib KPRD OLS)
include_directories(${KPA_COMPONENTS_INCLUDE} ${PROJECT_SOURCE_DIR})

include(ComponentModify.txt)
remove_impl(FOI FOIModule.cpp)


qt4_wrap_cpp (MOC_SOURCES ${HEADERS} ${KPA_COMPONENTS_SOURCES})

link_directories($ENV{VISA_HOME}/LIB/MSC $ENV{OMNIBUS_HOME}/lib)

add_executable(ASN_Server WIN32 ${SOURCES} 
			  ${HEADERS} 
			  ${MOC_SOURCES}
			  ${KPA_COMPONENTS_SOURCES})
target_link_libraries (ASN_Server ${QT_LIBRARIES} qtservice.lib BTI1553.LIB BTICARD.LIB unfoi_32.lib Visa32.lib unols_32.lib)
file(TO_NATIVE_PATH "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}" ASNSRV_BIN_DIR)
ADD_CUSTOM_COMMAND(TARGET ASN_Server
									 POST_BUILD
									 COMMAND idc.exe ARGS  		${ASNSRV_BIN_DIR}\\ASN_server.exe /idl ${ASNSRV_BIN_DIR}\\asn_server.idl
									 COMMAND midl.exe ARGS 		${ASNSRV_BIN_DIR}\\asn_server.idl /tlb ${ASNSRV_BIN_DIR}\\asn_server.tlb
									 COMMAND dumpcpp.exe ARGS ${ASNSRV_BIN_DIR}\\asn_server.tlb -o 	${ASNSRV_BIN_DIR}\\asn_server)