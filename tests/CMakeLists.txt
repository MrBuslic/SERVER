project(test_KPA)
cmake_minimum_required(VERSION 2.8)

enable_language(CXX)

SET(GMOCK_INCLUDE_DIR "${PROJECT_SOURCE_DIR}/../../vendor/gmock-1.6.0/include")
SET(GTEST_INCLUDE_DIR "${PROJECT_SOURCE_DIR}/../../vendor/gmock-1.6.0/gtest/include")

add_definitions(-D__WIN32__)

file(TO_NATIVE_PATH "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}" COMMON_BIN_DIR)
file(TO_NATIVE_PATH "${PROJECT_SOURCE_DIR}" COMMON_PR_DIR)

find_package (Qt4 COMPONENTS QtCore QtGui QtNetwork QAxContainer QAxServer qttest REQUIRED)
include (${QT_USE_FILE})
include(ComponentModify.txt)

SET(SERV_SOURCES test_main.cpp mocks/OmnibusModule_mock.hpp)
SET(SERV_HEADERS )

link_directories($ENV{VISA_HOME}/LIB/MSC $ENV{OMNIBUS_HOME}/lib ${Boost_LIBRARY_DIRS})

ADD_KPA_COMPONENTS(tests Server PUOP Interfaces Impl PowerSource KP50 FOI VVK IS4 KPRD KPRM GSCH OLS ADS ZAPROS KPI PUPS733 OmniBus omnibus_lib MKO MFSK24 
                   MBASE MDS MT8K4L MN8 MN3 RS422 MS OSC5 CBKTest RFSK MBKOI MBKUPI tpo_imit ab_imit TEST_1003
									 RFSW OKs LKA kpi_lib CRC NRPZ RRC101 RBStd serial_port Settings OMNIBUSBOX)

#Реализованы в клиенте
fullyremove_impl(Interfaces Upravlyayushhie_operatory_impl.cpp)
fullyremove_impl(Interfaces Operatory_zapisi_i_vosstanovleniya_znachenij_peremennyx__impl.cpp)

fullyremove_impl(Server main.cpp)

#Эти пока не реализованы
fullyremove_impl(Interfaces Operatory_kontrolya_ustrojstv_BKUPI_impl.cpp)
fullyremove_impl(Interfaces Operatory_dlya_upravleniya_MBK02_impl.cpp)
fullyremove_impl(Interfaces Operatory_upravleniya_BS_MCA_impl.cpp)
fullyremove_impl(Interfaces Operatory_upravleniya_BS_MCA_impl.hpp)
fullyremove_impl(Impl Operatory_upravleniya_BS_MCA.cpp)

fullyremove_impl(Impl Operatory_dlya_proverki_BTO.cpp)
fullyremove_impl(Interfaces Operatory_dlya_proverki_BTO_impl.cpp)
fullyremove_impl(Interfaces Operatory_dlya_proverki_BTO_impl.hpp)

fullyremove_impl(Impl Operatory_dlya_vydachi_KPI_cherez_PU.cpp)
fullyremove_impl(Interfaces Operatory_dlya_vydachi_KPI_cherez_PU_impl.cpp)
fullyremove_impl(Interfaces Operatory_dlya_vydachi_KPI_cherez_PU_impl.hpp)


include_directories(${KPA_COMPONENTS_INCLUDE} ${PROJECT_BINARY_DIR}	${PROJECT_SOURCE_DIR} ${GMOCK_INCLUDE_DIR} ${GTEST_INCLUDE_DIR})
link_directories($ENV{VISA_HOME}/LIB/MSC $ENV{OMNIBUS_HOME}/lib ${Boost_LIBRARY_DIRS} ${GMOCK_INCLUDE_DIR} ${GTEST_INCLUDE_DIR})

ADD_DEFINITIONS(-D__WIN32__ -D_TEST_FACILITY_)
SET(TEST_LIB "_debug")

add_subdirectory("${PROJECT_SOURCE_DIR}/../../vendor/gmock-1.6.0" "gmock-1.6.0")

if ( CMAKE_BUILD_TYPE STREQUAL "Debug" )
  set_target_properties(gmock      PROPERTIES COMPILE_FLAGS "${COMPILE_FLAGS} /MDd")
  set_target_properties(gmock_main PROPERTIES COMPILE_FLAGS "${COMPILE_FLAGS} /MDd")
  set_target_properties(gtest      PROPERTIES COMPILE_FLAGS "${COMPILE_FLAGS} /MDd")
  set_target_properties(gtest_main PROPERTIES COMPILE_FLAGS "${COMPILE_FLAGS} /MDd")
else(CMAKE_BUILD_TYPE STREQUAL "Debug" )
  set_target_properties(gmock      PROPERTIES COMPILE_FLAGS "${COMPILE_FLAGS} /MD")
  set_target_properties(gmock_main PROPERTIES COMPILE_FLAGS "${COMPILE_FLAGS} /MD")
  set_target_properties(gtest      PROPERTIES COMPILE_FLAGS "${COMPILE_FLAGS} /MD")
  set_target_properties(gtest_main PROPERTIES COMPILE_FLAGS "${COMPILE_FLAGS} /MD")
endif(CMAKE_BUILD_TYPE STREQUAL "Debug" )


enable_testing()

qt4_wrap_cpp (MOC_SOURCES  ${KPA_COMPONENTS_SOURCES} ${SERV_HEADERS})

add_executable(test_app ${SOURCES} ${HEADERS} ${MOC_SOURCES} ${KPA_COMPONENTS_SOURCES} ${SERV_SOURCES} ${SERV_HEADERS})
target_link_libraries (test_app ${QT_LIBRARIES} ${Boost_LIBRARIES} qtservice.lib gtest gtest_main gmock
											 unkp50_32.lib unmosc5_32.lib unfoi_32.lib unvvk4.lib unis4.lib unmt8k4l_32.lib
											 unols_32.lib unmbase_32.lib unmds32_32.lib unmn8i_32.lib unmn3i_32.lib 
											 unmfsk24_32.lib Vtvm6068_32.lib unrfsw_32.lib unads128_32.lib unms_32.lib 
											 VISA32.lib Winmm.lib unmkprm_32.lib unmbkoi_32.lib unmbkupi_32.lib
											 cbk_pkodll.lib CBKFlash.lib unrbstd_32.lib rsnrpz.lib test1003.lib LKALib.lib)

set_target_properties(test_app PROPERTIES COMPILE_FLAGS "${COMPILE_FLAGS} /EHa /wd\"4503\"" LINK_FLAGS "/NODEFAULTLIB:BTI1553.lib /NODEFAULTLIB:BTICARD.lib /SUBSYSTEM:CONSOLE")
set_source_files_properties(../common.h ../common.cpp ../asn_server.h ../asn_server.cpp ../MBK07.h ../MBK07.cpp PROPERTIES GENERATED TRUE)

add_custom_command(OUTPUT ${COMMON_PR_DIR}\\common.cpp ${COMMON_PR_DIR}\\common.h ${COMMON_PR_DIR}\\asn_server.cpp ${COMMON_PR_DIR}\\asn_server.h ${COMMON_PR_DIR}\\MBK07.cpp ${COMMON_PR_DIR}\\MBK07.h
									 COMMAND copy ARGS ${COMMON_BIN_DIR}\\common.cpp 		${COMMON_PR_DIR}\\common.cpp /Y
									 COMMAND copy ARGS ${COMMON_BIN_DIR}\\common.h 			${COMMON_PR_DIR}\\common.h /Y
									 COMMAND copy ARGS ${COMMON_BIN_DIR}\\asn_server.cpp 		${COMMON_PR_DIR}\\asn_server.cpp /Y
									 COMMAND copy ARGS ${COMMON_BIN_DIR}\\asn_server.h 			${COMMON_PR_DIR}\\asn_server.h /Y									 
									 COMMAND copy ARGS ${COMMON_BIN_DIR}\\MBK07.cpp 		${COMMON_PR_DIR}\\MBK07.cpp /Y
									 COMMAND copy ARGS ${COMMON_BIN_DIR}\\MBK07.h 			${COMMON_PR_DIR}\\MBK07.h /Y)									 

add_test(test_cases test_KPA)
