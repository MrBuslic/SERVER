project(Server1)
cmake_minimum_required(VERSION 2.8)

enable_language(CXX)


qt4_wrap_cpp (MOC_SOURCES  ${KPA_COMPONENTS_SOURCES} ${SERV_HEADERS})

add_executable(comapp1 WIN32 ${SOURCES} ${HEADERS} ${MOC_SOURCES} ${KPA_COMPONENTS_SOURCES} ${SERV_SOURCES} ${SERV_HEADERS})
target_link_libraries (comapp1 ${QT_LIBRARIES} ${Boost_LIBRARIES} qtservice.lib 
											 unkp50_32.lib unmosc5_32.lib unfoi_32.lib unvvk4.lib unis4.lib unmt8k4l_32.lib
											 unols_32.lib unmbase_32.lib unmds32_32.lib unmn8i_32.lib unmn3i_32.lib 
											 unmfsk24_32.lib Vtvm6068_32.lib unrfsw_32.lib unads128_32.lib unms_32.lib 
											 BTICARD.lib BTI1553.lib VISA32.lib Winmm.lib unmkprm_32.lib unmbkoi_32.lib unmbkupi_32.lib
											 cbk_pkodll.lib CBKFlash.lib unrbstd_32.lib rsnrpz.lib test1003.lib LKALib.lib)

ADD_CUSTOM_COMMAND(TARGET comapp1
									 POST_BUILD
									 COMMAND idc.exe ARGS  		${COMMON_BIN_DIR}\\comapp1.exe /idl ${COMMON_BIN_DIR}\\comapp1.idl
									 COMMAND midl.exe ARGS 		${COMMON_BIN_DIR}\\comapp1.idl /tlb ${COMMON_BIN_DIR}\\comapp1.tlb
									 COMMAND dumpcpp.exe ARGS ${COMMON_BIN_DIR}\\comapp1.tlb -o 	${COMMON_BIN_DIR}\\comapp1 -n comapp1Lib
									 COMMAND cd ${COMMON_BIN_DIR} && fast_connect.exe comapp1
									 COMMAND dir ${COMMON_BIN_DIR}\\..\\..\\TLB || mkdir ${COMMON_BIN_DIR}\\..\\..\\TLB
                   COMMAND copy ${COMMON_BIN_DIR}\\comapp1.tlb ${COMMON_BIN_DIR}\\..\\..\\TLB\\comapp1.tlb /Y
                   COMMAND copy ${COMMON_BIN_DIR}\\comapp1.cpp ${COMMON_BIN_DIR}\\..\\..\\TLB\\comapp1.cpp /Y
                   COMMAND copy ${COMMON_BIN_DIR}\\comapp1.h ${COMMON_BIN_DIR}\\..\\..\\TLB\\comapp1.h /Y)

set_target_properties(comapp1 PROPERTIES COMPILE_FLAGS "/EHa /wd\"4503\"" )

set_source_files_properties(../common.h ../common.cpp ../asn_server.h ../asn_server.cpp ../MBK07.h ../MBK07.cpp PROPERTIES GENERATED TRUE)

add_custom_command(OUTPUT ${COMMON_PR_DIR}\\common.cpp ${COMMON_PR_DIR}\\common.h ${COMMON_PR_DIR}\\asn_server.cpp ${COMMON_PR_DIR}\\asn_server.h ${COMMON_PR_DIR}\\MBK07.cpp ${COMMON_PR_DIR}\\MBK07.h
									 COMMAND copy ARGS ${COMMON_BIN_DIR}\\common.cpp 		${COMMON_PR_DIR}\\common.cpp /Y
									 COMMAND copy ARGS ${COMMON_BIN_DIR}\\common.h 			${COMMON_PR_DIR}\\common.h /Y
									 COMMAND copy ARGS ${COMMON_BIN_DIR}\\asn_server.cpp 		${COMMON_PR_DIR}\\asn_server.cpp /Y
									 COMMAND copy ARGS ${COMMON_BIN_DIR}\\asn_server.h 			${COMMON_PR_DIR}\\asn_server.h /Y									 
									 COMMAND copy ARGS ${COMMON_BIN_DIR}\\MBK07.cpp 		${COMMON_PR_DIR}\\MBK07.cpp /Y
									 COMMAND copy ARGS ${COMMON_BIN_DIR}\\MBK07.h 			${COMMON_PR_DIR}\\MBK07.h /Y)									 
