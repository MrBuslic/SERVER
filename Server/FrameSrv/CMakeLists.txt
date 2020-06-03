project(FrameServer)
cmake_minimum_required(VERSION 2.8)

set(CMAKE_AUTOMOC ON)
enable_language(CXX)

add_definitions(-DTHIRD_SERVER)
add_definitions(-D__WIN32__)
add_definitions(-DNOMINMAX)

file(TO_NATIVE_PATH "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}" COMMON_BIN_DIR)
file(TO_NATIVE_PATH "${PROJECT_SOURCE_DIR}" COMMON_PR_DIR)


find_package(Qt5Core)
find_package(Qt5Widgets)
find_package (Qt5Network)
find_package (Qt5Test)
find_package (Qt5SerialPort)

find_package(OpenMP)

include (../../recurse_source_find.txt)
include(../../ComponentModify.txt)

include_directories(${Qt5Core_INCLUDES})
include_directories(${Qt5Gui_INCLUDES})
include_directories(${Qt5Widgets_INCLUDES})


SET(SERV_SOURCES main.cpp application.cpp FrameDBThread.cpp frameseries.cpp FrameKIAThread.cpp)
SET(SERV_HEADERS application.h FrameReadThread.h frameseries.h percentile.hpp fftw_wrapper.hpp fft_classes.hpp FrameDBThread.h FrameKIAThread.h)

link_directories($ENV{VISA_HOME}/LIB/MSC ${Boost_LIBRARY_DIRS} ${SPO_BUILD_PATH}/lib)

SET(SOURCES ../../COMMonitor/UKP/ukp_data.cpp ../../COMMonitor/UKP/ukp_receiver.cpp)
SET(HEADERS ../../COMMonitor/UKP/ukp_data.h ../../COMMonitor/UKP/ukp_receiver.h)

ADD_KPA_COMPONENTS(PUOP Operators frameSrvImpl KPRM Generated_tables CRC
 MBASE frame Settings bu_arrays ResMgr Tools MBKUPI)

SET(RPC_SOURCES 		${PROJECT_SOURCE_DIR}/comappFrame_socket_rpc.h
					${PROJECT_SOURCE_DIR}/comappFrame_socket_rpc.cpp
					${PROJECT_SOURCE_DIR}/../../COMMonitor/monitor_rpc.h
                    ${PROJECT_SOURCE_DIR}/../../COMMonitor/monitor_rpc.cpp
					${PROJECT_SOURCE_DIR}/../Srv1/comapp1_rpc.h
					${PROJECT_SOURCE_DIR}/../Srv1/comapp1_rpc.cpp
)

fullyremove_impl(KPRM KPRMModule.cpp)
fullyremove_impl(frame FRAMEModule.cpp)
fullyremove_impl(frame syncframes.cpp)
fullyremove_impl(Generated_tables kiak_table.cpp)
fullyremove_impl(KPRM KPRMModule.h)
fullyremove_impl(frame FRAMEModule.h)
fullyremove_impl(Generated_tables kiak_table.h)
fullyremove_impl(frame syncframes.h)

include_directories(${KPA_COMPONENTS_INCLUDE} $ENV{MONGO_HOME}/include ${PROJECT_BINARY_DIR}	${PROJECT_SOURCE_DIR} ${PROJECT_SOURCE_DIR}/../../../lib/frame_converter ${PROJECT_SOURCE_DIR}/../../../lib/socket_rpc/include
					${PROJECT_SOURCE_DIR}/../../../vendor/fftw/api ../../../lib/mongo_ctrl ../../../lib/mongo_ctrl_v3 ../../../lib/db_ctrl ../../../lib/common_functions ../../../lib/db_ctrl ../../../lib/common_widgets)
				
link_directories($ENV{VISA_HOME}/LIB/MSC ${Boost_LIBRARY_DIRS} $ENV{MONGO_HOME}/lib)

###
#if (NOT CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
#    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Werror")
#endif()
find_package(libmongocxx REQUIRED)
include_directories(${LIBMONGOCXX_INCLUDE_DIRS})
###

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

include_directories(fpo ifunc ifunc/comp4 ifunc/snprintf pk_ooi_o1 spo_soi spo_soi/test_app tpo upr_fpo upr_fpo/Random uvp)
add_executable(comappFrame WIN32 ${SOURCES} ${HEADERS} ${RPC_SOURCES} ${KPA_COMPONENTS_SOURCES} ${SERV_SOURCES} ${SERV_HEADERS} comappFrame.rc)
target_link_libraries (comappFrame ${Boost_LIBRARIES} socket_rpc unmbase_32.lib unmbkupi_32.lib unmbkoi_32.lib
											  VISA32.lib unmkprm_32.lib frame_converter fm_o1_dll.lib fftw3.lib mongo_controller_v3 db_ctrl common_functions ${LIBMONGOCXX_LIBRARIES})

set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} /SAFESEH:NO")
set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} /SAFESEH:NO")
set(CMAKE_MODULE_LINKER_FLAGS "${CMAKE_MODULE_LINKER_FLAGS} /SAFESEH:NO")

set_target_properties(comappFrame PROPERTIES COMPILE_FLAGS "/MP /EHa /Zc:wchar_t /wd4503 /wd4251" )

ADD_CUSTOM_COMMAND(TARGET comappFrame
	PRE_BUILD
	COMMAND rpc_parser ${PROJECT_SOURCE_DIR}/application.h ${PROJECT_SOURCE_DIR} comappFrame
)

QT5_USE_MODULES(comappFrame Widgets Core Gui Network test SerialPort)

if (OPENMP_FOUND)
  set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} ${OpenMP_C_FLAGS}")
  set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${OpenMP_CXX_FLAGS}")
  set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} ${OpenMP_EXE_LINKER_FLAGS}")
else()
  message(FATAL_ERROR "OpenMP support not found")
endif()


set (FRAME_plugin_SOURCES frame_plugin.h frame_plugin.cpp ${PROJECT_SOURCE_DIR}/comappFrame_rpc.h ${PROJECT_SOURCE_DIR}/comappFrame_rpc.cpp)

add_library(frameSrv_plugin SHARED ${FRAME_plugin_SOURCES} )
target_link_libraries(frameSrv_plugin ${Qt5Core_LIBRARIES}  ${Qt5Widgets_LIBRARIES} common_functions db_ctrl mongo_controller_v3 socket_rpc)
qt5_use_modules(frameSrv_plugin Core Widgets)
