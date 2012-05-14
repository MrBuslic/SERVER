project(COMMon)
cmake_minimum_required(VERSION 2.8)

enable_language(CXX)
set (PROJECT COMMon)

set(SOURCES main.cpp
						mon_application.cpp
						MKO_Monitor.cpp)
set(HEADERS mon_application.h
						MKO_Monitor.h)

find_package (Qt4 COMPONENTS QAxServer REQUIRED)
include (${QT_USE_FILE})

ADD_KPA_COMPONENTS(OmniBus omnibus_lib MKO FOI PUOP FOI CRC KPI kpi_lib)

qt4_wrap_cpp (MOC_SOURCES ${HEADERS} ${KPA_COMPONENTS_SOURCES})

include_directories(${KPA_COMPONENTS_INCLUDE})
link_directories($ENV{VISA_HOME}/LIB/MSC $ENV{OMNIBUS_HOME}/lib)

add_executable(COMMon WIN32 ${SOURCES} 
			  ${HEADERS} 
			  ${MOC_SOURCES} 
			  ${QT_SERVICE_CPP}
			  ${KPA_COMPONENTS_SOURCES}
			  icon.rc)
target_link_libraries (${PROJECT} ${QT_LIBRARIES} ${Boost_LIBRARIES} qtservice.lib BTI1553.LIB BTICARD.LIB Visa32.lib unfoi_32.lib)

file(TO_NATIVE_PATH "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}" COMMON_BIN_DIR)

ADD_CUSTOM_COMMAND(TARGET COMMon
									 POST_BUILD
									 COMMAND idc.exe ARGS  		${COMMON_BIN_DIR}\\COMMon.exe /idl ${COMMON_BIN_DIR}\\common.idl
									 COMMAND midl.exe ARGS 		${COMMON_BIN_DIR}\\COMMon.idl /tlb ${COMMON_BIN_DIR}\\common.tlb
									 COMMAND dumpcpp.exe ARGS ${COMMON_BIN_DIR}\\common.tlb -o 	${COMMON_BIN_DIR}\\common -n commonLib)