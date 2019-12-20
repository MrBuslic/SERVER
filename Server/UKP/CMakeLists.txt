project(UKP)
cmake_minimum_required(VERSION 2.8)

set(CMAKE_AUTOMOC ON)
enable_language(CXX)

add_definitions(-DUKP_SERVER)
add_definitions(-D__WIN32__)

file(TO_NATIVE_PATH "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}" COMMON_BIN_DIR)
file(TO_NATIVE_PATH "${PROJECT_SOURCE_DIR}" COMMON_PR_DIR)

SET(UKP_SERV_SOURCES main.cpp UKPapplication.cpp)
SET(UKP_SERV_HEADERS UKPapplication.h)

#link_directories($ENV{VISA_HOME}/LIB/MSC ${Boost_LIBRARY_DIRS} ${SPO_BUILD_PATH}/lib)
link_directories($ENV{VISA_HOME}/LIB/MSC $ENV{OMNIBUS_HOME}/lib ${Boost_LIBRARY_DIRS} ${SPO_BUILD_PATH}/lib)

include (../../recurse_source_find.txt)
include(../ComponentModify.txt)

ADD_KPA_COMPONENTS(PUOP UkpImpl OmniBus omnibus_lib FOI PUPS733 MKO KPI ukp_imit ab_imit tpo_imit Settings Generated_tables Tools CRC)

SET (INTERFACES_DIR ${PROJECT_SOURCE_DIR}/../../src/Operators/Interfaces)

include_directories(${KPA_COMPONENTS_INCLUDE} ${PROJECT_BINARY_DIR}	${PROJECT_SOURCE_DIR} ${PROJECT_SOURCE_DIR}/../../../vendor/breakpad/src ${PROJECT_SOURCE_DIR}/../../../lib/socket_rpc/include ${INTERFACES_DIR})
link_directories($ENV{VISA_HOME}/LIB/MSC ${PROJECT_BINARY_DIR}/lib ${Boost_LIBRARY_DIRS} ${PROJECT_SOURCE_DIR}/../../../vendor/breakpad/src/client/windows/${CMAKE_BUILD_TYPE}/lib)

SET(OPERATORS) 
SET(OPERATORS_GEN)
SET(OMNIBUS_FILES)
SET(DEVICES)
SET(DEVICES_MISC)
foreach(srcFile ${KPA_COMPONENTS_SOURCES})
    set(tmp_fname)
    string( TOLOWER "${srcFile}" tmp_fname )
    if(${srcFile} MATCHES "Operatory.*impl")
      list(APPEND OPERATORS_GEN ${srcFile})
    elseif(${srcFile} MATCHES "Operatory.*cpp")
      list(APPEND OPERATORS ${srcFile})
    elseif(${tmp_fname} MATCHES "omnibus_lib")
      list(APPEND OMNIBUS_FILES ${srcFile})
    elseif(${tmp_fname} MATCHES "devices")
      if ((${tmp_fname} MATCHES "module"))
        list(APPEND DEVICES ${srcFile})
      else()
        list(APPEND DEVICES_MISC ${srcFile})
      endif()
    endif() 
endforeach(srcFile)

source_group(_Operators\\Generated FILES ${OPERATORS_GEN})
source_group(_Operators FILES ${OPERATORS})
source_group(_Devices\\Other FILES ${DEVICES_MISC})
source_group(_Devices FILES ${DEVICES})
source_group(_Omnibus FILES ${OMNIBUS_FILES})
source_group(MOC FILES ${MOC_SOURCES})

add_definitions(-DSEQREAD_COMM)

SET(RPC_SOURCES 			${PROJECT_SOURCE_DIR}/ukp_socket_rpc.h
					${PROJECT_SOURCE_DIR}/ukp_socket_rpc.cpp
					${PROJECT_SOURCE_DIR}/../../COMMonitor/monitor_rpc.h
                   	${PROJECT_SOURCE_DIR}/../../COMMonitor/monitor_rpc.cpp
			
)
 
add_executable(UKP WIN32 ${SOURCES} ${HEADERS} ${RPC_SOURCES} ${GEN_INTERFACES} ${KPA_COMPONENTS_SOURCES} ${UKP_SERV_SOURCES} ${UKP_SERV_HEADERS})

target_link_libraries (UKP ${QT_LIBRARIES} socket_rpc qtservice.lib VISA32.lib unfoi_32.lib unols_32.lib BTICARD.lib BTI1553.lib
											 common.lib VISA32.lib Winmm.lib crash_generation_client.lib exception_handler.lib)
 

set_target_properties(UKP PROPERTIES COMPILE_FLAGS "/MP /EHa /Zc:wchar_t /wd4503 /wd4251")

set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} /SAFESEH:NO")
set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} /SAFESEH:NO")
set(CMAKE_MODULE_LINKER_FLAGS "${CMAKE_MODULE_LINKER_FLAGS} /SAFESEH:NO")

ADD_CUSTOM_COMMAND(TARGET UKP
	PRE_BUILD
	COMMAND rpc_parser ${PROJECT_SOURCE_DIR}/UKPapplication.h ${PROJECT_SOURCE_DIR} UKP
)

qt5_use_modules(UKP Core Widgets Gui Network Sql SerialPort)

