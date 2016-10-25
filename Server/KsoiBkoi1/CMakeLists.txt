project(KsoiBkoi1)
cmake_minimum_required(VERSION 2.8)

enable_language(CXX)

add_definitions(-D__WIN32__)

file(TO_NATIVE_PATH "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}" COMMON_BIN_DIR)
file(TO_NATIVE_PATH "${PROJECT_SOURCE_DIR}" COMMON_PR_DIR)

SET(SERV_SOURCES main.cpp application.cpp STUFFModule.cpp)
SET(SERV_HEADERS application.h STUFFModule.h)

link_directories($ENV{VISA_HOME}/LIB/MSC $ENV{OMNIBUS_HOME}/lib ${Boost_LIBRARY_DIRS} ${SPO_BUILD_PATH}/lib)

SET(SOURCES common.cpp)
SET(HEADERS common.h)

include (../../recurse_source_find.txt)
include(../ComponentModify.txt)

ADD_KPA_COMPONENTS(PUOP Operators ksoibkoi1Impl OmniBus omnibus_lib MKO USU OLS FOI KPI PUPS733 MFSK24
                   MBASE CRC Settings Generated_tables ResMgr xch_mon Tools)


#TODO - Возможно нужно потом убрать:
#include(ComponentModify.txt)

#Реализованы в клиенте
SET (INTERFACES_DIR ${PROJECT_SOURCE_DIR}/../../src/Operators/Interfaces)

SET(GEN_INTERFACES ${INTERFACES_DIR}/Operatory_analiza_prinyatoj_iz_USU_kadrovoj_informacii_impl.cpp
				${INTERFACES_DIR}/Operatory_organizacii_obmena_po_MKO_impl.cpp
				${INTERFACES_DIR}/Operatory_priyoma_iz_USU_kadrovoj_informacii_impl.cpp
				${INTERFACES_DIR}/Operatory_upravleniya_MFSK_24E_impl.cpp)

include_directories(${KPA_COMPONENTS_INCLUDE} ${PROJECT_BINARY_DIR}	${PROJECT_SOURCE_DIR} ${PROJECT_SOURCE_DIR}/../../../vendor/breakpad/src ${INTERFACES_DIR})
link_directories($ENV{VISA_HOME}/LIB/MSC ${PROJECT_BINARY_DIR}/lib $ENV{OMNIBUS_HOME}/lib ${Boost_LIBRARY_DIRS} ${PROJECT_SOURCE_DIR}/../../../vendor/breakpad/src/client/windows/${CMAKE_BUILD_TYPE}/lib)

qt5_wrap_cpp (MOC_SOURCES  ${KPA_COMPONENTS_SOURCES} ${SERV_HEADERS})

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

add_executable(bkoisrv1 WIN32 ${SOURCES} ${HEADERS} ${MOC_SOURCES} ${GEN_INTERFACES} ${KPA_COMPONENTS_SOURCES} ${SERV_SOURCES} ${SERV_HEADERS})
target_link_libraries (bkoisrv1 ${QT_LIBRARIES} #${Boost_LIBRARIES} 
												qtservice.lib unfoi_32.lib
											 unols_32.lib unmbase_32.lib 
											 unmfsk24_32.lib 
											 BTICARD.lib BTI1553.lib VISA32.lib Winmm.lib 
											 
											 #LKALib.lib 
											 common.lib crash_generation_client.lib exception_handler.lib)

ADD_CUSTOM_COMMAND(TARGET bkoisrv1
									 POST_BUILD
									 COMMAND idc.exe ARGS  		${COMMON_BIN_DIR}\\bkoisrv1.exe /idl ${COMMON_BIN_DIR}\\bkoisrv1.idl
									 COMMAND midl.exe ARGS 		${COMMON_BIN_DIR}\\comapp1.idl /tlb ${COMMON_BIN_DIR}\\bkoisrv1.tlb
									 COMMAND dumpcpp.exe ARGS ${COMMON_BIN_DIR}\\bkoisrv1.tlb -o 	${COMMON_BIN_DIR}\\bkoisrv1 -n bkoisrv1Lib
									 COMMAND cd ${COMMON_BIN_DIR} && fast_connect.exe comapp1
									 COMMAND dir ${COMMON_BIN_DIR}\\..\\..\\TLB || mkdir ${COMMON_BIN_DIR}\\..\\..\\TLB
                   COMMAND copy ${COMMON_BIN_DIR}\\bkoisrv1.tlb ${COMMON_BIN_DIR}\\..\\..\\TLB\\bkoisrv1.tlb /Y
                   COMMAND copy ${COMMON_BIN_DIR}\\bkoisrv1.cpp ${COMMON_BIN_DIR}\\..\\..\\TLB\\bkoisrv1.cpp /Y
                   COMMAND copy ${COMMON_BIN_DIR}\\bkoisrv1.h ${COMMON_BIN_DIR}\\..\\..\\TLB\\bkoisrv1.h /Y)

set_target_properties(bkoisrv1 PROPERTIES COMPILE_FLAGS "/MP /EHa /Zc:wchar_t /wd\"4503\"" )

set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} /SAFESEH:NO")
set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} /SAFESEH:NO")
set(CMAKE_MODULE_LINKER_FLAGS "${CMAKE_MODULE_LINKER_FLAGS} /SAFESEH:NO")

set_source_files_properties(${GEN_INTERFACES} PROPERTIES GENERATED TRUE)
set_source_files_properties(common.h common.cpp PROPERTIES GENERATED TRUE)

add_custom_command(OUTPUT ${COMMON_PR_DIR}\\common.cpp ${COMMON_PR_DIR}\\common.h 
									 COMMAND copy ARGS ${COMMON_BIN_DIR}\\common.cpp 		${COMMON_PR_DIR}\\common.cpp /Y
									 COMMAND copy ARGS ${COMMON_BIN_DIR}\\common.h 			${COMMON_PR_DIR}\\common.h /Y
)									 
qt5_use_modules(bkoisrv1 Core Widgets Gui Network AxServer AxContainer Sql)
