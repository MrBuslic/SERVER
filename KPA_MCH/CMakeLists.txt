project(KPA_MCH2)
cmake_minimum_required(VERSION 2.8)

enable_language(CXX)

add_definitions(-D__WIN32__)

file(TO_NATIVE_PATH "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}" COMMON_BIN_DIR)
file(TO_NATIVE_PATH "${PROJECT_SOURCE_DIR}" COMMON_PR_DIR)

find_package (Qt4 COMPONENTS QtCore QtGui QtNetwork QAxContainer QAxServer REQUIRED)
include (${QT_USE_FILE})
include(ComponentModify.txt)

SET(SOURCES main.cpp application.cpp kpa_mch_settings.cpp common.cpp)
SET(HEADERS application.h SignalClass.h kpa_mch_settings.h common.h)

link_directories(${Boost_LIBRARY_DIRS} ${SPO_BUILD_PATH}/lib)

ADD_KPA_COMPONENTS(KPA_MCH_Devices_2 KPA_MCH_Operators_2 IKNS PK-MT KIP)
include_directories(${KPA_COMPONENTS_INCLUDE} ${PROJECT_SOURCE_DIR})

qt4_wrap_cpp (MOC_SOURCES  ${KPA_COMPONENTS_SOURCES} ${HEADERS})

add_executable(kpa_mch2 WIN32 ${SOURCES} ${HEADERS} ${MOC_SOURCES} ${KPA_COMPONENTS_SOURCES} ${SERV_SOURCES} ${SERV_HEADERS})
target_link_libraries (kpa_mch2 ${QT_LIBRARIES} ${Boost_LIBRARIES} qtservice.lib)

ADD_CUSTOM_COMMAND(TARGET kpa_mch2
									 POST_BUILD
									 COMMAND idc.exe ARGS  		${COMMON_BIN_DIR}\\kpa_mch2.exe /idl ${COMMON_BIN_DIR}\\kpa_mch2.idl
									 COMMAND midl.exe ARGS 		${COMMON_BIN_DIR}\\kpa_mch2.idl /tlb ${COMMON_BIN_DIR}\\kpa_mch2.tlb
									 COMMAND dumpcpp.exe ARGS ${COMMON_BIN_DIR}\\kpa_mch2.tlb -o 	${COMMON_BIN_DIR}\\kpa_mch2 -n kpa_mch2Lib
									 COMMAND cd ${COMMON_BIN_DIR} && fast_connect.exe kpa_mch2
									 COMMAND dir ${COMMON_BIN_DIR}\\..\\..\\TLB || mkdir ${COMMON_BIN_DIR}\\..\\..\\TLB
                   COMMAND copy ${COMMON_BIN_DIR}\\kpa_mch2.tlb ${COMMON_BIN_DIR}\\..\\..\\TLB\\kpa_mch2.tlb /Y
                   COMMAND copy ${COMMON_BIN_DIR}\\kpa_mch2.cpp ${COMMON_BIN_DIR}\\..\\..\\TLB\\kpa_mch2.cpp /Y
                   COMMAND copy ${COMMON_BIN_DIR}\\kpa_mch2.h ${COMMON_BIN_DIR}\\..\\..\\TLB\\kpa_mch2.h /Y)

add_custom_command(OUTPUT ${COMMON_PR_DIR}\\common.cpp ${COMMON_PR_DIR}\\common.h 
									 COMMAND copy ARGS ${COMMON_BIN_DIR}\\common.cpp 		${COMMON_PR_DIR}\\common.cpp /Y
									 COMMAND copy ARGS ${COMMON_BIN_DIR}\\common.h 			${COMMON_PR_DIR}\\common.h /Y)			