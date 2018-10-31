project(bkoisrv2)
cmake_minimum_required(VERSION 2.8)

set(CMAKE_AUTOMOC ON)
enable_language(CXX)

add_definitions(-D__WIN32__ -DBKOI2_SERVER)
add_definitions(-DSTATIC_LIBMONGOCLIENT)


file(TO_NATIVE_PATH "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}" COMMON_BIN_DIR)
file(TO_NATIVE_PATH "${PROJECT_SOURCE_DIR}" COMMON_PR_DIR)

SET(RPC_SOURCES 		${PROJECT_SOURCE_DIR}/bkoi2_socket_rpc.h
					${PROJECT_SOURCE_DIR}/bkoi2_socket_rpc.cpp
					${PROJECT_SOURCE_DIR}/../../COMMonitor/monitor_rpc.h
                    ${PROJECT_SOURCE_DIR}/../../COMMonitor/monitor_rpc.cpp

)

SET(BKOI2_SERV_SOURCES main.cpp application.cpp STUFFModule.cpp PSThread.cpp)
SET(BKOI2_SERV_HEADERS application.h STUFFModule.h PSThread.h)

link_directories($ENV{VISA_HOME}/LIB/MSC ${Boost_LIBRARY_DIRS} ${SPO_BUILD_PATH}/lib)

include (../../recurse_source_find.txt)
include(../ComponentModify.txt)

ADD_KPA_COMPONENTS(PUOP Operators ksoibkoi2Impl OLS BKOIOLS USU Settings PowerSource Tools frame ResMgr)


#TODO - Возможно нужно потом убрать:
#include(ComponentModify.txt)

#Реализованы в клиенте
#SET (INTERFACES_DIR ${PROJECT_SOURCE_DIR}/../../src/Operators/Interfaces)

#SET(GEN_INTERFACES ${INTERFACES_DIR}/Operatory_analiza_prinyatoj_iz_BKOI_kadrovoj_informacii_impl.cpp
#				${INTERFACES_DIR}/Operatory_po_obespecheniyu_energosnabzheniya_impl.cpp
#				${INTERFACES_DIR}/Operatory_priyoma_iz_BKOI_kadrovoj_informacii_impl.cpp
#				${INTERFACES_DIR}/Operatory_vydachi_v_BKOI_kadrovoj_informacii_impl.cpp)

include_directories(${KPA_COMPONENTS_INCLUDE} $ENV{MONGO_HOME}/include ${PROJECT_BINARY_DIR} ${PROJECT_SOURCE_DIR} ${PROJECT_SOURCE_DIR}/../../../vendor/breakpad/src ${PROJECT_SOURCE_DIR}/../../../lib/frame_converter ${PROJECT_SOURCE_DIR}/../../../lib/socket_rpc/include ${PROJECT_SOURCE_DIR}/../../../lib/db_ctrl ${PROJECT_SOURCE_DIR}/../../../lib/common_functions ${PROJECT_SOURCE_DIR}/../../../lib/db_ctrl ${PROJECT_SOURCE_DIR}/../../../lib/mongo_ctrl ${INTERFACES_DIR})
link_directories($ENV{VISA_HOME}/LIB/MSC ${PROJECT_BINARY_DIR}/lib ${Boost_LIBRARY_DIRS} ${PROJECT_SOURCE_DIR}/../../../vendor/breakpad/src/client/windows/${CMAKE_BUILD_TYPE}/lib $ENV{MONGO_HOME}/lib)

#qt5_wrap_cpp (MOC_SOURCES  ${KPA_COMPONENTS_SOURCES} ${BKOI2_SERV_HEADERS})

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

add_executable(bkoisrv2 WIN32 ${RPC_SOURCES} ${KPA_COMPONENTS_SOURCES} 
		${BKOI2_SERV_SOURCES} ${BKOI2_SERV_HEADERS} ${GEN_INTERFACES} 
		${UKP_HEADERS} ${UKP_SOURCES} bkoi2.rc)

target_link_libraries (bkoisrv2 ${QT_LIBRARIES} #${Boost_LIBRARIES} 
												socket_rpc unols_32.lib VISA32.lib
											 #LKALib.lib 
											 common.lib crash_generation_client.lib 
											 exception_handler.lib
											 fm_o1_dll.lib frame_converter db_ctrl common_functions)

set_target_properties(bkoisrv2 PROPERTIES COMPILE_FLAGS "/MP /EHa /Zc:wchar_t /wd\"4503\"" )

#set_source_files_properties(${GEN_INTERFACES} PROPERTIES GENERATED TRUE)
#set_source_files_properties(${RPC_SOURCES} PROPERTIES GENERATED TRUE)

set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} /SAFESEH:NO")
set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} /SAFESEH:NO")
set(CMAKE_MODULE_LINKER_FLAGS "${CMAKE_MODULE_LINKER_FLAGS} /SAFESEH:NO")

ADD_CUSTOM_COMMAND(TARGET bkoisrv2
	PRE_BUILD
	COMMAND rpc_parser ${PROJECT_SOURCE_DIR}/application.h ${PROJECT_SOURCE_DIR} bkoi2
)

qt5_use_modules(bkoisrv2 Core Widgets Gui Network Sql SerialPort)

