project(mbk02)
cmake_minimum_required(VERSION 2.8)

set(CMAKE_AUTOMOC ON)
enable_language(CXX)

add_definitions(-DMBK02_SERVER)
add_definitions(-D__WIN32__)
add_definitions(-DSEQREAD_DMA)

file(TO_NATIVE_PATH "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}" COMMON_BIN_DIR)
file(TO_NATIVE_PATH "${PROJECT_SOURCE_DIR}" COMMON_PR_DIR)



SET(MBK02_SERV_SOURCES main.cpp application.cpp STUFFModule.cpp OLSModule.cpp)
SET(MBK02_SERV_HEADERS application.h STUFFModule.h OLSModule.h)

link_directories($ENV{VISA_HOME}/LIB/MSC ${Boost_LIBRARY_DIRS} ${SPO_BUILD_PATH}/lib)

include (../../recurse_source_find.txt)
include(../ComponentModify.txt)

ADD_KPA_COMPONENTS(PUOP Operators MBK02Impl MFSK24 SCHWARZ FOI MBK02 KP50 KPRD OmniBus omnibus_lib MBASE MN8 CRC Generated_tables KPI kpi_lib Settings ResMgr Tools)



#TODO - Возможно нужно потом убрать:
#include(ComponentModify.txt)

#Реализованы в клиенте
#SET (INTERFACES_DIR ${PROJECT_SOURCE_DIR}/../../src/Operators/Interfaces)

#SET(GEN_INTERFACES ${INTERFACES_DIR}/Operatory_upravleniya_RM_MBK04_impl.cpp)

include_directories(${KPA_COMPONENTS_INCLUDE} ${PROJECT_BINARY_DIR}	${PROJECT_SOURCE_DIR} ${PROJECT_SOURCE_DIR}/../../../vendor/breakpad/src ${PROJECT_SOURCE_DIR}/../../../lib/socket_rpc/include ${INTERFACES_DIR})
#include_directories(${PROJECT_SOURCE_DIR}/../../src/Devices/PUOP/OmniBus)
include_directories(${PROJECT_SOURCE_DIR}/../../src/Devices/PUOP/OmniBus/omnibus_lib)
include_directories(${PROJECT_SOURCE_DIR}/../Srv1/Tcp_TRX)
include_directories(${PROJECT_SOURCE_DIR}/../../src/Devices/BKUPI/MKO)
include_directories(${PROJECT_SOURCE_DIR}/../../src/Devices/BKUPI/MKO/PUPS733)
link_directories($ENV{VISA_HOME}/LIB/MSC ${PROJECT_BINARY_DIR}/lib ${Boost_LIBRARY_DIRS} ${PROJECT_SOURCE_DIR}/../../../vendor/breakpad/src/client/windows/${CMAKE_BUILD_TYPE}/lib)

#qt5_wrap_cpp (MOC_SOURCES  ${KPA_COMPONENTS_SOURCES} ${MBK02_SERV_HEADERS})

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

SET(TRX_SOURCES ${PROJECT_SOURCE_DIR}/../Srv1/Tcp_TRX/Tcp_TRX.h
		${PROJECT_SOURCE_DIR}/../Srv1/Tcp_TRX/Tcp_TRX.cpp
		${PROJECT_SOURCE_DIR}/../Srv1/Tcp_TRX/cmn.h
		${PROJECT_SOURCE_DIR}/../Srv1/Tcp_TRX/cmn.cpp)

SET(RPC_SOURCES 		${PROJECT_SOURCE_DIR}/mbk02_socket_rpc.h
					${PROJECT_SOURCE_DIR}/mbk02_socket_rpc.cpp
					${PROJECT_SOURCE_DIR}/../../COMMonitor/monitor_rpc.h
                    ${PROJECT_SOURCE_DIR}/../../COMMonitor/monitor_rpc.cpp

)

add_executable(mbk02 WIN32 ${RPC_SOURCES} ${KPA_COMPONENTS_SOURCES} ${MBK02_SERV_SOURCES} ${MBK02_SERV_HEADERS} ${GEN_INTERFACES} ${TRX_SOURCES})
target_link_libraries (mbk02 ${QT_LIBRARIES} socket_rpc #${Boost_LIBRARIES}
												qtservice.lib unols_32.lib unmbase_32.lib unmfsk24_32.lib VISA32.lib
												unkp50_32.lib unmn8i_32.lib unfoi_32.lib rssmf.lib)
											 #LKALib.lib
											 #common.lib crash_generation_client.lib exception_handler.lib)

add_dependencies(${PROJECT_NAME} qtservice)

set_target_properties(mbk02 PROPERTIES COMPILE_FLAGS "/MP /EHa /Zc:wchar_t /wd4503 /wd4251" )

#set_source_files_properties(${GEN_INTERFACES} PROPERTIES GENERATED TRUE)
#set_source_files_properties(${RPC_SOURCES} PROPERTIES GENERATED TRUE)

set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} /SAFESEH:NO")
set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} /SAFESEH:NO")
set(CMAKE_MODULE_LINKER_FLAGS "${CMAKE_MODULE_LINKER_FLAGS} /SAFESEH:NO")

ADD_CUSTOM_COMMAND(TARGET mbk02
	PRE_BUILD
	COMMAND rpc_parser ${PROJECT_SOURCE_DIR}/application.h ${PROJECT_SOURCE_DIR} mbk02
)

qt5_use_modules(mbk02 Core Widgets Gui Network Sql SerialPort)

