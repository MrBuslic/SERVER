project(test_srv2)
cmake_minimum_required(VERSION 2.8)

enable_language(CXX)

add_definitions(-D__WIN32__)

file(TO_NATIVE_PATH "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}" COMMON_BIN_DIR)
file(TO_NATIVE_PATH "${PROJECT_SOURCE_DIR}" COMMON_PR_DIR)


find_package (Qt5Core)
find_package (Qt5Widgets)
find_package (Qt5Network)
find_package (Qt5AxContainer)
find_package (Qt5AxServer)
find_package (Qt5Test)
include (${QT_USE_FILE})
include(ComponentModify.txt)

SET(SERV_SOURCES test_main.cpp common.cpp)
SET(SERV_HEADERS )

SET(KPA_COMPONENTS_SOURCES)
SET(KPA_COMPONENTS_INCLUDE)
SET(MOC_SOURCES)

ADD_KPA_COMPONENTS(test_srv2 Server PUOP Interfaces Srv2 srv2Impl Impl bu_imit bu_arrays Tools frame ResMgr Generated_tables PowerSource KP50 FOI VVK IS4 KPRD KPRM GSCH OLS ADS ZAPROS KPI PUPS733 OmniBus omnibus_lib MKO MFSK24 MBASE MDS MT8K4L MN8 MN3 RS422 MS OSC5 CBKTest RFSK MBKOI MBKUPI tpo_imit ab_imit TEST_1003 RFSW OKs LKA kpi_lib CRC NRPZ RRC101 RBStd serial_port Settings OMNIBUSBOX)

#Реализованы в клиенте
fullyremove_impl(Interfaces Upravlyayushhie_operatory_impl.cpp)
fullyremove_impl(Interfaces Operatory_zapisi_i_vosstanovleniya_znachenij_peremennyx_impl.cpp)

fullyremove_impl(Srv2 main.cpp)
fullyremove_impl(Srv2 common.cpp)

fullyremove_impl(Interfaces Operatory_kontrolya_ustrojstv_BKUPI_impl.cpp)
fullyremove_impl(Interfaces Operatory_kontrolya_ustrojstv_BKUPI_impl.hpp)
fullyremove_impl(Impl		Operatory_kontrolya_ustrojstv_BKUPI.cpp)

fullyremove_impl(Interfaces Operatory_dlya_upravleniya_MBK02_impl.cpp)
fullyremove_impl(Interfaces Operatory_dlya_upravleniya_MBK02_impl.hpp)
fullyremove_impl(Impl		Operatory_dlya_upravleniya_MBK02.cpp)

fullyremove_impl(Interfaces Operatory_upravleniya_BS_MCA_impl.cpp)
fullyremove_impl(Interfaces Operatory_upravleniya_BS_MCA_impl.hpp)
fullyremove_impl(Impl		Operatory_upravleniya_BS_MCA.cpp)

fullyremove_impl(Interfaces Operatory_dlya_proverki_BTO_impl.cpp)
fullyremove_impl(Interfaces Operatory_dlya_proverki_BTO_impl.hpp)
fullyremove_impl(Impl		Operatory_dlya_proverki_BTO.cpp)

fullyremove_impl(Interfaces Operatory_dlya_vydachi_KPI_cherez_PU_impl.cpp)
fullyremove_impl(Interfaces Operatory_dlya_vydachi_KPI_cherez_PU_impl.hpp)
fullyremove_impl(Impl		Operatory_dlya_vydachi_KPI_cherez_PU.cpp)

fullyremove_impl(Interfaces Operatory_upravleniya_KIP_impl.cpp)
fullyremove_impl(Interfaces Operatory_upravleniya_KIP_impl.hpp)
fullyremove_impl(Impl		Operatory_upravleniya_KIP.cpp)

fullyremove_impl(Interfaces Operatory_dlya_imitacii_abonenta_MKO_impl.cpp)
fullyremove_impl(Interfaces Operatory_dlya_imitacii_abonenta_MKO_impl.hpp)
fullyremove_impl(Impl		Operatory_dlya_imitacii_abonenta_MKO.cpp)

fullyremove_impl(Interfaces Operatory_dlya_imitacii_soobshhenij_SPO_BU_CBK_impl.cpp)
fullyremove_impl(Interfaces Operatory_dlya_imitacii_soobshhenij_SPO_BU_CBK_impl.hpp)
fullyremove_impl(Impl		Operatory_dlya_imitacii_soobshhenij_SPO_BU_CBK.cpp)

fullyremove_impl(Interfaces Operatory_dlya_imitacii_soobshhenij_TPO_CBK_impl.cpp)
fullyremove_impl(Interfaces Operatory_dlya_imitacii_soobshhenij_TPO_CBK_impl.hpp)
fullyremove_impl(Impl		Operatory_dlya_imitacii_soobshhenij_TPO_CBK.cpp)

fullyremove_impl(Interfaces Operatory_dlya_kontrolya_CBK_i_raboty_s_servisnymi_kanalami_CBK_i_LKA_impl.cpp)
fullyremove_impl(Interfaces Operatory_dlya_kontrolya_CBK_i_raboty_s_servisnymi_kanalami_CBK_i_LKA_impl.hpp)
fullyremove_impl(Impl		Operatory_dlya_kontrolya_CBK_i_raboty_s_servisnymi_kanalami_CBK_i_LKA.cpp)

fullyremove_impl(Interfaces Operatory_dlya_vzaimodejstviya_s_SPO_BU_impl.cpp)
fullyremove_impl(Interfaces Operatory_dlya_vzaimodejstviya_s_SPO_BU_impl.hpp)
fullyremove_impl(Impl		Operatory_dlya_vzaimodejstviya_s_SPO_BU.cpp)

fullyremove_impl(Interfaces Operatory_imitacii_informacii_impl.cpp)
fullyremove_impl(Interfaces Operatory_imitacii_informacii_impl.hpp)
fullyremove_impl(Impl		Operatory_imitacii_informacii.cpp)

fullyremove_impl(Interfaces Operatory_kontrolya_kadrovoj_informacii_impl.cpp)
fullyremove_impl(Interfaces Operatory_kontrolya_kadrovoj_informacii_impl.hpp)
fullyremove_impl(Impl		Operatory_kontrolya_kadrovoj_informacii.cpp)

fullyremove_impl(Interfaces Operatory_kontrolya_raboty_SPO_BU_impl.cpp)
fullyremove_impl(Interfaces Operatory_kontrolya_raboty_SPO_BU_impl.hpp)
fullyremove_impl(Impl		Operatory_kontrolya_raboty_SPO_BU.cpp)

fullyremove_impl(Interfaces Operatory_kontrolya_ustrojstv_BKUPI_impl.cpp)
fullyremove_impl(Interfaces Operatory_kontrolya_ustrojstv_BKUPI_impl.hpp)
fullyremove_impl(Impl		Operatory_kontrolya_ustrojstv_BKUPI.cpp)

fullyremove_impl(Interfaces Operatory_kontrolya_vnekadrovoj_informacii_impl.cpp)
fullyremove_impl(Interfaces Operatory_kontrolya_vnekadrovoj_informacii_impl.hpp)
fullyremove_impl(Impl		Operatory_kontrolya_vnekadrovoj_informacii.cpp)

fullyremove_impl(Interfaces Operatory_scheta_vremeni_impl.cpp)
fullyremove_impl(Interfaces Operatory_scheta_vremeni_impl.hpp)
fullyremove_impl(Impl		Operatory_scheta_vremeni.cpp)

fullyremove_impl(Interfaces Operatory_upravleniya_nepreryvnym_kontrolem_impl.cpp)
fullyremove_impl(Interfaces Operatory_upravleniya_nepreryvnym_kontrolem_impl.hpp)
fullyremove_impl(Impl		Operatory_upravleniya_nepreryvnym_kontrolem.cpp)

fullyremove_impl(Interfaces Operatory_upravleniya_sredstvami_MKPA_impl.cpp)
fullyremove_impl(Interfaces Operatory_upravleniya_sredstvami_MKPA_impl.hpp)
fullyremove_impl(Impl		Operatory_upravleniya_sredstvami_MKPA.cpp)

fullyremove_impl(Interfaces Operatory_upravleniya_ustrojstvami_BKUPI_impl.cpp)
fullyremove_impl(Interfaces Operatory_upravleniya_ustrojstvami_BKUPI_impl.hpp)
fullyremove_impl(Impl		Operatory_upravleniya_ustrojstvami_BKUPI.cpp)

fullyremove_impl(Interfaces Operatory_vydachi_informacii_po_VCH_vxodu_i_kontrolya_rezultatov_ee_priema_impl.cpp)
fullyremove_impl(Interfaces Operatory_vydachi_informacii_po_VCH_vxodu_i_kontrolya_rezultatov_ee_priema_impl.hpp)
fullyremove_impl(Impl		Operatory_vydachi_informacii_po_VCH_vxodu_i_kontrolya_rezultatov_ee_priema.cpp)

fullyremove_impl(Interfaces Operatory_vydachi_komand_po_MKO_impl.cpp)
fullyremove_impl(Interfaces Operatory_vydachi_komand_po_MKO_impl.hpp)
fullyremove_impl(Impl		Operatory_vydachi_komand_po_MKO.cpp)

fullyremove_impl(Interfaces Operatory_vydachi_texnologicheskix_komand_i_signalov_impl.cpp)
fullyremove_impl(Interfaces Operatory_vydachi_texnologicheskix_komand_i_signalov_impl.hpp)
fullyremove_impl(Impl		Operatory_vydachi_texnologicheskix_komand_i_signalov.cpp)

fullyremove_impl(Interfaces Trebovaniya_k_operatoram_upravleniya_kontrolem_ASN_E_impl.cpp)
fullyremove_impl(Interfaces Trebovaniya_k_operatoram_upravleniya_kontrolem_ASN_E_impl.hpp)
fullyremove_impl(Impl		Trebovaniya_k_operatoram_upravleniya_kontrolem_ASN_E.cpp)

fullyremove_impl(Interfaces Operatory_upravleniya_MCH_IKNS_impl.cpp)
fullyremove_impl(Interfaces Operatory_upravleniya_MCH_IKNS_impl.hpp)
fullyremove_impl(Impl		Operatory_upravleniya_MCH_IKNS.cpp)

fullyremove_impl(Interfaces Operatory_upravleniya_MCH_PK_MT_impl.cpp)
fullyremove_impl(Interfaces Operatory_upravleniya_MCH_PK_MT_impl.hpp)
fullyremove_impl(Impl		Operatory_upravleniya_MCH_PK_MT.cpp)

add_subdirectory(${VENDORS_DIR} vendors)

GET_PROPERTY(GMOCK_INCLUDE GLOBAL PROPERTY GMOCK_INCLUDE_DIR)
GET_PROPERTY(GTEST_INCLUDE GLOBAL PROPERTY GTEST_INCLUDE_DIR)
GET_PROPERTY(G_PATCH       GLOBAL PROPERTY GMOCK_PATCH)

include_directories(${KPA_COMPONENTS_INCLUDE} ${PROJECT_BINARY_DIR}	 ${PROJECT_SOURCE_DIR} ${GMOCK_INCLUDE} ${GTEST_INCLUDE})
link_directories   ($ENV{VISA_HOME}/LIB/MSC   $ENV{OMNIBUS_HOME}/lib ${Boost_LIBRARY_DIRS} ${GMOCK_INCLUDE} ${GTEST_INCLUDE})

ADD_DEFINITIONS(-D__WIN32__ -D_TEST_FACILITY_)
SET(TEST_LIB "_debug")

enable_testing()

#qt4_wrap_cpp (MOC_SOURCES  ${KPA_COMPONENTS_SOURCES} ${SERV_HEADERS})

set_source_files_properties(common.h common.cpp ${MOC_SOURCES} PROPERTIES GENERATED TRUE)

SET(OPERATORS)
SET(OPERATORS_GEN)
SET(OMNIBUS_FILES)
SET(DEVICES)
SET(DEVICES_MISC)
SET(MOCK_OBJECTS)
foreach(srcFile ${KPA_COMPONENTS_SOURCES})
    set(tmp_fname)
    string( TOLOWER "${srcFile}" tmp_fname )
    if(${srcFile} MATCHES "Operatory.*impl")
      list(APPEND OPERATORS_GEN ${srcFile})
	elseif(${srcFile} MATCHES ".*_mock.*")
	  list(APPEND MOCK_OBJECTS ${srcFile})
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
source_group(GENERATED_MOC FILES ${MOC_SOURCES})
source_group(MOCK FILES ${MOCK_OBJECTS})

add_executable(test_srv2 ${SOURCES} ${HEADERS} ${MOC_SOURCES} ${KPA_COMPONENTS_SOURCES} ${SERV_SOURCES} ${SERV_HEADERS})
target_link_libraries (test_srv2 ${QT_LIBRARIES} ${Boost_LIBRARIES} qtservice.lib gtest.lib gtest_main.lib gmock.lib gmock_main.lib
											 unkp50_32.lib unmosc5_32.lib unfoi_32.lib unvvk4.lib unis4.lib unmt8k4l_32.lib
											 unols_32.lib unmbase_32.lib unmds32_32.lib unmn8i_32.lib unmn3i_32.lib 
											 unmfsk24_32.lib Vtvm6068_32.lib unrfsw_32.lib unads128_32.lib unms_32.lib 
											 VISA32.lib Winmm.lib unmkprm_32.lib unmbkoi_32.lib unmbkupi_32.lib
											 cbk_pkodll.lib CBKFlash.lib unrbstd_32.lib rsnrpz.lib test1003.lib LKALib.lib)

set_target_properties(test_srv2 PROPERTIES COMPILE_FLAGS "${COMPILE_FLAGS} /EHa /MP /Zc:wchar_t- /wd\"4503\"" 
                                          LINK_FLAGS    "/NODEFAULTLIB:BTI1553.lib /NODEFAULTLIB:BTICARD.lib /SUBSYSTEM:CONSOLE")

add_custom_command(OUTPUT 
									${CMAKE_CURRENT_SOURCE_DIR}/common.cpp 
									 COMMAND ${CMAKE_COMMAND} -E copy "${COMMON_BIN_DIR}/common.cpp"		"${CMAKE_CURRENT_SOURCE_DIR}/common.cpp")
add_custom_command(OUTPUT 
									${CMAKE_CURRENT_SOURCE_DIR}/common.h 
									 COMMAND ${CMAKE_COMMAND} -E copy "${COMMON_BIN_DIR}/common.h" 			"${CMAKE_CURRENT_SOURCE_DIR}/common.h")

add_test(test_cases test_srv2)
