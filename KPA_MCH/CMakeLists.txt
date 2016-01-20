project(KPA_MCH2)
cmake_minimum_required(VERSION 2.8)

enable_language(CXX)

add_definitions(-D__WIN32__)

SET (GLOBAL_INCLUDE ${PROJECT_SOURCE_DIR})

file(TO_NATIVE_PATH "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}" COMMON_BIN_DIR)
file(TO_NATIVE_PATH "${PROJECT_SOURCE_DIR}" COMMON_PR_DIR)

find_package(Qt5Core)
find_package(Qt5Widgets)
find_package (Qt5Network)
find_package (Qt5AxContainer)
find_package (Qt5AxServer)

#find_package (Boost)
include_directories(${Qt5Core_INCLUDES})
include_directories(${Qt5Gui_INCLUDES})
include_directories(${Qt5Widgets_INCLUDES})
include_directories(${Boost_INCLUDE_DIRS})
include_directories($ENV{LOKI_HOME}/include)

include (../recurse_source_find.txt)
build_project_recursively("*.h;*.hpp;*.cpp;*.c" ${GLOBAL_INCLUDE})

add_definitions(${Qt5Core_DEFINITIONS})
add_definitions(${Qt5Widgets_DEFINITIONS})
add_definitions(-DLOKI_CLASS_LEVEL_THREADING)
include(ComponentModify.txt)

set(CMAKE_CXX_FLAGS "${Qt5Widgets_EXECUTABLE_COMPILE_FLAGS}")
set(CMAKE_CXX_FLAGS "${Qt5Core_EXECUTABLE_COMPILE_FLAGS}")
set(CMAKE_CXX_FLAGS "/EHa /Zc:wchar_t-")

SET(SOURCES main.cpp application.cpp kpa_mch_settings.cpp common.cpp)
SET(HEADERS application.h SignalClass.h kpa_mch_settings.h common.h)

link_directories(${Boost_LIBRARY_DIRS} ${SPO_BUILD_PATH}/lib)

ADD_KPA_COMPONENTS(KPA_MCH_Devices_2 KPA_MCH_Operators_2 IKNS PK-MT KIP)
include_directories(${KPA_COMPONENTS_INCLUDE} ${PROJECT_SOURCE_DIR})

qt5_wrap_cpp (MOC_SOURCES  ${KPA_COMPONENTS_SOURCES} ${HEADERS})

#TODO DELETE ME WHEN YOU"RE READY
#add_subdirectory(qtservice)

add_executable(kpa_mch2 WIN32 ${SOURCES} ${HEADERS} ${MOC_SOURCES} ${KPA_COMPONENTS_SOURCES} ${SERV_SOURCES} ${SERV_HEADERS})

set_target_properties(kpa_mch2 PROPERTIES COMPILE_FLAGS "/MP /EHa /Zc:wchar_t /wd\"4503\"" )
target_link_libraries (kpa_mch2 ${Boost_LIBRARIES} qtservice.lib)

qt5_use_modules(kpa_mch2 Core Widgets Gui Network AxServer AxContainer)


set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} /SAFESEH:NO")
set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} /SAFESEH:NO")
set(CMAKE_MODULE_LINKER_FLAGS "${CMAKE_MODULE_LINKER_FLAGS} /SAFESEH:NO")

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