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

SET(SOURCES ../common.cpp ../asn_server.cpp)
SET(HEADERS ../common.h ../asn_server.h)

ADD_KPA_COMPONENTS(PUOP Interfaces Impl PowerSource KP50 FOI VVK IS4 KPRD KPRM GSCH OLS ADS ZAPROS KPI OmniBus omnibus_lib MKO MFSK24 MBASE MDS MN8 MN3 RS422 MS OSC5 CBKTest RFSK MBKOI 
									 RFSW OKs LKA kpi_lib CRC RRC101 RBStd serial_port)

#Реализованы в клиенте
fullyremove_impl(Interfaces Upravlyayushhie_operatory.cpp)
fullyremove_impl(Interfaces Operatory_zapisi_i_vosstanovleniya_znachenij_peremennyx_.cpp)

#Эти пока не реализованы
fullyremove_impl(Interfaces Operatory_kontrolya_ustrojstv_BKUPI.cpp)
fullyremove_impl(Interfaces Operatory_upravleniya_nepreryvnym_kontrolem.cpp)

include_directories(${KPA_COMPONENTS_INCLUDE} ${PROJECT_BINARY_DIR}	${PROJECT_SOURCE_DIR})
link_directories($ENV{VISA_HOME}/LIB/MSC $ENV{OMNIBUS_HOME}/lib ${Boost_LIBRARY_DIRS})

add_subdirectory(Srv1)
add_subdirectory(Srv2)
