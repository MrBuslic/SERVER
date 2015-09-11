project(Server3)
cmake_minimum_required(VERSION 2.8)

enable_language(CXX)
set (PROJECT Server3)

add_definitions(-D__WIN32__)

find_package (Qt4 COMPONENTS QtCore QtGui QtNetwork QAxContainer QAxServer REQUIRED)
include (${QT_USE_FILE})

ADD_KPA_COMPONENTS(Interfaces srv3Impl Settings Tools)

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
fullyremove_impl(Interfaces Operatory_dlya_vzaimodejstviya_s_TEST1003_impl.cpp)
fullyremove_impl(Interfaces Operatory_dlya_izmereniya_parametrov_impl.cpp)
fullyremove_impl(Interfaces Operatory_upravleniya_pitaniem_BKUPI_impl.cpp)
fullyremove_impl(Interfaces Operatory_dlya_imitacii_kadra_impl.cpp)
fullyremove_impl(Interfaces Operatory_upravleniya_IBEP_impl.cpp)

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
fullyremove_impl(Interfaces Operatory_imitacii_informacii_impl.hpp)
fullyremove_impl(Interfaces Operatory_kontrolya_kadrovoj_informacii_impl.hpp)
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
fullyremove_impl(Interfaces Operatory_upravleniya_IBEP_impl.hpp)

set_source_files_properties(../../../../ServerSide/src/Operators/Interfaces/Operatory_upravleniya_BS_MCA_impl.hpp
                            ../../../../ServerSide/src/Operators/Interfaces/Operatory_upravleniya_BS_MCA_impl.cpp
                            ../../../../ServerSide/src/Operators/Interfaces/Operatory_dlya_vydachi_KPI_cherez_PU_impl.hpp
                            ../../../../ServerSide/src/Operators/Interfaces/Operatory_dlya_vydachi_KPI_cherez_PU_impl.cpp PROPERTIES GENERATED TRUE)

SET(SERV3_SOURCES main.cpp application.cpp ${KPA_COMPONENTS_SOURCES})
                                           
SET(SERV3_HEADERS application.h MCAPUOP.h)

ADD_KPA_COMPONENTS(Interfaces Impl)
include_directories(${KPA_COMPONENTS_INCLUDE} ${PROJECT_BINARY_DIR} ${PROJECT_SOURCE_DIR})
link_directories(${SPO_BUILD_PATH}/lib)
qt4_wrap_cpp (MOC_SOURCES ${SERV3_HEADERS} ${KPA_COMPONENTS_SOURCES})

add_executable(comapp3 WIN32 ${MOC_SOURCES} ${SERV3_SOURCES} ${SERV3_HEADERS})
target_link_libraries (comapp3 ${QT_LIBRARIES} ${Boost_LIBRARIES} qtservice.lib )

file(TO_NATIVE_PATH "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}" COMMON_BIN_DIR)
ADD_CUSTOM_COMMAND(TARGET comapp3
									 POST_BUILD
									 COMMAND idc.exe ARGS  		${COMMON_BIN_DIR}\\comapp3.exe /idl ${COMMON_BIN_DIR}\\comapp3.idl
									 COMMAND midl.exe ARGS 		${COMMON_BIN_DIR}\\comapp3.idl /tlb ${COMMON_BIN_DIR}\\comapp3.tlb
									 COMMAND dumpcpp.exe ARGS ${COMMON_BIN_DIR}\\comapp3.tlb -o 	${COMMON_BIN_DIR}\\comapp3 -n comapp3Lib
									 COMMAND cd ${COMMON_BIN_DIR} && fast_connect.exe comapp3
									 COMMAND dir ${COMMON_BIN_DIR}\\..\\..\\TLB || mkdir ${COMMON_BIN_DIR}\\..\\..\\TLB
                   COMMAND copy ${COMMON_BIN_DIR}\\comapp3.tlb ${COMMON_BIN_DIR}\\..\\..\\TLB\\comapp3.tlb /Y
                   COMMAND copy ${COMMON_BIN_DIR}\\comapp3.cpp ${COMMON_BIN_DIR}\\..\\..\\TLB\\comapp3.cpp /Y
                   COMMAND copy ${COMMON_BIN_DIR}\\comapp3.h ${COMMON_BIN_DIR}\\..\\..\\TLB\\comapp3.h /Y)
set_target_properties(comapp3 PROPERTIES COMPILE_FLAGS "/MP /EHa /Zc:wchar_t- /wd\"4503\"" )
