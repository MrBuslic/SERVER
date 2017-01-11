project(mbk04)
cmake_minimum_required(VERSION 2.8)

enable_language(CXX)

add_definitions(-D__WIN32__)

file(TO_NATIVE_PATH "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}" COMMON_BIN_DIR)
file(TO_NATIVE_PATH "${PROJECT_SOURCE_DIR}" COMMON_PR_DIR)



SET(MBK04_SERV_SOURCES main.cpp application.cpp STUFFModule.cpp reader.cpp verificator.cpp)
SET(MBK04_SERV_HEADERS application.h STUFFModule.h reader.h verificator.h)

link_directories($ENV{VISA_HOME}/LIB/MSC ${Boost_LIBRARY_DIRS} ${SPO_BUILD_PATH}/lib)

include (../../recurse_source_find.txt)
include(../ComponentModify.txt)

ADD_KPA_COMPONENTS(PUOP Operators Interfaces mbk04Impl OLS MFSK24 MBASE Settings Tools)



#TODO - Возможно нужно потом убрать:
#include(ComponentModify.txt)

#Реализованы в клиенте
 fullyremove_impl(Interfaces Upravlyayushhie_operatory_impl.cpp)
 fullyremove_impl(Interfaces Operatory_zapisi_i_vosstanovleniya_znachenij_peremennyx_impl.cpp)


fullyremove_impl(Interfaces Operatory_kontrolya_i_chteniya_massivov_informacii_impl.cpp)
fullyremove_impl(Interfaces Operatory_kontrolya_ustrojstv_BKUPI_impl.cpp)
fullyremove_impl(Interfaces Operatory_dlya_upravleniya_MBK02_impl.cpp)
fullyremove_impl(Interfaces Operatory_upravleniya_BS_MCA_impl.cpp)
fullyremove_impl(Interfaces Operatory_dlya_proverki_BTO_impl.cpp)
fullyremove_impl(Interfaces Operatory_dlya_vydachi_KPI_cherez_PU_impl.cpp)
fullyremove_impl(Interfaces Operatory_upravleniya_KIP_impl.cpp)      

fullyremove_impl(Interfaces Operatory_dlya_imitacii_abonenta_MKO_impl.cpp)
fullyremove_impl(Interfaces Operatory_dlya_imitacii_soobshhenij_SPO_BU_CBK_impl.cpp)
fullyremove_impl(Interfaces Operatory_dlya_imitacii_soobshhenij_TPO_CBK_impl.cpp)
fullyremove_impl(Interfaces Operatory_dlya_kontrolya_CBK_i_raboty_s_servisnymi_kanalami_CBK_i_LKA_impl.cpp)
fullyremove_impl(Interfaces Operatory_dlya_vzaimodejstviya_s_SPO_BU_impl.cpp)
fullyremove_impl(Interfaces Operatory_imitacii_informacii_impl.cpp)
fullyremove_impl(Interfaces Operatory_kontrolya_kadrovoj_informacii_impl.cpp)
fullyremove_impl(Interfaces Operatory_kontrolya_raboty_SPO_BU_impl.cpp)
fullyremove_impl(Interfaces Operatory_kontrolya_ustrojstv_BKUPI_impl.cpp)
fullyremove_impl(Interfaces Operatory_kontrolya_vnekadrovoj_informacii_impl.cpp)
fullyremove_impl(Interfaces Operatory_scheta_vremeni_impl.cpp)
fullyremove_impl(Interfaces Operatory_upravleniya_nepreryvnym_kontrolem_impl.cpp)
fullyremove_impl(Interfaces Operatory_upravleniya_sredstvami_MKPA_impl.cpp)
fullyremove_impl(Interfaces Operatory_upravleniya_ustrojstvami_BKUPI_impl.cpp)
fullyremove_impl(Interfaces Operatory_vydachi_informacii_po_VCH_vxodu_i_kontrolya_rezultatov_ee_priema_impl.cpp)
fullyremove_impl(Interfaces Operatory_vydachi_komand_po_MKO_impl.cpp)
fullyremove_impl(Interfaces Operatory_vydachi_texnologicheskix_komand_i_signalov_impl.cpp)
fullyremove_impl(Interfaces Trebovaniya_k_operatoram_upravleniya_kontrolem_ASN_E_impl.cpp)
fullyremove_impl(Interfaces Operatory_upravleniya_MCH_IKNS_impl.cpp)
fullyremove_impl(Interfaces Operatory_upravleniya_MCH_PK_MT_impl.cpp)


 fullyremove_impl(Interfaces Operatory_kontrolya_kadrovoj_informacii.cpp)
 fullyremove_impl(Interfaces Operatory_kontrolya_i_chteniya_massivov_informacii.cpp)
 fullyremove_impl(Interfaces Operatory_kontrolya_i_chteniya_massivov_informacii_impl.cpp)
 fullyremove_impl(Interfaces Operatory_kontrolya_kadrovoj_informacii_impl.cpp)
 fullyremove_impl(Interfaces Operatory_upravleniya_KIP_impl.cpp)
 fullyremove_impl(Interfaces Operatory_upravleniya_IBEP_impl.cpp)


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
link_directories($ENV{VISA_HOME}/LIB/MSC ${PROJECT_BINARY_DIR}/lib ${Boost_LIBRARY_DIRS} ${PROJECT_SOURCE_DIR}/../../../vendor/breakpad/src/client/windows/${CMAKE_BUILD_TYPE}/lib)

qt5_wrap_cpp (MOC_SOURCES  ${KPA_COMPONENTS_SOURCES} ${MBK04_SERV_HEADERS})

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

add_executable(mbk04 WIN32 ${MOC_SOURCES} ${KPA_COMPONENTS_SOURCES} ${MBK04_SERV_SOURCES} ${MBK04_SERV_HEADERS} common.h)
target_link_libraries (mbk04 ${QT_LIBRARIES} #${Boost_LIBRARIES} 
												qtservice.lib unols_32.lib unmbase_32.lib unmfsk24_32.lib VISA32.lib
											 #LKALib.lib 
											 common.lib crash_generation_client.lib exception_handler.lib)

ADD_CUSTOM_COMMAND(TARGET mbk04
									 POST_BUILD
									 COMMAND idc.exe ARGS  		${COMMON_BIN_DIR}\\mbk04.exe /idl ${COMMON_BIN_DIR}\\mbk04.idl
									 COMMAND midl.exe ARGS 		${COMMON_BIN_DIR}\\mbk04.idl /tlb ${COMMON_BIN_DIR}\\mbk04.tlb
									 COMMAND dumpcpp.exe ARGS ${COMMON_BIN_DIR}\\mbk04.tlb -o 	${COMMON_BIN_DIR}\\mbk04 -n mbk04Lib
									 COMMAND cd ${COMMON_BIN_DIR} && fast_connect.exe mbk04
									 COMMAND dir ${COMMON_BIN_DIR}\\..\\..\\TLB || mkdir ${COMMON_BIN_DIR}\\..\\..\\TLB
                   COMMAND copy ${COMMON_BIN_DIR}\\mbk04.tlb ${COMMON_BIN_DIR}\\..\\..\\TLB\\mbk04.tlb /Y
                   COMMAND copy ${COMMON_BIN_DIR}\\mbk04.cpp ${COMMON_BIN_DIR}\\..\\..\\TLB\\mbk04.cpp /Y
                   COMMAND copy ${COMMON_BIN_DIR}\\mbk04.h ${COMMON_BIN_DIR}\\..\\..\\TLB\\mbk04.h /Y)

set_target_properties(mbk04 PROPERTIES COMPILE_FLAGS "/MP /EHa /Zc:wchar_t /wd\"4503\"" )

set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} /SAFESEH:NO")
set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} /SAFESEH:NO")
set(CMAKE_MODULE_LINKER_FLAGS "${CMAKE_MODULE_LINKER_FLAGS} /SAFESEH:NO")

qt5_use_modules(mbk04 Core Widgets Gui Network AxServer AxContainer Sql Script ScriptTools)

