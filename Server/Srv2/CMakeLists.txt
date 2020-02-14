project(Server2)
cmake_minimum_required(VERSION 2.8)

set(CMAKE_AUTOMOC ON)
enable_language(CXX)

add_definitions(-DSECOND_SERVER)
add_definitions(-D__WIN32__)

add_definitions(-DNOMINMAX)

file(TO_NATIVE_PATH "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}" COMMON_BIN_DIR)
file(TO_NATIVE_PATH "${PROJECT_SOURCE_DIR}" COMMON_PR_DIR)

find_package (Qt5 COMPONENTS REQUIRED Core Gui Network test )



SET(SERV_SOURCES main.cpp application.cpp STUFFModule.cpp)
SET(SERV_HEADERS application.h STUFFModule.h threads.hpp)

link_directories($ENV{VISA_HOME}/LIB/MSC $ENV{OMNIBUS_HOME}/lib ${Boost_LIBRARY_DIRS} ${SPO_BUILD_PATH}/lib)



ADD_KPA_COMPONENTS(PUOP Tools Operators srv2Impl BKOIOLS PowerSource KP50 VVK IS4 OLS ADS MFSK24 MBASE MN8 MN3 RS422 OSC5 RFSK TEST_1003
                                 CRC NRPZ RRC101 RBStd serial_port Settings Generated_tables ResMgr Tools N9010A DPO4054B frame)


#Реализованы в клиенте

fullyremove_impl(frame cbkinf_descriptor.h)
fullyremove_impl(frame cbkinf_descriptor.cpp)
fullyremove_impl(frame frame_inf_xmlparser.hpp)
fullyremove_impl(frame frameReceiver.cpp)
fullyremove_impl(frame frameReceiver.h)
fullyremove_impl(frame MKIModule.cpp)
fullyremove_impl(frame MKIModule.h)
fullyremove_impl(frame syncframes.cpp)
fullyremove_impl(frame syncframes.h)
fullyremove_impl(frame mchi_descriptor.hpp)
fullyremove_impl(frame frameSettings.hpp)
fullyremove_impl(BKOIOLS BKOIReceiver.h)
fullyremove_impl(BKOIOLS BKOIReceiver.cpp)

###
#if (NOT CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
#    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Werror")
#endif()
find_package(libmongocxx REQUIRED)
include_directories(${LIBMONGOCXX_INCLUDE_DIRS})
###

include_directories(${KPA_COMPONENTS_INCLUDE} $ENV{MONGO_HOME}/include ${PROJECT_BINARY_DIR}	${PROJECT_SOURCE_DIR} ${PROJECT_SOURCE_DIR}/../../../lib/socket_rpc/include 
${PROJECT_SOURCE_DIR}/../../../lib/frame_converter ${PROJECT_SOURCE_DIR}/../../../lib/mongo_ctrl ${PROJECT_SOURCE_DIR}/../../../lib/common_functions ${PROJECT_SOURCE_DIR}/../../../lib/common_widgets ${PROJECT_SOURCE_DIR}/../../../lib/mongo_ctrl_v3 ${PROJECT_SOURCE_DIR}/../../../lib/db_ctrl)
include_directories($ENV{MONGO_HOME}/include/libmongoc-1.0 $ENV{MONGO_HOME}/include/libbson-1.0 $ENV{MONGO_HOME}/include/mongocxx/v_noabi $ENV{MONGO_HOME}/include/bsoncxx/v_noabi)
link_directories($ENV{VISA_HOME}/LIB/MSC $ENV{OMNIBUS_HOME}/lib ${Boost_LIBRARY_DIRS} $ENV{MONGO_HOME}/lib)

SET(RPC_SOURCES 		${PROJECT_SOURCE_DIR}/comapp2_socket_rpc.h
                    ${PROJECT_SOURCE_DIR}/comapp2_socket_rpc.cpp
                    ${PROJECT_SOURCE_DIR}/../../COMMonitor/monitor_rpc.h
                    ${PROJECT_SOURCE_DIR}/../../COMMonitor/monitor_rpc.cpp
					${PROJECT_SOURCE_DIR}/../KPA_MCH2/kpa_mch2_rpc.h
					${PROJECT_SOURCE_DIR}/../KPA_MCH2/kpa_mch2_rpc.cpp
)

SET(OPERATORS)
SET(OPERATORS_GEN)
SET(OMNIBUS_FILES)
SET(DEVICES)
SET(DEVICES_MISC)
SET(MOCK_OBJECTS)
foreach(srcFile ${KPA_COMPONENTS_SOURCES})
    set(tmp_fname)
    string( TOLOWER "${srcFile}" tmp_fname )
    if(${srcFile} MATCHES "Operatory.*impl")
      list(APPEND OPERATORS_GEN ${srcFile})
    elseif(${srcFile} MATCHES ".*_mock.*")
      list(APPEND MOCK_OBJECTS ${srcFile})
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
source_group(GENERATED_MOC FILES ${MOC_SOURCES})
source_group(MOCK FILES ${MOCK_OBJECTS})

add_executable(comapp2 WIN32 ${RPC_SOURCES} ${KPA_COMPONENTS_SOURCES} ${SERV_SOURCES} ${SERV_HEADERS})
target_link_libraries (comapp2 ${QT_LIBRARIES} ${Boost_LIBRARIES} socket_rpc
                                             unkp50_32.lib unmosc5_32.lib unvvk4.lib unis4.lib
                                             unols_32.lib unmbase_32.lib unmn8i_32.lib unmn3i_32.lib
                                             unmfsk24_32.lib Vtvm6068_32.lib unads128_32.lib
                                             VISA32.lib Winmm.lib unrbstd_32.lib rsnrpz.lib test1003.lib mongo_controller_v3 db_ctrl common_widgets ${LIBMONGOCXX_LIBRARIES})


set_target_properties(comapp2 PROPERTIES COMPILE_FLAGS "/MP /EHa /Zc:wchar_t /wd4503 /wd4251" )

set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} /SAFESEH:NO")
set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} /SAFESEH:NO")
set(CMAKE_MODULE_LINKER_FLAGS "${CMAKE_MODULE_LINKER_FLAGS} /SAFESEH:NO")

ADD_CUSTOM_COMMAND(TARGET comapp2
    PRE_BUILD
    COMMAND rpc_parser ${PROJECT_SOURCE_DIR}/application.h ${PROJECT_SOURCE_DIR} comapp2
)

QT5_USE_MODULES(comapp2 Widgets Core Gui Network SerialPort)
IF(DEFINED SPO_TEST)
    add_subdirectory(tests_srv2)
    add_dependencies(test_srv2 comapp2)
ENDIF()

qt5_use_modules(comapp2 Core Widgets Gui Network Sql SerialPort)

set (COMAPP2_plugin_SOURCES comapp2_plugin.h comapp2_plugin.cpp ${PROJECT_SOURCE_DIR}/comapp2_rpc.h ${PROJECT_SOURCE_DIR}/comapp2_rpc.cpp)

add_library(comapp2_plugin SHARED ${COMAPP2_plugin_SOURCES} )
target_link_libraries(comapp2_plugin ${Qt5Core_LIBRARIES}  ${Qt5Widgets_LIBRARIES} common_functions db_ctrl mongo_controller_v3 socket_rpc)
qt5_use_modules(comapp2_plugin Core Widgets)