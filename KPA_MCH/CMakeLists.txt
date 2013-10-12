project(KPA_MCH)
cmake_minimum_required(VERSION 2.8)

enable_language(CXX)

add_definitions(-D__WIN32__)

file(TO_NATIVE_PATH "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}" COMMON_BIN_DIR)
file(TO_NATIVE_PATH "${PROJECT_SOURCE_DIR}" COMMON_PR_DIR)

find_package (Qt4 COMPONENTS QtCore QtGui QtNetwork QAxContainer QAxServer REQUIRED)
include (${QT_USE_FILE})
include(ComponentModify.txt)

SET(SOURCES main.cpp application.cpp)
SET(HEADERS application.h SignalClass.h)

link_directories(${Boost_LIBRARY_DIRS})

ADD_KPA_COMPONENTS(KPA_MCH_COMPONENTS KPA_MCH_OPERATORS IKNS PK-MT KIP Settings)
include_directories(${KPA_COMPONENTS_INCLUDE} ${PROJECT_SOURCE_DIR})

qt4_wrap_cpp (MOC_SOURCES  ${KPA_COMPONENTS_SOURCES} ${HEADERS})

add_executable(kpa_mch WIN32 ${SOURCES} ${HEADERS} ${MOC_SOURCES} ${KPA_COMPONENTS_SOURCES} ${SERV_SOURCES} ${SERV_HEADERS})
target_link_libraries (kpa_mch ${QT_LIBRARIES} ${Boost_LIBRARIES} qtservice.lib)

ADD_CUSTOM_COMMAND(TARGET kpa_mch
									 POST_BUILD
									 COMMAND idc.exe ARGS  		${COMMON_BIN_DIR}\\kpa_mch.exe /idl ${COMMON_BIN_DIR}\\kpa_mch.idl
									 COMMAND midl.exe ARGS 		${COMMON_BIN_DIR}\\kpa_mch.idl /tlb ${COMMON_BIN_DIR}\\kpa_mch.tlb
									 COMMAND dumpcpp.exe ARGS ${COMMON_BIN_DIR}\\kpa_mch.tlb -o 	${COMMON_BIN_DIR}\\kpa_mch -n kpa_mchLib
									 COMMAND cd ${COMMON_BIN_DIR} && fast_connect.exe kpa_mch
									 COMMAND dir ${COMMON_BIN_DIR}\\..\\..\\TLB || mkdir ${COMMON_BIN_DIR}\\..\\..\\TLB
                   COMMAND copy ${COMMON_BIN_DIR}\\kpa_mch.tlb ${COMMON_BIN_DIR}\\..\\..\\TLB\\kpa_mch.tlb /Y
                   COMMAND copy ${COMMON_BIN_DIR}\\kpa_mch.cpp ${COMMON_BIN_DIR}\\..\\..\\TLB\\kpa_mch.cpp /Y
                   COMMAND copy ${COMMON_BIN_DIR}\\kpa_mch.h ${COMMON_BIN_DIR}\\..\\..\\TLB\\kpa_mch.h /Y)

add_custom_command(OUTPUT ${COMMON_PR_DIR}\\kpa_mch.cpp ${COMMON_PR_DIR}\\kpa_mch.h
									 COMMAND copy ARGS ${COMMON_BIN_DIR}\\kpa_mch.cpp 		${COMMON_PR_DIR}\\kpa_mch.cpp /Y
									 COMMAND copy ARGS ${COMMON_BIN_DIR}\\kpa_mch.h 			${COMMON_PR_DIR}\\kpa_mch.h /Y)