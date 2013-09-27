project(Server)
cmake_minimum_required(VERSION 2.8)

enable_language(CXX)

add_definitions(-D__WIN32__)

file(TO_NATIVE_PATH "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}" COMMON_BIN_DIR)
file(TO_NATIVE_PATH "${PROJECT_SOURCE_DIR}" COMMON_PR_DIR)

find_package (Qt4 COMPONENTS QtCore QtGui QtNetwork QAxContainer QAxServer qttest REQUIRED)
include (${QT_USE_FILE})
include(ComponentModify.txt)

SET(SERV_SOURCES ../main.cpp ../application.cpp ../STUFFModule.cpp)
SET(SERV_HEADERS ../application.h ../STUFFModule.h)

link_directories($ENV{VISA_HOME}/LIB/MSC $ENV{OMNIBUS_HOME}/lib ${Boost_LIBRARY_DIRS})

SET(SOURCES ../common.cpp ../asn_server.cpp ../MBK07.cpp)
SET(HEADERS ../common.h ../asn_server.h ../MBK07.h)

ADD_KPA_COMPONENTS(PUOP Interfaces Impl PowerSource KP50 FOI VVK IS4 KPRD KPRM GSCH OLS ADS ZAPROS KPI PUPS733 OmniBus omnibus_lib MKO MFSK24 
                   MBASE MDS MT8K4L MN8 MN3 RS422 MS OSC5 CBKTest RFSK MBKOI MBKUPI tpo_imit ab_imit bu_imit ukp_imit frame TEST_1003
									 RFSW OKs LKA kpi_lib CRC NRPZ RRC101 RBStd serial_port Settings)

#Реализованы в клиенте
fullyremove_impl(Interfaces Upravlyayushhie_operatory_impl.cpp)
fullyremove_impl(Interfaces Operatory_zapisi_i_vosstanovleniya_znachenij_peremennyx__impl.cpp)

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


include_directories(${KPA_COMPONENTS_INCLUDE} ${PROJECT_BINARY_DIR}	${PROJECT_SOURCE_DIR})
link_directories($ENV{VISA_HOME}/LIB/MSC $ENV{OMNIBUS_HOME}/lib ${Boost_LIBRARY_DIRS})

add_subdirectory(Srv1)
add_subdirectory(Srv2)
