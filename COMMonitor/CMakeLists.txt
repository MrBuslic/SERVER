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
						Listeners/MKO_db.cpp
						Listeners/Control_BAO.cpp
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
						Listeners/MKO_db.h
						Listeners/Control_BAO.h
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
						MkoDbWriter.cpp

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
						MkoDbWriter.h


  						${CYCLOGRAM_HEADERS}
  						${UKP_HEADERS}
  						${LISTENERS_HEADERS}
						)

add_definitions(-DNOMINMAX)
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
find_package (Qt5Network)

include_directories(${Qt5Core_INCLUDES})
include_directories(${Qt5Gui_INCLUDES})
include_directories(${Qt5Network_INCLUDES})
include_directories(${Qt5Widgets_INCLUDES})
include_directories(${Boost_INCLUDE_DIRS})
include_directories($ENV{LOKI_HOME}/include)

add_definitions(-DWIN32_LEAN_AND_MEAN -DSEQREAD_DMA)
ADD_KPA_COMPONENTS(omnibus_lib CRC ResMgr OKs bu_arrays xch_mon Tools CallProfiler)

set (CMAKE_AUTOMOC ON)

#source_group(MOC FILES ${MOC_SOURCES})

include_directories(${KPA_COMPONENTS_INCLUDE} $ENV{MONGO_HOME}/include ../src/Devices/BKUPI/MKO/OKs/ ../src/Devices/BKUPI/MKO/bu_arrays/ ${PROJECT_SOURCE_DIR}/../../lib/socket_rpc/include ${PROJECT_SOURCE_DIR}/../../vendor/breakpad/src ../../lib/mongo_ctrl ../../lib/mongo_ctrl_v3 ../../lib/db_ctrl
${PROJECT_SOURCE_DIR}/../../lib/common_functions ${PROJECT_SOURCE_DIR}/../../lib/common_widgets)
#include_directories($ENV{MONGO_HOME}/include/libmongoc-1.0 $ENV{MONGO_HOME}/include/libbson-1.0 $ENV{MONGO_HOME}/include/mongocxx/v_noabi $ENV{MONGO_HOME}/include/bsoncxx/v_noabi)

###
#if (NOT CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
#    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Werror")
#endif()
find_package(libmongocxx REQUIRED)
include_directories(${LIBMONGOCXX_INCLUDE_DIRS})
###

link_directories($ENV{VISA_HOME}/LIB/MSC $ENV{OMNIBUS_HOME}/lib ${SPO_BUILD_PATH}/lib $ENV{MONGO_HOME}/lib ${PROJECT_SOURCE_DIR}/../../vendor/breakpad/src/client/windows/${CMAKE_BUILD_TYPE}/lib)

SET(RPC_SOURCES ${PROJECT_SOURCE_DIR}/monitor_socket_rpc.h ${PROJECT_SOURCE_DIR}/monitor_socket_rpc.cpp)
#set_source_files_properties(${RPC_SOURCES} PROPERTIES GENERATED TRUE)

add_executable(COMMon WIN32 ${SOURCES} ${RPC_SOURCES}
			  ${HEADERS}
			  ${MOC_SOURCES}
			  ${QT_SERVICE_CPP}
			  ${KPA_COMPONENTS_SOURCES}
			  icon.rc)

set_target_properties(COMMon PROPERTIES COMPILE_FLAGS "/MP /EHa /Zc:wchar_t /wd4503 /wd4251" )

target_link_libraries (COMMon ${QT_LIBRARIES} ${Boost_LIBRARIES} BTI1553.LIB BTICARD.LIB  socket_rpc #logging.lib Winmm.lib
							 common.lib crash_generation_client.lib exception_handler.lib  mongo_controller_v3 common_widgets db_ctrl ${LIBMONGOCXX_LIBRARIES})

qt5_use_modules(COMMon Core Widgets Gui Network)

file(TO_NATIVE_PATH "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}" COMMON_BIN_DIR)





ADD_CUSTOM_COMMAND(TARGET COMMon
	PRE_BUILD
	COMMAND rpc_parser ${PROJECT_SOURCE_DIR}/mon_application.h ${PROJECT_SOURCE_DIR} monitor
)