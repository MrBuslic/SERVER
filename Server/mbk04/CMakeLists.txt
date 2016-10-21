project(mbk04)
cmake_minimum_required(VERSION 2.8)

enable_language(CXX)

add_definitions(-D__WIN32__)

file(TO_NATIVE_PATH "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}" COMMON_BIN_DIR)
file(TO_NATIVE_PATH "${PROJECT_SOURCE_DIR}" COMMON_PR_DIR)



SET(MBK04_SERV_SOURCES main.cpp application.cpp STUFFModule.cpp reader.cpp verificator.cpp)
SET(MBK04_SERV_HEADERS application.h STUFFModule.h reader.h verificator.h)

link_directories($ENV{VISA_HOME}/LIB/MSC ${Boost_LIBRARY_DIRS} ${SPO_BUILD_PATH}/lib)

include (../../recurse_source_find.txt)
include(../ComponentModify.txt)

ADD_KPA_COMPONENTS(PUOP Operators mbk04Impl OLS MFSK24 MBK04 MBASE Settings Tools)



#TODO - Возможно нужно потом убрать:
#include(ComponentModify.txt)

#Реализованы в клиенте
 SET (INTERFACES_DIR ${PROJECT_SOURCE_DIR}/../../src/Operators/Interfaces)

SET(GEN_INTERFACES ${INTERFACES_DIR}/Operatory_upravleniya_RM_MBK04_impl.cpp)

include_directories(${KPA_COMPONENTS_INCLUDE} ${PROJECT_BINARY_DIR}	${PROJECT_SOURCE_DIR} ${PROJECT_SOURCE_DIR}/../../../vendor/breakpad/src ${INTERFACES_DIR})
link_directories($ENV{VISA_HOME}/LIB/MSC ${PROJECT_BINARY_DIR}/lib ${Boost_LIBRARY_DIRS} ${PROJECT_SOURCE_DIR}/../../../vendor/breakpad/src/client/windows/${CMAKE_BUILD_TYPE}/lib)

qt5_wrap_cpp (MOC_SOURCES  ${KPA_COMPONENTS_SOURCES} ${MBK04_SERV_HEADERS})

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

add_executable(mbk04 WIN32 ${MOC_SOURCES} ${KPA_COMPONENTS_SOURCES} ${MBK04_SERV_SOURCES} ${MBK04_SERV_HEADERS} ${GEN_INTERFACES} common.h)
target_link_libraries (mbk04 ${QT_LIBRARIES} #${Boost_LIBRARIES} 
												qtservice.lib unols_32.lib unmbase_32.lib unmfsk24_32.lib VISA32.lib
											 #LKALib.lib 
											 common.lib crash_generation_client.lib exception_handler.lib)

ADD_CUSTOM_COMMAND(TARGET mbk04
									 POST_BUILD
									 COMMAND idc.exe ARGS  		${COMMON_BIN_DIR}\\mbk04.exe /idl ${COMMON_BIN_DIR}\\mbk04.idl
									 COMMAND midl.exe ARGS 		${COMMON_BIN_DIR}\\mbk04.idl /tlb ${COMMON_BIN_DIR}\\mbk04.tlb
									 COMMAND dumpcpp.exe ARGS ${COMMON_BIN_DIR}\\mbk04.tlb -o 	${COMMON_BIN_DIR}\\mbk04 -n mbk04Lib
									 COMMAND cd ${COMMON_BIN_DIR} && fast_connect.exe mbk04
									 COMMAND dir ${COMMON_BIN_DIR}\\..\\..\\TLB || mkdir ${COMMON_BIN_DIR}\\..\\..\\TLB
                   COMMAND copy ${COMMON_BIN_DIR}\\mbk04.tlb ${COMMON_BIN_DIR}\\..\\..\\TLB\\mbk04.tlb /Y
                   COMMAND copy ${COMMON_BIN_DIR}\\mbk04.cpp ${COMMON_BIN_DIR}\\..\\..\\TLB\\mbk04.cpp /Y
                   COMMAND copy ${COMMON_BIN_DIR}\\mbk04.h ${COMMON_BIN_DIR}\\..\\..\\TLB\\mbk04.h /Y)

set_target_properties(mbk04 PROPERTIES COMPILE_FLAGS "/MP /EHa /Zc:wchar_t /wd\"4503\"" )

set_source_files_properties(${GEN_INTERFACES} PROPERTIES GENERATED TRUE)

set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} /SAFESEH:NO")
set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} /SAFESEH:NO")
set(CMAKE_MODULE_LINKER_FLAGS "${CMAKE_MODULE_LINKER_FLAGS} /SAFESEH:NO")

qt5_use_modules(mbk04 Core Widgets Gui Network AxServer AxContainer Sql Script ScriptTools)

