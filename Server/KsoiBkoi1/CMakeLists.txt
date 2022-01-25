project(KsoiBkoi1)
cmake_minimum_required(VERSION 2.8)

set(CMAKE_AUTOMOC ON)
enable_language(CXX)

add_definitions(-DBKOI1_SERVER)
add_definitions(-D__WIN32__)

file(TO_NATIVE_PATH "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}" COMMON_BIN_DIR)
file(TO_NATIVE_PATH "${PROJECT_SOURCE_DIR}" COMMON_PR_DIR)

find_package(Qt5Core)
find_package (Qt5SerialPort)
find_package (Qt5Network)

SET(SERV_SOURCES main.cpp application.cpp MonitorThread.cpp STUFFModule.cpp FrameKIAThread.cpp)
SET(SERV_HEADERS application.h MonitorThread.h STUFFModule.h FrameKIAThread.h)

link_directories($ENV{VISA_HOME}/LIB/MSC $ENV{OMNIBUS_HOME}/lib ${Boost_LIBRARY_DIRS} ${SPO_BUILD_PATH}/lib)

include (../../recurse_source_find.txt)
include(../ComponentModify.txt)

ADD_KPA_COMPONENTS(PUOP Operators ksoibkoi1Impl OmniBus omnibus_lib MKO BKOIOLS OLS FOI KPI PUPS733 MFSK24
                   MBASE CRC Settings Generated_tables ResMgr xch_mon Tools frame ResMgr BKOIOLS)

 fullyremove_impl(frame frameReceiver.cpp)
 fullyremove_impl(frame frameReceiver.h)
 fullyremove_impl(frame MKIModule.cpp)
 fullyremove_impl(frame MKIModule.h)

#TODO - Возможно нужно потом убрать:
#include(ComponentModify.txt)

#Реализованы в клиенте
#SET (INTERFACES_DIR ${PROJECT_SOURCE_DIR}/../../src/Operators/Interfaces)

#SET(GEN_INTERFACES ${INTERFACES_DIR}/Operatory_analiza_prinyatoj_iz_USU_kadrovoj_informacii_impl.cpp
#				${INTERFACES_DIR}/Operatory_organizacii_obmena_po_MKO_impl.cpp
#				${INTERFACES_DIR}/Operatory_priyoma_iz_USU_kadrovoj_informacii_impl.cpp
#				${INTERFACES_DIR}/Operatory_upravleniya_MFSK_24E_impl.cpp)

include_directories(${KPA_COMPONENTS_INCLUDE} $ENV{MONGO_HOME}/include ${PROJECT_BINARY_DIR}	${PROJECT_SOURCE_DIR} ${PROJECT_SOURCE_DIR}/../../../lib/frame_converter ${PROJECT_SOURCE_DIR}/../../../lib/socket_rpc/include ${PROJECT_SOURCE_DIR}/../../../vendor/breakpad/src ${INTERFACES_DIR} ../../../lib/common_functions)
link_directories($ENV{VISA_HOME}/LIB/MSC ${PROJECT_BINARY_DIR}/lib $ENV{OMNIBUS_HOME}/lib ${Boost_LIBRARY_DIRS} ${PROJECT_SOURCE_DIR}/../../../vendor/breakpad/src/client/windows/${CMAKE_BUILD_TYPE}/lib $ENV{MONGO_HOME}/lib)

SET(RPC_SOURCES 		${PROJECT_SOURCE_DIR}/bkoi1_socket_rpc.h
					${PROJECT_SOURCE_DIR}/bkoi1_socket_rpc.cpp
					${PROJECT_SOURCE_DIR}/../../COMMonitor/monitor_rpc.h
                    ${PROJECT_SOURCE_DIR}/../../COMMonitor/monitor_rpc.cpp

)

#qt5_wrap_cpp (MOC_SOURCES ${RPC_SOURCES} ${KPA_COMPONENTS_SOURCES} ${SERV_HEADERS})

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

fullyremove_impl(cyclogram_vch cyclogram_vch.h)
fullyremove_impl(cyclogram_vch cyclogram_vch.cpp)

SET(UKP_SOURCES ../../COMMonitor/UKP/ukp_data.cpp ../../COMMonitor/UKP/ukp_receiver.cpp)
SET(UKP_HEADERS ../../COMMonitor/UKP/ukp_data.h ../../COMMonitor/UKP/ukp_receiver.h)

source_group(_Operators\\Generated FILES ${OPERATORS_GEN})
source_group(_Operators FILES ${OPERATORS})
source_group(_Devices\\Other FILES ${DEVICES_MISC})
source_group(_Devices FILES ${DEVICES})
source_group(_Omnibus FILES ${OMNIBUS_FILES})
#source_group(MOC FILES ${MOC_SOURCES})




add_executable(bkoisrv1 WIN32 ${SOURCES} ${HEADERS} ${RPC_SOURCES} ${GEN_INTERFACES} ${KPA_COMPONENTS_SOURCES} ${SERV_SOURCES} ${SERV_HEADERS} ${UKP_HEADERS} ${UKP_SOURCES}  bkoi1.rc)
target_link_libraries (bkoisrv1 ${QT_LIBRARIES} socket_rpc #${Boost_LIBRARIES}
											${Qt5Core_LIBRARIES}
											common_functions
											unfoi_32.lib
											 unols_32.lib unmbase_32.lib
											 unmfsk24_32.lib
											 BTICARD.lib BTI1553.lib VISA32.lib Winmm.lib
											 common.lib crash_generation_client.lib exception_handler.lib fm_o1_dll.lib frame_converter)


set_target_properties(bkoisrv1 PROPERTIES COMPILE_FLAGS "/MP /EHa /Zc:wchar_t /wd4503 /wd4251" )

set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} /SAFESEH:NO")
set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} /SAFESEH:NO")
set(CMAKE_MODULE_LINKER_FLAGS "${CMAKE_MODULE_LINKER_FLAGS} /SAFESEH:NO")

add_definitions(-DSEQREAD_COMM)

#set_source_files_properties(${GEN_INTERFACES} PROPERTIES GENERATED TRUE)
#set_source_files_properties(${RPC_SOURCES} PROPERTIES GENERATED TRUE)

ADD_CUSTOM_COMMAND(TARGET bkoisrv1
	PRE_BUILD
	COMMAND rpc_parser ${PROJECT_SOURCE_DIR}/application.h ${PROJECT_SOURCE_DIR} bkoi1
)


qt5_use_modules(bkoisrv1 Core Widgets Gui Network Sql SerialPort)
