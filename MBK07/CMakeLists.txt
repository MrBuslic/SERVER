project(MBK07)
cmake_minimum_required(VERSION 2.8)

set(CMAKE_AUTOMOC ON)
enable_language(CXX)
set (PROJECT MBK07)

set(SOURCES main.cpp
						mbk07_application.cpp
						)
set(HEADERS mbk07_application.h
            KPAdefines.h
						)


include_directories(${PROJECT_SOURCE_DIR} ${PROJECT_SOURCE_DIR}/../../lib/socket_rpc/include)
find_package (Qt5 COMPONENTS REQUIRED Core Gui Network)

link_directories(${SPO_BUILD_PATH}/lib)

#qt5_wrap_cpp (MOC_SOURCES ${HEADERS})

SET(RPC_SOURCES 		${PROJECT_SOURCE_DIR}/mbk07_socket_rpc.h
					${PROJECT_SOURCE_DIR}/mbk07_socket_rpc.cpp
					)
#set_source_files_properties(${RPC_SOURCES} PROPERTIES GENERATED TRUE)

add_executable(MBK07 WIN32 ${SOURCES} ${RPC_SOURCES}
			  ${HEADERS} 

			  ${QT_SERVICE_CPP}
			  )
target_link_libraries (MBK07 ${Boost_LIBRARIES} socket_rpc)

qt5_use_modules(MBK07 Core Widgets Gui Network)

ADD_CUSTOM_COMMAND(TARGET MBK07
	PRE_BUILD
	COMMAND rpc_parser ${PROJECT_SOURCE_DIR}/mbk07_application.h ${PROJECT_SOURCE_DIR} mbk07
)


file(TO_NATIVE_PATH "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}" MBK07_BIN_DIR)

