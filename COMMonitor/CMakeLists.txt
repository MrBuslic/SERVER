project(COMMon)
cmake_minimum_required(VERSION 2.8)

enable_language(CXX)
set (PROJECT COMMon)

set(LISTENERS 
						Listeners/CBKNPK.cpp
						Listeners/OKNPK.cpp
						Listeners/XChg.cpp
						Listeners/MCANPK.cpp
						Listeners/BU_OKCollector.cpp
						Listeners/BU_TimeStamp.cpp
						Listeners/BU_MBK04Data.cpp
						Listeners/BU_MkoData.cpp
						Listeners/PUPS_732.cpp
						Listeners/TMSensor.cpp
	)

set(LISTENERS_HEADERS
	  					Listeners/BaseListener.h
						Listeners/CBKNPK.h
						Listeners/OKNPK.h
						Listeners/XChg.h
						Listeners/MCANPK.h
						Listeners/BU_OKCollector.h
						Listeners/BU_TimeStamp.h
						Listeners/BU_MBK04Data.h
						Listeners/BU_MkoData.h
						Listeners/PUPS_732.h
						Listeners/TMSensor.h
	)

set(MON_CORE
 						MKO_Monitor.cpp
						MKO_Monitor_Arrays.cpp
						MKO_Monitor_Cyclogram.cpp
						MKO_Monitor_helpers.cpp
						MKO_Monitor_TimeStamps.cpp
						MKO_Monitor_XChg.cpp
						MKO_Monitor_ModulesNpk.cpp
	)

set(UKP
						UKP/ukp_data.cpp
						UKP/ukp_receiver.cpp
	)

set(UKP_HEADERS
						UKP/ukp_data.h
						UKP/ukp_receiver.h
	)

set(CYCLOGRAM 
						Cycle/CycleCore.cpp
						Cycle/CycleOperations.cpp
						Cycle/CyclePrimitives.cpp

						Cycle/CycleXMLReader.cpp
	)

set(CYCLOGRAM_HEADERS
						Cycle/CycleCore.h
						Cycle/CycleOperations.h
						Cycle/CyclePrimitives.h
	
	  					Cycle/CycleXMLReader.h
	)

set(SOURCES main.cpp
						mon_application.cpp
						ListenersCommitter.cpp
						BU_DataStructs.cpp
						MArrayReader.cpp

						${CYCLOGRAM}
						${UKP}
						${MON_CORE}
						${LISTENERS}
						)

set(HEADERS mon_application.h
						MKO_Monitor.h
						BU_DataStructs.h
						MArrayReader.h
						ListenersCommitter.h


  						${CYCLOGRAM_HEADERS}
  						${UKP_HEADERS}
  						${LISTENERS_HEADERS}
						)

source_group(Cyclogram FILES ${CYCLOGRAM_HEADERS} ${CYCLOGRAM})
source_group(Listeners FILES ${LISTENERS_HEADERS} ${LISTENERS})
source_group(Core FILES ${MON_CORE} MKO_Monitor.h})
source_group(UKP FILES ${UKP_HEADERS} ${UKP})

SET (GLOBAL_INCLUDE ${PROJECT_SOURCE_DIR}/../src)

include (${PROJECT_SOURCE_DIR}/../recurse_source_find.txt)
build_project_recursively("*.h;*.hpp;*.cpp;*.c" ${GLOBAL_INCLUDE})
MESSAGE(${GLOBAL_INCLUDE})

find_package (Qt5Core)
find_package (Qt5Gui)
find_package (Qt5AxServer)
find_package (Boost)

include_directories(${Qt5Core_INCLUDES})
include_directories(${Qt5Gui_INCLUDES})
include_directories(${Qt5Widgets_INCLUDES})
include_directories(${Boost_INCLUDE_DIRS})
include_directories($ENV{LOKI_HOME}/include)


ADD_KPA_COMPONENTS(omnibus_lib CRC ResMgr OKs bu_arrays xch_mon Tools CallProfiler)

set (CMAKE_AUTOMOC ON)

#source_group(MOC FILES ${MOC_SOURCES})

include_directories(${KPA_COMPONENTS_INCLUDE} ../src/Devices/BKUPI/MKO/OKs/ ../src/Devices/BKUPI/MKO/bu_arrays/  ${PROJECT_SOURCE_DIR}/../../vendor/breakpad/src)

link_directories($ENV{VISA_HOME}/LIB/MSC $ENV{OMNIBUS_HOME}/lib ${SPO_BUILD_PATH}/lib ${PROJECT_SOURCE_DIR}/../../vendor/breakpad/src/client/windows/${CMAKE_BUILD_TYPE}/lib)

add_executable(COMMon WIN32 ${SOURCES} 
			  ${HEADERS} 
			  ${MOC_SOURCES} 
			  ${QT_SERVICE_CPP}
			  ${KPA_COMPONENTS_SOURCES}
			  icon.rc)
target_link_libraries (${PROJECT} ${Boost_LIBRARIES} qtservice.lib BTI1553.LIB BTICARD.LIB #logging.lib Winmm.lib
							 common.lib crash_generation_client.lib exception_handler.lib)

qt5_use_modules(COMMon Core Widgets Gui Network AxServer AxContainer)

file(TO_NATIVE_PATH "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}" COMMON_BIN_DIR)

set_target_properties(COMMon PROPERTIES COMPILE_FLAGS "/MP /EHa /Zc:wchar_t /wd\"4503\"" )
target_link_libraries (COMMon ${QT_LIBRARIES} ${Boost_LIBRARIES} qtservice.lib)

ADD_CUSTOM_COMMAND(TARGET COMMon
									 POST_BUILD
									 COMMAND idc.exe ARGS  		${COMMON_BIN_DIR}\\COMMon.exe /idl ${COMMON_BIN_DIR}\\common.idl
									 COMMAND midl.exe ARGS 		${COMMON_BIN_DIR}\\COMMon.idl /tlb ${COMMON_BIN_DIR}\\common.tlb
									 COMMAND dumpcpp.exe ARGS ${COMMON_BIN_DIR}\\common.tlb -o 	${COMMON_BIN_DIR}\\common -n commonLib
							     COMMAND cd ${COMMON_BIN_DIR} && fast_connect.exe common
							     COMMAND dir ${COMMON_BIN_DIR}\\..\\..\\TLB || mkdir ${COMMON_BIN_DIR}\\..\\..\\TLB
                   COMMAND copy ${COMMON_BIN_DIR}\\common.tlb ${COMMON_BIN_DIR}\\..\\..\\TLB\\common.tlb /Y
                   COMMAND copy ${COMMON_BIN_DIR}\\common.cpp ${COMMON_BIN_DIR}\\..\\..\\TLB\\common.cpp /Y
                   COMMAND copy ${COMMON_BIN_DIR}\\common.h ${COMMON_BIN_DIR}\\..\\..\\TLB\\common.h /Y)