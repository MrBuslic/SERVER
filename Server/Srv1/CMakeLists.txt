project(Server1)
cmake_minimum_required(VERSION 2.8)

enable_language(CXX)

add_definitions(-D__WIN32__)

file(TO_NATIVE_PATH "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}" COMMON_BIN_DIR)
file(TO_NATIVE_PATH "${PROJECT_SOURCE_DIR}" COMMON_PR_DIR)



SET(SERV_SOURCES main.cpp application.cpp STUFFModule.cpp)
SET(SERV_HEADERS application.h STUFFModule.h)

link_directories($ENV{VISA_HOME}/LIB/MSC $ENV{OMNIBUS_HOME}/lib ${Boost_LIBRARY_DIRS} ${SPO_BUILD_PATH}/lib)

SET(SOURCES common.cpp asn_server.cpp MBK07.cpp)
SET(HEADERS common.h asn_server.h MBK07.h)

include (../../recurse_source_find.txt)
include(../ComponentModify.txt)

ADD_KPA_COMPONENTS(CVK PUOP Ibep Operators Interfaces srv1Impl PowerSource FOI KPRD KPRM GSCH SCHWARZ OLS ZAPROS KPI PUPS733 OmniBus omnibus_lib MKO MFSK24  
                   MBASE MDS MT8K4L MVI102 RS422 MS OSC5 CBKTest RFSK MBKOI MBKUPI tpo_imit ab_imit bu_imit ukp_imit CVK frame BKOI
						SHRFunc	SHRModule RFSW OKs LKA kpi_lib CRC serial_port Settings Generated_tables bu_arrays ResMgr xch_mon Tools)



#TODO - Возможно нужно потом убрать:
#include(ComponentModify.txt)

#Реализованы в клиенте
 fullyremove_impl(Interfaces Upravlyayushhie_operatory_impl.cpp)
 fullyremove_impl(Interfaces Operatory_zapisi_i_vosstanovleniya_znachenij_peremennyx_impl.cpp)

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
 fullyremove_impl(Interfaces Operatory_kontrolya_kadrovoj_informacii.cpp)
 fullyremove_impl(Interfaces Operatory_kontrolya_i_chteniya_massivov_informacii.cpp)
 fullyremove_impl(Interfaces Operatory_kontrolya_i_chteniya_massivov_informacii_impl.cpp)
 fullyremove_impl(Interfaces Operatory_kontrolya_kadrovoj_informacii_impl.cpp)
 fullyremove_impl(Interfaces Operatory_kontrolya_ustrojstv_BKUPI_impl.cpp)
 fullyremove_impl(Interfaces Operatory_dlya_upravleniya_MBK02_impl.cpp)
#fullyremove_impl(Interfaces Operatory_upravleniya_BS_MCA_impl.cpp)
 fullyremove_impl(Interfaces Operatory_dlya_proverki_BTO_impl.cpp)
#fullyremove_impl(Interfaces Operatory_dlya_vydachi_KPI_cherez_PU_impl.cpp)
 fullyremove_impl(Interfaces Operatory_upravleniya_KIP_impl.cpp)
 fullyremove_impl(Interfaces Operatory_upravleniya_IBEP_impl.cpp)

 fullyremove_impl(Interfaces Operatory_upravleniya_RM_MBK04_impl.cpp)

 fullyremove_impl(Interfaces Operatory_upravleniya_pitaniem_BKUPI_impl.cpp)
 fullyremove_impl(Interfaces Operatory_dlya_izmereniya_parametrov_impl.cpp)
 fullyremove_impl(Interfaces Operatory_dlya_vzaimodejstviya_s_TEST1003_impl.cpp)
 fullyremove_impl(Interfaces Operatory_upravleniya_MCH_IKNS_impl.cpp)
 fullyremove_impl(Interfaces Operatory_upravleniya_MCH_PK_MT_impl.cpp)
 fullyremove_impl(Interfaces Operatory_dlya_imitacii_kadra_impl.cpp)

 fullyremove_impl(Interfaces Operatory_kontrolya_i_chteniya_massivov_informacii_impl.hpp)
 fullyremove_impl(Interfaces Operatory_kontrolya_kadrovoj_informacii_impl.hpp)
 fullyremove_impl(Interfaces Operatory_upravleniya_IBEP_impl.hpp)

include_directories(${KPA_COMPONENTS_INCLUDE} ${PROJECT_BINARY_DIR}	${PROJECT_SOURCE_DIR} ${PROJECT_SOURCE_DIR}/../../../vendor/breakpad/src)
link_directories($ENV{VISA_HOME}/LIB/MSC ${PROJECT_BINARY_DIR}/lib $ENV{OMNIBUS_HOME}/lib ${Boost_LIBRARY_DIRS} ${PROJECT_SOURCE_DIR}/../../../vendor/breakpad/src/client/windows/${CMAKE_BUILD_TYPE}/lib)

qt5_wrap_cpp (MOC_SOURCES  ${KPA_COMPONENTS_SOURCES} ${SERV_HEADERS})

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

add_executable(comapp1 WIN32 ${SOURCES} ${HEADERS} ${MOC_SOURCES} ${KPA_COMPONENTS_SOURCES} ${SERV_SOURCES} ${SERV_HEADERS} comapp1.rc)
target_link_libraries (comapp1 ${QT_LIBRARIES} #${Boost_LIBRARIES} 
												qtservice.lib 
											 unmosc5_32.lib unfoi_32.lib 
											 unols_32.lib unmbase_32.lib unmds32_32.lib unmvi102_32.lib unmn8i_32.lib unmt8k4l_32.lib
											 unmfsk24_32.lib Vtvm6068_32.lib unrfsw_32.lib unms_32.lib rssmf.lib
											 BTICARD.lib BTI1553.lib VISA32.lib Winmm.lib unmkprm_32.lib unmbkoi_32.lib unmbkupi_32.lib
											 cbk_pkodll.lib CBKFlash.lib rsnrpz.lib 
											 #LKALib.lib 
											 common.lib crash_generation_client.lib exception_handler.lib)

ADD_CUSTOM_COMMAND(TARGET comapp1
									 POST_BUILD
									 COMMAND idc.exe ARGS  		${COMMON_BIN_DIR}\\comapp1.exe /idl ${COMMON_BIN_DIR}\\comapp1.idl
									 COMMAND midl.exe ARGS 		${COMMON_BIN_DIR}\\comapp1.idl /tlb ${COMMON_BIN_DIR}\\comapp1.tlb
									 COMMAND dumpcpp.exe ARGS ${COMMON_BIN_DIR}\\comapp1.tlb -o 	${COMMON_BIN_DIR}\\comapp1 -n comapp1Lib
									 COMMAND cd ${COMMON_BIN_DIR} && fast_connect.exe comapp1
									 COMMAND dir ${COMMON_BIN_DIR}\\..\\..\\TLB || mkdir ${COMMON_BIN_DIR}\\..\\..\\TLB
                   COMMAND copy ${COMMON_BIN_DIR}\\comapp1.tlb ${COMMON_BIN_DIR}\\..\\..\\TLB\\comapp1.tlb /Y
                   COMMAND copy ${COMMON_BIN_DIR}\\comapp1.cpp ${COMMON_BIN_DIR}\\..\\..\\TLB\\comapp1.cpp /Y
                   COMMAND copy ${COMMON_BIN_DIR}\\comapp1.h ${COMMON_BIN_DIR}\\..\\..\\TLB\\comapp1.h /Y)

set_target_properties(comapp1 PROPERTIES COMPILE_FLAGS "/MP /EHa /Zc:wchar_t /wd\"4503\"" )

set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} /SAFESEH:NO")
set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} /SAFESEH:NO")
set(CMAKE_MODULE_LINKER_FLAGS "${CMAKE_MODULE_LINKER_FLAGS} /SAFESEH:NO")

set_source_files_properties(common.h common.cpp asn_server.h asn_server.cpp MBK07.h MBK07.cpp PROPERTIES GENERATED TRUE)

add_custom_command(OUTPUT ${COMMON_PR_DIR}\\common.cpp ${COMMON_PR_DIR}\\common.h ${COMMON_PR_DIR}\\asn_server.cpp ${COMMON_PR_DIR}\\asn_server.h ${COMMON_PR_DIR}\\MBK07.cpp ${COMMON_PR_DIR}\\MBK07.h
									 COMMAND copy ARGS ${COMMON_BIN_DIR}\\common.cpp 		${COMMON_PR_DIR}\\common.cpp /Y
									 COMMAND copy ARGS ${COMMON_BIN_DIR}\\common.h 			${COMMON_PR_DIR}\\common.h /Y
									 COMMAND copy ARGS ${COMMON_BIN_DIR}\\asn_server.cpp 		${COMMON_PR_DIR}\\asn_server.cpp /Y
									 COMMAND copy ARGS ${COMMON_BIN_DIR}\\asn_server.h 			${COMMON_PR_DIR}\\asn_server.h /Y									 
									 COMMAND copy ARGS ${COMMON_BIN_DIR}\\MBK07.cpp 		${COMMON_PR_DIR}\\MBK07.cpp /Y
									 COMMAND copy ARGS ${COMMON_BIN_DIR}\\MBK07.h 			${COMMON_PR_DIR}\\MBK07.h /Y)									 
qt5_use_modules(comapp1 Core Widgets Gui Network AxServer AxContainer Sql Script ScriptTools)
IF(DEFINED SPO_TEST)
	add_subdirectory(tests_srv1)
	add_dependencies(test_srv1 comapp1)
ENDIF()
