project(Server1)
cmake_minimum_required(VERSION 2.8)

set(CMAKE_AUTOMOC ON)
enable_language(CXX)

add_definitions(-DFIRST_SERVER)
add_definitions(-D__WIN32__)

file(TO_NATIVE_PATH "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}" COMMON_BIN_DIR)
file(TO_NATIVE_PATH "${PROJECT_SOURCE_DIR}" COMMON_PR_DIR)

file(TO_NATIVE_PATH "${Generated_tables_DIR}/table.cpp" GEN_TABLE_CPP)
file(TO_NATIVE_PATH "${Generated_tables_DIR}/kiak_table.cpp" GEN_KIAK_TABLE_CPP)
string(REPLACE "\\" "/" GEN_TABLE_CPP ${GEN_TABLE_CPP})
string(REPLACE "\\" "/" GEN_KIAK_TABLE_CPP ${GEN_KIAK_TABLE_CPP})

SET(SERV_SOURCES main.cpp application.cpp STUFFModule.cpp BAOTempControl.cpp TempControlResistance.cpp SignalBreak13.cpp ${GEN_TABLE_CPP} ${GEN_KIAK_TABLE_CPP})
SET(SERV_HEADERS application.h STUFFModule.h BAOTempControl.h TempControlResistance.h SignalBreak13.h)

link_directories($ENV{VISA_HOME}/LIB/MSC $ENV{OMNIBUS_HOME}/lib ${Boost_LIBRARY_DIRS} ${SPO_BUILD_PATH}/lib)

#SET(SOURCES common.cpp asn_server.cpp MBK07.cpp)
#SET(HEADERS common.h asn_server.h MBK07.h)

include (../../recurse_source_find.txt)
include(../ComponentModify.txt)

ADD_KPA_COMPONENTS(CVK PUOP Ibep Operators srv1Impl PowerSource FOI KPRD KPRM GSCH SCHWARZ OLS ZAPROS KPI PUPS733 OmniBus omnibus_lib MKO MFSK24
                   MBASE MDS MT8K4L MVI102 RS422 MS OSC5 CBKTest RFSK MBKOI MBKUPI tpo_imit ab_imit bu_imit ukp_imit CVK frame BKOI
						SHRFunc	SHRModule RFSW OKs LKA kpi_lib CRC serial_port Settings Generated_tables bu_arrays ResMgr xch_mon Tools)


 fullyremove_impl(frame cbkinf_descriptor.h)
 fullyremove_impl(frame cbkinf_descriptor.cpp)
 fullyremove_impl(frame frame_inf_xmlparser.hpp)
 fullyremove_impl(frame frameReceiver.cpp)
 fullyremove_impl(frame frameReceiver.h)
 fullyremove_impl(frame MKIModule.cpp)
 fullyremove_impl(frame MKIModule.h)
 fullyremove_impl(frame FRAMEModule.cpp)
 fullyremove_impl(frame FRAMEModule.h)
 fullyremove_impl(frame mchi_descriptor.hpp)
 fullyremove_impl(frame frameSettings.hpp)
 fullyremove_impl(KPRM MKPRMModule.cpp)
 fullyremove_impl(KPRM MKPRMModule.h)
 fullyremove_impl(BKOI Proc_vosst_adapter.cpp)
 fullyremove_impl(BKOI Proc_vosst_adapter.h)
 fullyremove_impl(BKOI MsgStructInfo.cpp)
 fullyremove_impl(BKOI MsgStructInfo.h)
 fullyremove_impl(BKOI FrameConverter.cpp)
 fullyremove_impl(BKOI FrameConverter.h)
 fullyremove_impl(BKOI CadrInfo.cpp)
 fullyremove_impl(BKOI CadrInfo.h)
 fullyremove_impl(BKOI bkoi_math.cpp)
 fullyremove_impl(BKOI bkoi_math.h)
 fullyremove_impl(BKOI bkoi_inf_descriptor.cpp)
 fullyremove_impl(BKOI bkoi_inf_descriptor.h)

#TODO - Возможно нужно потом убрать:
#include(ComponentModify.txt)


SET (INTERFACES_DIR ${PROJECT_SOURCE_DIR}/../../src/Operators/Interfaces)



#SET(GEN_INTERFACES
				#${INTERFACES_DIR}/Operatory_dlya_imitacii_abonenta_MKO_impl.cpp
#				${INTERFACES_DIR}/Operatory_dlya_imitacii_soobshhenij_SPO_BU_CBK_impl.cpp
#				${INTERFACES_DIR}/Operatory_dlya_imitacii_soobshhenij_TPO_CBK_impl.cpp
#				${INTERFACES_DIR}/Operatory_dlya_kontrolya_CBK_i_raboty_s_servisnymi_kanalami_CBK_i_LKA_impl.cpp
#				${INTERFACES_DIR}/Operatory_dlya_vzaimodejstviya_s_SPO_BU_impl.cpp
#				${INTERFACES_DIR}/Operatory_imitacii_informacii_impl.cpp
#				${INTERFACES_DIR}/Operatory_kontrolya_raboty_SPO_BU_impl.cpp
#				${INTERFACES_DIR}/Operatory_dlya_vydachi_KPI_cherez_PU_impl.cpp
#				${INTERFACES_DIR}/Operatory_upravleniya_BS_MCA_impl.cpp
#				${INTERFACES_DIR}/Operatory_kontrolya_vnekadrovoj_informacii_impl.cpp
#				${INTERFACES_DIR}/Operatory_scheta_vremeni_impl.cpp
#				${INTERFACES_DIR}/Operatory_upravleniya_nepreryvnym_kontrolem_impl.cpp
#				${INTERFACES_DIR}/Operatory_upravleniya_sredstvami_MKPA_impl.cpp
#				${INTERFACES_DIR}/Operatory_upravleniya_ustrojstvami_BKUPI_impl.cpp
#				${INTERFACES_DIR}/Operatory_vydachi_informacii_po_VCH_vxodu_i_kontrolya_rezultatov_ee_priema_impl.cpp
#				${INTERFACES_DIR}/Operatory_vydachi_komand_po_MKO_impl.cpp
#				${INTERFACES_DIR}/Operatory_vydachi_texnologicheskix_komand_i_signalov_impl.cpp
#				)

include_directories(${KPA_COMPONENTS_INCLUDE} ${PROJECT_BINARY_DIR}	${PROJECT_SOURCE_DIR} ${PROJECT_SOURCE_DIR}/../../../vendor/breakpad/src ${INTERFACES_DIR} ${PROJECT_SOURCE_DIR}/../../../lib/socket_rpc/include ${PROJECT_SOURCE_DIR}/../../../lib/frame_converter)
include_directories(${PROJECT_SOURCE_DIR}/Tcp_TRX)
link_directories($ENV{VISA_HOME}/LIB/MSC ${PROJECT_BINARY_DIR}/lib $ENV{OMNIBUS_HOME}/lib ${PROJECT_SOURCE_DIR}/../../../lib/common_functions ${PROJECT_SOURCE_DIR}/../../../lib/common_widgets ${Boost_LIBRARY_DIRS} ${PROJECT_SOURCE_DIR}/../../../vendor/breakpad/src/client/windows/${CMAKE_BUILD_TYPE}/lib)

###
#if (NOT CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
#    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Werror")
#endif()
find_package(libmongocxx REQUIRED)
include_directories(${LIBMONGOCXX_INCLUDE_DIRS})
###


SET(RPC_SOURCES 		${PROJECT_SOURCE_DIR}/comapp1_socket_rpc.h
					${PROJECT_SOURCE_DIR}/comapp1_socket_rpc.cpp
					${PROJECT_SOURCE_DIR}/../../COMMonitor/monitor_rpc.h
                    ${PROJECT_SOURCE_DIR}/../../COMMonitor/monitor_rpc.cpp
					${PROJECT_SOURCE_DIR}/../../MBK07/mbk07_rpc.h
                    ${PROJECT_SOURCE_DIR}/../../MBK07/mbk07_rpc.cpp
					${PROJECT_SOURCE_DIR}/../../Server/UKP/ukp_rpc.h
					${PROJECT_SOURCE_DIR}/../../Server/UKP/ukp_rpc.cpp
)

SET(TRX_SOURCES 		Tcp_TRX/Tcp_TRX.h Tcp_TRX/Tcp_TRX.cpp Tcp_TRX/cmn.h Tcp_TRX/cmn.cpp
                   
)

#qt5_wrap_cpp (MOC_SOURCES  ${KPA_COMPONENTS_SOURCES} ${SERV_HEADERS})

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

add_executable(comapp1 WIN32 ${SOURCES} ${HEADERS} ${RPC_SOURCES} ${GEN_INTERFACES} ${KPA_COMPONENTS_SOURCES} ${SERV_SOURCES} ${SERV_HEADERS} comapp1.rc ${TRX_SOURCES})
target_link_libraries (comapp1 ${QT_LIBRARIES} socket_rpc #${Boost_LIBRARIES}
											 unmosc5_32.lib unfoi_32.lib
											 unols_32.lib unmbase_32.lib unmds32_32.lib unmvi102_32.lib unmn8i_32.lib unmt8k4l_32.lib
											 unmfsk24_32.lib Vtvm6068_32.lib unrfsw_32.lib unms_32.lib rssmf.lib
											 BTICARD.lib BTI1553.lib VISA32.lib Winmm.lib unmkprm_32.lib unmbkoi_32.lib unmbkupi_32.lib
											 cbk_pkodll.lib CBKFlash.lib rsnrpz.lib
											 #LKALib.lib
											 common.lib crash_generation_client.lib exception_handler.lib db_ctrl mongo_controller_v3 common_widgets ${LIBMONGOCXX_LIBRARIES})

set_target_properties(comapp1 PROPERTIES COMPILE_FLAGS "/MP /EHa /Zc:wchar_t /wd4503 /wd4251" )

set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} /SAFESEH:NO")
set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} /SAFESEH:NO")
set(CMAKE_MODULE_LINKER_FLAGS "${CMAKE_MODULE_LINKER_FLAGS} /SAFESEH:NO")

#set_source_files_properties(${GEN_INTERFACES} PROPERTIES GENERATED TRUE)
#set_source_files_properties(${RPC_SOURCES} PROPERTIES GENERATED TRUE)

ADD_CUSTOM_COMMAND(TARGET comapp1
	PRE_BUILD
	COMMAND rpc_parser ${PROJECT_SOURCE_DIR}/application.h ${PROJECT_SOURCE_DIR} comapp1
)

qt5_use_modules(comapp1 Core Widgets Gui Network Sql SerialPort)

set (COMAPP1_plugin_SOURCES comapp1_plugin.h comapp1_plugin.cpp ${PROJECT_SOURCE_DIR}/comapp1_rpc.h ${PROJECT_SOURCE_DIR}/comapp1_rpc.cpp)

add_library(comapp1_plugin SHARED ${COMAPP1_plugin_SOURCES} )
target_link_libraries(comapp1_plugin ${Qt5Core_LIBRARIES}  ${Qt5Widgets_LIBRARIES} common_functions db_ctrl mongo_controller_v3 socket_rpc)
qt5_use_modules(comapp1_plugin Core Widgets)