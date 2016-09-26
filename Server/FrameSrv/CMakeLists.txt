project(FrameServer)
cmake_minimum_required(VERSION 2.8)

enable_language(CXX)

add_definitions(-DTHIRD_SERVER)
add_definitions(-D__WIN32__)

file(TO_NATIVE_PATH "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}" COMMON_BIN_DIR)
file(TO_NATIVE_PATH "${PROJECT_SOURCE_DIR}" COMMON_PR_DIR)


find_package(Qt5Core)
find_package(Qt5Widgets)
find_package (Qt5Network)
find_package (Qt5AxContainer)
find_package (Qt5AxServer)
find_package (Qt5Test)

include (../../recurse_source_find.txt)
include(../../ComponentModify.txt)

include_directories(${Qt5Core_INCLUDES})
include_directories(${Qt5Gui_INCLUDES})
include_directories(${Qt5Widgets_INCLUDES})


SET(SERV_SOURCES main.cpp application.cpp)
SET(SERV_HEADERS application.h)

link_directories($ENV{VISA_HOME}/LIB/MSC ${Boost_LIBRARY_DIRS} ${SPO_BUILD_PATH}/lib)

SET(SOURCES common.cpp ../../COMMonitor/UKP/ukp_data.cpp ../../COMMonitor/UKP/ukp_receiver.cpp)
SET(HEADERS common.h ../../COMMonitor/UKP/ukp_data.h ../../COMMonitor/UKP/ukp_receiver.h)

ADD_KPA_COMPONENTS(PUOP Operators Interfaces frameSrvImpl KPRM Generated_tables CRC BKOI 
cyclogram_vch MBASE frame Settings bu_arrays ResMgr Tools MBKUPI)

#Реализованы в клиенте
fullyremove_impl(Interfaces Upravlyayushhie_operatory_impl.cpp)
fullyremove_impl(Interfaces Operatory_zapisi_i_vosstanovleniya_znachenij_peremennyx_impl.cpp)
fullyremove_impl(Interfaces Operatory_upravleniya_IBEP_impl.cpp)

#Эти пока не реализованы
fullyremove_impl(Interfaces Operatory_kontrolya_raboty_SPO_BU_impl.cpp)
fullyremove_impl(Interfaces Operatory_dlya_proverki_BTO_impl.cpp)
fullyremove_impl(Interfaces Upravlyayushhie_operatory_impl.cpp)
fullyremove_impl(Interfaces Operatory_zapisi_i_vosstanovleniya_znachenij_peremennyx_impl.cpp)
fullyremove_impl(Interfaces Operatory_kontrolya_ustrojstv_BKUPI_impl.cpp)
fullyremove_impl(Interfaces Operatory_dlya_upravleniya_MBK02_impl.cpp)
fullyremove_impl(Interfaces Operatory_dlya_proverki_BTO_impl.cpp)
fullyremove_impl(Interfaces Operatory_upravleniya_KIP_impl.cpp)
fullyremove_impl(Interfaces Operatory_dlya_imitacii_abonenta_MKO_impl.cpp)
fullyremove_impl(Interfaces Operatory_dlya_imitacii_soobshhenij_SPO_BU_CBK_impl.cpp)
fullyremove_impl(Interfaces Operatory_dlya_imitacii_soobshhenij_TPO_CBK_impl.cpp)
fullyremove_impl(Interfaces Operatory_dlya_kontrolya_CBK_i_raboty_s_servisnymi_kanalami_CBK_i_LKA_impl.cpp)
fullyremove_impl(Interfaces Operatory_dlya_vzaimodejstviya_s_SPO_BU_impl.cpp)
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
fullyremove_impl(Interfaces Operatory_dlya_vzaimodejstviya_s_TEST1003_impl.cpp)
fullyremove_impl(Interfaces Operatory_dlya_izmereniya_parametrov_impl.cpp)
fullyremove_impl(Interfaces Operatory_upravleniya_pitaniem_BKUPI_impl.cpp)
fullyremove_impl(Interfaces Operatory_dlya_imitacii_kadra_impl.cpp)
fullyremove_impl(Interfaces Operatory_upravleniya_BS_MCA_impl.cpp)
fullyremove_impl(Interfaces Operatory_dlya_vydachi_KPI_cherez_PU_impl.cpp)
fullyremove_impl(Interfaces Operatory_imitacii_informacii_impl.cpp)
 fullyremove_impl(Interfaces Operatory_upravleniya_RM_MBK04_impl.cpp)

fullyremove_impl(KPRM KPRMModule.cpp)
fullyremove_impl(frame FRAMEModule.cpp)
fullyremove_impl(frame syncframes.cpp)
fullyremove_impl(Generated_tables kiak_table.cpp)

fullyremove_impl(Interfaces Operatory_dlya_proverki_BTO_impl.hpp)
fullyremove_impl(Interfaces Upravlyayushhie_operatory_impl.hpp)
fullyremove_impl(Interfaces Operatory_zapisi_i_vosstanovleniya_znachenij_peremennyx_impl.hpp)
fullyremove_impl(Interfaces Operatory_kontrolya_ustrojstv_BKUPI_impl.hpp)
fullyremove_impl(Interfaces Operatory_dlya_upravleniya_MBK02_impl.hpp)
fullyremove_impl(Interfaces Operatory_dlya_proverki_BTO_impl.hpp)
fullyremove_impl(Interfaces Operatory_upravleniya_KIP_impl.hpp)
fullyremove_impl(Interfaces Operatory_dlya_imitacii_abonenta_MKO_impl.hpp)
fullyremove_impl(Interfaces Operatory_dlya_imitacii_soobshhenij_SPO_BU_CBK_impl.hpp)
fullyremove_impl(Interfaces Operatory_dlya_imitacii_soobshhenij_TPO_CBK_impl.hpp)
fullyremove_impl(Interfaces Operatory_dlya_kontrolya_CBK_i_raboty_s_servisnymi_kanalami_CBK_i_LKA_impl.hpp)
fullyremove_impl(Interfaces Operatory_dlya_vzaimodejstviya_s_SPO_BU_impl.hpp)
fullyremove_impl(Interfaces Operatory_kontrolya_raboty_SPO_BU_impl.hpp)
fullyremove_impl(Interfaces Operatory_kontrolya_ustrojstv_BKUPI_impl.hpp)
fullyremove_impl(Interfaces Operatory_kontrolya_vnekadrovoj_informacii_impl.hpp)
fullyremove_impl(Interfaces Operatory_scheta_vremeni_impl.hpp)
fullyremove_impl(Interfaces Operatory_upravleniya_nepreryvnym_kontrolem_impl.hpp)
fullyremove_impl(Interfaces Operatory_upravleniya_sredstvami_MKPA_impl.hpp)
fullyremove_impl(Interfaces Operatory_upravleniya_ustrojstvami_BKUPI_impl.hpp)
fullyremove_impl(Interfaces Operatory_vydachi_informacii_po_VCH_vxodu_i_kontrolya_rezultatov_ee_priema_impl.hpp)
fullyremove_impl(Interfaces Operatory_vydachi_komand_po_MKO_impl.hpp)
fullyremove_impl(Interfaces Operatory_vydachi_texnologicheskix_komand_i_signalov_impl.hpp)
fullyremove_impl(Interfaces Trebovaniya_k_operatoram_upravleniya_kontrolem_ASN_E_impl.hpp)
fullyremove_impl(Interfaces Operatory_upravleniya_MCH_IKNS_impl.hpp)
fullyremove_impl(Interfaces Operatory_upravleniya_MCH_PK_MT_impl.hpp)
fullyremove_impl(Interfaces Operatory_dlya_vzaimodejstviya_s_TEST1003_impl.hpp)
fullyremove_impl(Interfaces Operatory_dlya_izmereniya_parametrov_impl.hpp)
fullyremove_impl(Interfaces Operatory_upravleniya_pitaniem_BKUPI_impl.hpp)
fullyremove_impl(Interfaces Operatory_dlya_imitacii_kadra_impl.hpp)
fullyremove_impl(Interfaces Operatory_dlya_vydachi_KPI_cherez_PU_impl.hpp)
fullyremove_impl(Interfaces Operatory_upravleniya_BS_MCA_impl.hpp)
fullyremove_impl(Interfaces Operatory_imitacii_informacii_impl.hpp)
fullyremove_impl(Interfaces Operatory_upravleniya_IBEP_impl.hpp)
fullyremove_impl(KPRM KPRMModule.h)
fullyremove_impl(frame FRAMEModule.h)
fullyremove_impl(Generated_tables kiak_table.h)
fullyremove_impl(frame syncframes.h)

include_directories(${KPA_COMPONENTS_INCLUDE} ${PROJECT_BINARY_DIR}	${PROJECT_SOURCE_DIR})
link_directories($ENV{VISA_HOME}/LIB/MSC ${Boost_LIBRARY_DIRS})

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

include_directories(fpo ifunc ifunc/comp4 ifunc/snprintf pk_ooi_o1 spo_soi spo_soi/test_app tpo upr_fpo upr_fpo/Random uvp)	
add_executable(comappFrame WIN32 ${SOURCES} ${HEADERS} ${MOC_SOURCES} ${KPA_COMPONENTS_SOURCES} ${SERV_SOURCES} ${SERV_HEADERS} comappFrame.rc)
target_link_libraries (comappFrame ${Boost_LIBRARIES} qtservice.lib unmbase_32.lib unmbkupi_32.lib unmbkoi_32.lib
											  VISA32.lib unmkprm_32.lib fm_o1_dll.lib)

set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} /SAFESEH:NO")
set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} /SAFESEH:NO")
set(CMAKE_MODULE_LINKER_FLAGS "${CMAKE_MODULE_LINKER_FLAGS} /SAFESEH:NO")

ADD_CUSTOM_COMMAND(TARGET comappFrame
									 POST_BUILD
									 COMMAND idc.exe ARGS  		${COMMON_BIN_DIR}\\comappFrame.exe /idl ${COMMON_BIN_DIR}\\comappFrame.idl
									 COMMAND midl.exe ARGS 		${COMMON_BIN_DIR}\\comappFrame.idl /tlb ${COMMON_BIN_DIR}\\comappFrame.tlb
									 COMMAND dumpcpp.exe ARGS ${COMMON_BIN_DIR}\\comappFrame.tlb -o 	${COMMON_BIN_DIR}\\comappFrame -n comappFrameLib
									 COMMAND cd ${COMMON_BIN_DIR} && fast_connect.exe comappFrame
									 COMMAND dir ${COMMON_BIN_DIR}\\..\\..\\TLB || mkdir ${COMMON_BIN_DIR}\\..\\..\\TLB
                   COMMAND copy ${COMMON_BIN_DIR}\\comappFrame.tlb ${COMMON_BIN_DIR}\\..\\..\\TLB\\comappFrame.tlb /Y
                   COMMAND copy ${COMMON_BIN_DIR}\\comappFrame.cpp ${COMMON_BIN_DIR}\\..\\..\\TLB\\comappFrame.cpp /Y
                   COMMAND copy ${COMMON_BIN_DIR}\\comappFrame.h ${COMMON_BIN_DIR}\\..\\..\\TLB\\comappFrame.h /Y)

set_target_properties(comappFrame PROPERTIES COMPILE_FLAGS "/MP /EHa /Zc:wchar_t /wd\"4503\"" )

set_source_files_properties(common.h common.cpp PROPERTIES GENERATED TRUE)

add_custom_command(OUTPUT ${COMMON_PR_DIR}\\common.cpp ${COMMON_PR_DIR}\\common.h
									 COMMAND copy ARGS ${COMMON_BIN_DIR}\\common.cpp 		${COMMON_PR_DIR}\\common.cpp /Y
									 COMMAND copy ARGS ${COMMON_BIN_DIR}\\common.h 			${COMMON_PR_DIR}\\common.h /Y)									 
QT5_USE_MODULES(comappFrame Widgets Core Gui Network AxContainer AxServer test)
