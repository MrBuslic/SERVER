SET_PROPERTY(GLOBAL PROPERTY USE_FOLDERS ON)

project(ServerSide)
cmake_minimum_required(VERSION 2.8)

enable_language(CXX)
add_definitions(-DUNICODE -D_UNICODE -DWIN32 -D_SCL_SECURE_NO_WARNINGS)

macro(check_env varname)
	if (NOT DEFINED ENV{${varname}})
		message(FATAL_ERROR "Environment variable '${varname}' is not set")
	else()
		message("Found ${varname}")
	endif()
endmacro()

check_env(OMNIBUS_HOME)
check_env(VISA_HOME)
#check_env(LOKI_HOME)
check_env(BOOST_ROOT)

if (NOT DEFINED SPO_BUILD_PATH)
	SET(SPO_BUILD_PATH ${PROJECT_BINARY_DIR})
endif()

SET (CMAKE_RUNTIME_OUTPUT_DIRECTORY ${SPO_BUILD_PATH}/bin)
SET (CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${SPO_BUILD_PATH}/lib)
SET (CMAKE_LIBRARY_OUTPUT_DIRECTORY ${SPO_BUILD_PATH}/lib)

SET (GLOBAL_INCLUDE ${PROJECT_SOURCE_DIR}/src)

SET (VENDORS_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../vendor)

find_package (Qt5Core)
find_package (Qt5Widgets)
find_package (Qt5Network)
find_package (Qt5SerialPort)
find_package (Qt5AxContainer)
find_package (Qt5AxServer)


include_directories(${Boost_INCLUDE_DIRS} $ENV{LOKI_HOME}/include ${GLOBAL_INCLUDE} $ENV{OMNIBUS_HOME}/INCLUDE $ENV{VISA_HOME}/INCLUDE ${PROJECT_BINARY_DIR} ${PROJECT_SOURCE_DIR}/CBK/CBK/CBKFlash )

include("ComponentModify.txt")

set( CMAKE_VERBOSE_MAKEFILE on )

include ("recurse_source_find.txt")
build_project_recursively("*.h;*.hpp;*.cpp;*.c" ${GLOBAL_INCLUDE})

add_definitions(-DLOKI_CLASS_LEVEL_THREADING -DWINDOWS -D_WINDOWS)

file(TO_NATIVE_PATH "${Generated_tables_Component_include}" Generated_tables_DIR)
file(TO_NATIVE_PATH "${PROJECT_SOURCE_DIR}" SRC)
file(TO_NATIVE_PATH "${OKs_Component_include}" OKs_DIR)
file(TO_NATIVE_PATH "${Srv1_Component_include}" Srv1_DIR)
file(TO_NATIVE_PATH "${KPA_MCH1_Component_include}" KPA_MCH1_DIR)
file(TO_NATIVE_PATH "${COMMonitor_Component_include}" COMMonitor_DIR)
file(TO_NATIVE_PATH "${Operators_Component_include}" Operators_DIR)
file(TO_NATIVE_PATH "${KPA_MCH_Operators_2_Component_include}" KPA_MCH_Operators_DIR)

set_source_files_properties(${Generated_tables_DIR}\\table.cpp ${Generated_tables_DIR}\\kiak_table.cpp # ${OKs_DIR}\\OKReader.cpp
														PROPERTIES GENERATED TRUE)

add_custom_target(	generated_files
										#COMMAND ${CMAKE_COMMAND} -E copy ${PROJECT_SOURCE_DIR}\\..\\vendor\\crashlib\\logging.lib ${CMAKE_ARCHIVE_OUTPUT_DIRECTORY}\\logging.lib
										#COMMAND ${CMAKE_COMMAND} -E copy ${PROJECT_SOURCE_DIR}\\..\\vendor\\crashlib\\${CMAKE_BUILD_TYPE}\\logging.dll ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}\\${CMAKE_BUILD_TYPE}\\logging.dll
										#COMMAND ${CMAKE_COMMAND} -E copy ${PROJECT_SOURCE_DIR}\\..\\vendor\\crashlib\\${CMAKE_BUILD_TYPE}\\logging.dll ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}\\${CMAKE_BUILD_TYPE}\\logging.dll

										COMMAND ${PROJECT_BINARY_DIR}\\..\\..\\..\\tzgenerator\\build2.bat release
										COMMAND ${CMAKE_COMMAND} -E copy ${PROJECT_BINARY_DIR}\\result\\cpp\\tables.cpp ${Generated_tables_DIR}\\table.cpp
										COMMAND ${CMAKE_COMMAND} -E copy ${PROJECT_BINARY_DIR}\\result\\cpp\\kiak_table.cpp ${Generated_tables_DIR}\\kiak_table.cpp

										#COMMAND ${CMAKE_COMMAND} -E copy ${PROJECT_BINARY_DIR}\\result\\cpp\\OKReader.cpp ${OKs_DIR}\\OKReader.cpp
										COMMAND ${CMAKE_COMMAND} -E copy ${PROJECT_BINARY_DIR}\\result\\xml\\okdata.xml ${Srv1_DIR}\\okdata.xml
										COMMAND ${CMAKE_COMMAND} -E copy ${PROJECT_BINARY_DIR}\\result\\xml\\okdata.xml ${KPA_MCH1_DIR}\\okdata.xml

										COMMAND ${CMAKE_COMMAND} -E copy ${PROJECT_BINARY_DIR}\\result\\xml\\okdata.xml ${COMMonitor_DIR}\\generated\\okdata.xml
										COMMAND ${CMAKE_COMMAND} -E copy ${PROJECT_BINARY_DIR}\\result\\xml\\bu_arrays.xml ${COMMonitor_DIR}\\generated\\bu_arrays.xml
										COMMAND ${CMAKE_COMMAND} -E copy ${PROJECT_BINARY_DIR}\\result\\cpp\\BUArray_lineparms.hpp ${COMMonitor_DIR}\\generated\\BUArray_lineparms.hpp

										COMMAND ${CMAKE_COMMAND} -E copy ${PROJECT_BINARY_DIR}\\result\\cpp\\BUArray_types.hpp ${PROJECT_SOURCE_DIR}\\src\\Devices\\BKUPI\\MKO\\bu_arrays\\generated\\BUArray_types.hpp
										COMMAND ${CMAKE_COMMAND} -E copy ${PROJECT_BINARY_DIR}\\result\\cpp\\BUArray_names.hpp ${PROJECT_SOURCE_DIR}\\src\\Devices\\BKUPI\\MKO\\bu_arrays\\generated\\BUArray_names.hpp

										COMMAND ${CMAKE_COMMAND} -E copy_directory ${PROJECT_BINARY_DIR}\\result\\cpp\\Interfaces  ${Operators_DIR}\\Interfaces

										COMMAND ${CMAKE_COMMAND} -E copy ${PROJECT_BINARY_DIR}\\result\\cpp\\props.hpp ${Srv1_DIR}\\props.hpp
										COMMAND ${CMAKE_COMMAND} -E copy ${PROJECT_BINARY_DIR}\\result\\cpp\\application_props.hpp ${Srv1_DIR}\\application_props.hpp
										COMMAND ${CMAKE_COMMAND} -E copy ${PROJECT_BINARY_DIR}\\result\\cpp\\application_props.hpp ${KPA_MCH1_DIR}\\application_props.hpp


										WORKING_DIRECTORY ${PROJECT_BINARY_DIR}
										COMMENT "TZ Parsing")

add_custom_target ( clean_generated_files
										COMMAND nmake clean
										WORKING_DIRECTORY ${PROJECT_BINARY_DIR}
										COMMENT "Cleaning TZ Cache")
set_target_properties ( clean_generated_files PROPERTIES
										EXCLUDE_FROM_DEFAULT_BUILD TRUE
										EXCLUDE_FROM_ALL TRUE
										)

add_custom_target ( clean_hash_files
										COMMENT "Cleaning RPC hash"
										COMMAND ${CMAKE_COMMAND} -E remove -f "${PROJECT_SOURCE_DIR}\\COMMonitor\\monitor.hash"
										COMMAND ${CMAKE_COMMAND} -E remove -f "${PROJECT_SOURCE_DIR}\\Server\\Srv1\\comapp1.hash"
										COMMAND ${CMAKE_COMMAND} -E remove -f "${PROJECT_SOURCE_DIR}\\Server\\Srv2\\comapp2.hash"
										COMMAND ${CMAKE_COMMAND} -E remove -f "${PROJECT_SOURCE_DIR}\\Server\\FrameSrv\\comappFrame.hash"
										COMMAND ${CMAKE_COMMAND} -E remove -f "${PROJECT_SOURCE_DIR}\\MBK07\\mbk07.hash"
										COMMAND ${CMAKE_COMMAND} -E remove -f "${PROJECT_SOURCE_DIR}\\Server\\KsoiBkoi1\\bkoi1.hash"
										COMMAND ${CMAKE_COMMAND} -E remove -f "${PROJECT_SOURCE_DIR}\\Server\\KsoiBkoi2\\bkoi2.hash"
										COMMAND ${CMAKE_COMMAND} -E remove -f "${PROJECT_SOURCE_DIR}\\Server\\KsoiBkoi3\\bkoi3.hash"
										COMMAND ${CMAKE_COMMAND} -E remove -f "${PROJECT_SOURCE_DIR}\\Server\\KPA_MCH1\\kpa_mch1.hash"
										COMMAND ${CMAKE_COMMAND} -E remove -f "${PROJECT_SOURCE_DIR}\\Server\\KPA_MCH2\\kpa_mch2.hash"
										COMMAND ${CMAKE_COMMAND} -E remove -f "${PROJECT_SOURCE_DIR}\\Server\\TEST1003srv\\test1003srv.hash"
										COMMAND ${CMAKE_COMMAND} -E remove -f "${PROJECT_SOURCE_DIR}\\Server\\mbk04\\mbk04.hash"
										COMMAND ${CMAKE_COMMAND} -E remove -f "${PROJECT_SOURCE_DIR}\\Server\\pk_sep\\pk_sep.hash"
										COMMAND ${CMAKE_COMMAND} -E remove -f "${PROJECT_SOURCE_DIR}\\Server\\UKP\\UKP.hash"

										COMMENT "Cleaning RPC hash done")
set_target_properties ( clean_hash_files PROPERTIES
										EXCLUDE_FROM_DEFAULT_BUILD TRUE
										EXCLUDE_FROM_ALL TRUE
										)

link_directories(${PROJECT_BINARY_DIR}/lib $ENV{OMNIBUS_HOME}/lib $ENV{VISA_HOME}/lib/msc ${Boost_LIBRARY_DIRS})

add_subdirectory(src/qtservice)

add_subdirectory(fast_connect)
add_subdirectory(ukp_converter)
add_subdirectory(logs_reporter)

add_subdirectory(COMMonitor)
#add_subdirectory(ASN)
add_subdirectory(MBK07)
add_subdirectory(Server/Srv1)
add_subdirectory(Server/Srv2)
add_subdirectory(Server/UKP)
add_subdirectory(Server/mbk02)
add_subdirectory(Server/mbk04)
add_subdirectory(Server/KsoiBkoi1)
add_subdirectory(Server/KsoiBkoi2)
add_subdirectory(Server/KsoiBkoi3)
#add_subdirectory(Server/YotaReconnect)
add_subdirectory(Server/FrameSrv)
add_subdirectory(Server/KPA_MCH1)
add_subdirectory(Server/KPA_MCH2)
add_subdirectory(Server/TEST1003srv)
add_subdirectory(Server/mkpd)
add_subdirectory(Server/PK_SEP)
#add_subdirectory(mbk02)
add_subdirectory(CBK/CBK)

add_subdirectory(crash_reporter)
#add_subdirectory(tests)

add_dependencies(rpc_parser  socket_rpc)
#add_dependencies(ASN_Serv qtservice COMMon )#crash_service)
add_dependencies(COMMon   BTICARD BTI1553 rpc_parser)
add_dependencies(MBK07    qtservice fast_connect)
add_dependencies(mbk04    qtservice fast_connect)
add_dependencies(comapp1  COMMon MBK07 CBKTPO-VK cbk_pkodll CBKFlash UKP)
add_dependencies(comapp2  COMMon)
add_dependencies(comappFrame COMMon)
add_dependencies(comappFrame frame_converter)
add_dependencies(comappFrame fftw3)
add_dependencies(kpa_mch2 qtservice fast_connect COMMon)
add_dependencies(bkoisrv1  COMMon rpc_parser frame_converter)
add_dependencies(bkoisrv2  rpc_parser frame_converter)
add_dependencies(bkoisrv3  rpc_parser)


#add_dependencies(mbk02   COMMon)
#add_dependencies(comapp2  comapp1)
#add_dependencies(test_srv1 comapp1 comapp2)

#SET_PROPERTY(TARGET ASN_Serv PROPERTY FOLDER "Servers")
SET_PROPERTY(TARGET comapp1  PROPERTY FOLDER "Servers")
SET_PROPERTY(TARGET comapp2  PROPERTY FOLDER "Servers")
SET_PROPERTY(TARGET comappFrame  PROPERTY FOLDER "Servers")
SET_PROPERTY(TARGET COMMon   PROPERTY FOLDER "Servers")
SET_PROPERTY(TARGET mbk04   PROPERTY FOLDER "Servers")
SET_PROPERTY(TARGET MBK07	 PROPERTY FOLDER "Servers")
SET_PROPERTY(TARGET kpa_mch1 PROPERTY FOLDER "Servers")
SET_PROPERTY(TARGET kpa_mch2 PROPERTY FOLDER "Servers")
SET_PROPERTY(TARGET mkpd PROPERTY FOLDER "Servers")
SET_PROPERTY(TARGET bkoisrv1 PROPERTY FOLDER "Servers")
SET_PROPERTY(TARGET bkoisrv2 PROPERTY FOLDER "Servers")
SET_PROPERTY(TARGET bkoisrv3 PROPERTY FOLDER "Servers")
SET_PROPERTY(TARGET test1003srv PROPERTY FOLDER "Servers")
SET_PROPERTY(TARGET UKP PROPERTY FOLDER "Servers")
SET_PROPERTY(TARGET pk_sep PROPERTY FOLDER "Servers")
SET_PROPERTY(TARGET BTI1553  PROPERTY FOLDER	 "Stubs")
SET_PROPERTY(TARGET BTICARD  PROPERTY FOLDER	 "Stubs")
SET_PROPERTY(TARGET hpe1472_32  PROPERTY FOLDER  "Stubs")
SET_PROPERTY(TARGET rsnrpz_32  PROPERTY FOLDER	 "Stubs")
SET_PROPERTY(TARGET test1003  PROPERTY FOLDER	 "Stubs")
SET_PROPERTY(TARGET unads128  PROPERTY FOLDER	 "Stubs")
SET_PROPERTY(TARGET unfoi_32  PROPERTY FOLDER	 "Stubs")
SET_PROPERTY(TARGET unis4  PROPERTY FOLDER		 "Stubs")
SET_PROPERTY(TARGET unkp50_32  PROPERTY FOLDER	 "Stubs")
SET_PROPERTY(TARGET unmbase_32  PROPERTY FOLDER  "Stubs")
SET_PROPERTY(TARGET unmbkoi_32  PROPERTY FOLDER	 "Stubs")
SET_PROPERTY(TARGET unmbkupi_32  PROPERTY FOLDER "Stubs")
SET_PROPERTY(TARGET unmds32_32  PROPERTY FOLDER  "Stubs")
SET_PROPERTY(TARGET unmfsk24_32  PROPERTY FOLDER "Stubs")
SET_PROPERTY(TARGET unmkprm_32  PROPERTY FOLDER  "Stubs")
SET_PROPERTY(TARGET unmn3i_32  PROPERTY FOLDER   "Stubs")
SET_PROPERTY(TARGET unmn8i_32  PROPERTY FOLDER   "Stubs")
SET_PROPERTY(TARGET unmosc5_32  PROPERTY FOLDER  "Stubs")
SET_PROPERTY(TARGET unms_32  PROPERTY FOLDER	 "Stubs")
SET_PROPERTY(TARGET unmt8k4l_32  PROPERTY FOLDER "Stubs")
SET_PROPERTY(TARGET unols_32  PROPERTY FOLDER	 "Stubs")
SET_PROPERTY(TARGET unrbstd_32  PROPERTY FOLDER  "Stubs")
SET_PROPERTY(TARGET unrfsw_32  PROPERTY FOLDER	 "Stubs")
SET_PROPERTY(TARGET unvvk4  PROPERTY FOLDER		 "Stubs")
SET_PROPERTY(TARGET visa32  PROPERTY FOLDER		 "Stubs")
SET_PROPERTY(TARGET rssmf_32  PROPERTY FOLDER		 "Stubs")
SET_PROPERTY(TARGET Vtvm6068_32  PROPERTY FOLDER "Stubs")
SET_PROPERTY(TARGET unmvi102_32  PROPERTY FOLDER "Stubs")

SET_PROPERTY(TARGET fast_connect  PROPERTY FOLDER "Tools")
SET_PROPERTY(TARGET RomCalc  PROPERTY FOLDER	  "Tools")

SET_PROPERTY(TARGET crash_service  PROPERTY FOLDER	  "Tools")
SET_PROPERTY(TARGET ukp_converter  PROPERTY FOLDER	  "Tools")
SET_PROPERTY(TARGET logs_reporter  PROPERTY FOLDER	  "Tools")

SET_PROPERTY(TARGET qtservice  PROPERTY FOLDER	"Lib")
SET_PROPERTY(TARGET fftw3  PROPERTY FOLDER	"Lib/fft")
SET_PROPERTY(TARGET bench  PROPERTY FOLDER	"Lib/fft")
SET_PROPERTY(TARGET fftw3_omp  PROPERTY FOLDER	"Lib/fft")
#SET_PROPERTY(TARGET git2  PROPERTY FOLDER	"Lib")

#SET_PROPERTY(TARGET asnlibDLL  PROPERTY FOLDER  "Lib")
SET_PROPERTY(TARGET cbk_pkodll  PROPERTY FOLDER "Lib/CBK")
SET_PROPERTY(TARGET CBKFlash  PROPERTY FOLDER   "Lib/CBK")
SET_PROPERTY(TARGET Common_lib  PROPERTY FOLDER "Lib/CBK")

SET_PROPERTY(TARGET clean_hash_files  PROPERTY FOLDER	"ServerSide")

IF(DEFINED SPO_TEST)
	SET_PROPERTY(TARGET gmock  PROPERTY FOLDER		"Tests/Tools")
	SET_PROPERTY(TARGET gmock_main  PROPERTY FOLDER "Tests/Tools")
	SET_PROPERTY(TARGET gtest PROPERTY FOLDER		"Tests/Tools")
	SET_PROPERTY(TARGET gtest_main PROPERTY FOLDER	"Tests/Tools")
	SET_PROPERTY(TARGET test_srv1 PROPERTY FOLDER	"Tests")
	SET_PROPERTY(TARGET test_srv2 PROPERTY FOLDER	"Tests")
ENDIF()

