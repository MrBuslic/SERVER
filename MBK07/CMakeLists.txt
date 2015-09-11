project(MBK07)
cmake_minimum_required(VERSION 2.8)

enable_language(CXX)
set (PROJECT MBK07)

set(SOURCES main.cpp
						mbk07_application.cpp
						)
set(HEADERS mbk07_application.h
            KPAdefines.h
						)

find_package (Qt4 COMPONENTS QtCore QtGui QtNetwork QAxServer REQUIRED)
include (${QT_USE_FILE})
link_directories(${SPO_BUILD_PATH}/lib)

qt4_wrap_cpp (MOC_SOURCES ${HEADERS})

add_executable(MBK07 WIN32 ${SOURCES} 
			  ${HEADERS} 
			  ${MOC_SOURCES} 
			  ${QT_SERVICE_CPP}
			  )
target_link_libraries (${PROJECT} ${QT_LIBRARIES} ${Boost_LIBRARIES} qtservice.lib)

file(TO_NATIVE_PATH "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}" MBK07_BIN_DIR)

ADD_CUSTOM_COMMAND(TARGET MBK07
									 POST_BUILD
									 COMMAND idc.exe ARGS  		${MBK07_BIN_DIR}\\MBK07.exe /idl ${MBK07_BIN_DIR}\\MBK07.idl
									 COMMAND midl.exe ARGS 		${MBK07_BIN_DIR}\\MBK07.idl /tlb ${MBK07_BIN_DIR}\\MBK07.tlb
									 COMMAND dumpcpp.exe ARGS ${MBK07_BIN_DIR}\\MBK07.tlb -o 	${MBK07_BIN_DIR}\\MBK07 -n MBK07Lib
                   COMMAND cd ${MBK07_BIN_DIR} && fast_connect.exe MBK07)