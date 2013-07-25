project(bto_srv)
cmake_minimum_required(VERSION 2.8)

enable_language(CXX)
set (PROJECT bto_srv)

add_definitions(-D__WIN32__)

find_package (Qt4 COMPONENTS QtCore QtGui QtNetwork QAxContainer QAxServer REQUIRED)
include (${QT_USE_FILE})

set_source_files_properties(../../../ServerSide/src/Operators/Interfaces/Operatory_dlya_proverki_BTO_impl.hpp ../../../ServerSide/src/Operators/Interfaces/Operatory_dlya_proverki_BTO_impl.cpp PROPERTIES GENERATED TRUE)

SET(BTO_SOURCES main.cpp application.cpp ../../../ServerSide/src/Operators/Impl/Operatory_dlya_proverki_BTO.cpp ../../../ServerSide/src/Operators/Interfaces/Operatory_dlya_proverki_BTO_impl.cpp)
SET(BTO_HEADERS application.h ../../../ServerSide/src/Operators/Interfaces/Operatory_dlya_proverki_BTO_impl.hpp)

ADD_KPA_COMPONENTS(PUOP OLS MBASE MFSK24 Settings)

SET(SOURCES common.cpp)
SET(HEADERS common.h)

link_directories($ENV{VISA_HOME}/LIB/MSC $ENV{OMNIBUS_HOME}/lib ${Boost_LIBRARY_DIRS})

include_directories(${KPA_COMPONENTS_INCLUDE} ../../../ServerSide/src/Operators/Interfaces ${PROJECT_BINARY_DIR} ${PROJECT_SOURCE_DIR})
qt4_wrap_cpp (MOC_SOURCES ${KPA_COMPONENTS_SOURCES} ${BTO_HEADERS})

add_executable(bto_srv WIN32 ${SOURCES} ${HEADERS} ${MOC_SOURCES} ${KPA_COMPONENTS_SOURCES} ${BTO_SOURCES} ${BTO_HEADERS})
target_link_libraries (bto_srv ${QT_LIBRARIES} ${Boost_LIBRARIES} qtservice.lib unols_32.lib unmbase_32.lib unmfsk24_32.lib VISA32.lib)

file(TO_NATIVE_PATH "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}" COMMON_BIN_DIR)
ADD_CUSTOM_COMMAND(TARGET bto_srv
									 POST_BUILD
									 COMMAND idc.exe ARGS  		${COMMON_BIN_DIR}\\bto_srv.exe /idl ${COMMON_BIN_DIR}\\bto_srv.idl
									 COMMAND midl.exe ARGS 		${COMMON_BIN_DIR}\\bto_srv.idl /tlb ${COMMON_BIN_DIR}\\bto_srv.tlb
									 COMMAND dumpcpp.exe ARGS ${COMMON_BIN_DIR}\\bto_srv.tlb -o 	${COMMON_BIN_DIR}\\bto_srv -n bto_srv
									 COMMAND cd ${COMMON_BIN_DIR} && fast_connect.exe bto_srv
									 COMMAND dir ${COMMON_BIN_DIR}\\..\\..\\TLB || mkdir ${COMMON_BIN_DIR}\\..\\..\\TLB
                   COMMAND copy ${COMMON_BIN_DIR}\\bto_srv.tlb ${COMMON_BIN_DIR}\\..\\..\\TLB\\bto_srv.tlb /Y
                   COMMAND copy ${COMMON_BIN_DIR}\\bto_srv.cpp ${COMMON_BIN_DIR}\\..\\..\\TLB\\bto_srv.cpp /Y
                   COMMAND copy ${COMMON_BIN_DIR}\\bto_srv.h ${COMMON_BIN_DIR}\\..\\..\\TLB\\bto_srv.h /Y)

set_source_files_properties(common.h common.cpp PROPERTIES GENERATED TRUE)

add_custom_command(OUTPUT common.cpp common.h
									 COMMAND copy ARGS ${COMMON_BIN_DIR}\\common.cpp 		common.cpp /Y
									 COMMAND copy ARGS ${COMMON_BIN_DIR}\\common.h 			common.h /Y)			

set_target_properties(bto_srv PROPERTIES COMPILE_FLAGS "/EHa" )
