project(ServerSide)
cmake_minimum_required(VERSION 2.8)

enable_language(CXX)
add_definitions(-DUNICODE -D_UNICODE -DWIN32 -DTEST_ENV -D__WIN32__)

find_package (Qt4 COMPONENTS QtNetwork QtCore QtGui QAxContainer REQUIRED)
include (${QT_USE_FILE})

ADD_KPA_COMPONENTS(Server PUOP Interfaces Impl PowerSource KP50 FOI VVK IS4 KPRD KPRM GSCH OLS ADS ZAPROS KPI OmniBus omnibus_lib MKO MFSK24 MBASE MDS MN8 MN3 RS422 MS OSC5 CBKTest RFSK MBKOI 
									 RFSW OKs LKA kpi_lib CRC RRC101 RBStd serial_port)

SET(SOURCES TestCases.hpp tests_mkprm.hpp tests_power.hpp tests_vnekadr_inf.hpp)

SET(GEN_SOURCES common.cpp asn_server.cpp)
SET(GEN_HEADERS common.h asn_server.h)

qt4_wrap_cpp (MOC_SOURCES ${KPA_COMPONENTS_SOURCES} ${SOURCES})

include_directories(${KPA_COMPONENTS_INCLUDE})

include(ComponentModify.txt)

remove_impl(Server main.cpp)
remove_impl(MDS MDSModule.cpp)
remove_impl(KPI OmnibusKPI.cpp)
remove_impl(omnibus_lib OMNI_controller.cpp)
remove_impl(OmniBus OMNIBUSModule.cpp OMNIBUSModuleDevice.cpp)
remove_impl(PowerSource PSModule.cpp)
remove_impl(OLS OLSModule.cpp)
remove_impl(GSCH GSCHModule.cpp)
remove_impl(OSC5 OSC5Module.cpp)
remove_impl(RFSW RFSWModule.cpp) 
remove_impl(MBKOI MBKOIModule.cpp) 
remove_impl(KPRM MKPRMModule.cpp) 

#Реализованы в клиенте
fullyremove_impl(Interfaces Upravlyayushhie_operatory.cpp)
fullyremove_impl(Interfaces Operatory_zapisi_i_vosstanovleniya_znachenij_peremennyx_.cpp)

#Эти пока не реализованы
fullyremove_impl(Interfaces Operatory_kontrolya_ustrojstv_BKUPI.cpp)
fullyremove_impl(Interfaces Operatory_upravleniya_nepreryvnym_kontrolem.cpp)

add_executable(test_app ${MOC_SOURCES} ${KPA_COMPONENTS_SOURCES} ${SOURCES})
target_link_libraries(test_app ${QT_LIBRARIES} ${QT_QTTEST_LIBRARY} ${Boost_LIBRARIES} qtservice.lib 
											 					unkp50_32.lib unmosc5_32.lib unfoi_32.lib unvvk4.lib unis4.lib 
											 					unols_32.lib unmbase_32.lib unmds32_32.lib unmn8i_32.lib unmn3i_32.lib 
											 					unmfsk24_32.lib Vtvm6068_32.lib unrfsw_32.lib unads128_32.lib unms_32.lib 
											 					BTICARD.lib BTI1553.lib VISA32.lib Winmm.lib unmkprm_32.lib unmbkoi_32.lib
											 					cbk_pkodll.lib CBKFlash.lib unrbstd_32.lib)
											 					
set_source_files_properties(common.h common.cpp PROPERTIES GENERATED TRUE)

add_custom_command(OUTPUT ${COMMON_PR_DIR}\\common.cpp ${COMMON_PR_DIR}\\common.h
									 COMMAND copy ARGS ${COMMON_BIN_DIR}\\common.cpp 		${COMMON_PR_DIR}\\common.cpp /Y
									 COMMAND copy ARGS ${COMMON_BIN_DIR}\\common.h 			${COMMON_PR_DIR}\\common.h /Y)

set_source_files_properties(asn_server.h asn_server.cpp PROPERTIES GENERATED TRUE)

add_custom_command(OUTPUT ${COMMON_PR_DIR}\\asn_server.cpp ${COMMON_PR_DIR}\\asn_server.h
									 COMMAND copy ARGS ${COMMON_BIN_DIR}\\asn_server.cpp 		${COMMON_PR_DIR}\\asn_server.cpp /Y
									 COMMAND copy ARGS ${COMMON_BIN_DIR}\\asn_server.h 			${COMMON_PR_DIR}\\asn_server.h /Y)											 					
